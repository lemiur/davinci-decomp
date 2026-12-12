/* Line tables: the overlay's (from the symbol ELF) and an object's (compiled with -g), per function, so a
 * unit can be checked line-faithful: every row (function offset, source line) equal. */
#include "dvc.h"

typedef struct {
	int func;
	u32 off, line, seq;
	const char *file;
} Row;

static LineRow *rows;
static int *first, *count;

static int cmp_row(const void *a, const void *b)
{
	const Row *x = a, *y = b;
	if (x->func != y->func)
		return x->func - y->func;
	if (x->off != y->off)
		return x->off < y->off ? -1 : 1;
	return x->seq < y->seq ? -1 : x->seq > y->seq;
}

static void build(const Target *t)
{
	Dwarf dw;
	Die d;
	u32 off = 0, seq = 0;
	Row *all = NULL;
	int n = 0, cap = 0, i;
	dwarf_init(&dw, t);
	while (off + 4 <= dw.n) {
		int len = dwarf_die(&dw, off, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x11) {
			const Attr *stmt = die_attr(&d, 0x0106), *sib = die_attr(&d, 0x0012);
			if (stmt && stmt->val + 8 <= dw.nline) {
				const u8 *L = dw.line + stmt->val;
				u32 total, base, q;
				memcpy(&total, L, 4);
				memcpy(&base, L + 4, 4);
				for (q = 8; q + 10 <= total && stmt->val + q + 10 <= dw.nline; q += 10) {
					u32 line, delta;
					const Func *f;
					memcpy(&line, L + q, 4);
					memcpy(&delta, L + q + 6, 4);
					if (!line || !(f = target_func_containing(t, base + delta)))
						continue;
					if (n == cap) {
						cap = cap ? cap * 2 : 1 << 16;
						all = xrealloc(all, sizeof *all * cap);
					}
					all[n].func = (int)(f - t->funcs);
					all[n].off = base + delta - f->addr;
					all[n].line = line;
					all[n].seq = seq++;
					all[n].file = die_name(&d);
					n++;
				}
			}
			if (sib && sib->val > off) {
				off = sib->val;
				continue;
			}
		}
		off += (u32)len;
	}
	qsort(all, n, sizeof *all, cmp_row);
	rows = xmalloc(sizeof *rows * (n + 1));
	first = xcalloc(t->nfuncs, sizeof *first);
	count = xcalloc(t->nfuncs, sizeof *count);
	for (i = 0; i < n; i++) {
		if (!count[all[i].func])
			first[all[i].func] = i;
		count[all[i].func]++;
		rows[i].off = all[i].off;
		rows[i].line = all[i].line;
		rows[i].file = all[i].file;
	}
	free(all);
}

const LineRow *target_line_rows(const Target *t, int func, int *n)
{
	if (!rows)
		build(t);
	*n = count[func];
	return rows + first[func];
}

static int cmp_linerow(const void *a, const void *b)
{
	const LineRow *x = a, *y = b;
	return x->off < y->off ? -1 : x->off > y->off;
}

/* An object's .line table for one function: base relocated to the function, rows relative to it. */
int object_line_rows(const u8 *tab, u32 size, u32 func_size, LineRow **out)
{
	u32 total, q;
	int n = 0;
	*out = NULL;
	if (size < 8)
		return 0;
	memcpy(&total, tab, 4);
	if (total > size)
		total = size;
	*out = xmalloc(sizeof **out * ((total - 8) / 10 + 1));
	for (q = 8; q + 10 <= total; q += 10) {
		u32 line, delta;
		memcpy(&line, tab + q, 4);
		memcpy(&delta, tab + q + 6, 4);
		if (!line || delta >= func_size)
			continue;
		(*out)[n].off = delta;
		(*out)[n].line = line;
		(*out)[n].file = NULL;
		n++;
	}
	/* insertion order is kept for rows at one offset: a stable sort */
	{
		int i, j;
		for (i = 1; i < n; i++) {
			LineRow r = (*out)[i];
			for (j = i; j > 0 && cmp_linerow(&(*out)[j - 1], &r) > 0; j--)
				(*out)[j] = (*out)[j - 1];
			(*out)[j] = r;
		}
	}
	return n;
}

int lines_compare(const LineRow *t, int nt, const LineRow *o, int no, char *msg, size_t n)
{
	int i;
	for (i = 0; i < nt && i < no; i++) {
		if (t[i].off != o[i].off || t[i].line != o[i].line) {
			snprintf(msg, n, "+0x%x line %u, ours +0x%x line %u", t[i].off, t[i].line, o[i].off, o[i].line);
			return 0;
		}
		if (t[i].file && o[i].file && _stricmp(path_base(t[i].file), path_base(o[i].file))) {
			snprintf(msg, n, "+0x%x is in %s, ours in %s", t[i].off, path_base(t[i].file), path_base(o[i].file));
			return 0;
		}
	}
	if (nt != no) {
		if (i < nt)
			snprintf(msg, n, "+0x%x line %u, ours has no more rows", t[i].off, t[i].line);
		else
			snprintf(msg, n, "ours has an extra row +0x%x line %u", o[i].off, o[i].line);
		return 0;
	}
	snprintf(msg, n, "lines ok");
	return 1;
}
