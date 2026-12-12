/* CodeWarrior's function assembler emits EE instructions and branch relocations.
 * It accepts only constants for lui/addiu. Keep %hi/%lo operands as MIPS REL
 * records, using the source symbol and the instruction's section offset. */
#include "dvc.h"

int assemble_ee(const char *path, Blob *obj, AsmLine **lines, int *count)
{
	Blob b;
	Str code = {0}, flags = {0}, error = {0};
	const char *compiler = unit_compiler(path, &flags);
	char *fn = NULL, *p, *next;
	u32 off = 0, row = 1;
	if (read_file(path, &b))
		return -1;
	sb_puts(&code, "extern \"C\" {\n");
	for (p = (char *)b.data; p; p = next, row++) {
		next = strchr(p, '\n');
		if (next)
			*next++ = 0;
		p += strspn(p, " \t");
		if (row <= 40 && !strncmp(p, "// flags:", 9))
			sb_puts(&flags, p + 9);
		char *comment = strstr(p, "//");
		if (comment)
			*comment = 0;
		size_t len = strcspn(p, "\r#");
		while (len && (p[len-1] == ' ' || p[len-1] == '\t'))
			len--;
		p[len] = 0;
		if (!len)
			continue;
		if (!strncmp(p, ".extern ", 8))
			sb_printf(&code, "void %s();\n", p + 8);
		else if (!strncmp(p, ".ent ", 5) && !fn) {
			fn = p + 5;
			off = 0;
			sb_printf(&code, "asm void %s() {\n", fn);
		} else if (fn && !strncmp(p, ".end ", 5) && !strcmp(fn, p + 5)) {
			fn = NULL;
			sb_puts(&code, "}\n");
		} else if (!fn || *p == '.')
			die("%s:%u: expected .extern, .ent or matching .end", path, row);
		else if (p[len-1] == ':') {
			if (strlen(fn) != len - 1 || strncmp(p, fn, len - 1))
				sb_printf(&code, "%s\n", p);
		} else {
			AsmLine line = {fn, NULL, row, off, 0};
			char *operand = strchr(p, '%');
			if (operand) {
				char *end = strchr(operand, ')');
				line.type = !strncmp(operand, "%hi(", 4) ? 5 : !strncmp(operand, "%lo(", 4) ? 6 : 0;
				if (!line.type || !end || end[1] || end == operand + 4)
					die("%s:%u: expected %%hi(symbol) or %%lo(symbol)", path, row);
				*end = 0;
				line.symbol = operand + 4;
				*operand = '0';
				operand[1] = 0;
			}
			*lines = xrealloc(*lines, sizeof **lines * (*count + 1));
			(*lines)[(*count)++] = line;
			off += 4;
			sb_printf(&code, "%s\n", p);
		}
	}
	if (fn || !*count)
		die("%s: incomplete assembly unit", path);
	sb_puts(&code, "}\n");
	int rc = compile_with(compiler, code.s, code.len, flags.s, obj, &error);
	if (rc)
		fprintf(stderr, "%s: %s\n", path, error.s ? error.s : "assembler failed");
	sb_free(&error);
	sb_free(&code);
	sb_free(&flags);
	return rc;
}

void assembly_rels(Elf *e, Rel **rels, int *counts, const Sym *fn, const AsmLine *line)
{
	int sec = fn->shndx, n = counts[sec], i = n;
	u32 offset = fn->value + line->off;
	Rel *rs = rels[sec] = xrealloc(rels[sec], sizeof *rs * (n + 1));
	while (i && rs[i-1].offset > offset) {
		rs[i] = rs[i-1];
		i--;
	}
	if (i && rs[i-1].offset == offset)
		die("duplicate assembly relocation in %s", fn->name);
	e->sym = xrealloc(e->sym, sizeof *e->sym * (e->nsym + 1));
	e->sym[e->nsym] = (Sym){line->symbol, 0, 0, 16, 0, 0};
	rs[i] = (Rel){offset, (u32)e->nsym++, line->type};
	counts[sec]++;
}
