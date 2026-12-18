/* Relocating a compiled function against retail's addresses, for rebuilding either image.
 *
 * A referent is resolved, in order:
 *  1. by its name in retail's symbol table, preferring the copy whose map entry names the same unit;
 *  2. for names with compiler counters (@123 constants, file statics like name$123): among the unit's map
 *     entries with the same name once the counters are removed, the same section and size, and the same
 *     contents where both sides have them. Equal candidates are taken in address order.
 * Data the object defines is compared with retail's where both have contents, the sizes are equal and the
 * object has no relocations inside it: such data lives in the main segment or CORED, so the overlay's hash can't see
 * it. A difference is reported as -2. A reference into a unit's string pool (@stringBase0) is resolved by the
 * string's contents (pooled_string). Archive section bases come from the owning member. */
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

/* The compiler's counter ends a name: "@123", "x$123", "@STRING@<function>@123". Digits after an '@' inside a
   name are not one: a thunk's "@12@__dt__..." or an anonymous namespace's "@unnamed@File_cpp@19TName". */
static const char *counter_at(const char *s)
{
	const char *e = s + strlen(s), *d = e;
	while (d > s && d[-1] >= '0' && d[-1] <= '9')
		d--;
	return d < e && d > s && (d[-1] == '$' || d[-1] == '@') ? d : NULL;
}

/* A name with the compiler's counter replaced: "@123" -> "@#", "x$123" -> "x$#". */
static void norm_counters(const char *s, char *out, size_t n)
{
	const char *d = counter_at(s);
	size_t k = d ? (size_t)(d - s) : strlen(s);
	if (k + 2 > n)
		k = n - 2;
	memcpy(out, s, k);
	if (d)
		out[k++] = '#';
	out[k] = 0;
}

static int has_counter(const char *s)
{
	return counter_at(s) != NULL;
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
		/* a unit's string pool is checked per string, by pooled_string_retail and pooled_string: its order
		   matches retail's only once the whole unit is written */
		if (strcmp(name, "@stringBase0") && same_data(t, oe, ys, r->value, r->size, how))
			return -2;
		sb_puts(how, picks == 1 ? "by name, this unit's copy" : "by name");
		return 0;
	}
	if (picks > 1 || nonlocals > 1)
		sb_printf(how, "%d symbols named %s", picks > 1 ? picks : nonlocals, name);
	return -1;
}

/* 2: a counter name, among the unit's map entries. */
static int resolve(const Target *t, const Elf *oe, u32 symi, const char *unit, u32 *addr, Str *how);
static int pooled_string(const Target *t, const Elf *oe, u32 symi, u32 addend, u32 *s, Str *how);

/* whether the object has relocations inside a data symbol */
static int has_relocs(const Elf *oe, const Sym *y)
{
	int nr, i, any = 0;
	Rel *rs = elf_rels(oe, y->shndx, &nr);
	for (i = 0; i < nr && !any; i++)
		any = rs[i].offset >= y->value && rs[i].offset < y->value + y->size;
	free(rs);
	return any;
}

/* Data with relocations inside it (a table of string pointers) holds offsets until it is relocated, so its raw
   bytes can't be compared with retail's. Relocate a copy against retail's addresses and compare that: 1 equal,
   0 different, -1 when a pointer in it can't be resolved or isn't an R_32. */
static int relocated_equal(const Target *t, const Elf *oe, const Sym *y, const char *unit, const u8 *ours,
                           const u8 *theirs)
{
	static int depth;
	int nr, i, rc = 1;
	Rel *rs;
	u8 *buf;
	if (depth > 4)
		return -1;
	rs = elf_rels(oe, y->shndx, &nr);
	buf = xmalloc(y->size);
	memcpy(buf, ours, y->size);
	depth++;
	for (i = 0; i < nr && rc == 1; i++) {
		u32 off, w, s = 0;
		Str how = {0};
		if (rs[i].offset < y->value || rs[i].offset >= y->value + y->size)
			continue;
		off = rs[i].offset - y->value;
		if (rs[i].type != 2 || off + 4 > y->size) {
			rc = -1;
			break;
		}
		w = rd32(buf + off);
		if (resolve(t, oe, rs[i].sym, unit, &s, &how))
			rc = -1;
		else {
			int pc = pooled_string(t, oe, rs[i].sym, w, &s, &how);
			if (pc < 0)
				rc = 0;
			else
				wr32(buf + off, s + w);
		}
		sb_free(&how);
	}
	depth--;
	if (rc == 1 && memcmp(buf, theirs, y->size))
		rc = 0;
	free(buf);
	free(rs);
	return rc;
}

static int by_counter(const Target *t, const Elf *oe, u32 symi, const char *unit, u32 *addr, Str *how)
{
	const Sym *y = &oe->sym[symi];
	const Shdr *os = y->shndx && y->shndx < oe->nsec ? &oe->sec[y->shndx] : NULL;
	const u8 *ours = os && os->type != 8 && y->size && (u64)os->offset + y->value + y->size <= oe->b.size
	                     ? oe->b.data + os->offset + y->value
	                     : NULL;
	char want[512], got[512];
	int first, n = target_unit_entries(t, unit, &first), i, rank = 0, seen = 0;
	int relocs = ours && has_relocs(oe, y);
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
		if (ours && theirs &&
		    (relocs ? relocated_equal(t, oe, y, unit, ours, theirs) == 0 : memcmp(ours, theirs, y->size) != 0)) {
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
	/* GNU objects use section symbols plus addends for local references. The map
	 * retains the input section starts, even though the linked ELF says "main". */
	if ((y->info & 15) == STT_SECTION && !_strnicmp(unit, "lib/", 4)) {
		const char *section = elf_sym_name(oe, symi);
		const DataEnt *base = NULL;
		int first, n = target_unit_entries(t, unit, &first);
		for (int i = 0; i < n; i++) {
			const DataEnt *e = &t->dmap[t->dmap_by_unit[first + i]];
			if (strcmp(e->sect, section) || strcmp(e->name, section))
				continue;
			if (base && base->addr != e->addr) {
				sb_printf(how, "ambiguous %s base in %s", section, unit);
				return -1;
			}
			base = e;
		}
		if (base) {
			*addr = base->addr;
			sb_printf(how, "%s section start in %s", section, unit);
			return 0;
		}
	}
	if ((y->info & 15) == STT_SECTION || !y->name[0]) {
		sb_printf(how, "section-relative reference to %s", elf_sym_name(oe, symi));
		return -1;
	}
	if (!has_counter(y->name))
		return by_name(t, oe, y, unit, addr, how);
	return by_counter(t, oe, symi, unit, addr, how);
}

/* A unit's string literals, pooled (-str pool) into one "@stringBase0" object. A reference is its base plus the
 * string's offset, and an offset matches retail's only once every earlier string of the unit is written. So a
 * reference into the pool is resolved by contents: the string ours points at, found at a string boundary in
 * retail's pool for the unit (the same occurrence, counting equal strings before it). *s becomes the base that
 * puts our offset on retail's string. 0 when this isn't a pooled string; 1 when resolved; -2 with how set when
 * retail's pool has no such string (a wrong literal). */
static int pooled_string(const Target *t, const Elf *oe, u32 symi, u32 addend, u32 *s, Str *how)
{
	const Sym *y;
	const Shdr *os;
	const DataEnt *e;
	const u8 *ours, *theirs;
	u32 len, i, rank = 0, seen = 0, ysize;
	if (symi >= (u32)oe->nsym)
		return 0;
	y = &oe->sym[symi];
	if (strcmp(y->name, "@stringBase0") || !y->shndx || y->shndx >= oe->nsec)
		return 0;
	/* CodeWarrior gives the pool's local symbol no size: it runs to the end of its section */
	os = &oe->sec[y->shndx];
	ysize = y->size ? y->size : os->size > y->value ? os->size - y->value : 0;
	if (os->type == 8 || !ysize || (u64)os->offset + y->value + ysize > oe->b.size || addend >= ysize)
		return 0;
	ours = oe->b.data + os->offset + y->value;
	if (!(e = target_map_at(t, *s)) || e->addr != *s || !(theirs = target_bytes(t, e->addr, e->size)))
		return 0;
	len = (u32)strnlen((const char *)ours + addend, ysize - addend) + 1;
	for (i = 0; i < addend; i++) /* equal strings at boundaries before ours */
		if ((i == 0 || ours[i - 1] == 0) && i + len <= ysize && !memcmp(ours + i, ours + addend, len))
			rank++;
	for (i = 0; i + len <= e->size; i++)
		if ((i == 0 || theirs[i - 1] == 0) && !memcmp(theirs + i, ours + addend, len) && seen++ == rank) {
			*s = e->addr + i - addend;
			sb_printf(how, "@stringBase0 +0x%x by contents", i);
			return 1;
		}
	sb_printf(how, "@stringBase0: retail's pool for the unit has no \"%.40s\"", (const char *)ours + addend);
	return -2;
}

/* The full addend of a HI16 (its own field and its LO16's) or of a LO16 (its field and its HI16's), pairing by
   the lui's register as case 5 below does. *partner becomes the paired instruction's object offset, 0 if none. */
static u32 hilo_addend(const u8 *code, const Rel *rels, int nrels, const Rel *r, u32 value, u32 size, u32 *partner)
{
	const Rel *q;
	u32 w = rd32(code + (r->offset - value));
	*partner = 0;
	if (r->type == 5) {
		u32 rt = (w >> 16) & 31;
		int lo = 0, found = 0;
		for (q = r + 1; q < rels + nrels; q++)
			if (q->type == 6 && q->sym == r->sym && q->offset >= value && q->offset < value + size) {
				u32 iw = rd32(code + (q->offset - value));
				if (!found) {
					lo = (int16_t)(iw & 0xffff);
					*partner = q->offset;
				}
				if (((iw >> 21) & 31) == rt) {
					lo = (int16_t)(iw & 0xffff);
					*partner = q->offset;
					break;
				}
				found = 1;
			}
		return ((w & 0xffff) << 16) + (u32)lo;
	}
	if (r->type == 6) {
		u32 rs = (w >> 21) & 31;
		for (q = r; q-- > rels;)
			if (q->type == 5 && q->sym == r->sym && q->offset >= value) {
				u32 hw = rd32(code + (q->offset - value));
				if (((hw >> 16) & 31) == rs) {
					*partner = q->offset;
					return ((hw & 0xffff) << 16) + (u32)(int16_t)(w & 0xffff);
				}
			}
		return (u32)(int16_t)(w & 0xffff);
	}
	return 0;
}

/* The retail function an object function is spliced over: the same name, unit and size. */
static const Func *retail_twin(const Target *t, const Elf *oe, int sec, u32 value, const char *unit)
{
	for (int i = 0; i < oe->nsym; i++) {
		const Sym *fn = oe->sym + i;
		int first, n;
		if (fn->shndx != sec || fn->value != value || (fn->info & 15) != STT_FUNC)
			continue;
		n = target_lookup(t, fn->name, &first);
		for (int j = 0; j < n; j++) {
			const Func *f = &t->funcs[t->names[first + j].func];
			if (!_stricmp(f->unit, unit) && f->size == fn->size)
				return f;
		}
	}
	return NULL;
}

/* A reference into the unit's string pool, resolved to the address retail's own instruction (or instruction pair)
 * at the same offset encodes, provided retail holds our string there. This is exact where a string occurs more than
 * once, and holds while the pool's order still differs from retail's. 1 when resolved, 0 when it doesn't apply (no
 * retail twin, no partner), -2 with how set when retail's instruction reaches a different string. */
static int pooled_string_retail(const Target *t, const Elf *oe, int sec, u32 value, const char *unit, const Rel *r,
                                u32 partner, u32 addend, u32 *s, Str *how)
{
	const Sym *y = r->sym < (u32)oe->nsym ? oe->sym + r->sym : NULL;
	const Shdr *os;
	const Func *f;
	const u8 *ours, *theirs, *a, *b;
	u32 ysize, len, full;
	if (!y || (strcmp(y->name, "@stringBase0") && strncmp(y->name, "@STRING@", 8)) || !y->shndx ||
	    y->shndx >= oe->nsec)
		return 0;
	os = &oe->sec[y->shndx];
	ysize = y->size ? y->size : y->name[1] == 's' && os->size > y->value ? os->size - y->value : 0;
	if (os->type == 8 || !ysize || (u64)os->offset + y->value + ysize > oe->b.size || addend >= ysize)
		return 0;
	if (!(f = retail_twin(t, oe, sec, value, unit)))
		return 0;
	if (r->type == 2) {
		if (!(a = target_code(t, f->addr + (r->offset - value), 4)))
			return 0;
		full = rd32(a);
	} else {
		u32 hi_off = r->type == 5 ? r->offset : partner, lo_off = r->type == 5 ? partner : r->offset;
		if (!partner || !(a = target_code(t, f->addr + (hi_off - value), 4)) ||
		    !(b = target_code(t, f->addr + (lo_off - value), 4)))
			return 0;
		full = ((rd32(a) & 0xffff) << 16) + (u32)(int16_t)(rd32(b) & 0xffff);
	}
	ours = oe->b.data + os->offset + y->value + addend;
	len = (u32)strnlen((const char *)ours, ysize - addend) + 1;
	theirs = target_bytes(t, full, len);
	if (!theirs || memcmp(theirs, ours, len)) {
		sb_printf(how, "%s: retail's instruction reaches 0x%08x, which doesn't hold \"%.40s\"", y->name, full,
		          (const char *)ours);
		return -2;
	}
	*s = full - addend;
	sb_printf(how, "string \"%.24s\" at retail's 0x%08x", (const char *)ours, full);
	return 1;
}

/* Pooled literals (an R_MIPS_LITERAL load, or an R_MIPS_GPREL16 address of one) have zero ELF values and no map
 * entries, and equal literals of one unit can occupy different addresses. Match the use by its function and
 * offset, and require the object's exact bits at the GP address. */
static int pooled_literal(const Target *t, const Elf *oe, int sec, u32 value, const char *unit,
                          const Sym *y, u32 type, u32 off, u32 *addr, Str *how)
{
	const u8 *ours = obj_data(oe, y);
	if (!ours || !t->gp || has_relocs(oe, y))
		return -1;
	for (int i = 0; i < oe->nsym; i++) {
		const Sym *fn = oe->sym + i;
		int first, n;
		if (fn->shndx != sec || fn->value != value || (fn->info & 15) != STT_FUNC)
			continue;
		n = target_lookup(t, fn->name, &first);
		for (int j = 0; j < n; j++) {
			const Func *f = &t->funcs[t->names[first + j].func];
			if (_stricmp(f->unit, unit) || f->size != fn->size)
				continue;
			const Rel *r = target_rel_at(t, f->addr + off);
			if (!r || r->type != type || r->sym >= (u32)t->elf.nsym || t->elf.sym[r->sym].size != y->size)
				continue;
			*addr = t->gp + (int16_t)rd32(target_code(t, r->offset, 4));
			const u8 *p = target_bytes(t, *addr, y->size);
			if (!p)
				continue;
			if (memcmp(p, ours, y->size))
				return same_data(t, oe, y, *addr, y->size, how);
			sb_puts(how, "pooled literal by contents at this GP reference");
			return 0;
		}
	}
	return -1;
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
		const Sym *y = r->sym < (u32)oe->nsym ? oe->sym + r->sym : NULL;
		int rc = -1, str = 0;
		u32 partner = 0, addend = 0;
		if (r->type == 2 || r->type == 5 || r->type == 6) {
			/* a string literal: at the address retail's own instruction reaches, if retail holds it there */
			addend = r->type == 2 ? w : hilo_addend(code, rels, nrels, r, value, size, &partner);
			str = pooled_string_retail(t, oe, sec, value, unit, r, partner, addend, &s, &how);
			if (str)
				rc = str < 0 ? str : 0;
		}
		if ((r->type == 8 || r->type == 7) && y && y->name[0] == '@' && !(w & 0xffff))
			rc = pooled_literal(t, oe, sec, value, unit, y, r->type, off, &s, &how);
		if (rc == -1 && !str)
			rc = resolve(t, oe, r->sym, unit, &s, &how);
		if (!rc && !str && (r->type == 2 || r->type == 5 || r->type == 6)) {
			if (how.len)
				sb_puts(&how, "; ");
			rc = pooled_string(t, oe, r->sym, addend, &s, &how);
			rc = rc < 0 ? rc : 0;
		}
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

/* ---------- the data a matched function references ---------- */

/* Anonymous referents, as match compares them: section symbols and empty or @-names (@N constants, string pools,
   @LOCAL@ statics). */
static int anonymous(const Sym *y)
{
	return (y->info & 15) == STT_SECTION || !y->name[0] || y->name[0] == '@';
}

static int pool_name(const char *n)
{
	return !strcmp(n, "@stringBase0") || !strncmp(n, "@STRING@", 8);
}

/* a NUL-terminated string of text, without control characters other than tab and line ends */
static int text_string(const u8 *p, u32 n)
{
	u32 i;
	if (n < 2 || p[n - 1])
		return 0;
	for (i = 0; i + 1 < n; i++)
		if (!p[i] || (p[i] < 0x20 && p[i] != '\t' && p[i] != '\n' && p[i] != '\r'))
			return 0;
	return 1;
}

static void show_data(Str *b, const u8 *p, u32 n, int kind)
{
	u32 i;
	if (kind == DATA_FLOAT && n == 4) {
		float f;
		memcpy(&f, p, 4);
		sb_printf(b, "%08x (f32 %.9g)", rd32(p), f);
		return;
	}
	if (kind == DATA_FLOAT && n == 8) {
		double d;
		memcpy(&d, p, 8);
		sb_printf(b, "%08x%08x (f64 %.17g)", rd32(p + 4), rd32(p), d);
		return;
	}
	if (kind != DATA_STRING) {
		hex_bytes(b, p, n);
		return;
	}
	sb_putc(b, '"');
	for (i = 0; i + 1 < n && i < 48; i++)
		if (p[i] == '"' || p[i] == '\\')
			sb_printf(b, "\\%c", p[i]);
		else if (p[i] < 0x20 || p[i] >= 0x7f)
			sb_printf(b, "\\x%02x", p[i]);
		else
			sb_putc(b, (char)p[i]);
	sb_puts(b, i + 1 < n ? "\"..." : "\"");
}

/* Compares every anonymous datum a function references (string literals, @N float and double constants, jump
 * tables and other .rodata, .sdata and .data) with retail's bytes at the address retail's own instruction at the
 * same offset reaches. It doesn't depend on how the rebuild resolves a referent, and it compares what the rebuild
 * passes over: data of another size, data holding relocations, functions left out of the rebuild.
 *  - A pooled string (@stringBase0, an inline function's @STRING@ object, shared by several units) compares as one
 *    NUL-terminated string at the referenced offset: the pool's order and its other strings are the unit's, not the
 *    function's.
 *  - Any other datum compares in full, from retail's address less our offset into it, and its size with the map's
 *    where the map names a symbol there (pooled literals have none). A word our object relocates compares only when
 *    it points into this function (a jump table's case); a pointer elsewhere resolves through the rebuild.
 *  - Not compared: data without contents (.bss, .sbss), named data (the rebuild compares it), a LO16 whose lui isn't
 *    found, and a section-relative reference to data that isn't a string (it has no extent).
 * Each datum that differs appends a DATA line to out; the result has a bit per kind that differs (DATA_STRING,
 * DATA_FLOAT, DATA_OTHER). *compared counts the data compared, unchecked[] those that can't be, by reason
 * (DATA_NO_PAIR, DATA_NO_SIZE, DATA_OUTSIDE). */
int data_check(const Target *t, const Func *tf, const Elf *oe, int sec, const Rel *rels, int nrels, u32 value,
               u32 size, Str *out, int *compared, int unchecked[3])
{
	const u8 *code, *retail = target_code(t, tf->addr, tf->size);
	const char *nm = tf->demangled ? tf->demangled : tf->name;
	u32 done_sym[256], done_add[256];
	int ndone = 0, kinds = 0, i;
	const Rel *r;
	if (!retail || size != tf->size || sec <= 0 || sec >= oe->nsec || (u64)oe->sec[sec].offset + value + size > oe->b.size)
		return 0;
	code = oe->b.data + oe->sec[sec].offset + value;
	for (r = rels; r < rels + nrels; r++) {
		const Sym *y;
		const Shdr *os;
		const u8 *ours, *theirs;
		u32 off, w, add, a, partner = 0, ysize, len, start;
		int pool, kind, diff = 0, dup = 0;
		if (r->offset < value || r->offset >= value + size || r->sym >= (u32)oe->nsym)
			continue;
		y = &oe->sym[r->sym];
		if (!anonymous(y) || !y->shndx || y->shndx >= oe->nsec)
			continue;
		os = &oe->sec[y->shndx];
		if (os->type == 8 || (os->flags & 4)) /* no contents, or code */
			continue;
		off = r->offset - value;
		w = rd32(code + off);
		switch (r->type) {
		case 2: /* R_32 */
			add = w;
			a = rd32(retail + off);
			break;
		case 5: /* HI16 */
		case 6: { /* LO16 */
			u32 hi, lo;
			add = hilo_addend(code, rels, nrels, r, value, size, &partner);
			/* a lui at offset 0 (the first instruction of a function at the start of its section) reads as none */
			for (i = 0; r->type == 6 && !partner && !value && i < nrels; i++)
				if (!rels[i].offset && rels[i].sym == r->sym && rels[i].type == 5 &&
				    ((rd32(code) >> 16) & 31) == ((w >> 21) & 31))
					partner = UINT32_MAX;
			if (partner == UINT32_MAX)
				partner = 0;
			else if (!partner) {
				unchecked[DATA_NO_PAIR]++;
				continue;
			}
			hi = (r->type == 5 ? r->offset : partner) - value;
			lo = (r->type == 5 ? partner : r->offset) - value;
			a = ((rd32(retail + hi) & 0xffff) << 16) + (u32)(int16_t)(rd32(retail + lo) & 0xffff);
			break;
		}
		case 7: /* GPREL16 */
		case 8: /* LITERAL */
			if (!t->gp) {
				unchecked[DATA_OUTSIDE]++;
				continue;
			}
			add = (u32)(int16_t)(w & 0xffff);
			a = t->gp + (u32)(int16_t)(rd32(retail + off) & 0xffff);
			break;
		default:
			continue;
		}
		for (i = 0; i < ndone && !dup; i++)
			dup = done_sym[i] == r->sym && done_add[i] == add;
		if (dup)
			continue;
		if (ndone < 256) {
			done_sym[ndone] = r->sym;
			done_add[ndone++] = add;
		}
		pool = pool_name(y->name);
		/* CodeWarrior gives a pool's symbol, and a section symbol, no size: it runs to the end of its section */
		ysize = y->size ? y->size : os->size > y->value ? os->size - y->value : 0;
		if (!ysize || add >= ysize || (u64)os->offset + y->value + ysize > oe->b.size) {
			unchecked[DATA_NO_SIZE]++;
			continue;
		}
		ours = oe->b.data + os->offset + y->value;
		if (pool || (!y->size && text_string(ours + add, (u32)strnlen((const char *)ours + add, ysize - add) + 1))) {
			/* one string at the referenced offset */
			len = (u32)strnlen((const char *)ours + add, ysize - add) + 1;
			start = a;
			ours += add;
			theirs = target_bytes(t, a, len);
			if (!theirs) {
				unchecked[DATA_OUTSIDE]++;
				continue;
			}
			diff = memcmp(ours, theirs, len) != 0;
			kind = DATA_STRING;
		} else if (!y->size) {
			unchecked[DATA_NO_SIZE]++;
			continue;
		} else {
			int nr;
			Rel *rs;
			const DataEnt *e;
			len = ysize;
			start = a - add;
			theirs = target_bytes(t, start, len);
			if (!theirs) {
				unchecked[DATA_OUTSIDE]++;
				continue;
			}
			/* retail's datum may be longer than ours: the map gives its size where it names one there */
			e = target_map_at(t, start);
			diff = e && e->addr == start && e->size && e->size != len;
			rs = elf_rels(oe, y->shndx, &nr);
			for (i = 0; i < (int)len && !diff; i++) {
				const Rel *q = NULL;
				int k;
				for (k = 0; k < nr && !q; k++)
					if (rs[k].offset <= y->value + (u32)i && y->value + (u32)i < rs[k].offset + 4)
						q = &rs[k];
				if (!q) {
					diff = ours[i] != theirs[i];
					continue;
				}
				/* a word the object relocates: a pointer into this function (a jump table's case) must reach the
				   same instruction in retail's copy; other pointers resolve elsewhere and aren't compared here */
				if (q->type == 2 && q->offset == y->value + (u32)i && i + 4 <= (int)len && q->sym < (u32)oe->nsym &&
				    oe->sym[q->sym].shndx == sec) {
					u32 to = oe->sym[q->sym].value + rd32(ours + i);
					if (to >= value && to < value + size)
						diff = rd32(theirs + i) != tf->addr + (to - value);
				}
				i = (int)(q->offset - y->value) + 3;
			}
			free(rs);
			kind = text_string(ours, len) ? DATA_STRING : len == 4 || len == 8 ? DATA_FLOAT : DATA_OTHER;
		}
		(*compared)++;
		if (!diff)
			continue;
		kinds |= kind;
		sb_printf(out, "DATA         %08x  %s: +0x%x %s %s", tf->addr, nm, off, reloc_type_name(r->type),
		          elf_sym_name(oe, r->sym));
		if (add)
			sb_printf(out, "+0x%x", add);
		sb_printf(out, " (%s) differs: ours ", kind == DATA_STRING ? "string" : kind == DATA_FLOAT ? "float" : "data");
		show_data(out, ours, len, kind);
		sb_printf(out, ", retail's at %08x ", start);
		{
			const DataEnt *e = kind == DATA_STRING && pool ? NULL : target_map_at(t, start);
			if (e && e->addr == start && e->size && e->size != len)
				sb_printf(out, "is %u bytes, ours %u: ", e->size, len);
		}
		show_data(out, theirs, len, kind);
		sb_putc(out, '\n');
	}
	return kinds;
}
