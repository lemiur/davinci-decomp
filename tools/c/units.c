/* Group both images by map owner, using DWARF for original source paths. */
#include "dvc.h"

typedef struct {
	const char *name;
	char *path;
	unsigned funcs, bytes, matched, mbytes;
	const char **headers;
	int nh;
} Unit;

static const char *sort_by = "path";

static int compare_units(const void *a, const void *b)
{
	const Unit *x = a, *y = b;
	int d = 0;
	if (!strcmp(sort_by, "size"))
		d = (int)y->bytes - (int)x->bytes;
	if (!strcmp(sort_by, "funcs"))
		d = (int)y->funcs - (int)x->funcs;
	if (!strcmp(sort_by, "matched"))
		d = (int)y->matched - (int)x->matched;
	return d ? d : _stricmp(x->path, y->path);
}

static char *source_path(const char *file)
{
	static const char root[] = "C:\\Slayer\\DVC\\";
	char *p = !_strnicmp(file, root, sizeof root - 1) ? path_join("src", file + sizeof root - 1) : xstrdup(file);
	path_slashes(p);
	return p;
}

static void find_paths(const Target *t, Unit *units, int n)
{
	Dwarf dw;
	Die d;
	u32 off = 0;
	int i;
	const char *root = config_get("source_root");
	dwarf_init(&dw, t);
	while (off < dw.n) {
		int len = dwarf_die(&dw, off, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x11) {
			const char *file = die_name(&d), *base = path_base(file);
			const Attr *sib = die_attr(&d, 0x0012);
			if (unit_is_code(base))
				for (i = 0; i < n; i++)
					if (!units[i].path && !_stricmp(base, units[i].name))
						units[i].path = _strnicmp(file, root, strlen(root)) ?
						                path_join("src/lib/Metrowerks", base) : source_path(file);
			if (sib && sib->val > off) {
				off = sib->val;
				continue;
			}
		}
		off += len;
	}
	for (i = 0; i < n; i++)
		if (!units[i].path)
			units[i].path = path_join("src", units[i].name);
}

static void add_headers(Unit *u, const Target *t, int index)
{
	int n, i, j;
	const LineRow *rows = target_line_rows(t, index, &n);
	for (i = 0; i < n; i++) {
		const char *p = rows[i].file;
		if (!p || (i && rows[i-1].file == p) || unit_is_code(p))
			continue;
		for (j = 0; j < u->nh && _stricmp(u->headers[j], p); j++)
			;
		if (j == u->nh) {
			u->headers = xrealloc(u->headers, sizeof *u->headers * (j + 1));
			u->headers[u->nh++] = p;
		}
	}
}

static int read_matches(const Target *t, u8 *matched)
{
	char *path = path_join(repo_root(), "build/report.tsv"), *line;
	Blob b;
	int rc = read_file(path, &b);
	free(path);
	if (rc)
		return 0;
	for (line = strtok((char *)b.data, "\n"); line; line = strtok(NULL, "\n")) {
		unsigned addr, size;
		char status[32];
		const Func *f;
		if (sscanf(line, "%x %u %31s", &addr, &size, status) == 3 && !strcmp(status, "match") &&
		    (f = target_func_at(t, addr)) && size == f->size)
			matched[f - t->funcs] = 1;
	}
	free(b.data);
	return 1;
}

int cmd_units(int argc, char **argv)
{
	int i, j, n = 0, todo = 0, headers = 0, shown = 0, sources = 0, report;
	const char *text = "";
	Target *t;
	Unit *units, total = {0};
	u8 *matched;
	for (i = 2; i < argc; i++) {
		if (!strcmp(argv[i], "--todo"))
			todo = 1;
		else if (!strcmp(argv[i], "--headers"))
			headers = 1;
		else if (!strcmp(argv[i], "--sort") && i + 1 < argc) {
			sort_by = argv[++i];
			if (strcmp(sort_by, "size") && strcmp(sort_by, "funcs") &&
			    strcmp(sort_by, "matched") && strcmp(sort_by, "path"))
				die("sort must be size, funcs, matched or path");
		} else if (*argv[i] != '-' && !*text)
			text = argv[i];
		else
			die("usage: dvc units [text] [--sort size|funcs|matched|path] [--todo] [--headers]");
	}
	t = target_load();
	matched = xcalloc(t->nfuncs, 1);
	report = read_matches(t, matched);
	units = xcalloc(t->nfuncs, sizeof *units);
	for (i = 0; i < t->nfuncs; i++) {
		const Func *f = &t->funcs[i];
		Unit *u;
		if (!f->unit || !unit_is_code(f->unit))
			continue;
		for (j = n - 1; j >= 0 && _stricmp(units[j].name, f->unit); j--)
			;
		if (j < 0)
			units[j = n++].name = f->unit;
		u = units + j;
		u->funcs++;
		u->bytes += f->size;
		if (matched[i]) {
			u->matched++;
			u->mbytes += f->size;
		}
		if (headers)
			add_headers(u, t, i);
	}
	find_paths(t, units, n);
	qsort(units, n, sizeof *units, compare_units);
	if (!report)
		puts("No build/report.tsv, treating all functions as unmatched.");
	puts(" funcs    bytes matched   mbytes source  path");
	for (i = 0; i < n; i++) {
		Unit *u = units + i;
		char *path;
		int present;
		if ((todo && u->matched == u->funcs) || !contains_ci(u->path, text))
			continue;
		path = path_join(repo_root(), u->path);
		present = file_exists(path);
		free(path);
		printf("%6u %8u %7u %8u %-7s %s\n", u->funcs, u->bytes, u->matched, u->mbytes,
		       present ? "yes" : "no", u->path);
		for (j = 0; j < u->nh; j++) {
			char *h = source_path(u->headers[j]);
			printf("    %s\n", h);
			free(h);
		}
		shown++;
		sources += present;
		total.funcs += u->funcs;
		total.bytes += u->bytes;
		total.matched += u->matched;
		total.mbytes += u->mbytes;
	}
	printf("%6u %8u %7u %8u total   %d units, %d with source\n", total.funcs, total.bytes,
	       total.matched, total.mbytes, shown, sources);
	return 0;
}
