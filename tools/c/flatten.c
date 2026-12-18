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
	u32 nout;       /* lines written so far */
	int macro_pos;  /* second pass of the lines compile: define the stand-ins below */
	int saw_macro_pos; /* a #define body uses __LINE__ or __FILE__ */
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

/* The lines compile (no #line directives, with a line map) would give __LINE__ the flattened text's line and
 * __FILE__ cromper's file name. A __LINE__ past 65,535 then takes two instructions, so the function's size differs
 * from the bytes compile's and its rows can't be used; a smaller one still changes an immediate. So each one gets
 * the bytes compile's value: a direct use becomes its original line, or its file's name without folders (what
 * CodeWarrior's __FILE__ gives under #line). A use in a #define body is expanded where the macro is used, so it
 * becomes (__LINE__-__dvc_line) and __dvc_file, two macros redefined where each stretch of one file starts: the
 * flattened line minus the original line, and the file's name. Only units with such a macro get them (a second
 * pass), so other units' text is unchanged. */
static int ident_char(char c)
{
	return c == '_' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
}

/* whether "##" is next to the token [s, e): a pasted __LINE__ is not expanded, so it stays */
static int pasted(const char *b, const char *s, const char *e, const char *le)
{
	while (s > b && (s[-1] == ' ' || s[-1] == '\t'))
		s--;
	while (e < le && (*e == ' ' || *e == '\t'))
		e++;
	return (s - b >= 2 && s[-1] == '#' && s[-2] == '#') || (le - e >= 2 && e[0] == '#' && e[1] == '#');
}

/* Writes one source line of the lines compile, giving __LINE__ and __FILE__ outside comments and literals their
 * bytes-compile values. Returns whether a #define body used one. */
static int put_positions(Flat *f, const char *p, const char *le, int in_block, u32 line, const char *rel, int define)
{
	const char *s = p, *done = p;
	char q = 0;
	int used = 0;
	while (s < le) {
		if (in_block) {
			if (s[0] == '*' && s + 1 < le && s[1] == '/') {
				in_block = 0;
				s++;
			}
			s++;
		} else if (q) {
			if (*s == '\\')
				s++;
			else if (*s == q)
				q = 0;
			s++;
		} else if (*s == '"' || *s == '\'') {
			q = *s++;
		} else if (s[0] == '/' && s + 1 < le && s[1] == '/') {
			break;
		} else if (s[0] == '/' && s + 1 < le && s[1] == '*') {
			in_block = 1;
			s += 2;
		} else if (ident_char(*s)) {
			const char *e = s;
			int is_line, is_file;
			while (e < le && ident_char(*e))
				e++;
			is_line = e - s == 8 && !strncmp(s, "__LINE__", 8);
			is_file = e - s == 8 && !strncmp(s, "__FILE__", 8);
			if ((is_line || is_file) && !(define && pasted(p, s, e, le))) {
				sb_putn(f->out, done, (size_t)(s - done));
				if (define) {
					used = 1;
					sb_puts(f->out, !f->macro_pos ? (is_line ? "__LINE__" : "__FILE__")
					                              : is_line ? "(__LINE__-__dvc_line)" : "__dvc_file");
				} else if (is_line)
					sb_printf(f->out, "%u", line);
				else
					sb_printf(f->out, "\"%s\"", path_base(rel)); /* CodeWarrior's __FILE__ is the name without folders */
				done = e;
			}
			s = e;
		} else
			s++;
	}
	sb_putn(f->out, done, (size_t)(le - done));
	return used;
}

/* "#define" at the start of a line */
static int is_define(const char *s, const char *e)
{
	while (s < e && (*s == ' ' || *s == '\t'))
		s++;
	if (s >= e || *s++ != '#')
		return 0;
	while (s < e && (*s == ' ' || *s == '\t'))
		s++;
	return e - s >= 6 && !strncmp(s, "define", 6) && (e - s == 6 || !ident_char(s[6]));
}

/* a line ending in a backslash continues a directive */
static int continues(const char *s, const char *e)
{
	while (e > s && e[-1] == '\r')
		e--;
	return e > s && e[-1] == '\\';
}

/* The stand-ins' values for a stretch of rel that starts at its line `line` (second pass only). */
static void stretch_start(Flat *f, const char *rel, u32 line)
{
	int i;
	if (!f->macro_pos || f->directives || !f->map)
		return;
	sb_printf(f->out, "#undef __dvc_line\n#define __dvc_line (%lld)\n#undef __dvc_file\n#define __dvc_file \"%s\"\n",
	          (long long)f->nout + 5 - (long long)line, path_base(rel));
	for (i = 0; i < 4; i++)
		map_line(f->map, -1, 0);
	f->nout += 4;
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
	int line = 1, in_block = 0, in_define = 0, i, fid = f->map ? map_file(f->map, rel) : -1;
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
		f->nout++;
	}
	stretch_start(f, rel, 1);
	for (p = (const char *)b.data, e = p + b.size; p < e; line++) {
		const char *nl = memchr(p, '\n', (size_t)(e - p)), *le = nl ? nl : e;
		char name[512];
		int quoted, was_block = in_block, define = in_define || (!was_block && is_define(p, le));
		in_block = block_state(p, le, in_block);
		in_define = define && continues(p, le);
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
					f->nout++;
				}
				stretch_start(f, rel, (u32)line + 1);
				p = nl ? nl + 1 : e;
				continue;
			}
			/* not ours: left for the compiler, which reports it (cromper passes -nostdinc) */
		}
		if (!f->directives && f->map)
			f->saw_macro_pos |= put_positions(f, p, le, was_block, (u32)line, rel, define);
		else
			sb_putn(f->out, p, (size_t)(le - p));
		sb_putc(f->out, '\n');
		map_line(f->map, fid, (u32)line);
		f->nout++;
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

static void flat_once_free(Flat *f)
{
	int i;
	for (i = 0; i < f->nonce; i++)
		free(f->once[i]);
	free(f->once);
	f->once = NULL;
	f->nonce = 0;
}

int flatten_unit(const char *path, int directives, Str *out, Str *flags, Str *err, LineMap *map)
{
	Flat f = {out, flags, err, NULL, 0, directives, map, 0, 0, 0};
	char *rel = path_rel(path);
	size_t out0 = out->len, flags0 = flags->len, err0 = err->len;
	int rc = flatten_file(&f, rel, 0, 1);
	flat_once_free(&f);
	if (!rc && f.saw_macro_pos && !directives && map) {
		/* a macro uses __LINE__ or __FILE__: again, with their stand-ins */
		out->len = out0;
		flags->len = flags0;
		err->len = err0;
		if (out->s)
			out->s[out0] = 0;
		if (flags->s)
			flags->s[flags0] = 0;
		if (err->s)
			err->s[err0] = 0;
		linemap_free(map);
		f.nout = 0;
		f.macro_pos = 1;
		rc = flatten_file(&f, rel, 0, 1);
		flat_once_free(&f);
	}
	free(rel);
	return rc;
}
