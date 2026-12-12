/* The target: the symbol ELF, the COREC.BIN overlay bytes and the linker map. */
#include "dvc.h"

/* doctor prints the original overlay inventory, independent of campaign scope. */
static int overlay_only;

void target_overlay_only(void)
{
	overlay_only = 1;
}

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

/* Keep the archive in the identity. ar pads names and may leave a long-name offset. */
char *map_owner(char *raw)
{
	char *member = strchr(raw, ' '), *end = raw + strlen(raw);
	Str path = {0};
	if (!member || overlay_only)
		return raw;
	*member++ = 0;
	while (end > member && (end[-1] == ' ' || end[-1] == '/'))
		*--end = 0;
	if (ends_with_ci(member, ".obj"))
		end[-4] = 0;
	else if (ends_with_ci(member, ".o"))
		end[-2] = 0;
	sb_printf(&path, "lib/%s/%s%s", raw, *member == '/' ? "offset-" : "", member + (*member == '/'));
	/* Fixed-size syscall stubs and the exception entry/restore sequences. */
	int assembly = !_stricmp(path.s, "lib/Libkernl.a/klib") || !_stricmp(path.s, "lib/Libkernl.a/tlbtrap");
	sb_puts(&path, assembly ? ".s" : ".c");
	free(raw);
	return path.s;
}

/* Split the map into bounded lines before scanning, including section anchors. */
static void parse_map_all(Target *t, char *text)
{
	char *line = text;
	int cap = 0;
	while (line && *line) {
		char *next = strchr(line, '\n'), *end = next ? next : line + strlen(line), *tab, *name;
		if (next)
			*next = 0;
		char *sect, *tail;
		unsigned addr, size;
		while (end > line && end[-1] == '\r')
			end--;
		if (line[0] == ' ' && line[1] == ' ') {
			addr = strtoul(line, &tail, 16);
			if (tail == line)
				goto advance;
			size = strtoul(tail, &sect, 16);
			if (sect == tail)
				goto advance;
			sect += strspn(sect, " \t");
			tail = sect + strcspn(sect, " \t\r");
			if (tail >= end || tail - sect > 31)
				goto advance;
			*tail++ = 0;
			name = tail + strspn(tail, " \t");
			for (tab = end; tab > name && tab[-1] != '\t'; tab--)
				;
			if (tab > name && tab[0] == '(' && end - tab >= 2 && end[-1] == ')') {
				DataEnt *e;
				if (t->ndmap == cap) {
					cap = cap ? cap * 2 : 8192;
					t->dmap = xrealloc(t->dmap, sizeof *t->dmap * cap);
				}
				e = &t->dmap[t->ndmap++];
				e->addr = addr;
				e->size = size;
				tab[-1] = end[-1] = 0;
				e->sect = sect;
				e->name = name;
				e->unit = strchr(tab + 1, ' ') ? map_owner(xstrdup(tab + 1)) : tab + 1;
			}
		}
advance:
		line = next ? next + 1 : NULL;
	}
}

static int cmp_dmap(const void *a, const void *b)
{
	const DataEnt *x = a, *y = b;
	return x->addr < y->addr ? -1 : x->addr > y->addr;
}

/* One immutable target per process. Sort each lookup index only on first use. */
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
	parse_map_all(t, (char *)mapb.data);
	/* Map entries borrow strings from mapb for the lifetime of the target. */
	t->map = xcalloc(t->ndmap, sizeof *t->map);
	for (i = 0; i < t->ndmap; i++) {
		DataEnt *e = t->dmap + i;
		if ((!overlay_only || e->addr >= t->corec_base) && !strcmp(e->sect, ".text") && e->size && strcmp(e->name, ".text"))
			t->map[t->nmap++] = (MapEnt){e->addr, e->size, e->name, e->unit};
	}
	qsort(t->map, t->nmap, sizeof *t->map, cmp_map);
	qsort(t->dmap, t->ndmap, sizeof *t->dmap, cmp_dmap);
	sort_target = t;
	t->dmap_by_unit = xmalloc(sizeof *t->dmap_by_unit * (t->ndmap + 1));
	for (i = 0; i < t->ndmap; i++)
		t->dmap_by_unit[i] = i;

	/* named symbols by name; _gp; the main segment, whose contents are in the file */
	t->symidx = xmalloc(sizeof *t->symidx * (t->elf.nsym + 1));
	for (i = 0; i < t->elf.nsym; i++) {
		if (t->elf.sym[i].name[0])
			t->symidx[t->nsymidx++] = i;
		if (!strcmp(t->elf.sym[i].name, "_gp"))
			t->gp = t->elf.sym[i].value;
	}
	t->main_sec = elf_section(&t->elf, "main");
	if (t->main_sec >= 0 && (t->elf.sec[t->main_sec].type != 1 ||
	                         (u64)t->elf.sec[t->main_sec].offset + t->elf.sec[t->main_sec].size > t->elf.b.size))
		t->main_sec = -1;

	if (t->main_sec < 0)
		die("missing main segment");

	/* Sized .text entries include assembly labels with no STT_FUNC. Prefer ELF linkage names. */
	t->funcs = xcalloc(t->ndmap, sizeof *t->funcs);
	for (i = 0; i < t->nmap; i++) {
		MapEnt *m = t->map + i;
		if (target_code(t, m->addr, m->size))
			t->funcs[t->nfuncs++] = (Func){m->addr, m->size, m->demangled, m->demangled, m->unit};
	}
	/* The map gives VIF/VU programs as pairs of zero-size labels. */
	for (i = 0; i < t->ndmap; i++) {
		DataEnt *e = t->dmap + i;
		if (overlay_only || strcmp(e->sect, ".vutext") || strncmp(e->name, "VU", 2) || !ends_with_ci(e->name, "_Begin"))
			continue;
		Str end = {0};
		sb_printf(&end, "_$%.*s_End", (int)strlen(e->name) - 6, e->name);
		for (int j = i + 1; j < t->ndmap; j++)
			if (!strcmp(t->dmap[j].name, end.s)) {
				u32 size = t->dmap[j].addr - e->addr;
				if (target_code(t, e->addr, size))
					t->funcs[t->nfuncs++] = (Func){e->addr, size, e->name, e->name, e->unit};
				break;
			}
		sb_free(&end);
	}
	qsort(t->funcs, t->nfuncs, sizeof *t->funcs, cmp_func);
	for (i = n = 0; i < t->nfuncs; i++) {
		if (n && t->funcs[n - 1].addr == t->funcs[i].addr)
			continue;
		t->funcs[n++] = t->funcs[i];
	}
	t->nfuncs = n;
	/* every FUNC symbol name, aliases included, points at its address's function */
	t->names = xcalloc(t->elf.nsym + n, sizeof *t->names);
	for (i = 0; i < t->elf.nsym; i++) {
		const Sym *y = &t->elf.sym[i];
		const Func *f;
		if ((y->info & 15) != STT_FUNC)
			continue;
		f = target_func_at(t, y->value);
		if (!f)
			continue;
		if (y->size == f->size)
			t->funcs[f - t->funcs].name = y->name;
		t->names[t->nnames].name = y->name;
		t->names[t->nnames].func = (int)(f - t->funcs);
		t->nnames++;
	}
	for (i = 0; i < n; i++)
		if (t->funcs[i].name == t->funcs[i].demangled)
			t->names[t->nnames++] = (NameRef){t->funcs[i].name, i};
	/* The map cuts demangled names off at 127 characters: decode those from the mangled symbol. The map's own
	 * demangler leaves a function template's arguments mangled and spaces function-pointer parameters, so the two
	 * spellings agree only up to the first '<' or '('; require that much. */
	for (i = 0; i < n; i++) {
		Func *g = &t->funcs[i];
		size_t len = g->demangled ? strlen(g->demangled) : 0, lead = len ? strcspn(g->demangled, "<(") : 0;
		Str full = {0};
		if (len >= 127 && g->name != g->demangled && cw_demangle(g, &full) && full.len > lead &&
		    !strncmp(full.s, g->demangled, lead))
			g->demangled = full.s;
		else
			sb_free(&full);
	}

	t->rels = elf_rels(&t->elf, sec, &t->nrels);
	n = 0;
	Rel *main_rels = overlay_only ? NULL : elf_rels(&t->elf, t->main_sec, &n);
	if (n) {
		main_rels = xrealloc(main_rels, sizeof *main_rels * (n + t->nrels));
		memcpy(main_rels + n, t->rels, sizeof *t->rels * t->nrels);
		free(t->rels);
		t->rels = main_rels;
		t->nrels += n;
	}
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
	static int sorted;
	if (!sorted) {
		qsort(t->names, t->nnames, sizeof *t->names, cmp_nameref);
		sorted = 1;
	}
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
	const Shdr *s = &t->elf.sec[t->main_sec];
	if (addr >= s->addr && (u64)addr + size <= (u64)s->addr + s->size)
		return t->elf.b.data + s->offset + (addr - s->addr);
	if (addr < t->corec_base || (u64)addr + size > t->corec_end)
		return NULL;
	return t->corec.data + (addr - t->corec_base);
}

const u8 *target_bytes(const Target *t, u32 addr, u32 size)
{
	const u8 *p = target_code(t, addr, size);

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
	static int sorted;
	if (!sorted) {
		qsort(t->dmap_by_unit, t->ndmap, sizeof *t->dmap_by_unit, cmp_dmap_unit);
		sorted = 1;
	}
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
	static int sorted;
	if (!sorted) {
		qsort(t->symidx, t->nsymidx, sizeof *t->symidx, cmp_symidx);
		sorted = 1;
	}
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
	       ends_with_ci(unit, ".cp") || ends_with_ci(unit, ".s") || ends_with_ci(unit, ".dsm");
}
