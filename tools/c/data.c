/* Linked data and references. Read the final instruction fields: ELF values alone
 * lose string pool offsets and the symbols of R_MIPS_LITERAL can have value zero. */
#include "dvc.h"
#include <errno.h>

typedef struct {
	Target *t;
	Blob data;
	u32 base;
	Sym *literals;
	const Sym **symbols;
	int count;
} Image;

static int by_address(const void *a, const void *b)
{
	const Sym *x = *(const Sym *const *)a, *y = *(const Sym *const *)b;
	if (x->value != y->value)
		return x->value < y->value ? -1 : 1;
	return x->size < y->size ? -1 : x->size > y->size;
}

static u32 instruction(const Target *t, const Rel *r)
{
	u32 w;
	memcpy(&w, target_code(t, r->offset, 4), 4);
	return w;
}

static void load_image(Image *im)
{
	Target *t = im->t = target_load();
	int i, sec = elf_section(&t->elf, "cored.bin");
	char *path = input_path("CORED.BIN");
	if (sec < 0 || read_file(path, &im->data))
		die("cannot load data overlay %s", path);
	free(path);
	im->base = t->elf.sec[sec].addr;
	im->symbols = xmalloc(sizeof *im->symbols * (t->elf.nsym + t->nrels));
	for (i = 0; i < t->elf.nsym; i++) {
		const Sym *s = t->elf.sym + i;
		if (s->value && s->size && *s->name && (s->info & 15) != STT_SECTION)
			im->symbols[im->count++] = s;
	}
	/* The linker pools literals without updating their ELF symbol values.
	 * Index the linked addresses separately, keeping the original ELF intact. */
	im->literals = xcalloc(t->elf.nsym, sizeof *im->literals);
	for (i = 0; i < t->nrels; i++) {
		const Rel *r = t->rels + i;
		Sym *s = im->literals + r->sym;
		if (r->type == 8 && !t->elf.sym[r->sym].value && !s->value) {
			*s = t->elf.sym[r->sym];
			s->value = t->gp + (int16_t)instruction(t, r);
			im->symbols[im->count++] = s;
		}
	}
	qsort(im->symbols, im->count, sizeof *im->symbols, by_address);
}

static const u8 *contents(const Image *im, u32 addr, u32 size)
{
	if (addr >= im->base)
		return (u64)(addr - im->base) + size <= im->data.size ? im->data.data + (addr - im->base) : NULL;
	if ((u64)addr + size > im->base)
		return NULL;
	return target_bytes(im->t, addr, size);
}

static const Sym *symbol_at(const Image *im, u32 addr)
{
	int lo = 0, hi = im->count;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (im->symbols[mid]->value <= addr)
			lo = mid + 1;
		else
			hi = mid;
	}
	if (lo && addr - im->symbols[lo-1]->value < im->symbols[lo-1]->size)
		return im->symbols[lo-1];
	return NULL;
}

static const DataEnt *map_at(const Target *t, u32 addr)
{
	int lo = 0, hi = t->ndmap;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (t->dmap[mid].addr <= addr)
			lo = mid + 1;
		else
			hi = mid;
	}
	while (lo) {
		const DataEnt *m = t->dmap + --lo;
		if (addr - m->addr < m->size)
			return m;
		if (m->size)
			break;
	}
	return target_map_at(t, addr);
}

static u32 number(const char *arg)
{
	char *end;
	u32 v;
	errno = 0;
	v = strtoul(arg, &end, !_strnicmp(arg, "0x", 2) ? 16 : 10);
	if (errno || *end || *arg == '-' || !v)
		die("invalid address or byte count: %s", arg);
	return v;
}

/* Prefer exact ELF and map names. Require an address to disambiguate local copies. */
static u32 resolve(const Target *t, const char *arg, int function)
{
	int i, n, first;
	u32 addr = 0;
	if (!_strnicmp(arg, "0x", 2))
		return number(arg);
	n = target_syms_named(t, arg, &first);
	for (i = 0; i < n; i++) {
		const Sym *s = &t->elf.sym[t->symidx[first+i]];
		if (!s->value || (function && !target_func_at(t, s->value)))
			continue;
		if (addr && addr != s->value)
			die("ambiguous %s (0x%08x, 0x%08x), give an address", arg, addr, s->value);
		addr = s->value;
	}
	if (!addr && n && !function) {
		for (i = 0; i < t->nrels; i++) {
			const Rel *r = t->rels + i;
			if (r->type == 8 && !strcmp(arg, elf_sym_name(&t->elf, r->sym))) {
				u32 a = t->gp + (int16_t)instruction(t, r);
				if (addr && addr != a)
					die("ambiguous literal %s, give an address", arg);
				addr = a;
			}
		}
	}
	if (addr)
		return addr;
	for (i = 0; i < t->ndmap; i++) {
		const DataEnt *m = t->dmap + i;
		if (strcmp(m->name, arg) || (function && !target_func_at(t, m->addr)))
			continue;
		if (addr && addr != m->addr)
			die("ambiguous %s (0x%08x, 0x%08x), give an address", arg, addr, m->addr);
		addr = m->addr;
	}
	if (!addr)
		for (i = 0; i < t->nfuncs; i++) {
			const Func *f = t->funcs + i;
			if (!strstr(f->name, arg) && !(f->demangled && strstr(f->demangled, arg)))
				continue;
			if (addr && addr != f->addr)
				die("ambiguous function %s, give an address", arg);
			addr = f->addr;
		}
	if (!addr)
		die("no symbol found for %s", arg);
	return addr;
}

static u32 word(const u8 *p)
{
	u32 w;
	memcpy(&w, p, 4);
	return w;
}

static void annotate(const Image *im, u32 w)
{
	const Sym *s = symbol_at(im, w);
	const DataEnt *m = map_at(im->t, w);
	u32 base;
	if (!s && !m)
		return;
	base = m ? m->addr : s->value;
	printf("  -> %s %s", (s && (s->info & 15) == STT_FUNC) || (m && !strcmp(m->sect, ".text")) ?
	       "func" : "data", m ? m->name : s->name);
	if (base != w)
		printf("+0x%x", w - base);
}

static u32 string_length(const u8 *p, u32 n)
{
	u32 i;
	for (i = 0; i < n; i++) {
		if (!p[i])
			return i;
		if ((p[i] < 32 || p[i] > 126) && p[i] != '\r' && p[i] != '\n' && p[i] != '\t')
			break;
	}
	return 0;
}

static void quoted(const u8 *p, u32 len)
{
	u32 i;
	putchar('"');
	for (i = 0; i < len; i++) {
		switch (p[i]) {
		case '\n': printf("\\n"); break;
		case '\r': printf("\\r"); break;
		case '\t': printf("\\t"); break;
		case '"': case '\\': putchar('\\'); /* fall through */
		default: putchar(p[i]);
		}
	}
	putchar('"');
}

static int string_pool(const DataEnt *m)
{
	return m && (strstr(m->name, "STRING") || strstr(m->name, "stringBase"));
}

static u32 extent(const Image *im, u32 a)
{
	const DataEnt *m = map_at(im->t, a);
	const Sym *s = symbol_at(im, a);
	if (m && m->size)
		return m->size - (a - m->addr);
	if (s)
		return s->size - (a - s->value);
	return 0;
}

static int dump(const Image *im, u32 a, u32 n)
{
	const Sym *s = symbol_at(im, a);
	const DataEnt *m = map_at(im->t, a);
	const u8 *p;
	u32 i;
	if (s && !m && *s->name == '@') {
		int j, count = 0;
		printf("pooled literal %08x %u +0x%x", s->value, s->size, a - s->value);
		for (j = 0; j < im->t->elf.nsym; j++) {
			const Sym *lit = im->literals + j;
			if (lit->value == s->value && count++ < 8)
				printf(" %s", lit->name);
		}
		if (count > 8)
			printf(" ... (%d symbols)", count);
		putchar('\n');
	} else if (s)
		printf("ELF %08x %u %s +0x%x\n", s->value, s->size, s->name, a - s->value);
	if (m)
		printf("map %08x %u %s %s (%s) +0x%x\n", m->addr, m->size, m->sect, m->name, m->unit, a - m->addr);
	if (!n)
		n = extent(im, a);
	if (!n)
		n = 64;
	p = contents(im, a, n);
	if (!p) {
		printf("%08x: no file contents for %u bytes\n", a, n);
		return 1;
	}
	for (i = 0; i < n && (!m || (strcmp(m->sect, ".vtables") && strcmp(m->sect, ".text")));) {
		u32 len = string_length(p+i, n-i);
		if ((len >= 3 && !(len == 3 && symbol_at(im, word(p+i)))) ||
		    (string_pool(m) && (len || (!i && !p[i])))) {
			printf("%08x  ", a+i);
			quoted(p+i, len);
			putchar('\n');
		}
		while (i < n && p[i])
			i++;
		if (i < n)
			i++;
	}
	for (i = 0; i < n; i += 4) {
		printf("%08x  ", a+i);
		if (n-i >= 4) {
			u32 w = word(p+i);
			printf("%08x", w);
			annotate(im, w);
		} else {
			u32 j;
			for (j = i; j < n; j++)
				printf("%02x ", p[j]);
		}
		putchar('\n');
	}
	return 0;
}

/* The low half includes the addend, even for a pooled string. Pair by
 * register as well as symbol since the scheduler interleaves lui pairs. */
static u32 referent(const Target *t, int i, const Func *f)
{
	const Rel *r = t->rels + i;
	const Sym *s = t->elf.sym + r->sym;
	u32 w = instruction(t, r), reg;
	int j;
	switch (r->type) {
	case 4:
		return ((r->offset + 4) & 0xf0000000) | ((w & 0x3ffffff) << 2);
	case 7: case 8:
		return t->gp + (int16_t)w;
	case 5:
		reg = (w >> 16) & 31;
		for (j = i+1; j < t->nrels && t->rels[j].offset < f->addr + f->size; j++) {
			const Rel *next = t->rels + j;
			u32 low;
			if (next->sym != r->sym)
				continue;
			low = instruction(t, next);
			if (next->type == 5 && ((low >> 16) & 31) == reg)
				break;
			if (next->type == 6 && ((low >> 21) & 31) == reg)
				return (w << 16) + (int16_t)low;
		}
		break;
	case 6:
		reg = (w >> 21) & 31;
		for (j = i-1; j >= 0 && t->rels[j].offset >= f->addr; j--) {
			const Rel *prev = t->rels + j;
			if (prev->type == 5 && prev->sym == r->sym) {
				u32 high = instruction(t, prev);
				if (((high >> 16) & 31) == reg)
					return (high << 16) + (int16_t)w;
			}
		}
		/* The base can be moved or indexed between the two instructions. */
		return s->value + (int16_t)(w - s->value);
	}
	return s->value;
}

static void inline_data(const Image *im, u32 a, const Rel *r)
{
	const Target *t = im->t;
	const DataEnt *m = map_at(t, a);
	const Sym *s = &t->elf.sym[r->sym];
	u32 n = r->type == 8 ? s->size : extent(im, a), len, i, op = instruction(t, r) >> 26;
	const u8 *p;
	int literal = r->type == 8 || op == 49 || op == 53;
	if ((s->info & 15) == STT_FUNC || (m && !strcmp(m->sect, ".text")))
		return;
	if (!n)
		n = s->size ? s->size : 4;
	p = contents(im, a, n);
	if (!p) {
		printf(" (no file contents)");
		return;
	}
	printf(" = ");
	len = string_length(p, n);
	if (!literal && ((len >= 3 && !(len == 3 && symbol_at(im, word(p)))) ||
	                 (string_pool(m) && (len || !*p)))) {
		quoted(p, len);
		return;
	}
	if (n == 4 || n == 8) {
		if (n == 4) {
			float f;
			memcpy(&f, p, 4);
			printf("%08x (f32 %.9g)", word(p), f);
		} else {
			double d;
			memcpy(&d, p, 8);
			printf("%08x %08x (f64 %.17g)", word(p), word(p+4), d);
		}
		return;
	}
	for (i = 0; i+4 <= n && i < 32; i += 4)
		printf("%s%08x", i ? " " : "", word(p+i));
	if (n > 32)
		printf(" ... (%u bytes)", n);
	else
		for (; i < n; i++)
			printf(" %02x", p[i]);
}

static int references(const Image *im, u32 addr, int reverse)
{
	const Target *t = im->t;
	const Func *f = reverse ? NULL : target_func_containing(t, addr), *last = NULL;
	const DataEnt *m = map_at(t, addr);
	const Sym *sym = symbol_at(im, addr);
	u32 size = m && m->addr == addr ? m->size : sym && sym->value == addr ? sym->size : 0;
	int i, count = 0;
	if (!reverse) {
		if (!f)
			die("no overlay function at %08x", addr);
		printf("%08x %s (%s)\n", f->addr, f->name, f->unit);
	} else
		printf("references to %08x\n", addr);
	for (i = 0; i < t->nrels; i++) {
		const Rel *r = &t->rels[i];
		const Sym *s = t->elf.sym + r->sym;
		u32 a;
		if (reverse) {
			f = target_func_containing(t, r->offset);
			if (!f || f == last)
				continue;
		} else if (r->offset < f->addr || r->offset - f->addr >= f->size)
			continue;
		a = referent(t, i, f);
		if (reverse) {
			if (a != addr && s->value != addr && a - addr >= size)
				continue;
			printf("%08x %-28s %s +0x%x %s\n", f->addr, f->unit ? f->unit : "?", f->name,
			       r->offset - f->addr, reloc_type_name(r->type));
			last = f;
		} else {
			printf("%08x %-8s %08x %s", r->offset, reloc_type_name(r->type), a, elf_sym_name(&t->elf, r->sym));
			if (s->value && a != s->value)
				printf("%s0x%x", a > s->value ? "+" : "-", a > s->value ? a-s->value : s->value-a);
			inline_data(im, a, r);
			putchar('\n');
		}
		count++;
	}
	printf("%d %s\n", count, reverse ? "functions" : "relocations");
	return 0;
}

/* DWARF 1 AT_subscr_data: constant lower/upper bounds followed by
 * FMT_ET and an embedded type attribute. Leave other forms to dwarf.c. */
static void global_type(const Dwarf *dw, const Die *d, Str *type)
{
	const Attr *ref = die_attr(d, 0x0072), *sub;
	Die array, elem = {0};
	Attr *a = elem.attr;
	const u8 *p;
	u32 i = 0, n;
	if (!ref || dwarf_die(dw, ref->val, &array) <= 0 || array.tag != 1 ||
	    !(sub = die_attr(&array, 0x00a3)) || !sub->blk)
		goto fallback;
	p = sub->blk;
	n = sub->blen;
	while (i+11 <= n && p[i] == 0)
		i += 11;
	if (!i || i+5 > n || p[i] != 8)
		goto fallback;
	memcpy(&a->at, p+i+1, 2);
	a->form = a->at & 15;
	if (a->at == 0x0055)
		memcpy(&a->val, p+i+3, 2);
	else if (a->at == 0x0072 && i+7 <= n)
		a->val = word(p+i+3);
	else if (a->at == 0x0063 || a->at == 0x0083) {
		memcpy(&a->blen, p+i+3, 2);
		if (i+5+a->blen > n)
			goto fallback;
		a->blk = p+i+5;
	} else
		goto fallback;
	elem.nattr = 1;
	dwarf_type_name(dw, &elem, type, 0);
	for (i = 0; p[i] == 0; i += 11)
		sb_printf(type, "[%u]", word(p+i+7) - word(p+i+3) + 1);
	return;
fallback:
	dwarf_type_name(dw, d, type, 0);
}

static int globals(const Image *im, const char *arg)
{
	Dwarf dw;
	Die d;
	u32 off = 0;
	const char *file = "?";
	int found = 0;
	dwarf_init(&dw, im->t);
	while (off < dw.n) {
		const Attr *loc, *link;
		const DataEnt *m;
		u32 a, n;
		Str type = {0};
		int len = dwarf_die(&dw, off, &d);
		if (len <= 0)
			break;
		off += len;
		if (d.tag == 0x11)
			file = die_name(&d);
		if (d.tag != 7 && d.tag != 12)
			continue;
		loc = die_attr(&d, 0x0023);
		if (!loc || !loc->blk || loc->blen != 5 || loc->blk[0] != 3)
			continue;
		a = word(loc->blk+1);
		if (!a)
			continue;
		link = die_attr(&d, 0x2008);
		m = map_at(im->t, a);
		if (strcmp(arg, die_name(&d)) && (!link || strcmp(arg, link->str))) {
			const Sym *s = symbol_at(im, a);
			/* Linker boundary labels can share a variable's address. */
			if (!*die_name(&d) || !s || !strstr(s->name, die_name(&d)) ||
			    (strcmp(arg, s->name) && (!m || strcmp(arg, m->name))))
				continue;
		}
		global_type(&dw, &d, &type);
		n = extent(im, a);
		printf("%s %s @%08x (%u byte%s)\n  %s %s, unit %s\n", type.s, die_name(&d),
		       a, n, n == 1 ? "" : "s", m && _stricmp(path_base(file), m->unit) ?
		       "recorded in" : "defined in", file, m ? m->unit : path_base(file));
		if (n && contents(im, a, n))
			dump(im, a, n);
		else
			printf("  %s (no file contents)\n", m ? m->sect : "unknown section");
		sb_free(&type);
		found++;
	}
	if (!found)
		printf("no located DWARF global or static for %s\n", arg);
	return !found;
}

int cmd_evidence(int argc, char **argv)
{
	Image im = {0};
	int data = !strcmp(argv[1], "data"), refs = !strcmp(argv[1], "refs");
	u32 a;
	if (argc != 3 && !(data && argc == 4))
		die("usage: dvc %s %s", argv[1], data ? "<symbol | 0xaddress> [bytes]" :
		    refs ? "<function>" : !strcmp(argv[1], "xref") ? "<function | global | 0xaddress>" : "<name>");
	load_image(&im);
	if (!strcmp(argv[1], "global"))
		return globals(&im, argv[2]);
	a = resolve(im.t, argv[2], refs);
	if (data)
		return dump(&im, a, argc == 4 ? number(argv[3]) : 0);
	return references(&im, a, !refs);
}
