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

/* Linked words already contain the target address. Object R_32 words hold an addend. */
static void describe_word(Str *out, const Elf *e, const Rel *rels, int n, u32 addr, u32 w, int linked)
{
	int lo = 0, hi = n;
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

static int compare_table(const Target *t, const VTable *vt,
                         const Elf *e, const Sym *obj, const char *name)
{
	const Shdr *sec = &e->sec[obj->shndx];
	const Sym *ret = vt->sym;
	u32 k;
	int no, different;
	Rel *rels;
	Str diff = {0};
	if (!ret || obj->size < 8 || ret->size < 8 || (obj->size | ret->size) % 4 ||
	    (u64)obj->value + obj->size > sec->size) {
		printf("DIFF %s: %s\n", name, !ret ? "no retail table" : "invalid vtable extent");
		return 1;
	}
	rels = elf_rels(e, obj->shndx, &no);
	for (k = 0; k < obj->size || k < ret->size; k += 4) {
		Str a = {0}, b = {0};
		if (k < obj->size) {
			u32 w;
			memcpy(&w, e->b.data + sec->offset + obj->value + k, 4);
			describe_word(&a, e, rels, no, obj->value + k, w, 0);
		} else
			sb_puts(&a, "<missing>");
		if (k < ret->size)
			describe_word(&b, &t->elf, t->rels, t->nrels, ret->value + k, vt->slots[k / 4].word, 1);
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
	int n = 0, bad = 0, i;
	if (argc != 3 && (argc != 5 || strcmp(argv[3], "--class")))
		die("usage: dvc vtables <src/...cpp> [--class <Name>]");
	load_object(argv[2], &e);
	t = target_load();
	object_retail_names(&e, argv[2], t);
	for (i = 0; i < e.nsym; i++) {
		const Sym *s = &e.sym[i];
		VTable vt;
		const DataEnt *m;
		const char *name;
		if (!s->size || !s->shndx || s->shndx >= e.nsec || strncmp(s->name, "__vt__", 6))
			continue;
		vtable_read(t, s->name, &vt);
		m = vt.sym ? target_map_at(t, vt.sym->value) : NULL;
		name = m ? m->name : s->name;
		if (argc != 5 || class_matches(argv[4], name, s->name)) {
			n++;
			bad += compare_table(t, &vt, &e, s, name);
		}
		free(vt.slots);
	}
	if (!n)
		printf("%s: no vtables emitted%s%s\n", argv[2], argc == 5 ? " for " : "", argc == 5 ? argv[4] : "");
	return bad || (!n && argc == 5);
}
