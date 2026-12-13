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

/* An enumeration's elements are (value, name) pairs in AT_element_list (0x00f4), in declaration order. */
#define AT_ELEMENT_LIST 0x000f
/* Fills names/vals with an enumeration DIE's elements, in declaration order; returns their count, or -1 when the
 * DIE has no element list. The names point into the .debug section. */
int dwarf_enum_elements(const Die *td, const char **names, u32 *vals, int max)
{
	const Attr *bs = die_attr(td, AT_BYTE_SIZE), *el = NULL;
	u32 size = bs ? bs->val : 4, q;
	int i, n = 0;
	for (i = 0; i < td->nattr; i++)
		if (td->attr[i].at >> 4 == AT_ELEMENT_LIST && td->attr[i].blk)
			el = &td->attr[i];
	if (!el)
		return -1;
	if (size != 1 && size != 2 && size != 4)
		size = 4;
	for (q = 0; q + size < el->blen && n < max;) {
		const u8 *b = el->blk;
		const char *nm = (const char *)b + q + size;
		u32 len = (u32)strnlen(nm, el->blen - q - size);
		vals[n] = size == 4 ? rd32(b + q) : size == 2 ? rd16(b + q) : b[q];
		names[n++] = nm;
		q += size + len + 1;
	}
	return n;
}

static void print_enum(const Die *td, const Die *cu)
{
	const Attr *bs = die_attr(td, AT_BYTE_SIZE);
	u32 vals[1024];
	const char *names[1024];
	int i, n = dwarf_enum_elements(td, names, vals, 1024);
	printf("enum %s  size 0x%x  (%s)\n", die_name(td), bs ? bs->val : 4, cu ? die_name(cu) : "?");
	if (n < 0) {
		printf("  (no element list)\n");
		return;
	}
	for (i = 0; i < n; i++)
		printf("  %-40s = %d (0x%x)\n", names[i], (int)vals[i], vals[i]);
}

int cmd_type(int argc, char **argv)
{
	Target *t;
	Dwarf dw;
	Die d, cu;
	u32 off = 0, sizes[64];
	int all = argc > 3 && !strcmp(argv[3], "--all"), nsizes = 0, have_cu = 0, shown = 0, i;
	if (argc < 3)
		die("usage: dvc type <Class|Enum> [--all]");
	t = target_load();
	dwarf_init(&dw, t);
	while (off + 4 <= dw.n) {
		int len = dwarf_die(&dw, off, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x11) {
			cu = d;
			have_cu = 1;
		} else if (d.tag == 0x04 && !strcmp(die_name(&d), argv[2])) {
			if (shown)
				printf("\n");
			print_enum(&d, have_cu ? &cu : NULL);
			shown++;
			if (!all)
				break;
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
		printf("no class, struct, union or enum named %s with a size\n", argv[2]);
		return 1;
	}
	return 0;
}

/* Generator helpers. A DIE's sibling skips its whole subtree. */
u32 dwarf_next(const Die *d)
{
	const Attr *a = die_attr(d, AT_SIBLING);
	return a && a->val > d->off + d->len ? a->val : d->off + d->len;
}

FunctionDie *dwarf_functions(const Target *t, const Dwarf *dw)
{
	FunctionDie *index = xcalloc(t->nfuncs, sizeof *index);
	Die d;
	const char *file = NULL;
	u32 p = 0;
	while (dwarf_die(dw, p, &d)) {
		if (d.tag == 0x11)
			file = die_name(&d);
		else if (d.tag == 6 || d.tag == 0x14) {
			const Attr *lo = die_attr(&d, AT_LOW_PC);
			const Func *f = lo ? target_func_at(t, lo->val) : NULL;
			if (f) {
				index[f - t->funcs].file = file;
				index[f - t->funcs].off = p;
			}
		}
		p += d.len;
	}
	return index;
}

/* An array's AT_subscr_data has zero or more constant-bound descriptors,
 * then FMT_ET (8) and an embedded type attribute. */
static u32 field_type(const Dwarf *dw, const Die *d, Str *type, Str *suffix, int depth)
{
	const Attr *a = die_attr(d, AT_USER_DEF_TYPE);
	u32 size = 0;
	if (a && depth < 12) {
		Die ref;
		dwarf_die(dw, a->val, &ref);
		if (ref.tag == 1 && (a = die_attr(&ref, 0xa3))) {
			const u8 *p = a->blk, *end = p + a->blen;
			u32 count = 1;
			while (end - p >= 11 && !*p) {
				u32 n = rd32(p + 7) - rd32(p + 3) + 1;
				sb_printf(suffix, "[%u]", n);
				count *= n;
				p += 11;
			}
			if (end - p >= 5 && *p == 8) {
				Die elem = {0};
				Attr *et = elem.attr;
				elem.nattr = 1;
				et->at = rd16(p + 1);
				p += 3;
				if (et->at == AT_FUND_TYPE)
					et->val = rd16(p);
				else if (et->at == AT_USER_DEF_TYPE && end - p >= 4)
					et->val = rd32(p);
				else if ((et->at == AT_MOD_FUND_TYPE || et->at == AT_MOD_UD_TYPE) && end - p >= 2 + rd16(p)) {
					et->blen = rd16(p);
					et->blk = p + 2;
				} else
					return 0;
				return count * field_type(dw, &elem, type, suffix, depth + 1);
			}
		}
		a = die_attr(&ref, AT_BYTE_SIZE);
		if (a)
			size = a->val;
	} else if ((a = die_attr(d, AT_FUND_TYPE))) {
		switch (a->val) {
		case 1: case 2: case 3: case 0x15: size = 1; break;
		case 4: case 5: case 6: size = 2; break;
		case 7: case 8: case 9: case 0xd: case 0xe: size = 4; break;
		case 0xf: case 0x8008: case 0x8208: size = 8; break;
		}
	} else if ((a = die_attr(d, AT_MOD_FUND_TYPE)) || (a = die_attr(d, AT_MOD_UD_TYPE))) {
		if (a->blen && (a->blk[0] == 1 || a->blk[0] == 2))
			size = 4;
	}
	dwarf_type_name(dw, d, type, 0);
	return size;
}

u32 dwarf_field(const Dwarf *dw, const Die *d, Str *type, Str *suffix)
{
	u32 size = field_type(dw, d, type, suffix, 0);
	if (!type->len)
		sb_puts(type, "/* unknown */");
	return size;
}

/* The map truncates long signatures and leaves function-template arguments
 * encoded. Decode common CW types directly, falling back to the map as a
 * whole if we encounter an unfamiliar encoding. */
static const char *cw_type(const char *p, const char *end, Str *out, int depth);

static int cw_name(const char *p, const char *end, Str *out, int depth)
{
	const char *lt = memchr(p, '<', end - p);
	if (!lt || end[-1] != '>') {
		sb_putn(out, p, end - p);
		return 1;
	}
	sb_putn(out, p, lt + 1 - p);
	p = lt + 1;
	while (p < end - 1) {
		p = cw_type(p, end - 1, out, depth + 1);
		if (!p)
			return 0;
		if (p < end - 1) {
			if (*p++ != ',')
				return 0;
			sb_puts(out, ", ");
		}
	}
	sb_puts(out, out->s[out->len - 1] == '>' ? " >" : ">");
	return 1;
}

static const char *cw_type(const char *p, const char *end, Str *out, int depth)
{
	char c;
	const char *type;
	if (p >= end || depth > 32)
		return NULL;
	c = *p++;
	switch (c) {
	case 'P': case 'R':
		if (p < end && *p == 'F') {
			/* A pointer to a function, F<parameters>_<return type>, spelled as the map does: "ret (*)(args)". */
			Str args = {0}, rt = {0};
			int first = 1;
			p++;
			if (p + 1 < end && p[0] == 'v' && p[1] == '_')
				p++;
			while (p && p < end && *p != '_') {
				if (!first)
					sb_putc(&args, ',');
				first = 0;
				p = cw_type(p, end, &args, depth + 1);
			}
			if (p && p < end)
				p = cw_type(p + 1, end, &rt, depth + 1);
			else
				p = NULL;
			if (p)
				sb_printf(out, "%s (%c)(%s)", rt.s ? rt.s : "", c == 'P' ? '*' : '&', args.s ? args.s : "");
			sb_free(&args);
			sb_free(&rt);
			return p;
		}
		p = cw_type(p, end, out, depth + 1);
		sb_putc(out, c == 'P' ? '*' : '&');
		return p;
	case 'C': case 'V': {
		int ptr = p < end && *p == 'P';
		if (!ptr)
			sb_puts(out, c == 'C' ? "const " : "volatile ");
		p = cw_type(p, end, out, depth + 1);
		if (ptr)
			sb_puts(out, c == 'C' ? " const" : " volatile");
		return p;
	}
	case 'U': case 'S':
		sb_puts(out, c == 'U' ? "unsigned " : "signed ");
		return cw_type(p, end, out, depth + 1);
	case 'Q': {
		int i, n;
		if (p == end || *p < '1' || *p > '9')
			return NULL;
		n = *p++ - '0';
		for (i = 0; i < n; i++) {
			if (i)
				sb_puts(out, "::");
			if (!(p = cw_type(p, end, out, depth + 1)))
				return NULL;
		}
		return p;
	}
	case 'v': type = "void"; break;
	case 'b': type = "bool"; break;
	case 'c': type = "char"; break;
	case 's': type = "short"; break;
	case 'i': type = "int"; break;
	case 'l': type = "long"; break;
	case 'x': type = "long long"; break;
	case 'f': type = "float"; break;
	case 'd': type = "double"; break;
	case 'e': type = "..."; break;
	default: {
		u32 n = 0;
		if (c < '0' || c > '9')
			return NULL;
		for (p--; p < end && *p >= '0' && *p <= '9'; p++) {
			n = n * 10 + (*p - '0');
			if (n > 65535)
				return NULL;
		}
		if (p == end || *p == ',') {
			sb_printf(out, "%u", n);
			return p;
		}
		if (!n || n > end - p || !cw_name(p, p + n, out, depth))
			return NULL;
		return p + n;
	}
	}
	sb_puts(out, type);
	return p;
}

static int cw_signature(const Func *f, Str *sig, Str *ret)
{
	const char *s = f->name, *end = s + strlen(s), *p, *sep;
	int is_const, first = 1;
	/* Operators, ctors and dtors already have C++ spellings in XMAP. */
	if (*s == '_' && s[1] == '_')
		return 0;
	sep = strstr(s, "__");
	if (!sep)
		return 0;
	p = sep + 2;
	if (*p != 'F') {
		p = cw_type(p, end, sig, 0);
		if (!p)
			return 0;
		sb_puts(sig, "::");
	}
	is_const = *p == 'C';
	if (is_const)
		p++;
	if (*p != 'F' || !cw_name(s, sep, sig, 0))
		return 0;
	p++;
	sb_putc(sig, '(');
	if (*p == 'v')
		p++;
	while (p < end && *p != '_') {
		if (!first)
			sb_putc(sig, ',');
		first = 0;
		if (!(p = cw_type(p, end, sig, 0)))
			return 0;
	}
	sb_puts(sig, is_const ? ") const" : ")");
	if (p < end)
		return cw_type(p + 1, end, ret, 0) == end;
	return 1;
}

/* DWARF omits unused formals in some inlines. Compare the underlying type
 * before consuming a name, ignoring qualifiers and template arguments. */
static int compatible(const char *arg, const char *end, const char *type)
{
	Str plain = {0};
	int depth = 0, same;
	while (arg < end) {
		if (*arg == '<')
			depth++;
		else if (*arg == '>')
			depth--;
		else if (!depth) {
			if (!strncmp(arg, "const", 5)) {
				arg += 5;
				continue;
			}
			if (*arg != ' ')
				sb_putc(&plain, *arg);
		}
		arg++;
	}
	if (!plain.len)
		return 0;
	if (!strcmp(plain.s, "bool"))
		same = !strcmp(type, "unsigned char") || !strcmp(type, "bool");
	else {
		/* The debug info records a class passed by value as a reference to it. */
		const char *p = plain.s, *tend = type + strlen(type);
		if (tend > type && tend[-1] == '&' && plain.s[plain.len - 1] != '&')
			tend--;
		while (type < tend && *p) {
			if (*type == ' ')
				type++;
			else if (*type == *p)
				type++, p++;
			else
				break;
		}
		same = type == tend && !*p;
	}
	sb_free(&plain);
	return same;
}

/* Find the argument list backwards so operator() works too. */
void dwarf_signature(const Dwarf *dw, u32 off, const Func *f, const char *owner, Str *out)
{
	const char *name = f->demangled ? f->demangled : f->name;
	Str decoded = {0}, ret = {0}, *types = NULL;
	const char *close, *open, *p, *arg;
	const char **params = NULL;
	int depth = 1, n = 0, i = 0, self = 0, remaining = 0;
	Die fd, d;
	u32 pos;
	if (cw_signature(f, &decoded, &ret) &&
	    (!owner || (!strncmp(decoded.s, owner, strlen(owner)) && !strncmp(decoded.s + strlen(owner), "::", 2))))
		name = decoded.s;
	else
		sb_clear(&ret);
	if (owner)
		name += strlen(owner) + 2;
	open = close = strrchr(name, ')');
	while (open && open > name && depth) {
		open--;
		depth += (*open == ')') - (*open == '(');
	}
	if (!close && off && dwarf_die(dw, off, &fd)) {
		/* A C function has no mangled signature: its debug entry alone gives the return and parameter types. */
		int first = 1;
		dwarf_type_name(dw, &fd, out, 0);
		sb_printf(out, " %s(", name);
		for (pos = off + fd.len; pos < dwarf_next(&fd) && dwarf_die(dw, pos, &d); pos = dwarf_next(&d)) {
			Str t = {0};
			const char *fp;
			if (d.tag != 5)
				continue;
			dwarf_type_name(dw, &d, &t, 0);
			if (!first)
				sb_puts(out, ", ");
			first = 0;
			fp = t.s ? strstr(t.s, "(*)") : NULL;
			if (fp) {
				sb_putn(out, t.s, fp + 2 - t.s);
				sb_puts(out, die_name(&d));
				sb_puts(out, fp + 2);
			} else
				sb_printf(out, "%s %s", t.s ? t.s : "int", die_name(&d));
			sb_free(&t);
		}
		sb_puts(out, first ? "void)" : ")");
		sb_free(&decoded);
		sb_free(&ret);
		return;
	}
	if (depth || !off || !dwarf_die(dw, off, &fd)) {
		sb_printf(out, "%s%s", !strncmp(f->name, "__dt__", 6) || !strncmp(f->name, "__ct__", 6) ?
		          "" : "/* incomplete */ ", name);
		sb_free(&decoded);
		sb_free(&ret);
		return;
	}
	for (pos = off + fd.len; pos < dwarf_next(&fd) && dwarf_die(dw, pos, &d); pos = dwarf_next(&d)) {
		if (d.tag != 5)
			continue;
		if (!strcmp(die_name(&d), "this"))
			self = 1;
		else {
			params = xrealloc(params, (n + 1) * sizeof *params);
			types = xrealloc(types, (n + 1) * sizeof *types);
			memset(types + n, 0, sizeof *types);
			dwarf_type_name(dw, &d, types + n, 0);
			params[n++] = die_name(&d);
		}
	}
	if (!self && strncmp(f->name, "__ct__", 6) && strncmp(f->name, "__dt__", 6) &&
	    !strstr(close, " const") && (owner || (strstr(name, "::") && strstr(name, "::") < open)))
		sb_puts(out, "static ");
	if (strncmp(f->name, "__ct__", 6) && strncmp(f->name, "__dt__", 6) && strncmp(f->name, "__op", 4)) {
		if (ret.len)
			sb_puts(out, ret.s);
		else
			dwarf_type_name(dw, &fd, out, 0);
		sb_putc(out, ' ');
	}
	for (p = name; p < open; p++) {
		if (*p == ' ' && p - name >= 8 && !memcmp(p - 8, "operator", 8) && strchr("+-*/%!=<>&|^~[]()", p[1]))
			continue;
		sb_putc(out, *p);
	}
	sb_putc(out, '(');
	for (p = open + 1; p < close; p++) {
		if (!depth && (p == open + 1 || p[-1] == ',') && strncmp(p, "...", 3))
			remaining++;
		depth += (*p == '<' || *p == '(') - (*p == '>' || *p == ')');
	}
	depth = 0;
	for (arg = open + 1; arg < close; arg = p + 1) {
		const char *param = "";
		const char *fp = strstr(arg, "(*)");
		for (p = arg; p < close; p++) {
			if (!depth && *p == ',')
				break;
			if (*p == '<' || *p == '(')
				depth++;
			if (*p == '>' || *p == ')')
				depth--;
		}
		if (arg != open + 1)
			sb_puts(out, ", ");
		if (i < n && (remaining <= n - i || compatible(arg, p, types[i].s)))
			param = params[i++];
		remaining--;
		if (fp && fp < p) {
			sb_putn(out, arg, fp + 2 - arg);
			sb_puts(out, param);
			sb_putn(out, fp + 2, p - fp - 2);
		} else {
			sb_putn(out, arg, p - arg);
			if (*param && strncmp(arg, "...", 3))
				sb_printf(out, " %s", param);
		}
	}
	sb_puts(out, close);
	for (i = 0; i < n; i++)
		sb_free(types + i);
	free(types);
	free(params);
	sb_free(&decoded);
	sb_free(&ret);
}

int cw_demangle(const Func *f, Str *out)
{
	Str ret = {0};
	int ok = cw_signature(f, out, &ret);
	sb_free(&ret);
	return ok;
}
