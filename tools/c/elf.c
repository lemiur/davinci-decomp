/* 32-bit little-endian MIPS ELF: sections, symbols, relocations. */
#include "dvc.h"

static u32 rd32(const u8 *p)
{
	return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24;
}

static u16 rd16(const u8 *p)
{
	return (u16)(p[0] | p[1] << 8);
}

static const char *strat(const Elf *e, u32 tab_off, u32 tab_size, u32 off)
{
	if (off >= tab_size || tab_off + off >= e->b.size)
		return "";
	return (const char *)e->b.data + tab_off + off;
}

int elf_parse(Elf *e, Blob b, const char *what)
{
	const u8 *d = b.data;
	u32 shoff;
	u16 shentsize, shnum, shstrndx;
	int i, st = -1;
	memset(e, 0, sizeof *e);
	e->b = b;
	if (b.size < 0x34 || memcmp(d, "\x7f" "ELF", 4) || d[4] != 1 || d[5] != 1) {
		warn("%s: not a 32-bit little-endian ELF", what);
		return -1;
	}
	shoff = rd32(d + 0x20);
	shentsize = rd16(d + 0x2e);
	shnum = rd16(d + 0x30);
	shstrndx = rd16(d + 0x32);
	if (shoff + (u64)shnum * shentsize > b.size || shentsize < 40) {
		warn("%s: bad section table", what);
		return -1;
	}
	e->nsec = shnum;
	e->sec = xcalloc(shnum, sizeof *e->sec);
	for (i = 0; i < shnum; i++) {
		const u8 *s = d + shoff + i * shentsize;
		Shdr *h = &e->sec[i];
		h->name = rd32(s);
		h->type = rd32(s + 4);
		h->flags = rd32(s + 8);
		h->addr = rd32(s + 12);
		h->offset = rd32(s + 16);
		h->size = rd32(s + 20);
		h->link = rd32(s + 24);
		h->info = rd32(s + 28);
		h->align = rd32(s + 32);
		h->entsize = rd32(s + 36);
	}
	for (i = 0; i < shnum; i++) {
		const Shdr *ss = shstrndx < shnum ? &e->sec[shstrndx] : NULL;
		e->sec[i].nm = ss ? strat(e, ss->offset, ss->size, e->sec[i].name) : "";
		if (e->sec[i].type == 2 && st < 0)
			st = i;
	}
	if (st >= 0) {
		const Shdr *sh = &e->sec[st];
		const Shdr *strs = sh->link < (u32)shnum ? &e->sec[sh->link] : NULL;
		e->nsym = sh->size / 16;
		e->sym = xcalloc(e->nsym, sizeof *e->sym);
		for (i = 0; i < e->nsym; i++) {
			const u8 *s = d + sh->offset + i * 16;
			Sym *y = &e->sym[i];
			y->name = strs ? strat(e, strs->offset, strs->size, rd32(s)) : "";
			y->value = rd32(s + 4);
			y->size = rd32(s + 8);
			y->info = s[12];
			y->other = s[13];
			y->shndx = rd16(s + 14);
		}
	}
	return 0;
}

int elf_section(const Elf *e, const char *name)
{
	int i;
	for (i = 0; i < e->nsec; i++)
		if (!strcmp(e->sec[i].nm, name))
			return i;
	return -1;
}

static int cmp_rel(const void *a, const void *b)
{
	const Rel *x = a, *y = b;
	return x->offset < y->offset ? -1 : x->offset > y->offset;
}

Rel *elf_rels(const Elf *e, int sec, int *count)
{
	Rel *out = NULL;
	int n = 0, i;
	u32 k;
	for (i = 0; i < e->nsec; i++) {
		const Shdr *s = &e->sec[i];
		u32 ent;
		if ((s->type != 9 && s->type != 4) || s->info != (u32)sec)
			continue;
		ent = s->type == 9 ? 8 : 12;
		out = xrealloc(out, sizeof *out * (n + s->size / ent + 1));
		for (k = 0; k + ent <= s->size; k += ent) {
			const u8 *p = e->b.data + s->offset + k;
			u32 info = rd32(p + 4);
			out[n].offset = rd32(p);
			out[n].type = (u8)(info & 0xff);
			out[n].sym = info >> 8;
			n++;
		}
	}
	if (n)
		qsort(out, n, sizeof *out, cmp_rel);
	*count = n;
	return out;
}

const char *elf_sym_name(const Elf *e, u32 sym)
{
	const Sym *y;
	if (sym >= (u32)e->nsym)
		return "?";
	y = &e->sym[sym];
	if ((y->info & 15) == STT_SECTION && y->shndx < e->nsec)
		return e->sec[y->shndx].nm;
	return y->name;
}

const char *reloc_type_name(u8 type)
{
	switch (type) {
	case 2: return "R_32";
	case 4: return "R_26";
	case 5: return "HI16";
	case 6: return "LO16";
	case 7: return "GPREL16";
	case 8: return "LITERAL";
	case 9: return "GOT16";
	case 11: return "CALL16";
	default: return "R_?";
	}
}

/* The bits a relocation of this type rewrites are cleared, so both sides compare on the rest. */
u32 reloc_mask(u32 w, u8 type)
{
	switch (type) {
	case 4: return w & ~0x3ffffffu;
	case 5: case 6: case 7: case 8: case 9: case 11: return w & ~0xffffu;
	case 2: return 0;
	default: return w;
	}
}
