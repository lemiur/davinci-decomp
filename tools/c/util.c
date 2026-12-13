/* Memory, files, strings, hashing and paths. */
#include "walk.h"

#include <windows.h>
#include <bcrypt.h>

void die(const char *fmt, ...)
{
	va_list ap;
	fflush(stdout);
	fputs("dvc: ", stderr);
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	fputc('\n', stderr);
	exit(2);
}

void warn(const char *fmt, ...)
{
	va_list ap;
	fflush(stdout);
	fputs("dvc: warning: ", stderr);
	va_start(ap, fmt);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	fputc('\n', stderr);
}

void *xmalloc(size_t n)
{
	void *p = malloc(n ? n : 1);
	if (!p)
		die("out of memory");
	return p;
}

void *xcalloc(size_t n, size_t m)
{
	void *p = calloc(n ? n : 1, m ? m : 1);
	if (!p)
		die("out of memory");
	return p;
}

void *xrealloc(void *p, size_t n)
{
	p = realloc(p, n ? n : 1);
	if (!p)
		die("out of memory");
	return p;
}

char *xstrdup(const char *s)
{
	return xstrndup(s, strlen(s));
}

char *xstrndup(const char *s, size_t n)
{
	char *p = xmalloc(n + 1);
	memcpy(p, s, n);
	p[n] = 0;
	return p;
}

int read_file(const char *path, Blob *out)
{
	FILE *f = fopen(path, "rb");
	long long n;
	out->data = NULL;
	out->size = 0;
	if (!f)
		return -1;
	_fseeki64(f, 0, SEEK_END);
	n = _ftelli64(f);
	_fseeki64(f, 0, SEEK_SET);
	if (n < 0) {
		fclose(f);
		return -1;
	}
	out->data = xmalloc((size_t)n + 1);
	out->size = fread(out->data, 1, (size_t)n, f);
	out->data[out->size] = 0;
	fclose(f);
	return out->size == (size_t)n ? 0 : -1;
}

void make_parent_dirs(const char *path)
{
	char *p = xstrdup(path);
	char *q;
	for (q = p; *q; q++) {
		if ((*q == '/' || *q == '\\') && q > p && q[-1] != ':') {
			char c = *q;
			*q = 0;
			CreateDirectoryA(p, NULL);
			*q = c;
		}
	}
	free(p);
}

int write_file(const char *path, const void *data, size_t size)
{
	FILE *f;
	make_parent_dirs(path);
	f = fopen(path, "wb");
	if (!f)
		return -1;
	if (fwrite(data, 1, size, f) != size) {
		fclose(f);
		return -1;
	}
	return fclose(f);
}

int file_exists(const char *path)
{
	DWORD a = GetFileAttributesA(path);
	return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static void sb_grow(Str *b, size_t extra)
{
	if (b->len + extra + 1 > b->cap) {
		size_t cap = b->cap ? b->cap * 2 : 256;
		while (cap < b->len + extra + 1)
			cap *= 2;
		b->s = xrealloc(b->s, cap);
		b->cap = cap;
	}
}

void sb_putc(Str *b, char c)
{
	sb_grow(b, 1);
	b->s[b->len++] = c;
	b->s[b->len] = 0;
}

void sb_putn(Str *b, const char *s, size_t n)
{
	sb_grow(b, n);
	memcpy(b->s + b->len, s, n);
	b->len += n;
	b->s[b->len] = 0;
}

void sb_puts(Str *b, const char *s)
{
	sb_putn(b, s, strlen(s));
}

void sb_printf(Str *b, const char *fmt, ...)
{
	va_list ap;
	int n;
	va_start(ap, fmt);
	n = _vscprintf(fmt, ap);
	va_end(ap);
	if (n < 0)
		return;
	sb_grow(b, (size_t)n);
	va_start(ap, fmt);
	vsnprintf(b->s + b->len, (size_t)n + 1, fmt, ap);
	va_end(ap);
	b->len += (size_t)n;
}

void sb_clear(Str *b)
{
	b->len = 0;
	if (b->s)
		b->s[0] = 0;
}

void sb_free(Str *b)
{
	free(b->s);
	b->s = NULL;
	b->len = b->cap = 0;
}

u64 fnv1a(const void *p, size_t n, u64 h)
{
	const u8 *c = p;
	size_t i;
	if (!h)
		h = 0xcbf29ce484222325ull;
	for (i = 0; i < n; i++) {
		h ^= c[i];
		h *= 0x100000001b3ull;
	}
	return h;
}

int sha256_file(const char *path, char hex[65])
{
	BCRYPT_ALG_HANDLE alg = NULL;
	BCRYPT_HASH_HANDLE h = NULL;
	u8 digest[32];
	static u8 buf[1 << 20];
	size_t n;
	int i, rc = -1;
	FILE *f = fopen(path, "rb");
	if (!f)
		return -1;
	if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, NULL, 0) != 0)
		goto done;
	if (BCryptCreateHash(alg, &h, NULL, 0, NULL, 0, 0) != 0)
		goto done;
	while ((n = fread(buf, 1, sizeof buf, f)) > 0)
		if (BCryptHashData(h, buf, (ULONG)n, 0) != 0)
			goto done;
	if (BCryptFinishHash(h, digest, sizeof digest, 0) != 0)
		goto done;
	for (i = 0; i < 32; i++)
		sprintf(hex + i * 2, "%02x", digest[i]);
	rc = 0;
done:
	if (h)
		BCryptDestroyHash(h);
	if (alg)
		BCryptCloseAlgorithmProvider(alg, 0);
	fclose(f);
	return rc;
}

void path_slashes(char *p)
{
	for (; *p; p++)
		if (*p == '\\')
			*p = '/';
}

const char *repo_root(void)
{
	static char *root;
	char buf[MAX_PATH * 2];
	char *probe;
	if (root)
		return root;
	if (getenv("DVC_ROOT")) {
		root = xstrdup(getenv("DVC_ROOT"));
		path_slashes(root);
		return root;
	}
	if (!GetCurrentDirectoryA(sizeof buf, buf))
		die("cannot read the current directory");
	path_slashes(buf);
	for (;;) {
		char *slash;
		probe = path_join(buf, "config/target.tsv");
		if (file_exists(probe)) {
			free(probe);
			root = xstrdup(buf);
			return root;
		}
		free(probe);
		slash = strrchr(buf, '/');
		if (!slash || slash == buf || slash[-1] == ':')
			break;
		*slash = 0;
	}
	die("not inside the davinci-decomp checkout (no config/target.tsv above the current directory); set DVC_ROOT");
}

char *path_join(const char *a, const char *b)
{
	size_t la = strlen(a);
	char *p = xmalloc(la + strlen(b) + 2);
	strcpy(p, a);
	if (la && a[la - 1] != '/' && a[la - 1] != '\\')
		strcat(p, "/");
	strcat(p, b);
	path_slashes(p);
	return p;
}

char *path_dir(const char *p)
{
	const char *s1 = strrchr(p, '/'), *s2 = strrchr(p, '\\');
	const char *s = s1 > s2 ? s1 : s2;
	if (!s)
		return xstrdup(".");
	return xstrndup(p, (size_t)(s - p));
}

const char *path_base(const char *p)
{
	const char *s1 = strrchr(p, '/'), *s2 = strrchr(p, '\\');
	const char *s = s1 > s2 ? s1 : s2;
	return s ? s + 1 : p;
}

char *path_rel(const char *path)
{
	char full[MAX_PATH * 2];
	const char *root = repo_root();
	size_t n = strlen(root);
	char *r;
	if (!GetFullPathNameA(path, sizeof full, full, NULL))
		return xstrdup(path);
	path_slashes(full);
	if (_strnicmp(full, root, n) == 0 && full[n] == '/')
		r = xstrdup(full + n + 1);
	else
		r = xstrdup(full);
	return r;
}

int ends_with_ci(const char *s, const char *suffix)
{
	size_t a = strlen(s), b = strlen(suffix);
	return a >= b && _stricmp(s + a - b, suffix) == 0;
}

int contains_ci(const char *hay, const char *needle)
{
	size_t n = strlen(needle);
	if (!n)
		return 1;
	for (; *hay; hay++)
		if (_strnicmp(hay, needle, n) == 0)
			return 1;
	return 0;
}

typedef struct {
	char *name;
	DWORD attributes;
	FILETIME modified;
	DWORD high, low;
} WalkEntry;

static int cmp_names(const void *a, const void *b)
{
	return strcmp(((const WalkEntry *)a)->name, ((const WalkEntry *)b)->name);
}

static int walk(const char *dir, WalkFn fn, void *ctx, u64 *stamp)
{
	WIN32_FIND_DATAA fd;
	char *pattern = path_join(dir, "*");
	HANDLE h = FindFirstFileA(pattern, &fd);
	WalkEntry *names = NULL;
	int n = 0, cap = 0, i, ok;
	free(pattern);
	if (h == INVALID_HANDLE_VALUE)
		return 0;
	do {
		if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, ".."))
			continue;
		if (n == cap) {
			cap = cap ? cap * 2 : 64;
			names = xrealloc(names, sizeof *names * cap);
		}
		names[n++] = (WalkEntry){xstrdup(fd.cFileName), fd.dwFileAttributes,
		                         fd.ftLastWriteTime, fd.nFileSizeHigh, fd.nFileSizeLow};
	} while (FindNextFileA(h, &fd));
	ok = GetLastError() == ERROR_NO_MORE_FILES;
	FindClose(h);
	qsort(names, n, sizeof *names, cmp_names);
	for (i = 0; i < n; i++) {
		char *p = path_join(dir, names[i].name);
		DWORD a = names[i].attributes;
		if (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY))
			ok &= walk(p, fn, ctx, stamp);
		else if (stamp) {
			*stamp = fnv1a(p, strlen(p) + 1, *stamp);
			*stamp = fnv1a(&names[i].modified, sizeof names[i].modified, *stamp);
			*stamp = fnv1a(&names[i].high, sizeof names[i].high, *stamp);
			*stamp = fnv1a(&names[i].low, sizeof names[i].low, *stamp);
		} else
			fn(p, ctx);
		free(p);
		free(names[i].name);
	}
	free(names);
	return ok;
}

void walk_files(const char *dir, WalkFn fn, void *ctx)
{
	walk(dir, fn, ctx, NULL);
}

int is_dir(const char *path)
{
	DWORD a = GetFileAttributesA(path);
	return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

int tree_stamp(const char *dir, u64 *stamp)
{
	return walk(dir, NULL, NULL, stamp);
}
