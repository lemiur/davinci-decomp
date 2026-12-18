/* Compiling units and comparing their functions with both images: match, report, unit. */
#include "dvc.h"

#include <ctype.h>

typedef struct {
	const char *name;
	u32 value, size;
	int sec, sym;
	LineRow *rows; /* from the object's .line, when compiled with -g */
	int nrows, has_lines;
	char lines_why[64]; /* why the lines compile's rows were not adopted, when it has the function */
} ObjFunc;

typedef struct {
	Elf elf;
	ObjFunc *f;
	int nf;
	Rel **rels; /* per section, sorted */
	int *nrels;
} Obj;

/* ---------- compiling ---------- */

/* Compiles a unit (cached by the hash of its flattened text, compiler and flags). The bytes compile keeps
 * #line directives (__LINE__ and __FILE__ come out right); the lines compile leaves them out, because
 * CodeWarrior drops most line-table rows of a template instance under #line, and its rows are mapped back to
 * files and lines through map. */
static int compile_unit(const char *path, int for_lines, Blob *obj, LineMap *map, int verbose)
{
	Str text = {0}, flags = {0}, err = {0}, key = {0};
	char *rel = path_rel(path), *base, *opath, *kpath, *ipath;
	const char *suffix = for_lines ? ".lines.o" : ".o";
	Blob old;
	u64 h;
	int rc = -1;
	const char *compiler = unit_compiler(path, &flags);
	if (flatten_unit(path, !for_lines, &text, &flags, &err, for_lines ? map : NULL)) {
		fprintf(stderr, "%s", err.s ? err.s : "");
		goto done;
	}
	if (err.len)
		fprintf(stderr, "%s", err.s);
	h = fnv1a(text.s, text.len, 0);
	h = fnv1a(compiler, strlen(compiler), h);
	h = fnv1a(flags.s, flags.len, h);
	sb_printf(&key, "%016llx\n", (unsigned long long)h);
	base = path_join(repo_root(), "build/obj");
	opath = xmalloc(strlen(base) + strlen(rel) + 16);
	sprintf(opath, "%s/%s%s", base, rel, suffix);
	kpath = xmalloc(strlen(opath) + 8);
	sprintf(kpath, "%s.key", opath);
	ipath = xmalloc(strlen(opath) + 8);
	sprintf(ipath, "%s.i", opath);
	if (!read_file(kpath, &old) && old.size == key.len && !memcmp(old.data, key.s, key.len) && !read_file(opath, obj)) {
		free(old.data);
		rc = 0;
	} else {
		sb_clear(&err);
		if (verbose)
			fprintf(stderr, "compiling %s%s\n", rel, for_lines ? " (line tables)" : "");
		write_file(ipath, text.s, text.len);
		if (compile_with(compiler, text.s, text.len, flags.s, obj, &err)) {
			fprintf(stderr, "%s: %s\n", rel, err.s ? err.s : "compile failed");
			remove(kpath);
		} else {
			write_file(opath, obj->data, obj->size);
			write_file(kpath, key.s, key.len);
			rc = 0;
		}
	}
	free(opath);
	free(kpath);
	free(ipath);
	free(base);
done:
	free(rel);
	sb_free(&text);
	sb_free(&flags);
	sb_free(&err);
	sb_free(&key);
	return rc;
}

static int cmp_objfunc(const void *a, const void *b)
{
	const ObjFunc *x = a, *y = b;
	if (x->sec != y->sec)
		return x->sec - y->sec;
	return x->value < y->value ? -1 : x->value > y->value;
}

/* CodeWarrior names an anonymous namespace after the file it compiles ("@unnamed@StdStringManage_cpp@"), and the
   compile service always compiles "code.cpp": rename the object's "@unnamed@code_cpp@" (and its length prefix in a
   mangled name) after the unit, as the original build named it. Like the "$N" counters, this is the compile
   driver's artifact, not the source's. */
static const char *unit_unnamed(const char *name, const char *unit_path)
{
	static const char *ours[] = {"@unnamed@code_cpp@", "@unnamed@code_c@"};
	char tag[160], *dot;
	const char *hit = NULL, *pat = NULL, *p;
	Str out = {0};
	size_t k, ol;
	for (k = 0; k < sizeof ours / sizeof *ours && !pat; k++)
		if (strstr(name, ours[k]))
			pat = ours[k];
	if (!pat)
		return name;
	ol = strlen(pat);
	snprintf(tag, sizeof tag, "@unnamed@%s@", path_base(unit_path));
	if ((dot = strrchr(tag + 9, '.')) != NULL)
		*dot = '_';
	for (p = name; (hit = strstr(p, pat)) != NULL;) {
		char len[16];
		size_t ll = (size_t)snprintf(len, sizeof len, "%u", (unsigned)ol);
		/* the length prefix is the trailing digits that spell the pattern's length (a preceding name may end in digits) */
		if ((size_t)(hit - p) >= ll && !memcmp(hit - ll, len, ll)) {
			sb_putn(&out, p, (size_t)(hit - ll - p));
			sb_printf(&out, "%u", (unsigned)strlen(tag));
		} else
			sb_putn(&out, p, (size_t)(hit - p));
		sb_puts(&out, tag);
		p = hit + ol;
	}
	sb_puts(&out, p);
	return out.s;
}


/* CodeWarrior names a function's local class "<Name>$<n><File>_cpp": n a position in the preprocessed unit, File the
   compiled file. The compile service compiles "code.cpp", and a unit's includes differ from the original build's, so
   both parts differ from retail's ("TInline$371code_cpp" for "TInline$3941StdMathHomogeneousMatrix_cpp"). Like the
   "$N" counters, they are the compile's artifacts, not the source's: rename the class after the retail local class of
   the same name among the unit's functions (one whose mangled name agrees up to the class first), with the length
   prefix of the mangled name. */
static const char *unit_local_class(const char *name, const char *unit_path, const Target *t)
{
	const char *hit, *dollar, *s, *end, *best = NULL, *best_end = NULL;
	char want[64], file[160], *dot;
	size_t k = 0, nlen, fl;
	unsigned long v = 0;
	int i, found = 0, pass;
	if (!t || !(hit = strstr(name, "code_cpp")))
		return name;
	for (dollar = hit; dollar > name && dollar[-1] >= '0' && dollar[-1] <= '9'; dollar--)
		;
	if (dollar == hit || dollar == name || *--dollar != '$')
		return name;
	end = hit + 8;
	/* "<len><Name>$<n>code_cpp": the class name starts after a run of digits whose trailing part spells the length of
	   "<Name>$<n>code_cpp" (the name before it may end in digits too) */
	s = NULL;
	for (const char *c = dollar; c > name && !found; c--) {
		const char *r = c;
		if (!isdigit((unsigned char)c[-1]) || isdigit((unsigned char)c[0]))
			continue;
		while (r > name && isdigit((unsigned char)r[-1]))
			r--;
		for (; r < c && !found; r++) {
			const char *q;
			for (v = 0, q = r; q < c; q++)
				v = v * 10 + (unsigned long)(*q - '0');
			if (v == (unsigned long)(end - c)) {
				s = r; /* the length prefix starts here; the class name at c */
				k = (size_t)(c - r);
				found = 1;
			}
		}
	}
	nlen = found ? (size_t)(dollar - (s + k)) : 0;
	if (!found || nlen + 2 > sizeof want)
		return name;
	memcpy(want, s + k, nlen);
	want[nlen] = '$';
	want[nlen + 1] = 0;
	snprintf(file, sizeof file, "%s", path_base(unit_path));
	if ((dot = strrchr(file, '.')) != NULL)
		*dot = 0;
	fl = strlen(file);
	for (pass = 0; pass < 2 && !best; pass++)
		for (i = 0; i < t->nfuncs && !best; i++) {
			const Func *f = &t->funcs[i];
			const char *c, *d;
			if (!f->unit || _strnicmp(f->unit, file, fl) || f->unit[fl] != '.')
				continue;
			for (c = f->name; !best && (c = strstr(c, want)) != NULL; c++) {
				const char *lp = c;
				for (d = c + nlen + 1; *d >= '0' && *d <= '9'; d++)
					;
				if (d == c + nlen + 1 || _strnicmp(d, file, fl) || strncmp(d + fl, "_cpp", 4))
					continue;
				while (lp > f->name && isdigit((unsigned char)lp[-1]))
					lp--;
				if (pass == 0 && ((size_t)(lp - f->name) != (size_t)(s - name) || strncmp(f->name, name, s - name)))
					continue;
				best = c;
				best_end = d + fl + 4;
			}
		}
	if (best) {
		Str out = {0};
		sb_putn(&out, name, (size_t)(s - name));
		sb_printf(&out, "%u", (unsigned)(best_end - best));
		sb_putn(&out, best, (size_t)(best_end - best));
		sb_puts(&out, end);
		return unit_local_class(out.s, unit_path, t);
	}
	return name;
}
void object_retail_names(Elf *e, const char *unit_path, const Target *t)
{
	int i;
	for (i = 0; i < e->nsym; i++)
		e->sym[i].name = unit_local_class(unit_unnamed(e->sym[i].name, unit_path), unit_path, t);
}

static int obj_load(Obj *o, Blob b, const char *what, const Target *t)
{
	int i;
	memset(o, 0, sizeof *o);
	if (elf_parse(&o->elf, b, what))
		return -1;
	object_retail_names(&o->elf, what, t);
	o->f = xcalloc(o->elf.nsym, sizeof *o->f);
	for (i = 0; i < o->elf.nsym; i++) {
		const Sym *y = &o->elf.sym[i];
		if ((y->info & 15) != STT_FUNC || !y->size || !y->shndx || y->shndx >= o->elf.nsec)
			continue;
		o->f[o->nf].name = y->name;
		o->f[o->nf].value = y->value;
		o->f[o->nf].size = y->size;
		o->f[o->nf].sec = y->shndx;
		o->f[o->nf].sym = i;
		o->nf++;
	}
	qsort(o->f, o->nf, sizeof *o->f, cmp_objfunc);
	o->rels = xcalloc(o->elf.nsec, sizeof *o->rels);
	o->nrels = xcalloc(o->elf.nsec, sizeof *o->nrels);
	for (i = 0; i < o->elf.nsec; i++)
		o->rels[i] = elf_rels(&o->elf, i, &o->nrels[i]);
	/* each function's .line section: its base address (offset 4) is relocated against the function */
	for (i = 0; i < o->elf.nsec; i++) {
		const Shdr *s = &o->elf.sec[i];
		int k, f;
		if (strcmp(s->nm, ".line"))
			continue;
		for (k = 0; k < o->nrels[i]; k++) {
			const Sym *y;
			if (o->rels[i][k].offset != 4 || o->rels[i][k].sym >= (u32)o->elf.nsym)
				continue;
			y = &o->elf.sym[o->rels[i][k].sym];
			for (f = 0; f < o->nf; f++) {
				if (o->f[f].sec != y->shndx || o->f[f].value != y->value || o->f[f].has_lines)
					continue;
				o->f[f].nrows = object_line_rows(o->elf.b.data + s->offset, s->size, o->f[f].size, &o->f[f].rows);
				o->f[f].has_lines = 1;
				break;
			}
		}
	}
	return 0;
}

static const Rel *obj_rel_at(const Obj *o, int sec, u32 off)
{
	int lo = 0, hi = o->nrels[sec] - 1;
	while (lo <= hi) {
		int mid = (lo + hi) / 2;
		if (o->rels[sec][mid].offset == off)
			return &o->rels[sec][mid];
		if (o->rels[sec][mid].offset < off)
			lo = mid + 1;
		else
			hi = mid - 1;
	}
	return NULL;
}

/* The first word where the lines compile's copy of a function differs from the bytes compile's, apart from relocated
   fields; -1 when none does. Its rows place this code only if the code is the same. */
static int lines_copy_differs(const Obj *o, const ObjFunc *of, const Obj *lo, const ObjFunc *lf)
{
	const u8 *a = o->elf.b.data + o->elf.sec[of->sec].offset + of->value;
	const u8 *b = lo->elf.b.data + lo->elf.sec[lf->sec].offset + lf->value;
	u32 i;
	for (i = 0; i + 4 <= of->size; i += 4)
		if (memcmp(a + i, b + i, 4) && !obj_rel_at(o, of->sec, of->value + i) && !obj_rel_at(lo, lf->sec, lf->value + i))
			return (int)i;
	return -1;
}

/* Line-table rows from the lines compile, mapped to source files and lines, replace the bytes compile's. */
static void adopt_rows(Obj *o, const Obj *lo, const LineMap *map)
{
	int i, j, k, at;
	for (i = 0; i < o->nf; i++) {
		o->f[i].has_lines = 0;
		o->f[i].nrows = 0;
		for (j = 0; j < lo->nf; j++) {
			if (strcmp(lo->f[j].name, o->f[i].name) || !lo->f[j].has_lines)
				continue;
			if (lo->f[j].size != o->f[i].size) {
				snprintf(o->f[i].lines_why, sizeof o->f[i].lines_why, "the lines compile's copy is %u bytes",
				         lo->f[j].size);
				continue;
			}
			if ((at = lines_copy_differs(o, &o->f[i], lo, &lo->f[j])) >= 0) {
				snprintf(o->f[i].lines_why, sizeof o->f[i].lines_why, "the lines compile's copy differs at +0x%x", at);
				continue;
			}
			o->f[i].rows = xmalloc(sizeof *o->f[i].rows * (lo->f[j].nrows + 1));
			for (k = 0; k < lo->f[j].nrows; k++) {
				u32 line = 0;
				const char *file = linemap_at(map, lo->f[j].rows[k].line, &line);
				o->f[i].rows[k].off = lo->f[j].rows[k].off;
				o->f[i].rows[k].line = file ? line : 0;
				o->f[i].rows[k].file = file;
			}
			o->f[i].nrows = lo->f[j].nrows;
			o->f[i].has_lines = 1;
			break;
		}
	}
}

/* Compiles both ways and loads the bytes object with the mapped rows. */
static int build_unit(const char *path, Obj *o, LineMap *map, int verbose, const Target *t)
{
	Blob b, lb;
	Obj lo;
	memset(map, 0, sizeof *map);
	if (ends_with_ci(path, ".dsm")) {
		fprintf(stderr, "%s: no VIF/VU assembler configured\n", path);
		return -1;
	}
	if (ends_with_ci(path, ".s")) {
		AsmLine *lines = NULL;
		int n = 0, used = 0;
		if (assemble_ee(path, &b, &lines, &n) || obj_load(o, b, path, t))
			return -1;
		for (int i = 0; i < o->nf; i++) {
			ObjFunc *f = o->f + i;
			f->rows = xcalloc(f->size / 4, sizeof *f->rows);
			f->has_lines = 1;
			f->nrows = 0;
			for (int j = 0; j < n; j++) {
				AsmLine *a = lines + j;
				if (strcmp(f->name, a->name))
					continue;
				if (a->off + 4 > f->size)
					die("%s: unexpected assembly size for %s", path, f->name);
				if (a->type)
					assembly_rels(&o->elf, o->rels, o->nrels, o->elf.sym + f->sym, a);
				f->rows[f->nrows++] = (LineRow){a->off, a->line, path};
				used++;
			}
			if ((u32)f->nrows * 4 != f->size)
				die("%s: expected one instruction per line in %s", path, f->name);
		}
		free(lines);
		if (used != n)
			die("%s: missing assembly function", path);
		return 0;
	}
	if (compile_unit(path, 0, &b, NULL, verbose) || obj_load(o, b, path, t))
		return -1;
	if (compile_unit(path, 1, &lb, map, verbose) || obj_load(&lo, lb, path, t)) {
		int i;
		for (i = 0; i < o->nf; i++)
			o->f[i].has_lines = 0;
		return 0;
	}
	adopt_rows(o, &lo, map);
	return 0;
}

/* ---------- comparing ---------- */

/* Anonymous referents (@N labels, string pools, section symbols) are not compared by name. */
static int anon_ref(const Elf *e, u32 sym)
{
	const char *n;
	if (sym >= (u32)e->nsym)
		return 1;
	if ((e->sym[sym].info & 15) == STT_SECTION)
		return 1;
	n = e->sym[sym].name;
	return !*n || *n == '@';
}

/* Names with the compiler's $N counters removed (file statics, local classes). */
static void norm_name(const char *s, char *out, size_t n)
{
	size_t k = 0;
	while (*s && k + 1 < n) {
		if (*s == '$' && s[1] >= '0' && s[1] <= '9') {
			s++;
			while (*s >= '0' && *s <= '9')
				s++;
			out[k++] = '$';
			continue;
		}
		out[k++] = *s++;
	}
	out[k] = 0;
}

static int same_ref(const Target *t, const Rel *tr, const Obj *o, const Rel *orl)
{
	char a[1024], b[1024];
	int ta = anon_ref(&t->elf, tr->sym), oa = anon_ref(&o->elf, orl->sym);
	if (ta || oa)
		return ta && oa;
	norm_name(elf_sym_name(&t->elf, tr->sym), a, sizeof a);
	norm_name(elf_sym_name(&o->elf, orl->sym), b, sizeof b);
	return !strcmp(a, b);
}

typedef struct {
	int same, total, match;
} Score;

static Score compare(const Target *t, const Func *tf, const Obj *o, const ObjFunc *of)
{
	const u8 *tb = target_code(t, tf->addr, tf->size);
	const u8 *ob = o->elf.b.data + o->elf.sec[of->sec].offset + of->value;
	u32 n = (tf->size > of->size ? tf->size : of->size) / 4, i;
	Score s = {0, (int)n, 0};
	for (i = 0; i < n && tb; i++) {
		u32 tw, ow;
		const Rel *tr, *orl;
		if (i * 4 + 4 > tf->size || i * 4 + 4 > of->size)
			continue;
		memcpy(&tw, tb + i * 4, 4);
		memcpy(&ow, ob + i * 4, 4);
		tr = target_rel_at(t, tf->addr + i * 4);
		orl = obj_rel_at(o, of->sec, of->value + i * 4);
		if (!tr != !orl)
			continue;
		if (tr) {
			if (tr->type != orl->type || reloc_mask(tw, tr->type) != reloc_mask(ow, orl->type) || !same_ref(t, tr, o, orl))
				continue;
		} else if (tw != ow)
			continue;
		s.same++;
	}
	s.match = tb && tf->size == of->size && s.same == s.total;
	return s;
}

/* The target function an object function stands for: by name, preferring the map's owner unit. */
static const Func *pick_target(const Target *t, const Obj *o, const ObjFunc *of, const char *unit, Score *best)
{
	int first, n = target_lookup(t, of->name, &first), i;
	const Func *pick = NULL;
	memset(best, 0, sizeof *best);
	for (i = 0; i < n; i++) {
		const Func *f = &t->funcs[t->names[first + i].func];
		int owner = f->unit && !_stricmp(f->unit, unit);
		if (!owner && (unit_assembly(unit) || unit_assembly(f->unit) ||
		               !_strnicmp(unit, "lib/", 4) || (f->unit && !_strnicmp(f->unit, "lib/", 4))))
			continue;
		Score s = compare(t, f, o, of);
		if (!pick || s.match > best->match || (s.match == best->match && owner) ||
		    (s.match == best->match && s.same > best->same)) {
			pick = f;
			*best = s;
			if (s.match && owner)
				break;
		}
	}
	return pick;
}

/* 1: every line-table row equal; 0: differs; -1: the object has no line table (compiled without -g) */
static int line_status(const Target *t, const Func *tf, const ObjFunc *of, char *msg, size_t n)
{
	int nt;
	const LineRow *tr = target_line_rows(t, (int)(tf - t->funcs), &nt);
	if (!nt && tf->unit && !_strnicmp(tf->unit, "lib/", 4)) {
		snprintf(msg, n, "no recorded lines");
		return -1;
	}
	if (!of->has_lines) {
		snprintf(msg, n, "%s", of->lines_why[0] ? of->lines_why : "no line table in the object");
		return -1;
	}
	return lines_compare(tr, nt, of->rows, of->nrows, msg, n);
}

/* R38 (owner ruling 2026-12-18): a matched function whose referenced anonymous data differs from retail's is open
   until the data is fixed, like a [match] rule it fails: its rules status becomes pending. */
#define DATA_RULE "R38"

static const char *with_data_rule(const char *rule)
{
	Str s = {0};
	if (!strcmp(rule, "ok"))
		return "pending:" DATA_RULE;
	if (strncmp(rule, "pending:", 8))
		return rule; /* original assembly is counted apart */
	sb_printf(&s, "%s," DATA_RULE, rule);
	return s.s;
}

/* ---------- diff ---------- */

static void line_text(const Elf *e, const u8 *code, u32 off, u32 pc, u32 base, const Rel *r, char *out, size_t n)
{
	u32 w;
	char ins[96];
	memcpy(&w, code + off, 4);
	if (r) {
		char nm[512];
		mips_dis(reloc_mask(w, r->type), pc, base, ins, sizeof ins);
		norm_name(anon_ref(e, r->sym) ? "@" : elf_sym_name(e, r->sym), nm, sizeof nm);
		snprintf(out, n, "%-34s %s %s", ins, reloc_type_name(r->type), nm);
	} else {
		mips_dis(w, pc, base, ins, sizeof ins);
		snprintf(out, n, "%s", ins);
	}
}

static void print_diff(const Target *t, const Func *tf, const Obj *o, const ObjFunc *of)
{
	int n = (int)(tf->size / 4), m = (int)(of->size / 4), i, j;
	const u8 *tb = target_code(t, tf->addr, tf->size);
	const u8 *ob = o->elf.b.data + o->elf.sec[of->sec].offset + of->value;
	char (*A)[160] = xmalloc(sizeof *A * (n + 1)), (*B)[160] = xmalloc(sizeof *B * (m + 1));
	u16 *L;
	for (i = 0; i < n; i++)
		line_text(&t->elf, tb, (u32)i * 4, tf->addr + (u32)i * 4, tf->addr, target_rel_at(t, tf->addr + (u32)i * 4), A[i], 160);
	for (j = 0; j < m; j++)
		line_text(&o->elf, ob, (u32)j * 4, of->value + (u32)j * 4, of->value, obj_rel_at(o, of->sec, of->value + (u32)j * 4), B[j], 160);
	if ((long long)(n + 1) * (m + 1) > 40000000) {
		printf("(too long to align; listing side by side)\n");
		for (i = 0; i < n || i < m; i++)
			printf("%c %04x  %-58s | %s\n", i < n && i < m && !strcmp(A[i], B[i]) ? ' ' : '!', i * 4, i < n ? A[i] : "-", i < m ? B[i] : "-");
		goto done;
	}
	L = xcalloc((size_t)(n + 1) * (m + 1), sizeof *L);
	for (i = n - 1; i >= 0; i--)
		for (j = m - 1; j >= 0; j--)
			L[i * (m + 1) + j] = !strcmp(A[i], B[j]) ? (u16)(L[(i + 1) * (m + 1) + j + 1] + 1)
			                     : (u16)(L[(i + 1) * (m + 1) + j] > L[i * (m + 1) + j + 1] ? L[(i + 1) * (m + 1) + j] : L[i * (m + 1) + j + 1]);
	printf("aligned: %d of %d target instructions in order (ours %d); '-' target only, '+' ours only\n",
	       L[0], n, m);
	for (i = j = 0; i < n || j < m;) {
		if (i < n && j < m && !strcmp(A[i], B[j])) {
			printf("  %04x %04x  %s\n", i * 4, j * 4, A[i]);
			i++;
			j++;
		} else if (j < m && (i == n || L[i * (m + 1) + j + 1] >= L[(i + 1) * (m + 1) + j])) {
			printf("+      %04x  %s\n", j * 4, B[j]);
			j++;
		} else {
			printf("- %04x       %s\n", i * 4, A[i]);
			i++;
		}
	}
	free(L);
done:
	free(A);
	free(B);
}

/* ---------- match ---------- */

static const char *demangled_or(const Func *f, const char *fallback)
{
	return f && f->demangled ? f->demangled : fallback;
}

int cmd_match(int argc, char **argv)
{
	const char *diff = NULL;
	const char *path = NULL;
	LineMap lmap;
	Obj o;
	Target *t;
	const char **rules;
	int assembled = 0;
	int i, nmatch = 0, nlines = 0, ndiff = 0, nextra = 0, shown = 0, all = 0, rows = 0, ndata = 0;
	for (i = 2; i < argc; i++) {
		if (!strcmp(argv[i], "--diff") && i + 1 < argc)
			diff = argv[++i];
		else if (!strcmp(argv[i], "--all"))
			all = 1;
		else if (!strcmp(argv[i], "--lines"))
			rows = 1;
		else if (!path)
			path = argv[i];
	}
	if (!path)
		die("usage: dvc match <src/path> [--diff <name substring or 0xaddress>] [--lines] [--all]");
	if (!file_exists(path))
		die("no such file: %s", path);
	t = target_load();
	rules = rules_scan(t);
	if (build_unit(path, &o, &lmap, 1, t))
		return 1;
	char *relative = path_rel(path);
	for (i = 0; i < o.nf; i++) {
		const ObjFunc *of = &o.f[i];
		Score s;
		const Func *tf = pick_target(t, &o, of, unit_owner(relative), &s);
		char lmsg[160];
		if (!tf) {
			/* inline functions -g emits out of line; retail's linker strips the unreferenced ones */
			if (all)
				printf("EXTRA  -           %5u  %s  (not in the target)\n", of->size, of->name);
			nextra++;
		} else if (s.match) {
			int ls = line_status(t, tf, of, lmsg, sizeof lmsg);
			const char *rule = rules[tf - t->funcs];
			const char *label;
			Str data = {0};
			int compared = 0, unchecked[3] = {0};
			if (data_check(t, tf, &o.elf, of->sec, o.rels[of->sec], o.nrels[of->sec], of->value, of->size, &data,
			               &compared, unchecked)) {
				rule = with_data_rule(rule);
				ndata++;
			}
			label = !strcmp(rule, "asm") ? "ORIGINAL-ASM" : *rule == 'p' ? "MATCH-PENDING" : "MATCH";
			printf("%s  %08x  %5u  %s  [%s]\n", label, tf->addr, tf->size, demangled_or(tf, of->name), lmsg);
			if (data.len)
				printf("%s", data.s);
			sb_free(&data);
			assembled += !strcmp(rule, "asm");
			if (!strcmp(rule, "ok")) {
				nmatch++;
				nlines += ls == 1;
			}
		} else {
			line_status(t, tf, of, lmsg, sizeof lmsg);
			printf("DIFF   %08x  %5u  %s  (%d/%d words; ours %u bytes)  [%s]\n", tf->addr, tf->size,
			       demangled_or(tf, of->name), s.same, s.total, of->size, lmsg);
			ndiff++;
		}
		if (rows && tf) {
			int nt, k;
			const LineRow *tr = target_line_rows(t, (int)(tf - t->funcs), &nt);
			printf("      recorded                                     ours\n");
			for (k = 0; k < nt || k < of->nrows; k++) {
				char ta[96] = "", ob[96] = "";
				if (k < nt)
					snprintf(ta, sizeof ta, "+0x%04x %5u %s", tr[k].off, tr[k].line, tr[k].file ? path_base(tr[k].file) : "");
				if (k < of->nrows)
					snprintf(ob, sizeof ob, "+0x%04x %5u %s", of->rows[k].off, of->rows[k].line,
					         of->rows[k].file ? path_base(of->rows[k].file) : "");
				printf("    %c %-44s %s\n",
				       k < nt && k < of->nrows && tr[k].off == of->rows[k].off && tr[k].line == of->rows[k].line ? ' ' : '!', ta, ob);
			}
		}
		if (diff && tf) {
			char hex[16];
			snprintf(hex, sizeof hex, "0x%08x", tf->addr);
			if (strstr(of->name, diff) || (tf->demangled && strstr(tf->demangled, diff)) || !_stricmp(hex, diff) ||
			    (diff[0] == '0' && (diff[1] == 'x' || diff[1] == 'X') && strtoul(diff, NULL, 16) == tf->addr)) {
				printf("\n%s\n", of->name);
				print_diff(t, tf, &o, of);
				printf("\n");
				shown++;
			}
		}
	}
	if (unit_assembly(path))
		printf("%s: %d ORIGINAL-ASM matched, %d differ, %d not in the target\n", path, assembled, ndiff, nextra);
	else
		printf("%s: %d match (%d on their recorded lines), %d differ, %d not in the target%s\n", path, nmatch, nlines,
	       ndiff, nextra, nextra && !all ? " (--all lists them)" : "");
	if (ndata)
		printf("%d matched function%s reference data that differs from retail's (DATA above): pending (" DATA_RULE
		       ") until it is fixed\n", ndata, ndata == 1 ? "" : "s");
	free(relative);
	if (diff && !shown)
		printf("no function in this unit matches '%s' for --diff\n", diff);
	return 0;
}

/* ---------- report ---------- */

typedef struct {
	char **paths;
	int n;
} Units;

static void add_unit(const char *path, void *ctx)
{
	Units *u = ctx;
	if (!unit_is_code(path))
		return;
	u->paths = xrealloc(u->paths, sizeof *u->paths * (u->n + 1));
	u->paths[u->n++] = xstrdup(path);
}

typedef struct {
	char status; /* 0 none, 'D' differs, 'M' matches, 'R' matches until relocated: a referent lands elsewhere */
	char lines;  /* matches: 1 when every line-table row is equal */
	char rebuilt; /* 'S' spliced into the rebuilt image, 'U' not: a referent could not be resolved, 'X' not: its data differs */
	int unit;
} FuncState;


static int cmp_u32(const void *a, const void *b)
{
	u32 x = *(const u32 *)a, y = *(const u32 *)b;
	return x < y ? -1 : x > y;
}

/* A commit id from "git -C dir <args>" (rev-parse, merge-base), or NULL. */
static char *git_commit(const char *dir, const char *args)
{
	Str cmd = {0};
	char buf[128], *out = NULL;
	FILE *p;
	sb_printf(&cmd, "git -C \"%s\" %s 2>nul", dir, args);
	p = _popen(cmd.s, "r");
	if (p) {
		if (fgets(buf, sizeof buf, p)) {
			buf[strcspn(buf, "\r\n")] = 0;
			if (strlen(buf) == 40 && strspn(buf, "0123456789abcdef") == 40)
				out = xstrdup(buf);
		}
		_pclose(p);
	}
	sb_free(&cmd);
	return out;
}

/* The main checkout keeps each report under the commit it describes (build/reports/<commit>.tsv), so a worktree can
   compare against main as it was where the branch left it. */
static void report_snapshot(const Str *tsv)
{
	char *sha, *dir, *path;
	if (main_checkout_dir() || !(sha = git_commit(repo_root(), "rev-parse HEAD")))
		return;
	dir = path_join(repo_root(), "build/reports");
	path = path_join(dir, sha);
	{
		Str p = {0};
		sb_printf(&p, "%s.tsv", path);
		if (write_file(p.s, tsv->s, tsv->len))
			printf("cannot write %s\n", p.s);
		sb_free(&p);
	}
	free(path);
	free(dir);
	free(sha);
}

/* In a linked worktree: the functions main matched where this branch left it (its saved report at the merge base)
   that this tree doesn't. Without that report, main's last one, which may be ahead of the branch. */
static void report_lost_against_main(const char *ours)
{
	char *main = main_checkout_dir(), *mp = NULL, *line, *next, *base;
	u32 *have = NULL, n = 0, cap = 0, lost = 0;
	const char *p;
	Blob b = {0};
	Str list = {0};
	int at_base = 0;
	if (!main)
		return;
	if ((base = git_commit(repo_root(), "merge-base HEAD refs/heads/main")) != NULL) {
		Str s = {0};
		sb_printf(&s, "%s/build/reports/%s.tsv", main, base);
		if (!read_file(s.s, &b)) {
			mp = s.s;
			at_base = 1;
		} else
			sb_free(&s);
	}
	if (!mp) {
		mp = path_join(main, "build/report.tsv");
		if (read_file(mp, &b)) {
			free(mp);
			free(main);
			free(base);
			return;
		}
	}
	free(main);
	for (p = ours; *p; p = strchr(p, '\n') ? strchr(p, '\n') + 1 : p + strlen(p)) {
		const char *tab = strchr(p, '\t'), *st = tab ? strchr(tab + 1, '\t') : NULL;
		if (*p == '#' || !st || strncmp(st + 1, "match\t", 6))
			continue;
		if (n == cap)
			have = xrealloc(have, (cap = cap ? cap * 2 : 1024) * sizeof *have);
		have[n++] = (u32)strtoul(p, NULL, 16);
	}
	qsort(have, n, sizeof *have, cmp_u32);
	for (line = (char *)b.data; line && *line; line = next) {
		char *tab, *st, *name;
		u32 a;
		next = strchr(line, '\n');
		if (next)
			*next++ = 0;
		tab = strchr(line, '\t');
		st = tab ? strchr(tab + 1, '\t') : NULL;
		if (*line == '#' || !st || strncmp(st + 1, "match\t", 6))
			continue;
		a = (u32)strtoul(line, NULL, 16);
		if (bsearch(&a, have, n, sizeof *have, cmp_u32))
			continue;
		if (lost++ < 20) {
			int k;
			for (name = line, k = 0; name && k < 6; k++)
				name = strchr(name, '\t') ? strchr(name, '\t') + 1 : NULL;
			sb_printf(&list, "  LOST %08x  %.*s\n", a, name ? (int)strcspn(name, "\t\r") : 1, name ? name : "?");
		}
	}
	if (lost && at_base)
		printf("against main where this branch left it (%.12s, %s): %u function%s matched there and not here\n%s%s",
		       base, mp, lost, lost == 1 ? "" : "s", list.s, lost > 20 ? "  ...\n" : "");
	else if (lost)
		printf("against main's last report (%s; none saved for this branch's base): %u function%s matched there and "
		       "not here (main may be ahead of this branch; rebase to compare like with like)\n%s%s",
		       mp, lost, lost == 1 ? "" : "s", list.s, lost > 20 ? "  ...\n" : "");
	free(mp);
	free(base);
	free(have);
	free(b.data);
	sb_free(&list);
}
/* Splices one matched function into the rebuilt image: its code, relocated against retail's addresses. */
static void splice(const Target *t, u8 *image, u32 base, FuncState *st, const Func *tf, const Obj *o, const ObjFunc *of,
                   int verbose, Str *problems)
{
	u8 *buf = xmalloc(of->size);
	Str why = {0}, trace = {0};
	const u8 *retail = target_code(t, tf->addr, tf->size);
	const char *nm = tf->demangled ? tf->demangled : tf->name;
	int rc = relocate_function(t, &o->elf, of->sec, o->rels[of->sec], o->nrels[of->sec], of->value, of->size, tf->unit, buf,
	                           &why, verbose ? &trace : NULL);
	if (rc == -2) {
		st->status = 'R';
		sb_printf(problems, "REFERENT     %08x  %s: %s\n", tf->addr, nm, why.s);
	} else if (rc) {
		st->rebuilt = 'U';
		if (verbose)
			sb_printf(problems, "NOT SPLICED  %08x  %s: %s\n", tf->addr, nm, why.s);
	} else {
		u32 i;
		memcpy(image + (tf->addr - base), buf, tf->size);
		st->rebuilt = 'S';
		for (i = 0; i + 4 <= tf->size && !memcmp(buf + i, retail + i, 4); i += 4)
			;
		if (i + 4 <= tf->size) {
			u32 ow, tw;
			const Rel *tr = target_rel_at(t, tf->addr + i);
			memcpy(&ow, buf + i, 4);
			memcpy(&tw, retail + i, 4);
			st->status = 'R';
			sb_printf(problems, "REFERENT     %08x  %s: +0x%x is %08x, retail %08x%s%s\n", tf->addr, nm, i, ow, tw,
			          tr ? " -> " : "", tr ? elf_sym_name(&t->elf, tr->sym) : "");
		} else if (verbose)
			printf("SPLICED      %08x  %s\n%s", tf->addr, nm, trace.s ? trace.s : "");
	}
	free(buf);
	sb_free(&why);
	sb_free(&trace);
}

/* report: compiles every unit, counts matches, and rebuilds both images from the matched functions.
 * rebuild: the same, listing every spliced function with how each referent was resolved. */
int cmd_report(int argc, char **argv)
{
	Target *t = target_load();
	Units u = {0};
	const char **rules = rules_scan(t);
	typedef struct {
		long long funcs, bytes, clean, clean_bytes, mf, mb, lf, assembly, assembled, spliced, unresolved, data;
	} Totals;
	Totals totals[3] = {0};
	const char *names[] = {"COREC.BIN", "SLUS_200.01", "total"};
	const Shdr *main = &t->elf.sec[t->main_sec];
	FuncState *st = xcalloc(t->nfuncs, sizeof *st);
	char *src = path_join(repo_root(), "src");
	int i, k, failed = 0, verbose = 0, rebuild = !strcmp(argv[1], "rebuild"), same = 1;
	long long nref = 0;
	Str tsv = {0}, problems = {0}, datalines = {0};
	int ndata_compared = 0, ndata_unchecked[3] = {0}, ndata_funcs[2] = {0}, ndata_kind[3][2] = {{0}};
	char *tsvpath, *binpath, got[65], want[65];
	u8 *images[] = {xmalloc(t->corec.size), xmalloc(main->size)};
	memcpy(images[0], t->corec.data, t->corec.size);
	memcpy(images[1], t->elf.b.data + main->offset, main->size);
	for (i = 2; i < argc; i++)
		if (!strcmp(argv[i], "--units"))
			verbose = 1;
	walk_files(src, add_unit, &u);
	for (k = 0; k < u.n; k++) {
		LineMap lmap;
		Obj o;
		int um = 0, ud = 0, ua = 0;
		char *rel = path_rel(u.paths[k]);
		if (build_unit(u.paths[k], &o, &lmap, 1, t)) {
			printf("FAILED %s\n", rel);
			failed++;
			free(rel);
			continue;
		}
		for (i = 0; i < o.nf; i++) {
			Score s;
			const Func *tf = pick_target(t, &o, &o.f[i], unit_owner(rel), &s);
			int fi;
			if (!tf)
				continue;
			fi = (int)(tf - t->funcs);
			if (s.match) {
				char lmsg[160];
				int ls = line_status(t, tf, &o.f[i], lmsg, sizeof lmsg) == 1;
				um += !strcmp(rules[fi], "ok");
				ua += !strcmp(rules[fi], "asm");
				if (st[fi].status == 'R')
					continue;
				if (st[fi].status == 'M') {
					if (ls && !st[fi].lines) {
						st[fi].lines = 1;
						st[fi].unit = k;
					}
					continue;
				}
				st[fi].lines = (char)ls;
				st[fi].unit = k;
				st[fi].status = 'M';
				const ObjFunc *of = &o.f[i];
				int kinds = data_check(t, tf, &o.elf, of->sec, o.rels[of->sec], o.nrels[of->sec], of->value, of->size,
				                       &datalines, &ndata_compared, ndata_unchecked);
				if (kinds) {
					/* open until its data is fixed (R38): still bytes matched, left out of the rebuild, which would
					   reach data that differs */
					int clean = !strcmp(rules[fi], "ok");
					ndata_funcs[0]++;
					ndata_funcs[1] += clean;
					for (int b = 0; b < 3; b++)
						if (kinds & (1 << b)) {
							ndata_kind[b][0]++;
							ndata_kind[b][1] += clean;
						}
					rules[fi] = with_data_rule(rules[fi]);
					st[fi].rebuilt = 'X';
					continue;
				}
				int bin = tf->addr < t->corec_base;
				splice(t, images[bin], bin ? main->addr : t->corec_base, &st[fi], tf, &o, &o.f[i], rebuild, &problems);
			} else {
				ud++;
				if (!st[fi].status) {
					st[fi].status = 'D';
					st[fi].unit = k;
				}
			}
		}
		if (verbose && unit_assembly(rel))
			printf("%-70s %4d ORIGINAL-ASM matched  %4d differ\n", rel, ua, ud);
		else if (verbose)
			printf("%-70s %4d match  %4d differ\n", rel, um, ud);
		free(rel);
	}
	sb_puts(&tsv, "# address\tsize\tstatus\tlines\trebuild\tsource\tname\trules\n");
	for (i = 0; i < t->nfuncs; i++) {
		const Func *f = &t->funcs[i];
		int bin = f->addr < t->corec_base;
		int original = !strcmp(rules[i], "asm");
		nref += st[i].status == 'R';
		if (original && st[i].status == 'M')
			printf("ORIGINAL-ASM %08x %s\n", f->addr, demangled_or(f, f->name));
		for (int j = 0; j < 2; j++) {
			Totals *a = &totals[j ? 2 : bin];
			a->spliced += st[i].rebuilt == 'S';
			a->unresolved += st[i].rebuilt == 'U';
			a->data += st[i].rebuilt == 'X';
			if (original) {
				a->assembly++;
				a->assembled += st[i].status == 'M';
				continue;
			}
			a->funcs++;
			a->bytes += f->size;
			if (st[i].status == 'M') {
				if (!strcmp(rules[i], "ok")) {
					a->clean++;
					a->clean_bytes += f->size;
				}
				a->mf++;
				a->mb += f->size;
				a->lf += st[i].lines;
			}
		}
		if (st[i].status) {
			char *rel = path_rel(u.paths[st[i].unit]);
			sb_printf(&tsv, "%08x\t%u\t%s\t%s\t%s\t%s\t%s\t%s\n", f->addr, f->size,
			          st[i].status == 'M' ? "match" : st[i].status == 'R' ? "referent" : "differs",
			          st[i].status != 'M' ? "-" : st[i].lines ? "lines" : "off-lines",
			          st[i].rebuilt == 'S' ? "spliced" : st[i].rebuilt == 'U' ? "unresolved" : st[i].rebuilt == 'X' ? "data" : "-",
			          rel, f->name, rules[i]);
			free(rel);
		}
	}
	tsvpath = path_join(repo_root(), "build/report.tsv");
	if (write_file(tsvpath, tsv.s, tsv.len))
		die("cannot write %s", tsvpath);
	if (problems.len)
		printf("%s", problems.s);
	if (datalines.len)
		printf("%s", datalines.s);
	printf("units: %d compiled, %d failed\n", u.n - failed, failed);
	for (i = 0; i < 3; i++) {
		Totals a = totals[i];
		printf("%s:\n", names[i]);
		printf("matched under the rules: %lld of %lld functions (%.2f%%), %lld of %lld bytes (%.2f%%)\n",
		       a.clean, a.funcs, 100.0 * a.clean / a.funcs, a.clean_bytes, a.bytes, 100.0 * a.clean_bytes / a.bytes);
		printf("bytes matched: %lld of %lld functions (%.2f%%), %lld of %lld bytes (%.2f%%)\n",
		       a.mf, a.funcs, 100.0 * a.mf / a.funcs, a.mb, a.bytes, 100.0 * a.mb / a.bytes);
		printf("on their recorded lines: %lld of the %lld matched\n", a.lf, a.mf);
		printf("ORIGINAL-ASM: %lld of %lld matched\n", a.assembled, a.assembly);
	}
	if (nref)
		printf("referents: %lld function%s match until relocated, or reach data that differs (REFERENT above)\n",
		       nref, nref == 1 ? "" : "s");
	printf("data (" DATA_RULE "): %d matched function%s reference anonymous data that differs from retail's (DATA above), "
	       "%d of them otherwise matched under the rules; pending until it is fixed. By kind: strings %d (%d), floats "
	       "%d (%d), other %d (%d)\n"
	       "  %d data compared; not comparable: %d without a paired LO16, %d without a size, %d outside retail's images\n",
	       ndata_funcs[0], ndata_funcs[0] == 1 ? "" : "s", ndata_funcs[1], ndata_kind[0][0], ndata_kind[0][1],
	       ndata_kind[1][0], ndata_kind[1][1], ndata_kind[2][0], ndata_kind[2][1], ndata_compared,
	       ndata_unchecked[DATA_NO_PAIR], ndata_unchecked[DATA_NO_SIZE], ndata_unchecked[DATA_OUTSIDE]);
	/* All other ELF sections remain unchanged. Verify the full output against the pinned input hash. */
	memcpy(t->elf.b.data + main->offset, images[1], main->size);
	for (i = 0; i < 2; i++) {
		Totals a = totals[i];
		char *dir = path_join(repo_root(), "build");
		binpath = path_join(dir, names[i]);
		free(dir);
		printf("rebuilt %s: %lld function%s spliced in", names[i], a.spliced, a.spliced == 1 ? "" : "s");
		if (a.unresolved)
			printf(", %lld left out (a referent could not be resolved; 'dvc rebuild' says which)", a.unresolved);
		if (a.data)
			printf(", %lld left out (data that differs, DATA above)", a.data);
		printf("\n");
		if (write_file(binpath, i ? t->elf.b.data : images[0], i ? t->elf.b.size : t->corec.size) ||
		    sha256_file(binpath, got) || input_expected_sha256(names[i], want)) {
			printf("  cannot write or verify build/%s\n", names[i]);
			same = 0;
		} else {
			int equal = !strcmp(got, want);
			printf("  build/%s: sha256 %s %s inputs/%s\n", names[i], got, equal ? "equals" : "DIFFERS from", names[i]);
			same &= equal;
		}
		free(binpath);
		free(images[i]);
	}
	report_snapshot(&tsv);
	report_lost_against_main(tsv.s);
	printf("per function: build/report.tsv\n");
	free(tsvpath);
	free(src);
	sb_free(&tsv);
	sb_free(&problems);
	sb_free(&datalines);
	return failed || nref || !same ? 1 : 0;
}

/* ---------- unit ---------- */

typedef struct {
	u32 line, addr;
	const char *file;
} FirstLine;

/* The lowest-addressed line-table row inside each function, from every compile unit's line table. */
static void first_lines(const Target *t, const Dwarf *dw, FirstLine *out)
{
	u32 off = 0;
	Die d;
	while (off + 4 <= dw->n) {
		int len = dwarf_die(dw, off, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x11) {
			const Attr *stmt = die_attr(&d, 0x0106), *sib = die_attr(&d, 0x0012);
			if (stmt && stmt->val + 8 <= dw->nline) {
				const u8 *L = dw->line + stmt->val;
				u32 total, base, q;
				memcpy(&total, L, 4);
				memcpy(&base, L + 4, 4);
				for (q = 8; q + 10 <= total && stmt->val + q + 10 <= dw->nline; q += 10) {
					u32 line, delta;
					const Func *f;
					memcpy(&line, L + q, 4);
					memcpy(&delta, L + q + 6, 4);
					f = line ? target_func_containing(t, base + delta) : NULL;
					if (f) {
						FirstLine *r = &out[f - t->funcs];
						if (!r->file || base + delta < r->addr) {
							r->line = line;
							r->addr = base + delta;
							r->file = die_name(&d);
						}
					}
				}
			}
			if (sib && sib->val > off) {
				off = sib->val;
				continue;
			}
		}
		off += (u32)len;
	}
}

int cmd_unit(int argc, char **argv)
{
	Target *t;
	Dwarf dw;
	FirstLine *fl;
	Blob rep = {0};
	char *rp, *cu;
	const char *root;
	int i, n = 0, matched = 0, assembled = 0;
	if (argc < 3)
		die("usage: dvc unit <file | lib/archive/member.c | \"archive member.o\">");
	t = target_load();
	dwarf_init(&dw, t);
	path_slashes(argv[2]);
	const char *unit = !_strnicmp(argv[2], "src/", 4) ? unit_owner(argv[2]) : argv[2];
	if (strchr(unit, ' '))
		unit = map_owner(xstrdup(unit));
	cu = dwarf_unit_path(&dw, unit);
	root = config_get("source_root");
	if (cu) {
		const char *rel = cu;
		char *s;
		if (!_strnicmp(cu, root, strlen(root)))
			rel = cu + strlen(root);
		s = rel == cu ? path_join("src/lib/Metrowerks", path_base(cu)) : path_join("src", rel);
		printf("%s  ->  %s\n", cu, s);
		free(s);
	} else if (!_strnicmp(unit, "lib/", 4) || unit_assembly(unit))
		printf("%s  ->  src/%s\n", unit, unit);
	else
		printf("%s: no compile unit of that name in the debug info\n", argv[2]);
	rp = path_join(repo_root(), "build/report.tsv");
	read_file(rp, &rep);
	free(rp);
	fl = xcalloc(t->nfuncs, sizeof *fl);
	first_lines(t, &dw, fl);
	for (i = 0; i < t->nfuncs; i++) {
		const Func *f = &t->funcs[i];
		char key[16], *hit;
		const char *status = "";
		if (!f->unit || _stricmp(f->unit, unit))
			continue;
		snprintf(key, sizeof key, "%08x\t", f->addr);
		hit = rep.data ? strstr((char *)rep.data, key) : NULL;
		if (hit && (hit == (char *)rep.data || hit[-1] == '\n')) {
			const char *st = strchr(hit + 9, '\t');
			const char *rule = st;
			for (int col = 3; rule && col < 8; col++) {
				size_t len = strcspn(rule + 1, "\t\r\n");
				rule = rule[1 + len] == '\t' ? rule + 1 + len : NULL;
			}
			if (rule && !strncmp(rule + 1, "asm", 3) && !strncmp(st + 1, "match", 5))
				status = "ORIGINAL-ASM";
			else if (rule && !strncmp(rule + 1, "pending:", 8) && !strncmp(st + 1, "match", 5))
				status = "MATCH-PENDING";
			else if (st && !strncmp(st + 1, "match", 5))
				status = !strncmp(st + 7, "lines", 5) ? "MATCH" : "MATCH*";
			else if (st && !strncmp(st + 1, "referent", 8))
				status = "referent";
			else
				status = "differs";
		}
		assembled += !strcmp(status, "ORIGINAL-ASM");
		matched += !strcmp(status, "MATCH") || !strcmp(status, "MATCH*");
		if (fl[i].file)
			printf("%08x %5u  %-7s %-22s %5u  %s\n", f->addr, f->size, status, path_base(fl[i].file), fl[i].line,
			       demangled_or(f, f->name));
		else
			printf("%08x %5u  %-7s %-22s %5s  %s\n", f->addr, f->size, status, "-", "", demangled_or(f, f->name));
		n++;
	}
	if (unit_assembly(unit))
		printf("%d functions, %d ORIGINAL-ASM matched (status from the last 'dvc report')\n", n, assembled);
	else
		printf("%d functions, %d matched (status from the last 'dvc report'; MATCH* = bytes equal, not on the recorded lines)\n",
	       n, matched);
	return n ? 0 : 1;
}
