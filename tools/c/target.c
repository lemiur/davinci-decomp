/* The target: the symbol ELF, the COREC.BIN overlay bytes and the linker map. */
#include "dvc.h"

static int cmp_func(const void *a, const void *b)
{
	const Func *x = a, *y = b;
	if (x->addr != y->addr)
		return x->addr < y->addr ? -1 : 1;
	return 0;
}

static int cmp_nameref(const void *a, const void *b)
{
	const NameRef *x = a, *y = b;
	int c = strcmp(x->name, y->name);
	return c ? c : x->func - y->func;
}

static int cmp_map(const void *a, const void *b)
{
	const MapEnt *x = a, *y = b;
	return x->addr < y->addr ? -1 : x->addr > y->addr;
}

/* "  001D4B80 00000060 .text   IStaticPC::~IStaticPC()\t(IStaticPC.cpp)" lines of the "# .corec" section. */
static void parse_map(Target *t, char *text)
{
	char *p = strstr(text, "\n# .corec");
	int cap = 0;
	if (!p) {
		warn("XMAP.TXT has no '# .corec' section");
		return;
	}
	p = strchr(p + 1, '\n'); /* each pass: p is the end of the previous line */
	while (p) {
		char *line = p + 1, *next = strchr(line, '\n'), *end;
		char section[32];
		unsigned addr, size;
		int used = 0;
		if (next)
			*next = 0;
		end = line + strlen(line);
		while (end > line && end[-1] == '\r')
			*--end = 0;
		if (line[0] == '#' && line[1] == ' ' && line[2] == '.')
			break;
		if (line[0] == ' ' && sscanf(line, " %x %x %31s %n", &addr, &size, section, &used) == 3 && used &&
		    !strcmp(section, ".text")) {
			char *name = line + used, *tab = strrchr(name, '\t'), *unit = NULL;
			if (tab) {
				*tab = 0;
				unit = tab + 1;
				if (*unit == '(')
					unit++;
				end = unit + strlen(unit);
				if (end > unit && end[-1] == ')')
					end[-1] = 0;
			}
			if (t->nmap == cap) {
				cap = cap ? cap * 2 : 4096;
				t->map = xrealloc(t->map, sizeof *t->map * cap);
			}
			t->map[t->nmap].addr = addr;
			t->map[t->nmap].size = size;
			t->map[t->nmap].demangled = name;
			t->map[t->nmap].unit = unit;
			t->nmap++;
		}
		p = next;
	}
	qsort(t->map, t->nmap, sizeof *t->map, cmp_map);
}

/* Every "  ADDR SIZE .sect  name\t(unit)" line of the map, in every section. Copies; leaves text alone. */
static void parse_map_all(Target *t, const char *text)
{
	const char *line = text;
	int cap = 0;
	while (line && *line) {
		const char *next = strchr(line, '\n'), *end = next ? next : line + strlen(line), *tab, *name;
		char sect[32];
		unsigned addr, size;
		int used = 0;
		while (end > line && end[-1] == '\r')
			end--;
		if (line[0] == ' ' && line[1] == ' ' && sscanf(line, " %x %x %31s %n", &addr, &size, sect, &used) == 3 && used &&
		    line + used < end) {
			name = line + used;
			for (tab = end; tab > name && tab[-1] != '\t'; tab--)
				;
			if (tab > name && tab[0] == '(' && end > tab && end[-1] == ')') {
				DataEnt *e;
				if (t->ndmap == cap) {
					cap = cap ? cap * 2 : 8192;
					t->dmap = xrealloc(t->dmap, sizeof *t->dmap * cap);
				}
				e = &t->dmap[t->ndmap++];
				e->addr = addr;
				e->size = size;
				e->sect = xstrdup(sect);
				e->name = xstrndup(name, (size_t)(tab - 1 - name));
				e->unit = xstrndup(tab + 1, (size_t)(end - 1 - (tab + 1)));
			}
		}
		line = next ? next + 1 : NULL;
	}
}

static int cmp_dmap(const void *a, const void *b)
{
	const DataEnt *x = a, *y = b;
	return x->addr < y->addr ? -1 : x->addr > y->addr;
}

static const Target *sort_target;

static int cmp_dmap_unit(const void *a, const void *b)
{
	const DataEnt *x = &sort_target->dmap[*(const int *)a], *y = &sort_target->dmap[*(const int *)b];
	int c = _stricmp(x->unit, y->unit);
	if (c)
		return c;
	if (x->addr != y->addr)
		return x->addr < y->addr ? -1 : 1;
	return *(const int *)a - *(const int *)b;
}

static int cmp_symidx(const void *a, const void *b)
{
	int x = *(const int *)a, y = *(const int *)b;
	int c = strcmp(sort_target->elf.sym[x].name, sort_target->elf.sym[y].name);
	return c ? c : x - y;
}

static const MapEnt *map_at(const Target *t, u32 addr)
{
	int lo = 0, hi = t->nmap - 1;
	while (lo <= hi) {
		int mid = (lo + hi) / 2;
		if (t->map[mid].addr == addr)
			return &t->map[mid];
		if (t->map[mid].addr < addr)
			lo = mid + 1;
		else
			hi = mid - 1;
	}
	return NULL;
}

Target *target_load(void)
{
	static Target *cached;
	Target *t;
	Blob elfb, mapb;
	char *p;
	int sec, dsec, i, n;
	if (cached)
		return cached;
	t = xcalloc(1, sizeof *t);
	p = input_path("SLUS_200.01");
	if (read_file(p, &elfb))
		die("cannot read %s (see inputs/README.md)", p);
	free(p);
	if (elf_parse(&t->elf, elfb, "SLUS_200.01"))
		die("SLUS_200.01 is not the symbol ELF");
	p = input_path("COREC.BIN");
	if (read_file(p, &t->corec))
		die("cannot read %s (see inputs/README.md)", p);
	free(p);
	sec = elf_section(&t->elf, "corec.bin");
	if (sec < 0)
		die("SLUS_200.01 has no corec.bin section");
	t->corec_base = t->elf.sec[sec].addr;
	t->corec_end = t->corec_base + (u32)t->corec.size;

	/* the data overlay: the units' .data, .rodata, .init and .ctor (file offset = address - its base) */
	p = input_path("CORED.BIN");
	if (read_file(p, &t->cored))
		die("cannot read %s (see inputs/README.md)", p);
	free(p);
	dsec = elf_section(&t->elf, "cored.bin");
	if (dsec < 0)
		die("SLUS_200.01 has no cored.bin section");
	t->cored_base = t->elf.sec[dsec].addr;

	p = input_path("XMAP.TXT");
	if (read_file(p, &mapb))
		die("cannot read %s (see inputs/README.md)", p);
	free(p);
	parse_map_all(t, (const char *)mapb.data);
	parse_map(t, (char *)mapb.data);
	qsort(t->dmap, t->ndmap, sizeof *t->dmap, cmp_dmap);
	sort_target = t;
	t->dmap_by_unit = xmalloc(sizeof *t->dmap_by_unit * (t->ndmap + 1));
	for (i = 0; i < t->ndmap; i++)
		t->dmap_by_unit[i] = i;
	qsort(t->dmap_by_unit, t->ndmap, sizeof *t->dmap_by_unit, cmp_dmap_unit);

	/* named symbols by name; _gp; the main segment, whose contents are in the file */
	t->symidx = xmalloc(sizeof *t->symidx * (t->elf.nsym + 1));
	for (i = 0; i < t->elf.nsym; i++) {
		if (t->elf.sym[i].name[0])
			t->symidx[t->nsymidx++] = i;
		if (!strcmp(t->elf.sym[i].name, "_gp"))
			t->gp = t->elf.sym[i].value;
	}
	qsort(t->symidx, t->nsymidx, sizeof *t->symidx, cmp_symidx);
	t->main_sec = elf_section(&t->elf, "main");
	if (t->main_sec >= 0 && (t->elf.sec[t->main_sec].type != 1 ||
	                         (u64)t->elf.sec[t->main_sec].offset + t->elf.sec[t->main_sec].size > t->elf.b.size))
		t->main_sec = -1;

	/* functions: FUNC symbols with a size inside the overlay, one per address */
	t->funcs = xcalloc(t->elf.nsym, sizeof *t->funcs);
	for (i = 0; i < t->elf.nsym; i++) {
		const Sym *y = &t->elf.sym[i];
		if ((y->info & 15) != STT_FUNC || !y->size || y->value < t->corec_base || y->value >= t->corec_end)
			continue;
		t->funcs[t->nfuncs].addr = y->value;
		t->funcs[t->nfuncs].size = y->size;
		t->funcs[t->nfuncs].name = y->name;
		t->nfuncs++;
	}
	qsort(t->funcs, t->nfuncs, sizeof *t->funcs, cmp_func);
	for (i = n = 0; i < t->nfuncs; i++) {
		if (n && t->funcs[n - 1].addr == t->funcs[i].addr)
			continue;
		t->funcs[n++] = t->funcs[i];
	}
	t->nfuncs = n;
	for (i = 0; i < t->nfuncs; i++) {
		const MapEnt *m = map_at(t, t->funcs[i].addr);
		if (m) {
			t->funcs[i].demangled = m->demangled;
			t->funcs[i].unit = m->unit;
		}
	}

	/* every FUNC symbol name, aliases included, points at its address's function */
	t->names = xcalloc(t->elf.nsym, sizeof *t->names);
	for (i = 0; i < t->elf.nsym; i++) {
		const Sym *y = &t->elf.sym[i];
		const Func *f;
		if ((y->info & 15) != STT_FUNC || y->value < t->corec_base || y->value >= t->corec_end)
			continue;
		f = target_func_at(t, y->value);
		if (!f)
			continue;
		t->names[t->nnames].name = y->name;
		t->names[t->nnames].func = (int)(f - t->funcs);
		t->nnames++;
	}
	qsort(t->names, t->nnames, sizeof *t->names, cmp_nameref);

	t->rels = elf_rels(&t->elf, sec, &t->nrels);
	cached = t;
	return t;
}

const Func *target_func_at(const Target *t, u32 addr)
{
	int lo = 0, hi = t->nfuncs - 1;
	while (lo <= hi) {
		int mid = (lo + hi) / 2;
		if (t->funcs[mid].addr == addr)
			return &t->funcs[mid];
		if (t->funcs[mid].addr < addr)
			lo = mid + 1;
		else
			hi = mid - 1;
	}
	return NULL;
}

const Func *target_func_containing(const Target *t, u32 a)
{
	int lo = 0, hi = t->nfuncs - 1, best = -1;
	while (lo <= hi) {
		int mid = (lo + hi) / 2;
		if (t->funcs[mid].addr <= a) {
			best = mid;
			lo = mid + 1;
		} else
			hi = mid - 1;
	}
	if (best < 0 || a >= t->funcs[best].addr + t->funcs[best].size)
		return NULL;
	return &t->funcs[best];
}

int target_lookup(const Target *t, const char *name, int *first)
{
	int lo = 0, hi = t->nnames, n = 0;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (strcmp(t->names[mid].name, name) < 0)
			lo = mid + 1;
		else
			hi = mid;
	}
	*first = lo;
	while (lo + n < t->nnames && !strcmp(t->names[lo + n].name, name))
		n++;
	return n;
}

const Rel *target_rel_at(const Target *t, u32 addr)
{
	int lo = 0, hi = t->nrels - 1;
	while (lo <= hi) {
		int mid = (lo + hi) / 2;
		if (t->rels[mid].offset == addr)
			return &t->rels[mid];
		if (t->rels[mid].offset < addr)
			lo = mid + 1;
		else
			hi = mid - 1;
	}
	return NULL;
}

const u8 *target_code(const Target *t, u32 addr, u32 size)
{
	if (addr < t->corec_base || addr + size > t->corec_end)
		return NULL;
	return t->corec.data + (addr - t->corec_base);
}

const u8 *target_bytes(const Target *t, u32 addr, u32 size)
{
	const u8 *p = target_code(t, addr, size);
	if (!p && t->main_sec >= 0) {
		const Shdr *s = &t->elf.sec[t->main_sec];
		if (addr >= s->addr && (u64)addr + size <= (u64)s->addr + s->size)
			p = t->elf.b.data + s->offset + (addr - s->addr);
	}
	if (!p && addr >= t->cored_base && (u64)(addr - t->cored_base) + size <= t->cored.size)
		p = t->cored.data + (addr - t->cored_base);
	return p;
}

const DataEnt *target_map_at(const Target *t, u32 addr)
{
	int lo = 0, hi = t->ndmap;
	const DataEnt *any = NULL;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (t->dmap[mid].addr < addr)
			lo = mid + 1;
		else
			hi = mid;
	}
	for (; lo < t->ndmap && t->dmap[lo].addr == addr; lo++) {
		if (t->dmap[lo].size)
			return &t->dmap[lo];
		if (!any)
			any = &t->dmap[lo];
	}
	return any;
}

int target_unit_entries(const Target *t, const char *unit, int *first)
{
	int lo = 0, hi = t->ndmap, n = 0;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (_stricmp(t->dmap[t->dmap_by_unit[mid]].unit, unit) < 0)
			lo = mid + 1;
		else
			hi = mid;
	}
	*first = lo;
	while (lo + n < t->ndmap && !_stricmp(t->dmap[t->dmap_by_unit[lo + n]].unit, unit))
		n++;
	return n;
}

int target_syms_named(const Target *t, const char *name, int *first)
{
	int lo = 0, hi = t->nsymidx, n = 0;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (strcmp(t->elf.sym[t->symidx[mid]].name, name) < 0)
			lo = mid + 1;
		else
			hi = mid;
	}
	*first = lo;
	while (lo + n < t->nsymidx && !strcmp(t->elf.sym[t->symidx[lo + n]].name, name))
		n++;
	return n;
}

int unit_is_code(const char *unit)
{
	return !unit || ends_with_ci(unit, ".cpp") || ends_with_ci(unit, ".c") || ends_with_ci(unit, ".cc") ||
	       ends_with_ci(unit, ".cp");
}
