/* dvc layout <Class> [<File.h>]: compile a probe that includes the header defining Class, read the class from
 * the probe object's own debug info, and compare its size, bases and member offsets with retail's. The compiler
 * lays the class out, so every rule it applies (alignment, padding, vtable pointers, base order) is in the answer. */
#include "dvc.h"
#include <ctype.h>

#define AT_BYTE_SIZE 0x00b6
#define AT_LOCATION 0x0023

typedef struct {
	u32 off;
	int base, known, used;
	Str type;
	const char *name;
} Field;

typedef struct {
	u32 size;
	int n;
	Field f[1024];
} Layout;

static const char *last_scope(const char *name)
{
	const char *p, *last = name;
	for (p = name; *p; p++)
		if (p[0] == ':' && p[1] == ':')
			last = p + 2;
	return last;
}

/* A definition with a size: the first whose size is want when want is not 0, else the first. Several classes can
 * share a name (nested or file-local ones); sizes, when given, collects the distinct sizes seen (up to 8). */
static int find_class(const Dwarf *dw, const char *name, u32 want, Die *out, u32 *sizes, int *nsizes)
{
	u32 off = 0, have = 0;
	int found = 0, i;
	Die d;
	while (off + 4 <= dw->n) {
		int len = dwarf_die(dw, off, &d);
		const Attr *bs;
		if (len <= 0)
			break;
		if ((d.tag == 0x02 || d.tag == 0x13 || d.tag == 0x17) && !strcmp(die_name(&d), name) &&
		    (bs = die_attr(&d, AT_BYTE_SIZE)) && bs->val) {
			if (sizes) {
				for (i = 0; i < *nsizes && sizes[i] != bs->val; i++)
					;
				if (i == *nsizes && *nsizes < 8)
					sizes[(*nsizes)++] = bs->val;
			}
			if (!found || (want && bs->val == want && have != want)) {
				*out = d;
				have = bs->val;
				found = 1;
			}
			if (!want && !sizes)
				return 1;
		}
		off += (u32)len;
	}
	return found;
}

static void collect(const Dwarf *dw, const Die *td, Layout *l)
{
	u32 end = dwarf_next(td), p;
	Die d;
	l->size = die_attr(td, AT_BYTE_SIZE)->val;
	l->n = 0;
	for (p = td->off + td->len; p < end && l->n < 1024;) {
		int len = dwarf_die(dw, p, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x0d || d.tag == 0x1c) {
			Field *f = &l->f[l->n++];
			memset(f, 0, sizeof *f);
			f->base = d.tag == 0x1c;
			f->known = dwarf_member_offset(die_attr(&d, AT_LOCATION), &f->off);
			dwarf_type_name(dw, &d, &f->type, 0);
			f->name = f->base ? "" : die_name(&d);
		}
		p = d.tag ? dwarf_next(&d) : p + (u32)len;
	}
}

static int word_at(const char *s, const char *p, const char *w)
{
	size_t n = strlen(w);
	const char *b = p - n;
	return p >= s + n && !memcmp(b, w, n) && (b == s || !(isalnum((u8)b[-1]) || b[-1] == '_'));
}

typedef struct {
	const char *name;
	char **hits;
	int n;
} Search;

/* A definition is "class|struct|union Name" followed by ':' (not "::") or '{', across whitespace and newlines. */
static void search_file(const char *path, void *ctx)
{
	Search *s = ctx;
	Blob b;
	const char *t, *p;
	size_t n = strlen(s->name);
	if (!(ends_with_ci(path, ".h") || ends_with_ci(path, ".hpp")) || read_file(path, &b))
		return;
	t = (const char *)b.data;
	for (p = t; (p = strstr(p, s->name)); p += n) {
		const char *q = p - 1, *e = p + n;
		if ((p > t && (isalnum((u8)p[-1]) || p[-1] == '_')) || isalnum((u8)*e) || *e == '_')
			continue;
		while (q > t && (*q == ' ' || *q == '\t'))
			q--;
		if (!(word_at(t, q + 1, "class") || word_at(t, q + 1, "struct") || word_at(t, q + 1, "union")))
			continue;
		/* Skip blanks and comments between the name and its brace or base list ("class X // size 0x38"). */
		for (;;) {
			while (*e == ' ' || *e == '\t' || *e == '\r' || *e == '\n')
				e++;
			if (e[0] == '/' && e[1] == '/') {
				while (*e && *e != '\n')
					e++;
			} else if (e[0] == '/' && e[1] == '*') {
				const char *c = strstr(e + 2, "*/");
				e = c ? c + 2 : e + strlen(e);
			} else
				break;
		}
		if (*e == '{' || (*e == ':' && e[1] != ':')) {
			s->hits = xrealloc(s->hits, (s->n + 1) * sizeof *s->hits);
			s->hits[s->n++] = path_rel(path);
			break;
		}
	}
	free(b.data);
}

typedef struct {
	const char *header;
	char *unit;
	Str pre;
} Borrow;

/* The first unit that includes header: its #include lines up to and including that one. */
static void borrow_file(const char *path, void *ctx)
{
	Borrow *b = ctx;
	Blob f;
	const char *p, *line, *q;
	Str pre = {0};
	if (b->unit || !(ends_with_ci(path, ".cpp") || ends_with_ci(path, ".c")) || read_file(path, &f))
		return;
	for (p = (const char *)f.data; *p; p = *q ? q + 1 : q) {
		const char *name, *end;
		for (q = p; *q && *q != '\n'; q++)
			;
		for (line = p; *line == ' ' || *line == '\t'; line++)
			;
		if (strncmp(line, "#include", 8))
			continue;
		sb_putn(&pre, line, q - line);
		if (pre.len && pre.s[pre.len - 1] == '\r')
			pre.s[--pre.len] = 0;
		sb_putc(&pre, '\n');
		if ((name = strchr(line, '"')) && (end = strchr(name + 1, '"')) && end < q &&
		    (size_t)(end - name - 1) == strlen(b->header) && !_strnicmp(name + 1, b->header, end - name - 1)) {
			b->unit = path_rel(path);
			b->pre = pre;
			free(f.data);
			return;
		}
	}
	sb_free(&pre);
	free(f.data);
}

typedef struct {
	const char *base;
	Str uses;
	int found;
} Spaces;

/* "using namespace X;" for every namespace the header (found by its file name) declares, so an unqualified class
 * name resolves in the probe. */
static void spaces_file(const char *path, void *ctx)
{
	Spaces *s = ctx;
	Blob f;
	const char *p, *t;
	if (s->found || _stricmp(path_base(path), s->base) || read_file(path, &f))
		return;
	s->found = 1;
	t = (const char *)f.data;
	for (p = t; (p = strstr(p, "namespace")); p += 9) {
		const char *n = p + 9, *e;
		if ((p > t && (isalnum((u8)p[-1]) || p[-1] == '_')) || !(*n == ' ' || *n == '\t'))
			continue;
		while (*n == ' ' || *n == '\t')
			n++;
		for (e = n; isalnum((u8)*e) || *e == '_'; e++)
			;
		if (e > n) {
			Str one = {0};
			sb_printf(&one, "using namespace %.*s;\n", (int)(e - n), n);
			if (!s->uses.s || !strstr(s->uses.s, one.s))
				sb_puts(&s->uses, one.s);
			sb_free(&one);
		}
	}
	free(f.data);
}

/* Writes the probe, flattens it with the unit defaults and compiles it. */
static int compile_probe(const char *probe, const Str *code, Blob *obj, Str *err)
{
	Str flags = {0}, text = {0};
	const char *compiler;
	int rc;
	write_file(probe, code->s, code->len);
	compiler = unit_compiler(probe, &flags);
	if (flatten_unit(probe, 0, &text, &flags, err, NULL))
		rc = -1;
	else {
		sb_clear(err);
		rc = compile_with(compiler, text.s, text.len, flags.s, obj, err);
	}
	sb_free(&flags);
	sb_free(&text);
	return rc;
}

static int same_type(const Field *a, const Field *b)
{
	/* An array type prints as its entry's offset, which differs between the two files; the offsets after it show a size difference. */
	if (a->type.s && b->type.s && !strncmp(a->type.s, "<array@", 7) && !strncmp(b->type.s, "<array@", 7))
		return 1;
	return !strcmp(a->type.s ? a->type.s : "", b->type.s ? b->type.s : "");
}

int cmd_layout(int argc, char **argv)
{
	const char *cls, *simple, *header = NULL;
	Search s = {0};
	Str code = {0}, err = {0};
	char *probe;
	Spaces sp = {0};
	Target *t;
	Dwarf rd, od;
	Die rtd, otd;
	Blob obj;
	Elf e;
	Layout *r, *o;
	int i, j, sec, bad = 0;
	if (argc < 3)
		die("usage: dvc layout <Class> [<File.h>]");
	cls = argv[2];
	simple = last_scope(cls);
	if (argc > 3)
		header = path_base(argv[3]);
	else {
		s.name = simple;
		walk_files(path_join(repo_root(), "src"), search_file, &s);
		walk_files(path_join(repo_root(), "include"), search_file, &s);
		if (!s.n)
			die("no header under src/ or include/ defines %s; name it: dvc layout %s <File.h>", simple, cls);
		if (s.n > 1) {
			fprintf(stderr, "%s is defined in %d headers (an R1 problem); name one:\n", simple, s.n);
			for (i = 0; i < s.n; i++)
				fprintf(stderr, "  %s\n", s.hits[i]);
			return 2;
		}
		header = path_base(s.hits[0]);
	}
	t = target_load();
	dwarf_init(&rd, t);
	if (!find_class(&rd, simple, 0, &rtd, NULL, NULL))
		die("the debug info records no %s with a size (dvc type %s)", simple, simple);

	sp.base = header;
	walk_files(path_join(repo_root(), "src"), spaces_file, &sp);
	walk_files(path_join(repo_root(), "include"), spaces_file, &sp);
	sb_printf(&code, "#include \"%s\"\n%s%s* __dvc_layout_probe_v;\nvoid __dvc_layout_probe(%s* p) { __dvc_layout_probe_v = p; }\n",
	          header, sp.uses.s ? sp.uses.s : "", cls, cls);
	probe = path_join(repo_root(), "build/probe/layout_probe.cpp");
	if (compile_probe(probe, &code, &obj, &err)) {
		/* Many headers rely on what their includer included first: borrow a unit's includes up to this one. */
		Borrow b = {0};
		b.header = header;
		walk_files(path_join(repo_root(), "src"), borrow_file, &b);
		if (!b.unit)
			die("the probe including %s does not compile, and no unit includes it:\n%s", header, err.s ? err.s : "");
		sb_clear(&code);
		sb_printf(&code, "%s%s%s* __dvc_layout_probe_v;\nvoid __dvc_layout_probe(%s* p) { __dvc_layout_probe_v = p; }\n",
		          b.pre.s, sp.uses.s ? sp.uses.s : "", cls, cls);
		sb_clear(&err);
		if (compile_probe(probe, &code, &obj, &err))
			die("the probe including %s does not compile, alone or after %s's includes:\n%s", header, b.unit,
			    err.s ? err.s : "");
		printf("(%s needs earlier includes: the probe used %s's)\n", header, b.unit);
	}
	if (elf_parse(&e, obj, "probe") || (sec = elf_section(&e, ".debug")) < 0)
		die("the probe object has no debug info");
	od.d = e.b.data + e.sec[sec].offset;
	od.n = e.sec[sec].size;
	od.line = NULL;
	od.nline = 0;
	if (!find_class(&od, simple, 0, &otd, NULL, NULL))
		die("the probe's debug info has no complete %s: is it defined in %s?", simple, header);
	{
		u32 sizes[8];
		int nsizes = 0;
		find_class(&rd, simple, die_attr(&otd, AT_BYTE_SIZE)->val, &rtd, sizes, &nsizes);
		if (nsizes > 1) {
			printf("the debug info has %d differently sized classes named %s (", nsizes, simple);
			for (i = 0; i < nsizes; i++)
				printf("%s0x%x", i ? ", " : "", sizes[i]);
			printf("); comparing the 0x%x one\n", die_attr(&rtd, AT_BYTE_SIZE)->val);
		}
	}

	r = xcalloc(1, sizeof *r);
	o = xcalloc(1, sizeof *o);
	collect(&rd, &rtd, r);
	collect(&od, &otd, o);
	printf("%s %s: retail 0x%x bytes, %s gives 0x%x%s\n", dwarf_tag_name(rtd.tag), cls, r->size, header, o->size,
	       r->size == o->size ? "" : "  << size differs");
	bad += r->size != o->size;
	for (i = 0; i < r->n; i++) {
		Field *rf = &r->f[i], *of = NULL;
		/* Pair by name, then a base by type, then an unused member at the same offset. */
		for (j = 0; j < o->n && !of; j++)
			if (!o->f[j].used && o->f[j].base == rf->base &&
			    (rf->base ? same_type(rf, &o->f[j]) : !strcmp(o->f[j].name, rf->name)))
				of = &o->f[j];
		for (j = 0; j < o->n && !of; j++)
			if (!o->f[j].used && o->f[j].base == rf->base && o->f[j].known && rf->known && o->f[j].off == rf->off)
				of = &o->f[j];
		printf("  +0x%03x  %s%-28s %s", rf->off, rf->base ? "base " : "", rf->type.s ? rf->type.s : "?", rf->name);
		if (!of) {
			printf("  << missing\n");
			bad++;
			continue;
		}
		of->used = 1;
		if (of->off != rf->off) {
			printf("  << ours at +0x%x", of->off);
			bad++;
		}
		if (!rf->base && strcmp(of->name, rf->name))
			printf("  (ours: %s)", of->name);
		if (!same_type(rf, of))
			printf("  (our type: %s)", of->type.s ? of->type.s : "?");
		printf("\n");
	}
	for (j = 0; j < o->n; j++)
		if (!o->f[j].used) {
			printf("  +0x%03x  %s%-28s %s  << only in ours\n", o->f[j].off, o->f[j].base ? "base " : "",
			       o->f[j].type.s ? o->f[j].type.s : "?", o->f[j].name);
			bad++;
		}
	printf(bad ? "%d difference%s in offsets, members or size\n" : "same layout\n", bad, bad == 1 ? "" : "s");
	return bad ? 1 : 0;
}
