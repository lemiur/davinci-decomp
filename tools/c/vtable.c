/* CodeWarrior tables in the boot ELF. Bound the walk by the symbol, never by a zero
 * word: abstract classes have holes and derived tables can contain secondary tables. */
#include "dvc.h"

int vtable_read(const Target *t, const char *key, VTable *vt)
{
	const Sym *sym = NULL;
	const u8 *bytes;
	int i, pass, by_addr = !_strnicmp(key, "0x", 2);
	size_t len = strlen(key);
	char *end;
	u32 addr = strtoul(key, &end, 16);
	memset(vt, 0, sizeof *vt);
	if (by_addr && (*end || !addr))
		return 0;
	/* A class name names its table exactly first; failing that, inside any namespace, anonymous ones included
	   ("@unnamed@StdGlobalIDStringTable_cpp@::TStringTable_Implementation"). */
	for (pass = 0; pass < 2 && !sym; pass++)
		for (i = 0; i < t->elf.nsym; i++) {
			const Sym *s = &t->elf.sym[i];
			if (strncmp(s->name, "__vt__", 6) || s->size < 8 || s->size % 4)
				continue;
			if (by_addr) {
				if (pass || s->value != addr)
					continue;
			} else if (strcmp(s->name, key)) {
				const DataEnt *m = target_map_at(t, s->value);
				size_t ml = m ? strlen(m->name) : 0;
				if (!m)
					continue;
				if (!pass ? strncmp(m->name, key, len) || strcmp(m->name + len, "::__vt") :
				            ml < len + 8 || strcmp(m->name + ml - 6, "::__vt") ||
				                strncmp(m->name + ml - 6 - len, key, len) || strncmp(m->name + ml - 8 - len, "::", 2))
					continue;
			} else if (pass)
				continue;
			if (sym && sym->value != s->value)
				die("ambiguous vtable %s at 0x%x and 0x%x, use an address", key, sym->value, s->value);
			sym = s;
		}
	if (!sym || !(bytes = target_bytes(t, sym->value, sym->size)))
		return 0;
	vt->sym = sym;
	vt->count = (int)(sym->size / 4);
	vt->slots = xcalloc(vt->count, sizeof *vt->slots);
	for (i = 0; i < vt->count; i++) {
		VSlot *s = &vt->slots[i];
		const Func *f;
		memcpy(&s->word, bytes + 4 * i, 4);
		if (i < 2 || !s->word)
			continue;
		f = target_func_at(t, s->word);
		if (f) {
			s->symbol = f->name;
			s->name = f->demangled;
		} else if (s->word >= 0x100000 && s->word < t->corec_base) {
			const DataEnt *m = target_map_at(t, s->word);
			int j;
			if (m)
				s->name = m->name;
			for (j = 0; j < t->elf.nsym; j++) {
				const Sym *fn = &t->elf.sym[j];
				if (fn->value == s->word && (fn->info & 15) == STT_FUNC) {
					s->symbol = fn->name;
					break;
				}
			}
		}
	}
	return 1;
}

int cmd_vtable(int argc, char **argv)
{
	VTable vt;
	int i;
	if (argc != 3)
		die("usage: dvc vtable <Class | __vt symbol | 0xaddress>");
	if (!vtable_read(target_load(), argv[2], &vt)) {
		printf("no vtable found for %s\n", argv[2]);
		return 1;
	}
	printf("%s at 0x%08x, %u bytes\nslot offset  word      symbol  demangled\n",
	       vt.sym->name, vt.sym->value, vt.sym->size);
	for (i = 0; i < vt.count; i++) {
		const VSlot *s = &vt.slots[i];
		if (i < 2)
			printf("head +0x%03x  %08x  %s\n", i * 4, s->word, i ? "offset" : "RTTI");
		else
			printf("%4d +0x%03x  %08x  %s%s%s\n", i - 2, i * 4, s->word,
			       s->symbol ? s->symbol : s->word ? "?" : "(null)",
			       s->name ? "  " : "", s->name ? s->name : "");
	}
	free(vt.slots);
	return 0;
}
