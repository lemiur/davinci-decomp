/* dvc: the command-line front end. */
#include "dvc.h"

static const char *usage =
	"usage: dvc <command> [arguments]\n"
	"\n"
	"  doctor                          check the inputs, their hashes and the compile service\n"
	"  data <symbol | 0xaddress> [bytes]  annotated words and strings in main, COREC or CORED\n"
	"  refs <function>                 relocations and referenced contents\n"
	"  xref <function | global | 0xaddress>  functions referencing a target\n"
	"  global <name>                   debug type, location, unit and initial contents\n"
	"  vtables <src/...cpp> [--class <Name>]  compare emitted vtables with retail\n"
	"  units [text] [--sort size|funcs|matched|path] [--todo] [--headers]  EE and VU units\n"
	"  progress [--out <folder> | --publish]  objdiff report.json and reports.json for bytematch.dev; --publish pushes them\n"
	"  find <text>                     functions whose mangled or demangled name or unit contains <text>\n"
	"  func <name | 0xaddress>         one target function: unit, debug info (parameters, locals, lines), disassembly\n"
	"  type <Class|Enum> [--all]       a class, struct or union layout, or an enum's elements, from the debug info\n"
	"  layout <Class> [<File.h>]       compile the header defining Class and compare its layout with the debug info's\n"
	"  unit <unit>                     every function of an original unit, with its source line and match status\n"
	"  files [text]                    source files named by the debug info (units, and headers that define functions)\n"
	"  defs <File.h>                   functions the debug info defines in one file, with their recorded lines\n"
	"  shh <function | 0xaddress> [--full] [--loose] [--all]  Silent Hill: Homecoming's source for its namesake (a draft)\n"
	"  shh --unit <File.cpp>           each function of a unit with its SHH namesake and that one's status\n"
	"  rules [<file | folder>...] [--advisory] [--strict]   check source rules (strict fails on match findings)\n"
	"  rules --test                    check the rule fixtures\n"
	"  skeleton [--check] <File.cpp | File.h> [--write]   generate or check recorded function frames\n"
	"  header <Class>... [--out <file>]                   draft class declarations from debug info\n"
	"  vtable <Class | __vt symbol | 0xaddress>           inspect retail virtual slots\n"
	"  match <src/path> [--diff <name | 0xaddress>] [--lines] [--all]\n"
	"                                  compile one unit and compare each of its functions with retail\n"
	"                                  (--lines: line-table rows beside retail's; --all: also functions not in it)\n"
	"  report [--units]                compile every unit under src/, count matched functions and bytes, and rebuild\n"
	"                                  build/COREC.BIN and build/SLUS_200.01 and check both hashes\n"
	"  rebuild                         the same, listing every spliced function and how each referent was resolved\n";

static int cmd_doctor(void)
{
	Blob b;
	char *p;
	int bad = 0, i;
	Str rep = {0};
	printf("checkout: %s\n", repo_root());
	printf("compiler: %s\nflags:    %s\n", config_get("compiler"), config_get("cflags"));
	p = path_join(repo_root(), "config/inputs.tsv");
	if (read_file(p, &b))
		die("cannot read %s", p);
	free(p);
	{
		char *line, *next;
		for (line = (char *)b.data; line && *line; line = next) {
			char name[128], want[80], got[65];
			char *ip;
			next = strchr(line, '\n');
			if (next)
				*next++ = 0;
			if (*line == '#' || sscanf(line, "%127[^\t]\t%79[^\t]", name, want) != 2)
				continue;
			ip = input_path(name);
			if (!file_exists(ip)) {
				printf("MISSING  %s (see inputs/README.md)\n", ip);
				bad++;
			} else if (sha256_file(ip, got) || strcmp(got, want)) {
				printf("BAD      %s: sha256 %s, expected %s\n", ip, got, want);
				bad++;
			} else
				printf("OK       %s\n", ip);
			free(ip);
		}
	}
	if (!bad) {
		Target *t = target_load();
		long long code = 0;
		for (i = 0; i < t->nfuncs; i++)
			code += unit_is_code(t->funcs[i].unit);
		printf("OK       overlay at 0x%08x-0x%08x: %d functions, %lld in C/C++ units; %d relocations; %d map entries\n",
		       t->corec_base, t->corec_end, t->nfuncs, code, t->nrels, t->nmap);
	}
	if (cromper_check(&rep)) {
		printf("FAIL     compile service: %s\n", rep.s ? rep.s : "");
		bad++;
	} else
		printf("OK       compile service: %s\n", rep.s);
	sb_free(&rep);
	printf(bad ? "doctor: %d problem(s)\n" : "doctor: all good\n", bad);
	return bad ? 1 : 0;
}

static int cmd_find(int argc, char **argv)
{
	Target *t;
	int i, n = 0;
	if (argc < 3)
		die("usage: dvc find <text>");
	t = target_load();
	for (i = 0; i < t->nfuncs; i++) {
		const Func *f = &t->funcs[i];
		if (!strstr(f->name, argv[2]) && !(f->demangled && contains_ci(f->demangled, argv[2])) &&
		    !(f->unit && contains_ci(f->unit, argv[2])))
			continue;
		if (n < 200)
			printf("%08x %6u  %-26s %s\n", f->addr, f->size, f->unit ? f->unit : "?", f->demangled ? f->demangled : f->name);
		n++;
	}
	if (n > 200)
		printf("... %d more\n", n - 200);
	printf("%d functions\n", n);
	return n ? 0 : 1;
}

static const Func *resolve_func(const Target *t, const char *arg)
{
	int first, n, i, hits = 0;
	const Func *hit = NULL;
	if (arg[0] == '0' && (arg[1] == 'x' || arg[1] == 'X')) {
		u32 a = strtoul(arg, NULL, 16);
		for (i = 0; i < t->nfuncs; i++)
			if (a >= t->funcs[i].addr && a < t->funcs[i].addr + t->funcs[i].size)
				return &t->funcs[i];
		return NULL;
	}
	n = target_lookup(t, arg, &first);
	if (n)
		return &t->funcs[t->names[first].func];
	for (i = 0; i < t->nfuncs; i++) {
		const Func *f = &t->funcs[i];
		if (strstr(f->name, arg) || (f->demangled && strstr(f->demangled, arg))) {
			if (hits < 20)
				printf("  %08x %6u  %s\n", f->addr, f->size, f->demangled ? f->demangled : f->name);
			hit = f;
			hits++;
		}
	}
	if (hits == 1)
		return hit;
	if (hits > 1)
		printf("%d functions contain '%s'; give the mangled name or the address\n", hits, arg);
	return NULL;
}

static int cmd_func(int argc, char **argv)
{
	Target *t;
	Dwarf dw;
	const Func *f;
	const u8 *code;
	u32 i;
	if (argc < 3)
		die("usage: dvc func <mangled name | demangled substring | 0xaddress>");
	t = target_load();
	f = resolve_func(t, argv[2]);
	if (!f) {
		printf("no function found for '%s'\n", argv[2]);
		return 1;
	}
	printf("%s\n", f->name);
	if (f->demangled)
		printf("%s\n", f->demangled);
	printf("address %08x, %u bytes, unit %s\n", f->addr, f->size, f->unit ? f->unit : "?");
	dwarf_init(&dw, t);
	cmd_func_dwarf(&dw, f);
	code = target_code(t, f->addr, f->size);
	for (i = 0; code && i < f->size; i += 4) {
		u32 w;
		char ins[96];
		const Rel *r = target_rel_at(t, f->addr + i);
		memcpy(&w, code + i, 4);
		mips_dis(w, f->addr + i, NO_BASE, ins, sizeof ins);
		if (r)
			printf("%08x %08x  %-36s ; %s %s\n", f->addr + i, w, ins, reloc_type_name(r->type), elf_sym_name(&t->elf, r->sym));
		else
			printf("%08x %08x  %s\n", f->addr + i, w, ins);
	}
	return 0;
}

static int cmp_str(const void *a, const void *b)
{
	return _stricmp(*(const char *const *)a, *(const char *const *)b);
}

typedef struct {
	u32 first, last;
	const char *name;
	int copies;
} Def;

static int cmp_def(const void *a, const void *b)
{
	const Def *x = a, *y = b;
	if (x->first != y->first)
		return x->first < y->first ? -1 : 1;
	return x->last < y->last ? -1 : x->last > y->last;
}

/* Functions the debug info defines in one source file (a header or a unit), with their recorded line ranges.
 * Template instances and per-unit copies that share a range are listed once. */
static int cmd_defs(int argc, char **argv)
{
	Target *t;
	Dwarf dw;
	Die d;
	u32 off = 0;
	const char *cu = "";
	Def *defs = NULL;
	int n = 0, i, j;
	if (argc < 3)
		die("usage: dvc defs <File.h | File.cpp> (a path is matched by its file name)");
	t = target_load();
	dwarf_init(&dw, t);
	while (off + 4 <= dw.n) {
		int len = dwarf_die(&dw, off, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x11)
			cu = die_name(&d);
		else if ((d.tag == 0x06 || d.tag == 0x14) && !_stricmp(path_base(cu), path_base(argv[2]))) {
			const Attr *lo = die_attr(&d, 0x0111);
			const Func *f = lo ? target_func_at(t, lo->val) : NULL;
			if (f) {
				int nr, k;
				const LineRow *r = target_line_rows(t, (int)(f - t->funcs), &nr);
				u32 a = 0xffffffffu, b = 0;
				for (k = 0; k < nr; k++) {
					if (r[k].line < a)
						a = r[k].line;
					if (r[k].line > b)
						b = r[k].line;
				}
				if (nr) {
					for (j = 0; j < n; j++)
						if (defs[j].first == a && defs[j].last == b)
							break;
					if (j < n)
						defs[j].copies++;
					else {
						defs = xrealloc(defs, sizeof *defs * (n + 1));
						defs[n].first = a;
						defs[n].last = b;
						defs[n].name = f->demangled ? f->demangled : f->name;
						defs[n].copies = 1;
						n++;
					}
				}
			}
		}
		off += (u32)len;
	}
	if (n)
		qsort(defs, n, sizeof *defs, cmp_def);
	for (i = 0; i < n; i++)
		printf("%5u-%-5u %s%s\n", defs[i].first, defs[i].last, defs[i].name, defs[i].copies > 1 ? "  (and other copies)" : "");
	printf("%d functions with recorded lines in %s\n", n, argv[2]);
	return n ? 0 : 1;
}

/* Source files the debug info names: every unit's .cpp, and each header that defines a function. */
static int cmd_files(int argc, char **argv)
{
	Target *t = target_load();
	Dwarf dw;
	Die d;
	u32 off = 0;
	const char **names = NULL;
	int n = 0, i, shown = 0;
	dwarf_init(&dw, t);
	while (off + 4 <= dw.n) {
		int len = dwarf_die(&dw, off, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x11) {
			const Attr *sib = die_attr(&d, 0x0012);
			const char *nm = die_name(&d);
			if (argc < 3 || contains_ci(nm, argv[2])) {
				names = xrealloc(names, sizeof *names * (n + 1));
				names[n++] = nm;
			}
			if (sib && sib->val > off) {
				off = sib->val;
				continue;
			}
		}
		off += (u32)len;
	}
	qsort(names, n, sizeof *names, cmp_str);
	for (i = 0; i < n; i++)
		if (!i || _stricmp(names[i], names[i - 1])) {
			printf("%s\n", names[i]);
			shown++;
		}
	printf("%d files\n", shown);
	return shown ? 0 : 1;
}

int main(int argc, char **argv)
{
	const char *c = argc > 1 ? argv[1] : "";
	setvbuf(stdout, NULL, _IOFBF, 1 << 16);
	if (!strcmp(c, "doctor")) {
		target_overlay_only();
		return cmd_doctor();
	}
	if (!strcmp(c, "data") || !strcmp(c, "refs") || !strcmp(c, "xref") || !strcmp(c, "global"))
		return cmd_evidence(argc, argv);
	if (!strcmp(c, "vtables"))
		return cmd_vtables(argc, argv);
	if (!strcmp(c, "units"))
		return cmd_units(argc, argv);
	if (!strcmp(c, "progress"))
		return cmd_progress(argc, argv);
	if (!strcmp(c, "find"))
		return cmd_find(argc, argv);
	if (!strcmp(c, "func"))
		return cmd_func(argc, argv);
	if (!strcmp(c, "type"))
		return cmd_type(argc, argv);
	if (!strcmp(c, "layout"))
		return cmd_layout(argc, argv);
	if (!strcmp(c, "unit"))
		return cmd_unit(argc, argv);
	if (!strcmp(c, "files"))
		return cmd_files(argc, argv);
	if (!strcmp(c, "defs"))
		return cmd_defs(argc, argv);
	if (!strcmp(c, "skeleton"))
		return cmd_skeleton(argc, argv);
	if (!strcmp(c, "header"))
		return cmd_header(argc, argv);
	if (!strcmp(c, "vtable"))
		return cmd_vtable(argc, argv);
	if (!strcmp(c, "match"))
		return cmd_match(argc, argv);
	if (!strcmp(c, "shh"))
		return cmd_shh(argc, argv);
	if (!strcmp(c, "rules"))
		return cmd_rules(argc, argv);
	if (!strcmp(c, "report") || !strcmp(c, "rebuild"))
		return cmd_report(argc, argv);
	fputs(usage, c[0] && strcmp(c, "help") && strcmp(c, "--help") ? stderr : stdout);
	return c[0] && strcmp(c, "help") && strcmp(c, "--help") ? 2 : 0;
}
