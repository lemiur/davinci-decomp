/* R13: compare the compiler's .vtables against the linked main segment. */
#include "dvc.h"

/* Read match.c's bytes object only when its complete cache key agrees. */
static void load_object(const char *path, Elf *e)
{
	Str text = {0}, flags = {0}, err = {0}, obj = {0}, key = {0};
	Blob b, old = {0};
	char *rel = path_rel(path);
	const char *compiler = unit_compiler(path, &flags);
	u64 h;
	char hash[32];
	if (!file_exists(path) || flatten_unit(path, 1, &text, &flags, &err, NULL))
		die("%s: %s", path, err.s ? err.s : "cannot read source");
	if (err.len)
		fprintf(stderr, "%s", err.s);
	h = fnv1a(text.s, text.len, 0);
	h = fnv1a(compiler, strlen(compiler), h);
	h = fnv1a(flags.s, flags.len, h);
	sprintf(hash, "%016llx\n", (unsigned long long)h);
	sb_printf(&obj, "%s/build/obj/%s.o", repo_root(), rel);
	sb_printf(&key, "%s.key", obj.s);
	if (read_file(key.s, &old) || old.size != strlen(hash) || memcmp(old.data, hash, old.size) ||
	    read_file(obj.s, &b)) {
		sb_clear(&err);
		if (compile_with(compiler, text.s, text.len, flags.s, &b, &err))
			die("%s: %s", path, err.s ? err.s : "compile failed");
	}
	if (elf_parse(e, b, path))
		die("bad object for %s", path);
	free(old.data);
	free(rel);
	sb_free(&text);
	sb_free(&flags);
	sb_free(&err);
	sb_free(&obj);
	sb_free(&key);
}

static const Sym *retail_table(const Target *t, const char *name, const char *unit)
{
	int first, i, n = target_syms_named(t, name, &first);
	const Sym *best = NULL;
	for (i = 0; i < n; i++) {
		const Sym *s = &t->elf.sym[t->symidx[first + i]];
		const DataEnt *m = target_map_at(t, s->value);
		if (!s->size || s->shndx != t->main_sec)
			continue;
		if (m && !_stricmp(m->unit, unit))
			return s;
		best = s;
	}
	return best;
}

/* Linked words already contain the target address. Object R_32 words hold an addend. */
static void describe_word(Str *out, const Elf *e, const Rel *rels, int n, u32 addr, const u8 *p, int linked)
{
	int lo = 0, hi = n;
	u32 w;
	memcpy(&w, p, 4);
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (rels[mid].offset < addr)
			lo = mid + 1;
		else
			hi = mid;
	}
	if (lo < n && rels[lo].offset == addr) {
		const Rel *r = rels + lo;
		if (r->type != 2)
			sb_printf(out, "%s ", reloc_type_name(r->type));
		sb_puts(out, elf_sym_name(e, r->sym));
		if (linked && r->sym < (u32)e->nsym)
			w -= e->sym[r->sym].value;
		if (w)
			sb_printf(out, "+0x%x", w);
	} else
		sb_printf(out, "0x%08x", w);
}

static int compare_table(const Target *t, const Rel *mainrels, int nr, const Sym *ret,
                         const Elf *e, const Sym *obj, const char *name)
{
	const Shdr *sec = &e->sec[obj->shndx];
	const u8 *p = ret ? target_bytes(t, ret->value, ret->size) : NULL;
	u32 k;
	int no, different;
	Rel *rels;
	Str diff = {0};
	if (!p || obj->size < 8 || ret->size < 8 || (obj->size | ret->size) % 4 ||
	    (u64)obj->value + obj->size > sec->size) {
		printf("DIFF %s: %s\n", name, !p ? "no retail table" : "invalid vtable extent");
		return 1;
	}
	rels = elf_rels(e, obj->shndx, &no);
	for (k = 0; k < obj->size || k < ret->size; k += 4) {
		Str a = {0}, b = {0};
		if (k < obj->size)
			describe_word(&a, e, rels, no, obj->value + k, e->b.data + sec->offset + obj->value + k, 0);
		else
			sb_puts(&a, "<missing>");
		if (k < ret->size)
			describe_word(&b, &t->elf, mainrels, nr, ret->value + k, p + k, 1);
		else
			sb_puts(&b, "<missing>");
		if (strcmp(a.s, b.s))
			sb_printf(&diff, "  +%04x %s[%u] %s -> %s\n", k, k < 8 ? "head" : "slot",
			          k < 8 ? k / 4 : k / 4 - 2, a.s, b.s);
		sb_free(&a);
		sb_free(&b);
	}
	printf("%s %s @%08x slots %u/%u (object -> retail)\n%s", diff.len ? "DIFF" : "OK", name,
	       ret->value, obj->size / 4 - 2, ret->size / 4 - 2, diff.s ? diff.s : "");
	different = diff.len != 0;
	sb_free(&diff);
	free(rels);
	return different;
}

static int class_matches(const char *filter, const char *name, const char *symbol)
{
	size_t len = strlen(filter);
	char *end;
	unsigned long size;
	if (!strcmp(filter, symbol) || (!strncmp(name, filter, len) && !strcmp(name + len, "::__vt")))
		return 1;
	/* A new class can be absent from the map and still needs a DIFF. */
	size = strtoul(symbol + 6, &end, 10);
	return size == len && !strcmp(end, filter);
}

int cmd_vtables(int argc, char **argv)
{
	Elf e;
	Target *t;
	int n = 0, bad = 0, nr, i;
	Rel *rels;
	if (argc != 3 && (argc != 5 || strcmp(argv[3], "--class")))
		die("usage: dvc vtables <src/...cpp> [--class <Name>]");
	char *rel = path_rel(argv[2]);
	load_object(argv[2], &e);
	t = target_load();
	rels = elf_rels(&t->elf, t->main_sec, &nr);
	for (i = 0; i < e.nsym; i++) {
		const Sym *s = &e.sym[i], *ret;
		const DataEnt *m;
		const char *name;
		if (!s->size || !s->shndx || s->shndx >= e.nsec || strncmp(s->name, "__vt__", 6))
			continue;
		ret = retail_table(t, s->name, unit_owner(rel));
		m = ret ? target_map_at(t, ret->value) : NULL;
		name = m ? m->name : s->name;
		if (argc == 5 && !class_matches(argv[4], name, s->name))
			continue;
		n++;
		bad += compare_table(t, rels, nr, ret, &e, s, name);
	}
	free(rel);
	if (!n)
		printf("%s: no vtables emitted%s%s\n", argv[2], argc == 5 ? " for " : "", argc == 5 ? argv[4] : "");
	return bad || (!n && argc == 5);
}
