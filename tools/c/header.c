/* Draft declarations. Keep facts (member offsets, sizes and slot targets)
 * separate from inference (where a missing pointer fits). */
#include "dvc.h"
#include <ctype.h>

typedef struct {
	u32 offset, size;
	int base;
	const char *name;
	Str type, suffix;
} Field;

typedef struct {
	const char *file, *kind;
	u32 size;
	Field *fields;
	int n;
} Layout;

typedef struct {
	const char *name;
	Layout *layouts;
	int n;
} Class;

static void insert_field(Layout *l, Field field)
{
	int i = l->n++;
	l->fields = xrealloc(l->fields, l->n * sizeof field);
	while (i && l->fields[i - 1].offset > field.offset) {
		l->fields[i] = l->fields[i - 1];
		i--;
	}
	l->fields[i] = field;
}

static int same_layout(const Layout *a, const Layout *b)
{
	int i;
	if (a->size != b->size || a->n != b->n)
		return 0;
	for (i = 0; i < a->n; i++) {
		const Field *x = a->fields + i, *y = b->fields + i;
		if (x->offset != y->offset || x->size != y->size || x->base != y->base ||
		    strcmp(x->name, y->name) || strcmp(x->type.s, y->type.s) ||
		    strcmp(x->suffix.s ? x->suffix.s : "", y->suffix.s ? y->suffix.s : ""))
			return 0;
	}
	return 1;
}

static void add_layout(Class *c, const Dwarf *dw, const Die *td, const char *file)
{
	const Attr *size = die_attr(td, 0xb6);
	Layout l = {0};
	Die d;
	u32 p;
	int i;
	if (!size || !size->val)
		return;
	l.file = file;
	l.size = size->val;
	l.kind = dwarf_tag_name(td->tag);
	for (p = td->off + td->len; p < dwarf_next(td) && dwarf_die(dw, p, &d); p = dwarf_next(&d)) {
		Field field = {0};
		if (d.tag != 0xd && d.tag != 0x1c)
			continue;
		field.base = d.tag == 0x1c;
		field.name = die_name(&d);
		field.size = dwarf_field(dw, &d, &field.type, &field.suffix);
		if (!dwarf_member_offset(die_attr(&d, 0x23), &field.offset))
			field.offset = UINT32_MAX;
		insert_field(&l, field);
	}
	for (i = 0; i < c->n; i++) {
		if (same_layout(&l, c->layouts + i)) {
			for (i = 0; i < l.n; i++) {
				sb_free(&l.fields[i].type);
				sb_free(&l.fields[i].suffix);
			}
			free(l.fields);
			return;
		}
	}
	c->layouts = xrealloc(c->layouts, (c->n + 1) * sizeof l);
	c->layouts[c->n++] = l;
}

/* Collect type identifiers from types alone (before adding argument names). */
static void needs(Str *list, const char *text, const char *owner)
{
	static const char skip[] = " void bool char signed unsigned short int long float double const volatile static virtual ";
	while (text && *text) {
		const char *start = text;
		Str key = {0};
		if (!isalpha((unsigned char)*text) && *text != '_') {
			text++;
			continue;
		}
		while (isalnum((unsigned char)*text) || *text == '_' || *text == ':')
			text++;
		sb_printf(&key, " %.*s ", (int)(text - start), start);
		if (!strstr(skip, key.s) && !(strlen(owner) == (size_t)(text - start) && !strncmp(start, owner, text - start)) &&
		    !strstr(list->s, key.s))
			sb_puts(list, key.s + 1);
		sb_free(&key);
	}
}

static int method(const Func *f, const char *owner)
{
	const char *s = f->demangled;
	size_t n = strlen(owner);
	return s && !strncmp(s, owner, n) && !strncmp(s + n, "::", 2) &&
	       strcspn(s + n + 2, ":(<") == strcspn(s + n + 2, "(<") && strchr(s, '(');
}

static void declare_method(Str *out, Str *deps, const Dwarf *dw, const FunctionDie *info,
                           const Func *f, const char *owner, int slot)
{
	Str sig = {0};
	const char *args = strchr(f->demangled, '(');
	Die fd;
	if (info->off && dwarf_die(dw, info->off, &fd)) {
		Str ret = {0};
		dwarf_type_name(dw, &fd, &ret, 0);
		needs(deps, ret.s, owner);
		sb_free(&ret);
	}
	needs(deps, args, owner);
	dwarf_signature(dw, info->off, f, owner, &sig);
	/* Optimized inline bodies can lack even the implicit this DIE. */
	sb_printf(out, "\t%s%s;", slot >= 0 ? "virtual " : "",
	          slot >= 0 && !strncmp(sig.s, "static ", 7) ? sig.s + 7 : sig.s);
	if (slot >= 0)
		sb_printf(out, " // slot %d (+0x%x)", slot, 8 + 4 * slot);
	sb_putc(out, '\n');
	sb_free(&sig);
}

static void virtuals(Str *out, Str *deps, const Target *t, const Dwarf *dw, const FunctionDie *index,
                     const char *owner, const VTable *vt, int *seen)
{
	int i;
	for (i = 2; i < vt->count; i++) {
		const VSlot *s = vt->slots + i;
		const Func *f = target_func_at(t, s->word);
		if (f && method(f, owner)) {
			declare_method(out, deps, dw, index + (f - t->funcs), f, owner, i - 2);
			seen[f - t->funcs] = 1;
		} else if (s->word)
			sb_printf(out, "\t// slot %d (+0x%x) %s\n", i - 2, 4 * i, s->name ? s->name : "unresolved");
		else
			sb_printf(out, "\t// slot %d (+0x%x) null\n", i - 2, 4 * i);
	}
}

static void render(Str *out, const Target *t, const Dwarf *dw, const FunctionDie *index,
                   const char *name, const Layout *l, const VTable *vt)
{
	Str body = {0}, deps = {0};
	int *seen = xcalloc(t->nfuncs, sizeof *seen);
	int i, bases = 0, inherited = 0, pending = vt->count != 0;
	u32 cursor = 0;
	sb_putc(&deps, ' ');
	sb_printf(&body, "%s %s", l->kind, name);
	for (i = 0; i < l->n; i++) {
		const Field *f = l->fields + i;
		needs(&deps, f->type.s, name);
		if (f->base) {
			VTable base;
			sb_printf(&body, "%spublic %s", bases++ ? ", " : " : ", f->type.s);
			if (vtable_read(t, f->type.s, &base)) {
				inherited = 1;
				free(base.slots);
			}
		}
	}
	sb_printf(&body, " // size 0x%x, %s\n{\n", l->size, l->file);
	for (i = 0; i <= l->n; i++) {
		const Field *f = i == l->n ? NULL : l->fields + i;
		u32 next = f ? f->offset : l->size;
		if (next == UINT32_MAX)
			next = cursor;
		if (pending && (inherited || next >= ((cursor + 3) & ~3u) + 4 || !f)) {
			if (inherited)
				sb_puts(&body, "\t// vptr inherited\n");
			else {
				cursor = (cursor + 3) & ~3u;
				sb_printf(&body, "\t// inferred vptr +0x%x\n", cursor);
				cursor += 4;
			}
			virtuals(&body, &deps, t, dw, index, name, vt, seen);
			pending = 0;
		}
		if (next != cursor)
			sb_printf(&body, "\t// %s +0x%x..+0x%x\n", next > cursor ? "gap (possible padding)" : "overlap",
			          next > cursor ? cursor : next, next > cursor ? next : cursor);
		if (!f)
			break;
		if (f->base)
			sb_printf(&body, "\t// base %s", f->type.s);
		else
			sb_printf(&body, "\t%s %s%s; //", f->type.s, f->name, f->suffix.s ? f->suffix.s : "");
		if (f->offset == UINT32_MAX)
			sb_puts(&body, " offset unknown");
		else
			sb_printf(&body, " +0x%x", f->offset);
		if (!f->size)
			sb_puts(&body, " size unknown");
		sb_putc(&body, '\n');
		if (cursor < next + f->size)
			cursor = next + f->size;
	}
	for (i = 0; i < t->nfuncs; i++) {
		const Func *f = t->funcs + i;
		int j, first, n;
		if (seen[i] || !method(f, name))
			continue;
		n = target_lookup(t, f->name, &first);
		for (j = 0; j < n; j++)
			if (seen[t->names[first + j].func])
				break;
		if (j == n) {
			declare_method(&body, &deps, dw, index + i, f, name, -1);
			seen[i] = 1;
		}
	}
	deps.s[deps.len - 1] = 0;
	sb_printf(out, "// needs:%s\n%s};\n\n", deps.len > 1 ? deps.s : " (none)", body.s);
	free(seen);
	sb_free(&body);
	sb_free(&deps);
}

int cmd_header(int argc, char **argv)
{
	const char *path = NULL, *file = "?";
	Class *classes = xcalloc(argc, sizeof *classes);
	int i, j, n = 0, bad = 0;
	Target *t;
	Dwarf dw;
	Die d;
	FunctionDie *index;
	u32 pos = 0;
	Str out = {0};
	for (i = 2; i < argc; i++) {
		if (!strcmp(argv[i], "--out") && i + 1 < argc && !path)
			path = argv[++i];
		else if (*argv[i] == '-')
			die("usage: dvc header <Class>... [--out <file>]");
		else
			classes[n++].name = argv[i];
	}
	if (!n)
		die("usage: dvc header <Class>... [--out <file>]");
	t = target_load();
	dwarf_init(&dw, t);
	index = dwarf_functions(t, &dw);
	while (dwarf_die(&dw, pos, &d)) {
		if (d.tag == 0x11)
			file = die_name(&d);
		else if (d.tag == 2 || d.tag == 0x13 || d.tag == 0x17)
			for (i = 0; i < n; i++)
				if (!strcmp(classes[i].name, die_name(&d)))
					add_layout(classes + i, &dw, &d, file);
		pos += d.len;
	}
	for (i = 0; i < n; i++) {
		Class *c = classes + i;
		VTable vt;
		if (!c->n) {
			warn("no sized definition of %s", c->name);
			bad = 1;
			continue;
		}
		vtable_read(t, c->name, &vt);
		if (c->n > 1)
			sb_printf(&out, "// %s: %d distinct layouts\n", c->name, c->n);
		for (j = 0; j < c->n; j++)
			render(&out, t, &dw, index, c->name, c->layouts + j, &vt);
		free(vt.slots);
	}
	if (path && out.len) {
		if (write_file(path, out.s, out.len))
			die("cannot write %s", path);
	} else if (out.len)
		fputs(out.s, stdout);
	return bad;
}
