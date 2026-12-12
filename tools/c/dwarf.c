/* DWARF 1 (.debug and .line) as CodeWarrior for PS2 writes it: functions, parameters, locals, classes, lines. */
#include "dvc.h"

#define AT_SIBLING 0x0012
#define AT_LOCATION 0x0023
#define AT_NAME 0x0038
#define AT_FUND_TYPE 0x0055
#define AT_MOD_FUND_TYPE 0x0063
#define AT_USER_DEF_TYPE 0x0072
#define AT_MOD_UD_TYPE 0x0083
#define AT_BYTE_SIZE 0x00b6
#define AT_STMT_LIST 0x0106
#define AT_LOW_PC 0x0111
#define AT_HIGH_PC 0x0121

static u32 rd32(const u8 *p)
{
	return p[0] | p[1] << 8 | p[2] << 16 | (u32)p[3] << 24;
}

static u16 rd16(const u8 *p)
{
	return (u16)(p[0] | p[1] << 8);
}

void dwarf_init(Dwarf *dw, const Target *t)
{
	int s = elf_section(&t->elf, ".debug"), l = elf_section(&t->elf, ".line");
	if (s < 0 || l < 0)
		die("SLUS_200.01 has no .debug or .line section");
	dw->d = t->elf.b.data + t->elf.sec[s].offset;
	dw->n = t->elf.sec[s].size;
	dw->line = t->elf.b.data + t->elf.sec[l].offset;
	dw->nline = t->elf.sec[l].size;
}

/* Returns the entry's length; out->tag is 0 for a padding entry. */
int dwarf_die(const Dwarf *dw, u32 off, Die *out)
{
	const u8 *d = dw->d;
	u32 len, q, stop;
	memset(out, 0, sizeof(Die) - sizeof out->attr);
	out->off = off;
	if (off + 4 > dw->n)
		return 0;
	len = rd32(d + off);
	out->len = len < 8 ? (len < 4 ? 4 : len) : len;
	if (len < 8 || off + len > dw->n)
		return (int)out->len;
	out->tag = rd16(d + off + 4);
	q = off + 6;
	stop = off + len;
	while (q + 2 <= stop && out->nattr < 32) {
		Attr *a = &out->attr[out->nattr];
		a->at = rd16(d + q);
		a->form = a->at & 15;
		a->blk = NULL;
		a->str = NULL;
		a->val = 0;
		q += 2;
		switch (a->form) {
		case 1: case 2: case 6: a->val = rd32(d + q); q += 4; break;
		case 5: a->val = rd16(d + q); q += 2; break;
		case 7: a->val = rd32(d + q); q += 8; break;
		case 3: a->blen = rd16(d + q); a->blk = d + q + 2; q += 2 + a->blen; break;
		case 4: a->blen = rd32(d + q); a->blk = d + q + 4; q += 4 + a->blen; break;
		case 8: a->str = (const char *)d + q; q += (u32)strnlen(a->str, stop - q) + 1; break;
		default: return (int)out->len;
		}
		out->nattr++;
	}
	return (int)out->len;
}

const Attr *die_attr(const Die *d, u16 at)
{
	int i;
	for (i = 0; i < d->nattr; i++)
		if (d->attr[i].at == at)
			return &d->attr[i];
	return NULL;
}

const char *die_name(const Die *d)
{
	const Attr *a = die_attr(d, AT_NAME);
	return a && a->str ? a->str : "";
}

const char *dwarf_tag_name(u16 tag)
{
	switch (tag) {
	case 0x01: return "array";
	case 0x02: return "class";
	case 0x04: return "enum";
	case 0x05: return "param";
	case 0x06: return "function";
	case 0x07: return "global";
	case 0x0a: return "label";
	case 0x0b: return "block";
	case 0x0c: return "local";
	case 0x0d: return "member";
	case 0x11: return "cu";
	case 0x13: return "struct";
	case 0x14: return "function";
	case 0x15: return "functype";
	case 0x16: return "typedef";
	case 0x17: return "union";
	case 0x1c: return "base";
	case 0x1d: return "inlined";
	default: return "tag";
	}
}

static const char *fund_type(u32 ft)
{
	switch (ft) {
	case 0x1: return "char";
	case 0x2: return "signed char";
	case 0x3: return "unsigned char";
	case 0x4: case 0x5: return "short";
	case 0x6: return "unsigned short";
	case 0x7: case 0x8: return "int";
	case 0x9: return "unsigned int";
	case 0xa: case 0xb: return "long";
	case 0xc: return "unsigned long";
	case 0xd: return "void*";
	case 0xe: return "float";
	case 0xf: return "double";
	case 0x10: return "long double";
	case 0x14: return "void";
	case 0x15: return "bool";
	case 0x8008: return "long long";
	case 0x8208: return "unsigned long long";
	default: return NULL;
	}
}

static void ref_name(const Dwarf *dw, u32 off, Str *out, int depth)
{
	Die d;
	const char *nm;
	dwarf_die(dw, off, &d);
	nm = die_name(&d);
	if (*nm)
		sb_puts(out, nm);
	else if (d.tag == 0x15 && depth < 4) {
		dwarf_type_name(dw, &d, out, depth + 1);
		sb_puts(out, "(*)(...)");
	} else
		sb_printf(out, "<%s@%x>", dwarf_tag_name(d.tag), off);
}

void dwarf_type_name(const Dwarf *dw, const Die *d, Str *out, int depth)
{
	const Attr *a;
	if ((a = die_attr(d, AT_FUND_TYPE))) {
		const char *f = fund_type(a->val);
		f ? sb_puts(out, f) : sb_printf(out, "ft%x", a->val);
	} else if ((a = die_attr(d, AT_USER_DEF_TYPE)))
		ref_name(dw, a->val, out, depth);
	else if ((a = die_attr(d, AT_MOD_FUND_TYPE)) && a->blk && a->blen >= 2) {
		u32 i, nm = a->blen - 2;
		const char *f = fund_type(rd16(a->blk + nm));
		f ? sb_puts(out, f) : sb_printf(out, "ft%x", rd16(a->blk + nm));
		for (i = nm; i-- > 0;)
			sb_puts(out, a->blk[i] == 1 ? "*" : a->blk[i] == 2 ? "&" : a->blk[i] == 3 ? " const" : a->blk[i] == 4 ? " volatile" : "?");
	} else if ((a = die_attr(d, AT_MOD_UD_TYPE)) && a->blk && a->blen >= 4) {
		u32 i, nm = a->blen - 4;
		ref_name(dw, rd32(a->blk + nm), out, depth);
		for (i = nm; i-- > 0;)
			sb_puts(out, a->blk[i] == 1 ? "*" : a->blk[i] == 2 ? "&" : a->blk[i] == 3 ? " const" : a->blk[i] == 4 ? " volatile" : "?");
	} else
		sb_puts(out, "void");
}

static const char *reg_name(u32 r)
{
	static const char *R[32] = {"zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2",
	                            "t3",   "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5",
	                            "s6",   "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"};
	return r < 32 ? R[r] : NULL;
}

void dwarf_location(const Attr *a, Str *out)
{
	u32 i = 0;
	if (!a || !a->blk)
		return;
	while (i < a->blen) {
		u8 op = a->blk[i++];
		if (op >= 1 && op <= 4) {
			u32 v;
			if (i + 4 > a->blen) {
				sb_printf(out, "op%u? ", op);
				break;
			}
			v = rd32(a->blk + i);
			i += 4;
			if ((op == 1 || op == 2) && reg_name(v))
				sb_printf(out, "%s(%s) ", op == 1 ? "reg" : "basereg", reg_name(v));
			else if ((op == 1 || op == 2) && v >= 32 && v < 64)
				sb_printf(out, "%s($f%u) ", op == 1 ? "reg" : "basereg", v - 32);
			else
				sb_printf(out, "%s(%s0x%x) ", op == 1 ? "reg" : op == 2 ? "basereg" : op == 3 ? "addr" : "const",
				          (int)v < 0 ? "-" : "", (int)v < 0 ? (u32)-(int)v : v);
		} else
			sb_puts(out, op == 5 ? "deref2 " : op == 6 ? "deref " : op == 7 ? "add " : "op? ");
	}
	if (out->len && out->s[out->len - 1] == ' ')
		out->s[--out->len] = 0;
}

int dwarf_member_offset(const Attr *a, u32 *off)
{
	if (!a || !a->blk || a->blen != 6 || a->blk[0] != 4 || a->blk[5] != 7)
		return 0;
	*off = rd32(a->blk + 1);
	return 1;
}

/* The compile unit whose name ends in \<unit>, preferring the unit's own source over headers. */
char *dwarf_unit_path(const Dwarf *dw, const char *unit)
{
	u32 off = 0;
	Die d;
	char *best = NULL;
	while (off + 4 <= dw->n) {
		int len = dwarf_die(dw, off, &d);
		const Attr *sib;
		if (len <= 0)
			break;
		if (d.tag == 0x11) {
			const char *nm = die_name(&d);
			if (!_stricmp(path_base(nm), unit)) {
				best = xstrdup(nm);
				break;
			}
			sib = die_attr(&d, AT_SIBLING);
			if (sib && sib->val > off) {
				off = sib->val;
				continue;
			}
		}
		off += (u32)len;
	}
	return best;
}

static int find_function_die(const Dwarf *dw, u32 addr, Die *fd, Die *cu)
{
	u32 off = 0;
	Die d;
	int have_cu = 0;
	while (off + 4 <= dw->n) {
		int len = dwarf_die(dw, off, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x11) {
			*cu = d;
			have_cu = 1;
		} else if (d.tag == 0x06 || d.tag == 0x14) {
			const Attr *lo = die_attr(&d, AT_LOW_PC);
			if (lo && lo->val == addr) {
				*fd = d;
				return have_cu ? 2 : 1;
			}
		}
		off += (u32)len;
	}
	return 0;
}

void cmd_func_dwarf(const Dwarf *dw, const Func *f)
{
	Die fd, cu, d;
	const Attr *sib, *stmt;
	u32 end, p, stack[64];
	int depth = 0, found = find_function_die(dw, f->addr, &fd, &cu);
	Str s = {0};
	if (!found) {
		printf("debug info: none for this address\n");
		return;
	}
	if (found == 2)
		printf("defined in: %s\n", die_name(&cu));
	dwarf_type_name(dw, &fd, &s, 0);
	printf("debug name: %s, returns %s\n", die_name(&fd), s.s);
	sb_clear(&s);
	sib = die_attr(&fd, AT_SIBLING);
	end = sib && sib->val > fd.off ? sib->val : fd.off + fd.len;
	stack[depth++] = end;
	for (p = fd.off + fd.len; p < end;) {
		int len = dwarf_die(dw, p, &d);
		if (len <= 0)
			break;
		while (depth && p >= stack[depth - 1])
			depth--;
		if (d.tag) {
			const Attr *s2 = die_attr(&d, AT_SIBLING);
			sb_clear(&s);
			dwarf_type_name(dw, &d, &s, 0);
			printf("%*s%-6s %-24s %-28s ", depth * 2, "", dwarf_tag_name(d.tag), die_name(&d), s.s);
			sb_clear(&s);
			dwarf_location(die_attr(&d, AT_LOCATION), &s);
			printf("%s\n", s.s ? s.s : "");
			if (s2 && s2->val > p + (u32)len && depth < 63)
				stack[depth++] = s2->val;
		}
		p += (u32)len;
	}
	stmt = found == 2 ? die_attr(&cu, AT_STMT_LIST) : NULL;
	if (stmt && stmt->val + 8 <= dw->nline) {
		const u8 *L = dw->line + stmt->val;
		u32 total = rd32(L), base = rd32(L + 4), q;
		int col = 0;
		printf("lines (offset:line):");
		for (q = 8; q + 10 <= total && stmt->val + q + 10 <= dw->nline; q += 10) {
			u32 line = rd32(L + q), a = base + rd32(L + q + 6);
			if (a >= f->addr && a < f->addr + f->size) {
				printf("%s%x:%u", col % 12 ? " " : "\n  ", a - f->addr, line);
				col++;
			}
		}
		printf("\n");
	}
	sb_free(&s);
}

static void print_type(const Dwarf *dw, const Die *td, const Die *cu)
{
	const Attr *sib = die_attr(td, AT_SIBLING), *bs = die_attr(td, AT_BYTE_SIZE);
	u32 end = sib && sib->val > td->off ? sib->val : td->off + td->len, p;
	Die d;
	Str s = {0};
	printf("%s %s  size 0x%x  (%s)\n", dwarf_tag_name(td->tag), die_name(td), bs ? bs->val : 0, cu ? die_name(cu) : "?");
	for (p = td->off + td->len; p < end;) {
		int len = dwarf_die(dw, p, &d);
		const Attr *s2;
		if (len <= 0)
			break;
		if (d.tag == 0x0d || d.tag == 0x1c) {
			u32 off;
			sb_clear(&s);
			dwarf_type_name(dw, &d, &s, 0);
			if (dwarf_member_offset(die_attr(&d, AT_LOCATION), &off))
				printf("  +0x%03x  ", off);
			else
				printf("  +?      ");
			if (d.tag == 0x1c)
				printf("base %s\n", s.s);
			else
				printf("%-30s %s\n", s.s, die_name(&d));
		}
		s2 = die_attr(&d, AT_SIBLING);
		if (d.tag && s2 && s2->val > p + (u32)len)
			p = s2->val;
		else
			p += (u32)len;
	}
	sb_free(&s);
}

int cmd_type(int argc, char **argv)
{
	Target *t;
	Dwarf dw;
	Die d, cu;
	u32 off = 0, sizes[64];
	int all = argc > 3 && !strcmp(argv[3], "--all"), nsizes = 0, have_cu = 0, shown = 0, i;
	if (argc < 3)
		die("usage: dvc type <Class> [--all]");
	t = target_load();
	dwarf_init(&dw, t);
	while (off + 4 <= dw.n) {
		int len = dwarf_die(&dw, off, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x11) {
			cu = d;
			have_cu = 1;
		} else if ((d.tag == 0x02 || d.tag == 0x13 || d.tag == 0x17) && !strcmp(die_name(&d), argv[2]) &&
		           die_attr(&d, AT_BYTE_SIZE) && (all || die_attr(&d, AT_BYTE_SIZE)->val)) {
			u32 sz = die_attr(&d, AT_BYTE_SIZE)->val;
			int seen = 0;
			for (i = 0; i < nsizes; i++)
				seen |= sizes[i] == sz;
			if (!seen || all) {
				if (shown)
					printf("\n");
				print_type(&dw, &d, have_cu ? &cu : NULL);
				shown++;
				if (nsizes < 64)
					sizes[nsizes++] = sz;
				if (!all)
					break;
			}
		}
		off += (u32)len;
	}
	if (!shown) {
		printf("no class, struct or union named %s with a size\n", argv[2]);
		return 1;
	}
	return 0;
}
