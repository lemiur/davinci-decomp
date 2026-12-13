/* Line-preserving function frames. Lines are one-based throughout. */
#include "dvc.h"
#include <ctype.h>
#include <windows.h>

typedef struct {
	const Func *fn;
	const LineRow *rows;
	int nr;
	u32 die, first, last, decl, brace, close;
	Str sig;
	int unsure; /* no this in the debug info, but nothing shows the function is static either */
} Frame;

typedef struct {
	char *raw, *code;
	Str draft;
	int occupied;
} Line;

static int by_line(const void *a, const void *b)
{
	const Frame *x = a, *y = b;
	if (x->first != y->first)
		return x->first < y->first ? -1 : 1;
	return x->last < y->last ? -1 : x->last > y->last;
}

/* An offset-zero row can be an ordinary instruction in a frameless leaf.
 * A stack allocation (sometimes scheduled after the first instruction) or
 * a return to the first line during the prologue is stronger evidence.
 * A sole tail jump row in a .cpp often denotes only the return statement. */
static void place(const Target *t, Frame *f, int unit, u32 prev, u32 next)
{
	const u8 *code = target_code(t, f->fn->addr, f->fn->size);
	int prologue = 0, tail = 0, i;
	u32 k;
	for (k = 0; code && k + 4 <= f->fn->size; k += 4) {
		u32 w;
		memcpy(&w, code + k, 4);
		if (k < 20 && ((w & 0xffff8000) == 0x27bd8000 || (w & 0xffff8000) == 0x67bd8000))
			prologue = 1;
		if (k + 8 == f->fn->size && (w >> 26) == 2)
			tail = 1;
	}
	for (i = 1; i < f->nr; i++)
		if (f->rows[i].line == f->first)
			prologue = 1;
	f->decl = f->brace = f->first;
	f->close = f->last;
	if (f->first == f->last) {
		if (unit && tail && f->first > prev + 2 && f->last + 1 < next) {
			f->decl -= 2;
			f->brace--;
			f->close++;
		}
	} else {
		if ((!prologue || f->rows[0].off) && f->first > prev + 2)
			f->brace--;
		if (f->brace > prev + 1)
			f->decl = f->brace - 1;
		else
			f->decl = f->brace;
	}
}

static void headers(const Target *t, const char *unit, Str *out)
{
	const char **files = NULL;
	int n = 0, i, j, k, nr;
	for (i = 0; i < t->nfuncs; i++) {
		const LineRow *r;
		if (!t->funcs[i].unit || _stricmp(t->funcs[i].unit, unit))
			continue;
		r = target_line_rows(t, i, &nr);
		for (j = 0; j < nr; j++) {
			const char *file = r[j].file;
			if (!file || !_stricmp(path_base(file), unit))
				continue;
			for (k = 0; k < n && _stricmp(files[k], file); k++)
				;
			if (k == n) {
				files = xrealloc(files, (n + 1) * sizeof *files);
				files[n++] = file;
				sb_printf(out, "%s%s", k ? ", " : "// Line table: ", path_base(file));
			}
		}
	}
	free(files);
}

/* The highest argument register (a0-a3, t0-t3 as 0-7) the code reads before writing it, in address order, or -1. */
static int args_read(const Target *t, const Func *fn)
{
	const u8 *code = target_code(t, fn->addr, fn->size);
	u32 i, written = 0;
	int top = -1;
	for (i = 0; code && i + 4 <= fn->size; i += 4) {
		u32 w, op, rs, rt, rd, fn6, reads = 0, dst = 0;
		memcpy(&w, code + i, 4);
		op = w >> 26, rs = (w >> 21) & 31, rt = (w >> 16) & 31, rd = (w >> 11) & 31, fn6 = w & 63;
		if (op == 0 && (fn6 == 0xc || fn6 == 0xd || fn6 == 0xf))
			; /* syscall, break and sync hold a code, not registers */
		else if (op == 0 && fn6 >= 0x30 && fn6 <= 0x37)
			reads = 1u << rs | 1u << rt; /* traps */
		else if (op == 0) {
			/* Shifts by an immediate have a zero rs field. */
			reads = 1u << rs | (fn6 == 8 || fn6 == 9 || fn6 == 0x11 || fn6 == 0x13 ? 0 : 1u << rt);
			dst = fn6 == 8 || fn6 == 0x11 || fn6 == 0x13 || (fn6 >= 0x1a && fn6 <= 0x1f) ? 0 : rd;
			if (fn6 == 0x0a || fn6 == 0x0b) /* movz, movn keep rd when the test fails */
				reads |= 1u << rd;
		} else if (op == 1 || op == 6 || op == 7 || op == 0x16 || op == 0x17)
			reads = 1u << rs;
		else if (op == 4 || op == 5 || op == 0x14 || op == 0x15)
			reads = 1u << rs | 1u << rt;
		else if ((op >= 8 && op <= 0xe) || op == 0x18 || op == 0x19 || (op >= 0x20 && op <= 0x27) || op == 0x1a ||
		         op == 0x1b || op == 0x1e || op == 0x37) {
			reads = 1u << rs | (op == 0x22 || op == 0x26 || op == 0x1a || op == 0x1b ? 1u << rt : 0);
			dst = rt;
		} else if (op == 0xf)
			dst = rt;
		else if ((op >= 0x28 && op <= 0x2e) || op == 0x3f || op == 0x1f)
			reads = 1u << rs | 1u << rt;
		else if (op == 0x2f) /* cache: rt is the operation */
			reads = 1u << rs;
		else if (op == 0x31 || op == 0x39 || op == 0x36 || op == 0x3e)
			reads = 1u << rs;
		else if (op >= 0x10 && op <= 0x12) {
			if (rs == 4 || rs == 6 || (op == 0x12 && rs == 5))
				reads = 1u << rt; /* mtc, ctc, qmtc2 */
			else if (rs == 0 || rs == 2 || (op == 0x12 && rs == 1))
				dst = rt; /* mfc, cfc, qmfc2 */
		} else if (op == 0x1c) {
			reads = 1u << rs | 1u << rt;
			dst = rd;
		}
		reads &= ~written & 0xff0u;
		while (reads) {
			int r = 31;
			while (!(reads >> r & 1))
				r--;
			if (r - 4 > top)
				top = r - 4;
			reads &= ~(1u << r);
		}
		if (dst)
			written |= 1u << dst;
	}
	return top;
}

/* Whether the function returns a class by value, through a hidden first argument. */
static int returns_object(const Dwarf *dw, u32 die)
{
	Die d;
	const Attr *a;
	int hops = 0;
	if (!dwarf_die(dw, die, &d))
		return 0;
	while ((a = die_attr(&d, 0x0072)) && hops++ < 8 && dwarf_die(dw, a->val, &d)) {
		if (d.tag == 0x0002 || d.tag == 0x0013 || d.tag == 0x0017)
			return 1;
		if (d.tag != 0x0016)
			return 0;
	}
	return 0;
}

/* The parameters a signature declares, and how many of them go in integer registers; -1 for a variadic list. */
static int declared(const char *sig, int *gprs)
{
	const char *close = strrchr(sig, ')'), *open = close, *p, *arg;
	int depth = 1, n = 0;
	*gprs = 0;
	while (open && open > sig && depth) {
		open--;
		depth += (*open == ')') - (*open == '(');
	}
	if (!open || depth || strstr(open, "..."))
		return -1;
	for (arg = open + 1; arg < close; arg = p + 1) {
		while (*arg == ' ')
			arg++;
		for (p = arg; p < close && (depth || *p != ','); p++)
			depth += (*p == '<' || *p == '(') - (*p == '>' || *p == ')');
		if (p == arg || (p - arg == 4 && !strncmp(arg, "void", 4)))
			continue;
		n++;
		if (!((!strncmp(arg, "float", 5) || !strncmp(arg, "double", 6)) && !memchr(arg, '*', p - arg) &&
		      !memchr(arg, '&', p - arg)))
			(*gprs)++;
	}
	return n;
}

/* The debug info leaves out every formal the code never reads, this included, so a member that ignores this looks
 * like a static. A virtual slot, or an argument register read past the declared parameters, shows a this; every
 * declared parameter read and nothing past them shows a static; anything else stays unsure. */
static void signature(const Target *t, const Dwarf *dw, Frame *f)
{
	const char *scope = NULL, *p, *name = f->fn->demangled;
	VTable vt;
	Die fd, d;
	u32 pos;
	char *owner;
	int i, member = 0, gprs, params, used = 0, hidden, top;
	dwarf_signature(dw, f->die, f->fn, NULL, &f->sig);
	if (strncmp(f->sig.s, "static ", 7) || !name)
		return;
	for (p = name; *p && *p != '('; p++)
		if (p[0] == ':' && p[1] == ':')
			scope = p;
	if (!scope)
		return;
	owner = xstrndup(name, scope - name);
	if (vtable_read(t, owner, &vt)) {
		for (i = 2; i < vt.count && !member; i++)
			member = vt.slots[i].word == f->fn->addr;
		free(vt.slots);
	}
	free(owner);
	params = declared(f->sig.s, &gprs);
	hidden = returns_object(dw, f->die);
	top = args_read(t, f->fn);
	if (!member && params >= 0 && top >= hidden + gprs)
		member = 1;
	if (member) {
		f->sig.len -= 7;
		memmove(f->sig.s, f->sig.s + 7, f->sig.len + 1);
		return;
	}
	if (dwarf_die(dw, f->die, &fd))
		for (pos = fd.off + fd.len; pos < dwarf_next(&fd) && dwarf_die(dw, pos, &d); pos = dwarf_next(&d))
			used += d.tag == 5;
	f->unsure = !(params > 0 && gprs > 0 && used == params && top == hidden + gprs - 1);
}

static void emit(Line *lines, const Frame *f, const Dwarf *dw)
{
	Die fd, d;
	u32 p, line = f->brace, ends[64];
	int depth = 0;
	sb_printf(&lines[f->decl].draft, "// UNWRITTEN: %s%s",
	          strncmp(f->sig.s, "static ", 7) ? "" : f->unsure ? "/* static, or a member that never reads this */ " : "/* static */ ",
	          f->sig.s + (strncmp(f->sig.s, "static ", 7) ? 0 : 7));
	sb_puts(&lines[f->brace].draft, f->decl == f->brace ? " {" : "// {");
	dwarf_die(dw, f->die, &fd);
	for (p = fd.off + fd.len; p < dwarf_next(&fd) && dwarf_die(dw, p, &d); p += d.len) {
		Str type = {0}, suffix = {0};
		while (depth && ends[depth - 1] <= p)
			depth--;
		if (d.tag == 0xb && depth < 64) {
			const Attr *lo = die_attr(&d, 0x111);
			int i;
			ends[depth++] = dwarf_next(&d);
			for (i = 0; lo && i < f->nr && f->fn->addr + f->rows[i].off <= lo->val; i++)
				if (f->rows[i].line > line && f->rows[i].line < f->close)
					line = f->rows[i].line - 1;
		}
		if (d.tag != 0xc)
			continue;
		dwarf_field(dw, &d, &type, &suffix);
		if (line + 1 < f->close)
			line++;
		if (!lines[line].draft.len)
			sb_puts(&lines[line].draft, "//");
		sb_printf(&lines[line].draft, "%*s%s %s%s;", 1 + depth * 2, "", type.s, die_name(&d),
		          suffix.s ? suffix.s : "");
		sb_free(&type);
		sb_free(&suffix);
	}
	sb_puts(&lines[f->close].draft, f->close == f->brace ? " }" : "// }");
}

/* Ignore comments, whitespace and quoted braces for the placement check.
 * Keep the original bytes separately, including mixed line endings. */
static char *compact(const char *s, int *block)
{
	Str b = {0};
	char quote = 0;
	for (; *s; s++) {
		if (*block) {
			if (s[0] == '*' && s[1] == '/') {
				*block = 0;
				s++;
			}
		} else if (quote) {
			if (*s == '\\' && s[1])
				s++;
			else if (*s == quote)
				quote = 0;
		} else if (*s == '"' || *s == '\'')
			quote = *s;
		else if (s[0] == '/' && s[1] == '/')
			break;
		else if (s[0] == '/' && s[1] == '*') {
			*block = 1;
			s++;
		} else if (!isspace((unsigned char)*s))
			sb_putc(&b, *s);
	}
	return b.s ? b.s : xstrdup("");
}

static u32 split(Line *lines, const char *text)
{
	const char *p = text, *end;
	u32 n = 0;
	int block = 0;
	while (*p) {
		Line *l = &lines[++n];
		end = strchr(p, '\n');
		end = end ? end + 1 : p + strlen(p);
		l->raw = xstrndup(p, end - p);
		l->occupied = l->raw[strspn(l->raw, " \r\n\t")] != 0;
		l->code = compact(l->raw, &block);
		p = end;
	}
	return n;
}

/* Locate definitions, not calls or prototypes. Overloads prefer the closest
 * declaration with the same qualified name. */
static int locate(const Frame *f, Line *lines, u32 n, u32 *decl, u32 *brace, u32 *close)
{
	const char *name = f->fn->demangled;
	char *key;
	int block = 0;
	u32 i, distance = UINT32_MAX;
	if (!name || !strchr(name, '('))
		return 0;
	key = compact(name, &block);
	strchr(key, '(')[1] = 0;
	for (i = 1; i <= n; i++) {
		const char *hit = strstr(lines[i].code, key), *p;
		u32 j = i, delta = i > f->decl ? i - f->decl : f->decl - i;
		int depth = 0;
		if (!hit || delta >= distance || (hit > lines[i].code && strchr("(.!=>", hit[-1])))
			continue;
		p = hit + strlen(key);
		depth = 1;
		while (depth) {
			if (!*p) {
				if (j == n)
					break;
				p = lines[++j].code;
				continue;
			}
			depth += (*p == '(') - (*p == ')');
			p++;
		}
		while (j < n && !*p)
			p = lines[++j].code;
		if (depth || *p == ')')
			continue;
		while (j < n && !strpbrk(p, ";{}"))
			p = lines[++j].code;
		p = strpbrk(p, ";{}");
		if (!p || *p != '{')
			continue;
		distance = delta;
		*decl = i;
		*brace = j;
		*close = 0;
		for (; j <= n; j++, p = j <= n ? lines[j].code : NULL) {
			for (; *p; p++) {
				if (*p == '{')
					depth++;
				if (*p == '}' && !--depth) {
					*close = j;
					break;
				}
			}
			if (*close)
				break;
		}
	}
	free(key);
	return distance != UINT32_MAX;
}

static void save(const char *path, const Str *out, int exists)
{
	Str tmp = {0};
	FILE *fp;
	sb_printf(&tmp, "%s.%lu.tmp", path, GetCurrentProcessId());
	make_parent_dirs(path);
	fp = fopen(tmp.s, "wbx");
	if (!fp)
		die("cannot create %s", tmp.s);
	size_t written = fwrite(out->s, 1, out->len, fp);
	if (fclose(fp) || written != out->len ||
	    !MoveFileExA(tmp.s, path, exists ? MOVEFILE_REPLACE_EXISTING : 0)) {
		DeleteFileA(tmp.s);
		die("cannot write %s", path);
	}
	sb_free(&tmp);
}

int cmd_skeleton(int argc, char **argv)
{
	int check = 0, write = 0, n = 0, i, j, bad = 0, added = 0, found = 0;
	const char *file = NULL, *cu = NULL, *eol = "\n";
	char *path = NULL;
	Target *t;
	Dwarf dw;
	FunctionDie *index;
	Frame *frames = NULL;
	Line *lines;
	Blob old = {0};
	Str out = {0};
	u32 max = 0, count = 0, original = 0, k;
	int exists = 0;
	for (i = 2; i < argc; i++) {
		if (!strcmp(argv[i], "--check"))
			check = 1;
		else if (!strcmp(argv[i], "--write"))
			write = 1;
		else if (!file && *argv[i] != '-')
			file = path_base(argv[i]);
		else
			die("usage: dvc skeleton [--check] <File.cpp | File.h> [--write]");
	}
	if (!file || (check && write))
		die("usage: dvc skeleton <File.cpp | File.h> [--write] or dvc skeleton --check <file>");
	t = target_load();
	dwarf_init(&dw, t);
	index = dwarf_functions(t, &dw);
	for (i = 0; i < t->nfuncs; i++) {
		Frame f = {0};
		if (!index[i].file || _stricmp(path_base(index[i].file), file))
			continue;
		if (cu && _stricmp(cu, index[i].file))
			die("ambiguous file: %s and %s", cu, index[i].file);
		cu = index[i].file;
		f.rows = target_line_rows(t, i, &f.nr);
		if (!f.nr)
			continue;
		f.fn = t->funcs + i;
		f.die = index[i].off;
		f.first = UINT32_MAX;
		for (j = 0; j < f.nr; j++) {
			if (f.rows[j].line < f.first)
				f.first = f.rows[j].line;
			if (f.rows[j].line > f.last)
				f.last = f.rows[j].line;
		}
		for (j = 0; j < n; j++)
			if (frames[j].first == f.first && frames[j].last == f.last)
				break;
		if (j == n) {
			frames = xrealloc(frames, (n + 1) * sizeof f);
			frames[n++] = f;
		}
	}
	if (!n) {
		warn("no recorded functions for %s", file);
		return 1;
	}
	qsort(frames, n, sizeof *frames, by_line);
	for (i = 0; i < n; i++) {
		Frame *f = frames + i;
		place(t, f, ends_with_ci(file, ".cpp"), max, i + 1 < n ? frames[i + 1].first : UINT32_MAX);
		signature(t, &dw, f);
		if (f->close > max)
			max = f->close;
	}
	if (check || write) {
		const char root[] = "C:\\Slayer\\DVC\\";
		if (_strnicmp(cu, root, sizeof root - 1) || strstr(cu, ".."))
			die("no src path for %s", cu);
		path = path_join(path_join(repo_root(), "src"), cu + sizeof root - 1);
		exists = file_exists(path);
		if ((exists || check) && read_file(path, &old))
			die("cannot read %s", path);
		if (old.size && memchr(old.data, 0, old.size))
			die("not a text file: %s", path);
		if (old.size && strstr((char *)old.data, "\r\n"))
			eol = "\r\n";
	}
	lines = xcalloc(max + old.size + 2, sizeof *lines);
	if (old.size)
		original = count = split(lines, (char *)old.data);
	if (!exists && frames[0].decl > 1)
		headers(t, file, &lines[1].draft);
	for (i = 0; i < n; i++) {
		Frame *f = frames + i;
		u32 decl = 0, brace = 0, close = 0;
		if (locate(f, lines, original, &decl, &brace, &close)) {
			/* A different overload can already occupy its own recorded range. */
			for (j = 0; j < n; j++)
				if (j != i && frames[j].decl == decl)
					break;
			if (j == n) {
				found++;
				if (decl != f->decl || brace != f->brace || close != f->close) {
					warn("%s: %s expected declaration/{/} %u/%u/%u, found %u/%u/%u", file, f->sig.s,
					     f->decl, f->brace, f->close, decl, brace, close);
					bad++;
				}
				continue;
			}
		}
		if (check)
			continue;
		if (lines[f->decl].raw && !strncmp(lines[f->decl].raw, "// UNWRITTEN: ", 14) &&
		    strstr(lines[f->decl].raw, f->sig.s))
			continue;
		for (k = f->decl; k <= f->close; k++)
			if (lines[k].occupied)
				break;
		if (k <= f->close) {
			warn("%s:%u: conflict in %u-%u for %s", file, k, f->decl, f->close, f->sig.s);
			bad++;
			continue;
		}
		emit(lines, f, &dw);
		for (k = f->decl; k <= f->close; k++)
			lines[k].occupied = 1;
		added++;
		if (count < f->close)
			count = f->close;
	}
	if (check)
		printf("%s: %d definitions checked, %d differences (%d recorded ranges)\n", file, found, bad, n);
	else {
		for (k = 1; k <= count; k++) {
			if (lines[k].draft.len)
				sb_puts(&out, lines[k].draft.s);
			else if (lines[k].raw) {
				sb_puts(&out, lines[k].raw);
				if (k == count || out.s[out.len - 1] == '\n')
					continue;
			}
			sb_puts(&out, eol);
		}
		if (write) {
			if (added)
				save(path, &out, exists);
			printf("%s: %d added, %d defined, %d conflicts\n", path, added, found, bad);
		} else if (out.len)
			fputs(out.s, stdout);
	}
	return bad ? 1 : 0;
}
