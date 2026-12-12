/* Relocating a compiled function against retail's addresses, for rebuilding COREC.BIN.
 *
 * A referent is resolved, in order:
 *  1. by its name in retail's symbol table, preferring the copy whose map entry names the same unit;
 *  2. for names with compiler counters (@123 constants, file statics like name$123): among the unit's map
 *     entries with the same name once the counters are removed, the same section and size, and the same
 *     contents where both sides have them. Equal candidates are taken in address order.
 * Data the object defines is compared with retail's where both have contents, the sizes are equal and the
 * object has no relocations inside it: such data lives in the main segment, so the overlay's hash can't see
 * it. A difference is reported as -2. Section-relative references are not resolved yet. */
#include "dvc.h"

static u32 rd32(const u8 *p)
{
	return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24;
}

static void wr32(u8 *p, u32 w)
{
	p[0] = (u8)w;
	p[1] = (u8)(w >> 8);
	p[2] = (u8)(w >> 16);
	p[3] = (u8)(w >> 24);
}

/* A name with the compiler's counters replaced: "@123" -> "@#", "x$123" -> "x$#". */
static void norm_counters(const char *s, char *out, size_t n)
{
	size_t k = 0;
	while (*s && k + 2 < n) {
		if ((*s == '$' || *s == '@') && s[1] >= '0' && s[1] <= '9') {
			out[k++] = *s++;
			while (*s >= '0' && *s <= '9')
				s++;
			out[k++] = '#';
			continue;
		}
		out[k++] = *s++;
	}
	out[k] = 0;
}

static int has_counter(const char *s)
{
	for (; *s; s++)
		if ((*s == '$' || *s == '@') && s[1] >= '0' && s[1] <= '9')
			return 1;
	return 0;
}

static void hex_bytes(Str *b, const u8 *p, u32 n)
{
	u32 i;
	for (i = 0; i < n && i < 16; i++)
		sb_printf(b, "%02x", p[i]);
	if (n > 16)
		sb_puts(b, "...");
}

/* The object's contents of a data symbol it defines, or NULL (code, no contents, or out of range). */
static const u8 *obj_data(const Elf *oe, const Sym *y)
{
	const Shdr *os = y->shndx && y->shndx < oe->nsec ? &oe->sec[y->shndx] : NULL;
	if (!os || os->type == 8 || (os->flags & 4) || !y->size || (u64)os->offset + y->value + y->size > oe->b.size)
		return NULL;
	return oe->b.data + os->offset + y->value;
}

/* 0 when the object's data equals retail's at addr, or can't be compared; -2 with how set when it differs. */
static int same_data(const Target *t, const Elf *oe, const Sym *y, u32 addr, u32 retail_size, Str *how)
{
	const u8 *ours = obj_data(oe, y), *theirs;
	int nr, i, reloc = 0;
	Rel *rs;
	if (!ours || retail_size != y->size || !(theirs = target_bytes(t, addr, y->size)))
		return 0;
	rs = elf_rels(oe, y->shndx, &nr);
	for (i = 0; i < nr; i++)
		reloc |= rs[i].offset >= y->value && rs[i].offset < y->value + y->size;
	free(rs);
	if (reloc || !memcmp(ours, theirs, y->size))
		return 0;
	sb_printf(how, "%s holds ", y->name);
	hex_bytes(how, ours, y->size);
	sb_printf(how, ", retail's at 0x%08x holds ", addr);
	hex_bytes(how, theirs, y->size);
	return -2;
}

static int in_unit(const Target *t, u32 addr, const char *unit)
{
	const DataEnt *e = target_map_at(t, addr);
	return e && !_stricmp(e->unit, unit);
}

/* 1: by name in the symbol table. */
static int by_name(const Target *t, const Elf *oe, const Sym *ys, const char *unit, u32 *addr, Str *how)
{
	const char *name = ys->name;
	int first, n = target_syms_named(t, name, &first), i, pick = -1, picks = 0, nonlocal = -1, nonlocals = 0;
	for (i = 0; i < n; i++) {
		const Sym *y = &t->elf.sym[t->symidx[first + i]];
		if (!y->shndx)
			continue;
		if (in_unit(t, y->value, unit)) {
			if (pick < 0 || t->elf.sym[t->symidx[first + pick]].value != y->value)
				picks++;
			pick = i;
		}
		if (y->info >> 4) {
			if (nonlocal < 0 || t->elf.sym[t->symidx[first + nonlocal]].value != y->value)
				nonlocals++;
			nonlocal = i;
		}
	}
	if (picks == 1 || (!picks && nonlocals == 1)) {
		const Sym *r = &t->elf.sym[t->symidx[first + (picks == 1 ? pick : nonlocal)]];
		*addr = r->value;
		if (same_data(t, oe, ys, r->value, r->size, how))
			return -2;
		sb_puts(how, picks == 1 ? "by name, this unit's copy" : "by name");
		return 0;
	}
	if (picks > 1 || nonlocals > 1)
		sb_printf(how, "%d symbols named %s", picks > 1 ? picks : nonlocals, name);
	return -1;
}

/* 2: a counter name, among the unit's map entries. */
static int by_counter(const Target *t, const Elf *oe, u32 symi, const char *unit, u32 *addr, Str *how)
{
	const Sym *y = &oe->sym[symi];
	const Shdr *os = y->shndx && y->shndx < oe->nsec ? &oe->sec[y->shndx] : NULL;
	const u8 *ours = os && os->type != 8 && y->size && (u64)os->offset + y->value + y->size <= oe->b.size
	                     ? oe->b.data + os->offset + y->value
	                     : NULL;
	char want[512], got[512];
	int first, n = target_unit_entries(t, unit, &first), i, rank = 0, seen = 0;
	const DataEnt *other = NULL; /* same name, section and size, different contents */
	norm_counters(y->name, want, sizeof want);
	/* our rank among the object's equal symbols */
	for (i = 0; i < oe->nsym; i++) {
		const Sym *z = &oe->sym[i];
		if ((u32)i == symi || z->shndx != y->shndx || z->size != y->size || z->value >= y->value)
			continue;
		norm_counters(z->name, got, sizeof got);
		if (strcmp(got, want))
			continue;
		if (ours && memcmp(oe->b.data + os->offset + z->value, ours, y->size))
			continue;
		rank++;
	}
	for (i = 0; i < n; i++) {
		const DataEnt *e = &t->dmap[t->dmap_by_unit[first + i]];
		const u8 *theirs;
		if (os && strcmp(e->sect, os->nm))
			continue;
		if (y->size && e->size != y->size)
			continue;
		norm_counters(e->name, got, sizeof got);
		if (strcmp(got, want))
			continue;
		theirs = target_bytes(t, e->addr, e->size);
		if (ours && theirs && memcmp(ours, theirs, y->size)) {
			if (!other)
				other = e;
			continue;
		}
		if (seen++ == rank) {
			*addr = e->addr;
			if (rank)
				sb_printf(how, "%s %s, number %d of the equal ones by address", e->sect, e->name, rank + 1);
			else
				sb_printf(how, "%s %s", e->sect, e->name);
			return 0;
		}
	}
	if (!seen && other) {
		sb_printf(how, "%s holds ", y->name);
		hex_bytes(how, ours, y->size);
		sb_printf(how, "; the unit's %s %s holds ", other->sect, other->name);
		hex_bytes(how, target_bytes(t, other->addr, other->size), other->size);
		return -2;
	}
	sb_printf(how, "%d candidate%s in %s for %s (our rank %d)", seen, seen == 1 ? "" : "s", unit, y->name, rank);
	return -1;
}

static int resolve(const Target *t, const Elf *oe, u32 symi, const char *unit, u32 *addr, Str *how)
{
	const Sym *y;
	if (symi >= (u32)oe->nsym) {
		sb_puts(how, "bad symbol index");
		return -1;
	}
	y = &oe->sym[symi];
	if ((y->info & 15) == STT_SECTION || !y->name[0]) {
		sb_printf(how, "section-relative reference to %s", elf_sym_name(oe, symi));
		return -1;
	}
	if (!has_counter(y->name))
		return by_name(t, oe, y, unit, addr, how);
	return by_counter(t, oe, symi, unit, addr, how);
}

int relocate_function(const Target *t, const Elf *oe, int sec, const Rel *rels, int nrels, u32 value, u32 size,
                      const char *unit, u8 *out, Str *why, Str *trace)
{
	const Rel *r;
	const u8 *code;
	if (sec <= 0 || sec >= oe->nsec || (u64)oe->sec[sec].offset + value + size > oe->b.size) {
		sb_puts(why, "function outside its section");
		return -1;
	}
	code = oe->b.data + oe->sec[sec].offset + value;
	memcpy(out, code, size);
	for (r = rels; r < rels + nrels; r++) {
		u32 off, w, a, s = 0, v;
		Str how = {0};
		if (r->offset < value || r->offset >= value + size)
			continue;
		off = r->offset - value;
		w = rd32(code + off);
		int rc = resolve(t, oe, r->sym, unit, &s, &how);
		if (rc) {
			sb_printf(why, "+0x%x %s %s: %s", off, reloc_type_name(r->type), elf_sym_name(oe, r->sym),
			          how.s ? how.s : "not in the symbol table or the map");
			sb_free(&how);
			return rc;
		}
		switch (r->type) {
		case 2: /* R_32 */
			v = w + s;
			w = v;
			break;
		case 4: /* R_26 */
			a = (w & 0x3ffffffu) << 2;
			v = s + a;
			w = (w & 0xfc000000u) | ((v >> 2) & 0x3ffffffu);
			break;
		case 5: { /* HI16, with the addend's low half from its LO16: the next LO16 against the same symbol whose
		             instruction uses the lui's register as its base. The scheduler interleaves two address loads
		             of one symbol (s_state + 0x7ffc, s_state + 0x8010), so the first following LO16 may belong to
		             the other lui and carry differently. Without a register match, the first LO16 is used. */
			const Rel *q;
			int lo = 0, found = 0;
			u32 rt = (w >> 16) & 31;
			for (q = r + 1; q < rels + nrels; q++)
				if (q->type == 6 && q->sym == r->sym && q->offset >= value && q->offset < value + size) {
					u32 iw = rd32(code + (q->offset - value));
					if (!found)
						lo = (int16_t)(iw & 0xffff);
					if (((iw >> 21) & 31) == rt) {
						lo = (int16_t)(iw & 0xffff);
						break;
					}
					found = 1;
				}
			v = s + ((w & 0xffff) << 16) + (u32)lo;
			w = (w & 0xffff0000u) | (((v + 0x8000) >> 16) & 0xffff);
			break;
		}
		case 6: /* LO16 */
			v = s + (u32)(int16_t)(w & 0xffff);
			w = (w & 0xffff0000u) | (v & 0xffff);
			break;
		case 7: /* GPREL16 */
		case 8: { /* LITERAL */
			long long d = (long long)s + (int16_t)(w & 0xffff) - (long long)t->gp;
			if (!t->gp || d < -32768 || d > 32767) {
				sb_printf(why, "+0x%x %s %s: 0x%08x is out of reach of _gp", off, reloc_type_name(r->type),
				          elf_sym_name(oe, r->sym), s);
				sb_free(&how);
				return -1;
			}
			v = (u32)d;
			w = (w & 0xffff0000u) | (v & 0xffff);
			break;
		}
		default:
			sb_printf(why, "+0x%x: relocation type %u is not handled", off, r->type);
			sb_free(&how);
			return -1;
		}
		wr32(out + off, w);
		if (trace)
			sb_printf(trace, "    +0x%04x %-8s %s -> %08x (%s)\n", off, reloc_type_name(r->type), elf_sym_name(oe, r->sym), s,
			          how.s ? how.s : "");
		sb_free(&how);
	}
	return 0;
}
