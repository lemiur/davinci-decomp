/* Flattening a unit for cromper, which compiles one text with -nostdinc and no include folders.
 * Every #include is replaced by the file's text between #line directives, so __LINE__ and diagnostics keep
 * their files and lines. Lookup follows CodeWarrior's recursive access paths: the including file's folder first,
 * then any file under src/ or include/ whose path ends with the name. */
#include "dvc.h"

typedef struct {
	char **paths; /* every file under src/ and include/, repo-relative with forward slashes */
	int n, cap;
} Index;

static Index idx;
static int idx_built;

static void idx_add(const char *path, void *ctx)
{
	(void)ctx;
	if (idx.n == idx.cap) {
		idx.cap = idx.cap ? idx.cap * 2 : 1024;
		idx.paths = xrealloc(idx.paths, sizeof *idx.paths * idx.cap);
	}
	idx.paths[idx.n++] = path_rel(path);
}

static void idx_build(void)
{
	char *d;
	if (idx_built)
		return;
	idx_built = 1;
	d = path_join(repo_root(), "include");
	walk_files(d, idx_add, NULL);
	free(d);
	d = path_join(repo_root(), "src");
	walk_files(d, idx_add, NULL);
	free(d);
}

/* Returns a repo-relative path, or NULL; *ambiguous counts other candidates. */
static char *resolve(const char *cur_rel_dir, const char *name, int quoted, int *ambiguous)
{
	char *norm = xstrdup(name), *found = NULL, *p;
	size_t nl;
	int i;
	*ambiguous = 0;
	path_slashes(norm);
	if (quoted) {
		char *rel = path_join(cur_rel_dir, norm), *abs = path_join(repo_root(), rel);
		if (file_exists(abs)) {
			free(abs);
			free(norm);
			return rel;
		}
		free(abs);
		free(rel);
	}
	idx_build();
	nl = strlen(norm);
	for (i = 0; i < idx.n; i++) {
		size_t pl;
		p = idx.paths[i];
		pl = strlen(p);
		if (pl < nl || _stricmp(p + pl - nl, norm) || (pl > nl && p[pl - nl - 1] != '/'))
			continue;
		if (!found)
			found = xstrdup(p);
		else
			(*ambiguous)++;
	}
	free(norm);
	return found;
}

/* Comment state at the end of a line, given the state at its start. */
static int block_state(const char *s, const char *e, int in_block)
{
	char q = 0;
	for (; s < e; s++) {
		if (in_block) {
			if (s[0] == '*' && s + 1 < e && s[1] == '/') {
				in_block = 0;
				s++;
			}
		} else if (q) {
			if (*s == '\\')
				s++;
			else if (*s == q)
				q = 0;
		} else if (*s == '"' || *s == '\'')
			q = *s;
		else if (s[0] == '/' && s + 1 < e && s[1] == '/')
			return 0;
		else if (s[0] == '/' && s + 1 < e && s[1] == '*') {
			in_block = 1;
			s++;
		}
	}
	return in_block;
}

/* "#include <x>" or "#include "x"" at the start of a line: the name and whether it was quoted. */
static int include_name(const char *s, const char *e, char *name, size_t n, int *quoted)
{
	const char *close;
	char end;
	while (s < e && (*s == ' ' || *s == '\t'))
		s++;
	if (s >= e || *s != '#')
		return 0;
	s++;
	while (s < e && (*s == ' ' || *s == '\t'))
		s++;
	if (e - s < 7 || strncmp(s, "include", 7))
		return 0;
	s += 7;
	while (s < e && (*s == ' ' || *s == '\t'))
		s++;
	if (s >= e || (*s != '"' && *s != '<'))
		return 0;
	*quoted = *s == '"';
	end = *quoted ? '"' : '>';
	s++;
	close = memchr(s, end, (size_t)(e - s));
	if (!close || (size_t)(close - s) >= n)
		return 0;
	memcpy(name, s, (size_t)(close - s));
	name[close - s] = 0;
	return 1;
}

typedef struct {
	Str *out, *flags, *err;
	char **once;
	int nonce;
	int directives; /* write #line directives */
	LineMap *map;   /* each output line's source file and line, when not NULL */
} Flat;

static int map_file(LineMap *m, const char *rel)
{
	int i;
	for (i = 0; i < m->nfiles; i++)
		if (!strcmp(m->files[i], rel))
			return i;
	m->files = xrealloc(m->files, sizeof *m->files * (m->nfiles + 1));
	m->files[m->nfiles] = xstrdup(rel);
	return m->nfiles++;
}

static void map_line(LineMap *m, int file, u32 line)
{
	if (!m)
		return;
	if (m->n == m->cap) {
		m->cap = m->cap ? m->cap * 2 : 4096;
		m->file = xrealloc(m->file, sizeof *m->file * m->cap);
		m->line = xrealloc(m->line, sizeof *m->line * m->cap);
	}
	m->file[m->n] = file;
	m->line[m->n] = line;
	m->n++;
}

const char *linemap_at(const LineMap *m, u32 out_line, u32 *line)
{
	if (!out_line || out_line > (u32)m->n || m->file[out_line - 1] < 0)
		return NULL;
	*line = m->line[out_line - 1];
	return m->files[m->file[out_line - 1]];
}

void linemap_free(LineMap *m)
{
	int i;
	for (i = 0; i < m->nfiles; i++)
		free(m->files[i]);
	free(m->files);
	free(m->file);
	free(m->line);
	memset(m, 0, sizeof *m);
}

static int has_pragma_once(const char *text)
{
	const char *p = text;
	while ((p = strstr(p, "#pragma once")) != NULL) {
		const char *b = p;
		while (b > text && (b[-1] == ' ' || b[-1] == '\t'))
			b--;
		if (b == text || b[-1] == '\n')
			return 1;
		p += 12;
	}
	return 0;
}

static int flatten_file(Flat *f, const char *rel, int depth, int is_unit)
{
	char *abs = path_join(repo_root(), rel), *dir = path_dir(rel);
	Blob b;
	const char *p, *e;
	int line = 1, in_block = 0, i, fid = f->map ? map_file(f->map, rel) : -1;
	if (depth > 64) {
		sb_printf(f->err, "%s: includes nested deeper than 64\n", rel);
		return -1;
	}
	if (read_file(abs, &b)) {
		sb_printf(f->err, "cannot read %s\n", rel);
		free(abs);
		free(dir);
		return -1;
	}
	if (has_pragma_once((const char *)b.data)) {
		for (i = 0; i < f->nonce; i++)
			if (!_stricmp(f->once[i], rel))
				goto done;
		f->once = xrealloc(f->once, sizeof *f->once * (f->nonce + 1));
		f->once[f->nonce++] = xstrdup(rel);
	}
	if (f->directives) {
		sb_printf(f->out, "#line 1 \"%s\"\n", rel);
		map_line(f->map, -1, 0);
	}
	for (p = (const char *)b.data, e = p + b.size; p < e; line++) {
		const char *nl = memchr(p, '\n', (size_t)(e - p)), *le = nl ? nl : e;
		char name[512];
		int quoted, was_block = in_block;
		in_block = block_state(p, le, in_block);
		if (is_unit && line <= 40) {
			const char *fl = p;
			while (fl < le && (*fl == ' ' || *fl == '\t'))
				fl++;
			if (le - fl > 9 && !strncmp(fl, "// flags:", 9)) {
				const char *v = fl + 9, *ve = le;
				while (ve > v && (ve[-1] == '\r' || ve[-1] == ' '))
					ve--;
				sb_putc(f->flags, ' ');
				sb_putn(f->flags, v, (size_t)(ve - v));
			}
		}
		if (!was_block && include_name(p, le, name, sizeof name, &quoted)) {
			int amb = 0;
			char *inc = resolve(dir, name, quoted, &amb);
			if (inc) {
				if (amb)
					sb_printf(f->err, "%s:%d: \"%s\" matches %d more files; using %s\n", rel, line, name, amb, inc);
				if (flatten_file(f, inc, depth + 1, 0)) {
					free(inc);
					goto fail;
				}
				free(inc);
				if (f->directives) {
					sb_printf(f->out, "#line %d \"%s\"\n", line + 1, rel);
					map_line(f->map, -1, 0);
				}
				p = nl ? nl + 1 : e;
				continue;
			}
			/* not ours: left for the compiler, which reports it (cromper passes -nostdinc) */
		}
		sb_putn(f->out, p, (size_t)(le - p));
		sb_putc(f->out, '\n');
		map_line(f->map, fid, (u32)line);
		p = nl ? nl + 1 : e;
	}
done:
	free(b.data);
	free(abs);
	free(dir);
	return 0;
fail:
	free(b.data);
	free(abs);
	free(dir);
	return -1;
}

int flatten_unit(const char *path, int directives, Str *out, Str *flags, Str *err, LineMap *map)
{
	Flat f = {out, flags, err, NULL, 0, directives, map};
	char *rel = path_rel(path);
	int rc = flatten_file(&f, rel, 0, 1), i;
	for (i = 0; i < f.nonce; i++)
		free(f.once[i]);
	free(f.once);
	free(rel);
	return rc;
}
