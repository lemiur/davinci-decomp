/* Mechanical checks for the project's decomp-code-rules profile. Tokenize once,
 * retain source locations across files for declaration conflicts, then project
 * findings onto all copies of each recorded definition. */
#include "dvc.h"
#include <ctype.h>

typedef struct Token Token;
typedef struct File File;
typedef struct Scope Scope;
struct Token {
	char *s;
	int line;
	Token *pair, *block;
};
struct Scope {
	const char *name, *qualified;
	int first, last, original, helper, recorded;
};
typedef struct {
	char *note;
	int comment, directive, expected, seen;
	Scope *fn, *cls;
} Line;
struct File {
	char *path;
	Line *lines;
	Token *tokens;
	int n, header;
	Str owners;
	File *next;
};
typedef struct Decl {
	File *file;
	Token *name;
	char *key, *body;
	const char *kind;
	int conflict, mismatch;
	struct Decl *next;
} Decl;
typedef struct {
	File *file;
	int line, rule, advisory;
	const char *msg;
} Finding;
typedef struct EnumDef {
	File *file;
	Token *name, **elems;
	int nelems;
	struct EnumDef *next;
} EnumDef;
typedef struct {
	File *files;
	Decl *decls[1024];
	Finding *findings;
	int n, cap, advisory, test, expected;
	char *helpers;
	EnumDef *enums;
} Check;

#define IS(t, str) (!strcmp((t)->s, str))
#define ID(t) (isalpha((unsigned char)*(t)->s) || *(t)->s == '_')
#define DIGIT(t) isdigit((unsigned char)*(t)->s)
static int starts(const char *s, const char *prefix)
{
	return !strncmp(s, prefix, strlen(prefix));
}

static int evidence(const char *s, const char *tag)
{
	if (!s || !starts(s, tag))
		return 0;
	s += strlen(tag);
	return s[strspn(s, " \t\r")] != 0;
}

static int quirk(const char *s)
{
	return evidence(s, "BUG:") || evidence(s, "QUIRK:") || evidence(s, "R36:");
}

static int rule_number(const char *s, const char *tag)
{
	int r = 0;
	if (s && starts(s, tag))
		sscanf(s + strlen(tag), " R%d", &r);
	return r;
}

static void finding(Check *c, File *f, int line, int rule, int advisory, const char *msg)
{
	Line *l = &f->lines[line];
	if (advisory && (!c->advisory || rule_number(l->note, "RULE-EXCEPTION:") == rule))
		return;
	if (c->n == c->cap) {
		c->cap = c->cap ? c->cap * 2 : 64;
		c->findings = xrealloc(c->findings, sizeof(Finding) * c->cap);
	}
	c->findings[c->n++] = (Finding){f, line, rule, advisory, msg};
}

#define HIT(t, r, msg) finding(c, f, (t)->line, r, 0, msg)
#define ADVISE(t, r, msg) finding(c, f, (t)->line, r, 1, msg)

/* Leave lookaround sentinels on both ends. Directives are separate logical
 * lines, including backslash continuations. Do not discard conditional arms. */
static void tokenize(Check *c, File *f, char *src)
{
	int line = 1, bol = 1, directive = 0, n = 0, cap = 128;
	char *p;
	Token *stack = NULL, *block = NULL, *t;
	for (p = src; *p; p++)
		n += *p == '\n';
	f->lines = xcalloc(n + 3, sizeof(Line));
	f->tokens = (Token *)xcalloc(cap + 32, sizeof(Token)) + 16;
	for (p = src; *p;) {
		char *a = p++;
		int at = line;
		if (*a == '\n') {
			if (a == src || (a[-1] != '\\' && !(a - src >= 2 && a[-1] == '\r' && a[-2] == '\\'))) {
				directive = 0;
				bol = 1;
			}
			line++;
			continue;
		}
		if (isspace((unsigned char)*a))
			continue;
		if (*a == '/' && *p == '/') {
			Line *l = &f->lines[line];
			p++;
			p += strspn(p, " \t");
			l->note = xstrndup(p, strcspn(p, "\r\n"));
			l->comment = 1;
			if (c->test && (l->expected = rule_number(strstr(l->note, "expect:"), "expect:")) != 0)
				c->expected++;
			p += strcspn(p, "\n");
			continue;
		}
		if (*a == '/' && *p == '*') {
			p++;
			while (*p && !starts(p, "*/")) {
				if (*p++ == '\n') {
					line++;
					bol = 1;
					directive = 0;
				}
			}
			if (*p) p += 2;
			f->lines[line].comment = 1;
			continue;
		}
		if (bol && *a == '#') {
			char *q = p + strspn(p, " \t");
			directive = line;
			f->lines[line].directive = 1;
			if (starts(q, "if") && isspace((unsigned char)q[2])) {
				q += 2;
				q += strspn(q, " \t");
				if (*q == '0' && !isalnum((unsigned char)q[1]) && q[1] != '_')
					finding(c, f, line, 37, 1, "disabled #if 0 block");
			}
		}
		bol = 0;
		if (*a == '"' || *a == '\'') {
			while (*p && *p != *a) {
				if (*p == '\\' && p[1]) p++;
				if (*p++ == '\n') line++;
			}
			if (*p) p++;
		} else if (isalnum((unsigned char)*a) || *a == '_') {
			while (isalnum((unsigned char)*p) || *p == '_' || (isdigit((unsigned char)*a) && *p == '.'))
				p++;
		} else if ((*p == '=' && strchr("=!<>+-*/%&|^", *a)) ||
		           (*p == *a && strchr("+-:&|", *a)) || (*a == '-' && *p == '>'))
			p++;
		if (directive)
			continue;
		if (f->n == cap) {
			cap *= 2;
			f->tokens = (Token *)xrealloc(f->tokens - 16, (cap + 32) * sizeof(Token)) + 16;
		}
		f->tokens[f->n++] = (Token){xstrndup(a, p - a), at, NULL};
	}
	for (int i = 0; i < 16; i++) {
		f->tokens[i - 16] = (Token){"", 0, NULL};
		f->tokens[f->n + i] = (Token){"", line + 1, NULL};
	}
	for (t = f->tokens; *t->s; t++) {
		t->block = block;
		if (IS(t, "{")) block = t;
		if (IS(t, "}") && block) block = block->block;
		if (strchr("({[", *t->s)) {
			t->pair = stack;
			stack = t;
		} else if (stack && strchr(")}]", *t->s)) {
			t->pair = stack;
			stack = stack->pair;
			t->pair->pair = t;
		}
	}
	while (stack) {
		t = stack;
		stack = stack->pair;
		t->pair = NULL;
	}
}

static char *join(Token *a, Token *end)
{
	Str b = {0};
	for (; a < end; a++) {
		if (b.len) sb_putc(&b, ' ');
		sb_puts(&b, a->s);
	}
	return b.s ? b.s : xstrdup("");
}

static char *qualify(const char *prefix, const char *name)
{
	Str b = {0};
	if (prefix && *prefix) sb_printf(&b, "%s::", prefix);
	sb_puts(&b, name);
	return b.s;
}

/* Keep both locations. A conflicting declaration leaves both owners open. */
static void declare(Check *c, File *f, Token *name, char *key, const char *kind, char *body)
{
	int global = !strcmp(kind, "global");
	unsigned bucket = (unsigned)(fnv1a(key, strlen(key), 0) % 1024);
	Decl *d = xcalloc(1, sizeof *d);
	*d = (Decl){f, name, key, body, kind, 0, 0, c->decls[bucket]};
	for (Decl *p = d->next; p; p = p->next) {
		if (strcmp(p->key, key) || global != !strcmp(p->kind, "global"))
			continue;
		if (!global && strcmp(kind, p->kind)) {
			if (!p->mismatch) finding(c, p->file, p->name->line, 1, 0, "inconsistent type keyword");
			if (!d->mismatch) HIT(name, 1, "inconsistent type keyword");
			p->mismatch = d->mismatch = 1;
		} else if (body && p->body && (global || f != p->file) && (!global || strcmp(p->body, body))) {
			/* A type defined in two files is a copy (R1) even when the copies agree; a global's extern and its
			 * definition agree by design. */
			const char *msg = global              ? "conflicting global types" :
			                  strcmp(p->body, body) ? "different definitions of the same type" :
			                                          "the same type defined in two files";
			if (!p->conflict) finding(c, p->file, p->name->line, global ? 2 : 1, 0, msg);
			if (!d->conflict) HIT(name, global ? 2 : 1, msg);
			p->conflict = d->conflict = 1;
		}
	}
	c->decls[bucket] = d;
}

static int helper(Check *c, File *f, const char *name)
{
	Str key = {0};
	sb_printf(&key, "\n%s\t%s\t", f->path, name);
	int found = strstr(c->helpers, key.s) != NULL;
	sb_free(&key);
	return found;
}

static int control(Token *t)
{
	return IS(t, "if") || IS(t, "while") || IS(t, "for") || IS(t, "switch") || IS(t, "catch");
}

static int digits(const char *s)
{
	return strspn(s, "0123456789") == strlen(s);
}

static int padding(const char *s)
{
	return !strcmp(s, "_pad") || (starts(s, "pad") && digits(s + 3));
}

static int placeholder(const char *s)
{
	size_t n = strlen(s);
	if ((starts(s, "unk") && n > 3 && strspn(s + 3, "0123456789abcdefABCDEF") == n - 3) ||
	    (starts(s, "var") && n > 3 && digits(s + 3)) || starts(s, "field_") ||
	    starts(s, "param_") || starts(s, "local_") || starts(s, "sub_") || starts(s, "FUN_") || starts(s, "DAT_"))
		return 1;
	for (; n >= 6; s++, n--) {
		if (n <= 8 && strspn(s, "0123456789abcdefABCDEF") == n && strpbrk(s, "0123456789"))
			return 1;
		if (!isalpha((unsigned char)*s) && *s != '_') break;
	}
	return 0;
}

static int qualifier(Token *t)
{
	return IS(t, "const") || IS(t, "volatile") || IS(t, "signed") || IS(t, "unsigned") ||
	       IS(t, "long") || IS(t, "short") || IS(t, "register") || IS(t, "mutable");
}

static int builtin(Token *t)
{
	return IS(t, "int") || IS(t, "float") || IS(t, "double") || IS(t, "bool") ||
	       IS(t, "char") || IS(t, "short") || IS(t, "long") || IS(t, "unsigned") || IS(t, "signed");
}

/* Recognize simple object declarations only. In particular, expressions a * b
 * and a & b cannot be distinguished from declarations without a type table. */
static void object(Check *c, File *f, Token *a, Token *end, const char *prefix, Scope *cls, Token *limit)
{
	int local = limit != NULL, ext = IS(a, "extern"), internal = IS(a, "static"), alias = IS(a, "typedef");
	Token *type, *p, *base;
	if (ext || internal || alias) a++;
	if (ext && *a->s == '"') a++;
	if (!ID(a) || IS(a, "return") || IS(a, "delete") || IS(a, "goto") || IS(a, "throw") ||
	    IS(a, "else") || IS(a, "case") || IS(a, "using") || IS(a, "new") || IS(a, "friend") || IS(a, "virtual") || IS(a, "template"))
		return;
	type = p = a;
	while (qualifier(p)) p++;
	if (p == type || !builtin(p - 1) || builtin(p)) {
		if (!ID(p)) return;
		p++;
		while (IS(p, "::") && ID(p + 1)) p += 2;
	}
	while (IS(p, "const") || IS(p, "volatile")) p++;
	base = p;
	while (p < end) {
		Token *ptr = p, *name;
		while (IS(p, "*") || IS(p, "&") || IS(p, "const") || IS(p, "volatile")) p++;
		if (!ID(p)) return;
		name = p++;
		while (IS(p, "[") && p->pair) p = p->pair + 1;
		if (p != end && !IS(p, "=") && !IS(p, ",") && !IS(p, ":")) return;
		if (alias) {
			if (!local) declare(c, f, name, qualify(prefix, name->s), "typedef", join(type, name));
		} else if (cls && !local) {
			const char *note = f->lines[name->line].note;
			if (padding(name->s) && !(note && (evidence(note, "SDK:") || evidence(note, "file format:") || evidence(note, "DWARF:"))))
				HIT(name, 17, "padding member");
		} else if (!local || ext) {
			if (!internal) {
				char *b = join(type, base), *suffix = join(ptr, name);
				Str key = {0};
				sb_printf(&key, "%s %s", b, suffix);
				if (IS(name + 1, "[")) sb_puts(&key, "[]");
				declare(c, f, name, qualify(prefix, name->s), "global", key.s);
				free(b);
				free(suffix);
			}
		} else {
			int used = 0;
			for (Token *q = name + 1; q < limit; q++) {
				if (!IS(q, name->s)) continue;
				used = 1;
				if (base == type + 1 && ptr == name && IS(q - 1, ")") && IS(q - 2, type->s) && IS(q - 3, "("))
					ADVISE(q - 3, 19, "cast to variable's own type");
			}
			if (!used && (ptr == name || builtin(type) || builtin(base - 1) || isupper((unsigned char)*type->s)) &&
			    !quirk(f->lines[name->line].note))
				HIT(name, 17, "unused local");
		}
		while (p < end && !IS(p, ",")) {
			if (p->pair && p->pair > p) p = p->pair;
			p++;
		}
		if (p < end) p++;
	}
}

static void function(Check *c, File *f, Token *a, Token *name, Token *open)
{
	Scope *fn = xcalloc(1, sizeof *fn);
	fn->name = name->s;
	if (c->advisory) {
		for (Token *p = name + 1; p + 1 < open; p++) {
			if (!builtin(p) || !ID(p + 1)) continue;
			for (Token *q = open + 1; q < open->pair; q++)
				if (IS(q, "(") && IS(q + 1, p->s) && IS(q + 2, ")") && IS(q + 3, p[1].s))
					ADVISE(q, 19, "cast to parameter's own type");
		}
	}
	fn->first = a->line;
	fn->last = open->pair->line;
	fn->helper = helper(c, f, fn->name);
	for (int i = fn->first; i <= fn->last; i++) {
		Line *l = &f->lines[i];
		l->fn = fn;
		if (i <= open->line && l->note) {
			if (starts(l->note, "ORIGINAL-ASM") && !isalnum((unsigned char)l->note[12]) && l->note[12] != '_')
				fn->original = 1;
			if (starts(l->note, "MATCH-PENDING:")) {
				int r = rule_number(l->note, "MATCH-PENDING:");
				finding(c, f, i, r > 0 && r < 64 ? r : 17, 0, "MATCH-PENDING review marker");
			}
		}
	}
	if (!f->lines[a->line - 1].comment)
		ADVISE(a, 33, "missing function header comment");
}

/* Parse declarations at file/namespace/class depth. Skip nested parameter
 * lists and template arguments so 'template<class T>' never declares T. */
static void declarations(Check *c, File *f, Token *a, Token *end, const char *prefix, Scope *cls)
{
	while (a < end) {
		Token *p = a, *name = NULL, *args = NULL, *virt = NULL;
		if (IS(a, ";")) { a++; continue; }
		if (IS(a + 1, ":")) { a += 2; continue; }
		if (IS(p, "template") && IS(p + 1, "<")) {
			int depth = 1;
			p += 2;
			while (p < end && depth) {
				depth += IS(p, "<") - IS(p, ">");
				p++;
			}
		}
		Token *kind = p;
		if (IS(kind, "typedef") && (IS(p + 1, "struct") || IS(p + 1, "enum"))) kind = ++p;
		int record = IS(kind, "class") || IS(kind, "struct") || IS(kind, "enum") || IS(kind, "union");
		if ((record || IS(kind, "namespace")) && ID(kind + 1)) name = kind + 1;
		for (; p < end && !IS(p, ";") && !IS(p, "{"); p++) {
			if (IS(p, "virtual")) virt = p;
			if (IS(p, "(") && p->pair) {
				if (!args && !control(p - 1)) args = p;
				p = p->pair;
			}
		}
		if (p >= end) break;
		Token *close = IS(p, "{") ? p->pair : NULL;
		if (IS(p, "{") && !close) break;
		if (virt && args && (padding(args[-1].s) || (starts(args[-1].s, "dummy") && digits(args[-1].s + 5))))
			HIT(args - 1, 13, "padding virtual");
		if (record && name && (p == name + 1 || IS(name + 1, "<") || IS(name + 1, ":"))) {
			Token *keyend = name + 1;
			if (IS(keyend, "<"))
				while (keyend < p && !IS(keyend, ":")) keyend++;
			char *key = qualify(prefix, join(name, keyend));
			declare(c, f, name, key, kind->s, close ? join(keyend, close + 1) : NULL);
			if (close && IS(kind, "enum") && p == name + 1) {
				/* An enumerator is a name after '{' or ',' and before ',', '=' or '}'. */
				EnumDef *e = xcalloc(1, sizeof *e);
				e->file = f;
				e->name = name;
				e->elems = xcalloc((size_t)(close - p) + 1, sizeof *e->elems);
				for (Token *q = p + 1; q < close; q++)
					if (ID(q) && (IS(q - 1, "{") || IS(q - 1, ",")) && (IS(q + 1, ",") || IS(q + 1, "=") || IS(q + 1, "}")))
						e->elems[e->nelems++] = q;
				e->next = c->enums;
				c->enums = e;
			}
			if (close && !IS(kind, "enum")) {
				Scope *scope = xcalloc(1, sizeof *scope);
				scope->name = name->s;
				scope->qualified = qualify(prefix, name->s);
				for (int i = p->line; i <= close->line; i++) f->lines[i].cls = scope;
				declarations(c, f, p + 1, close, key, scope);
			}
		} else if (close && IS(kind, "namespace")) {
			declarations(c, f, p + 1, close, qualify(prefix, name ? name->s : f->path), NULL);
		} else if (close && args) {
			Token *id = args - 1;
			if (!ID(id) && IS(id - 1, "operator")) id--;
			function(c, f, a, id, p);
		} else if (close && IS(a, "extern") && *a[1].s == '"') {
			declarations(c, f, p + 1, close, prefix, cls);
		} else if (!args) {
			if (IS(a, "extern") && !f->header && !IS(a + 1, "template") && !IS(a + 1, "class"))
				HIT(a, 2, "global extern outside a header");
			object(c, f, a, p, prefix, cls, NULL);
		}
		a = (close ? close : p) + 1;
	}
}

static int operand(Token *p)
{
	return (ID(p) && !IS(p, "return") && !IS(p, "case") && !IS(p, "throw")) ||
	       DIGIT(p) || IS(p, ")") || IS(p, "]");
}

/* For a '{': 1 when it opens a named struct, union, class or enum body ("struct TInline {"), 2 when an anonymous
 * one ("union {", whose members belong to the enclosing scope), 0 for a block or a function body. */
static int aggregate_body(Token *open)
{
	Token *p = open - 1;
	int k;
	if (IS(p, "struct") || IS(p, "union") || IS(p, "class") || IS(p, "enum"))
		return 2;
	for (k = 0; k < 16 && (ID(p) || IS(p, "::") || IS(p, ":") || IS(p, ",")); k++, p--)
		if (IS(p, "struct") || IS(p, "union") || IS(p, "class") || IS(p, "enum"))
			return 1;
	return 0;
}

/* Whether a 'volatile' qualifies what a pointer points at ("volatile int* p": memory another processor writes), not
 * the declared object itself ("volatile int x", "int* volatile p": a carrier the compiler must keep). */
static int pointee_volatile(Token *t)
{
	int k;
	for (k = 1; k < 12; k++) {
		Token *q = t + k;
		if (IS(q, "*"))
			return 1;
		if (IS(q, ";") || IS(q, "=") || IS(q, ",") || IS(q, ")") || IS(q, "(") || IS(q, "[") || IS(q, "{"))
			return 0;
	}
	return 0;
}

static int statement_start(Token *p)
{
	if (IS(p - 1, ")") && p[-1].pair)
		return control(p[-1].pair - 1);
	return IS(p - 1, "{") || IS(p - 1, "}") || IS(p - 1, ";") ||
	       IS(p - 1, ":") || IS(p - 1, "else") || IS(p - 1, "do");
}

/* Start at the byte-pointer cast. Require a literal displacement and an
 * enclosing dereference, except for arithmetic on this itself. */
static int offset_cast(Token *p)
{
	int cpp = IS(p, "reinterpret_cast") && IS(p + 1, "<");
	if (!cpp && !IS(p, "(")) return 0;
	Token *q = p + (cpp ? 2 : 1);
	if (IS(q, "const")) q++;
	if (IS(q, "unsigned") && IS(q + 1, "char")) q++;
	if (!IS(q, "char") && !IS(q, "BYTE") && !IS(q, "u8")) return 0;
	if (!IS(q + 1, "*") || !IS(q + 2, cpp ? ">" : ")")) return 0;
	q += 3;
	int self = IS(q, "this");
	if (IS(q, "(") && q->pair) {
		self = IS(q + 1, "this");
		q = q->pair;
	} else if (!ID(q)) return 0;
	q++;
	while (IS(q, ")") && q->pair && q->pair < p) q++;
	if (!(IS(q, "+") || IS(q, "-")) || !DIGIT(q + 1)) return 0;
	if (self) return 1;
	q = p - 1;
	while (IS(q, "(")) q--;
	if (!IS(q - 1, "*")) return 0;
	if (IS(q, ">")) {
		q -= 2;
		while (ID(q) || IS(q, "::")) q--;
		if (!IS(q, "<") || !IS(q - 1, "reinterpret_cast")) return 0;
		q -= 2;
	} else if (IS(q, ")") && q->pair) q = q->pair - 1;
	else return 0;
	while (IS(q, "(")) q--;
	return IS(q, "*");
}

static void statements(Check *c, File *f)
{
	Token *limit = NULL;
	int parens = 0;
	for (Token *t = f->tokens; *t->s; t++) {
		Line *l = &f->lines[t->line];
		Scope *fn = l->fn;
		Token *prev = t - 1, *next = t + 1;
		int local = fn && limit && t < limit;
		if (fn && IS(t, "{") && t->pair && !local) {
			limit = t->pair;
			local = 1;
		}
		parens += IS(t, "(") - IS(t, ")");
		if (c->advisory && ID(t) && placeholder(t->s))
			ADVISE(t, 7, "open placeholder or address-like name");
		if (IS(t, "!") && IS(next, "!")) ADVISE(t, 19, "double negation");
		if (IS(t, "asm") || IS(t, "__asm") || IS(t, "__asm__") || IS(t, "INCLUDE_ASM")) {
			if (!fn || (!fn->original && !fn->helper)) HIT(t, 18, "inline assembly");
			if (IS(next, "{") && next->pair) t = next->pair;
			continue;
		}
		if (offset_cast(t)) HIT(t, 4, "fixed byte offset cast");
		if (IS(t, "volatile") && !IS(prev, ")") && (!IS(prev, "(") || control(t - 2)) &&
		    !IS(prev, "asm") && !IS(prev, "__asm__") &&
		    ((local && !pointee_volatile(t)) || !evidence(l->note, "volatile:")))
			HIT(t, 17, local ? "volatile local" : "volatile without evidence");
		if (!local) continue;
		if (IS(t, "extern")) {
			HIT(t, 2, "local extern");
			ADVISE(t, 25, "move local extern to header");
		}
		if (t->line != prev->line && l->note && !_strnicmp(l->note, "probe", 5) &&
		    !isalnum((unsigned char)l->note[5]))
			HIT(t, 17, "statement marked as probe");
		if (!quirk(l->note)) {
			if (IS(t, "if") && IS(next, "(") && next->pair && IS(next->pair + 1, "{") && IS(next->pair + 2, "}"))
				HIT(t, 17, "empty if block");
			if (IS(t, "else") && IS(next, "{") && IS(next + 1, "}"))
				HIT(t, 17, "empty else block");
			if (IS(t, ";") && !parens && statement_start(t) && !IS(prev, ":") && !IS(prev, "do") &&
			    !(IS(prev, "}") && prev->pair && (IS(prev->pair - 1, "=") || aggregate_body(prev->pair))) &&
			    !(IS(prev, ")") && prev->pair && (IS(prev->pair - 1, "for") || IS(prev->pair - 1, "while"))))
				HIT(t, 17, "bare semicolon");
			if (IS(t, "do") && IS(next, "{") && next->pair) {
				Token *q = next->pair + 1;
				if (IS(q, "while") && IS(q + 1, "(") && IS(q + 2, "0") && IS(q + 3, ")"))
					HIT(t, 17, "do while (0) outside a macro");
			}
			if (ID(t) && statement_start(t) && IS(next, "=") && IS(next + 1, t->s) && IS(next + 2, ";"))
				HIT(t, 17, "self-assignment");
			if (operand(prev) && ((IS(t, "+") && IS(next, "0")) || (IS(t, "*") && IS(next, "1"))) &&
			    !(IS(t, "+") && (IS(next + 1, "*") || IS(next + 1, "/") || IS(next + 1, "%"))))
				HIT(t, 17, "identity arithmetic");
		}
		if (ID(t) && ((!parens && statement_start(t)) || (IS(prev, "(") && IS(t - 2, "for")))) {
			Token *e = t;
			while (e < limit && !IS(e, ";") && !IS(e, "{") && !IS(e, "}")) e++;
			/* a local class's members are not locals; an anonymous union's are, of the enclosing block */
			Token *scope = t->block;
			while (scope && aggregate_body(scope) == 2)
				scope = scope->block;
			if (IS(e, ";") && !(scope && aggregate_body(scope) == 1))
				object(c, f, t, e, "", NULL, scope && scope->pair ? scope->pair : limit);
		}
	}
}


/* A common initial field alone proves nothing. Require two complete simple
 * records, a proper token prefix and a cast between those very pointer types. */
static Decl *plain_struct(Check *c, const char *name)
{
	unsigned bucket = (unsigned)(fnv1a(name, strlen(name), 0) % 1024);
	for (Decl *d = c->decls[bucket]; d; d = d->next)
		if (!strcmp(d->kind, "struct") && !strcmp(d->key, name) && d->body &&
		    starts(d->body, "{ ") && !strpbrk(d->body + 1, "({:"))
			return d;
	return NULL;
}

static void layout_views(Check *c)
{
	for (File *f = c->files; f; f = f->next) {
		for (Token *t = f->tokens; *t->s; t++) {
			if (!IS(t, "(") || !ID(t + 1) || !IS(t + 2, "*") || !IS(t + 3, ")") || !ID(t + 4))
				continue;
			Decl *dst = plain_struct(c, t[1].s);
			if (!dst) continue;
			for (Token *p = t - 1; p >= f->tokens && f->lines[p->line].fn == f->lines[t->line].fn; p--) {
				if (!IS(p, t[4].s) || !IS(p - 1, "*") || !ID(p - 2)) continue;
				Decl *src = plain_struct(c, p[-2].s);
				if (!src) break;
				const char *a = src->body, *b = dst->body;
				size_t n = strlen(a), m = strlen(b);
				if (n > m) {
					a = dst->body;
					b = src->body;
					n = m;
				}
				if (n > 3 && n < strlen(b) && a[n - 3] == ';' && !strncmp(a, b, n - 1))
					HIT(t, 1, "cast between a struct and a copy of its leading fields");
				break;
			}
		}
	}
}

/* Inspect replacement lists in isolation. Macro control flow (particularly
 * do/while wrappers) must never enter the function statement checker. */
static void macro_offsets(Check *c, File *f, char *src)
{
	int line = 1;
	for (char *a = src; *a; line++) {
		char *end = a + strcspn(a, "\n");
		if (f->lines[line].directive) {
			char *p = a + strspn(a, " \t");
			if (*p == '#') {
				p++;
				p += strspn(p, " \t");
				if (starts(p, "define") && isspace((unsigned char)p[6])) {
					while (*end && end > p && (end[-1] == '\\' || (end[-1] == '\r' && end[-2] == '\\'))) {
						end++;
						end += strcspn(end, "\n");
					}
					File macro = {0};
					Check isolated = {0};
					char *text = xstrndup(p + 6, end - p - 6);
					tokenize(&isolated, &macro, text);
					for (Token *t = macro.tokens; *t->s; t++)
						if (offset_cast(t))
							finding(c, f, line + t->line - 1, 4, 0, "fixed byte offset macro");
					for (int i = 0; i < macro.n; i++) free(macro.tokens[i].s);
					for (int i = 1; i < macro.tokens[macro.n].line; i++) free(macro.lines[i].note);
					free(macro.tokens - 16);
					free(macro.lines);
					free(text);
				}
			}
		}
		while (a < end) {
			if (*a == '\n') line++;
			a++;
		}
		if (*a) a++;
	}
}

static void scan_file(const char *path, void *ctx)
{
	Check *c = ctx;
	File *f = xcalloc(1, sizeof *f);
	Blob b;
	if (read_file(path, &b)) die("cannot read %s", path);
	f->path = path_rel(path);
	f->header = ends_with_ci(path, ".h") || ends_with_ci(path, ".hpp") || ends_with_ci(path, ".inl") ||
	            ends_with_ci(path, ".hh") || ends_with_ci(path, ".hxx");
	f->next = c->files;
	c->files = f;
	tokenize(c, f, (char *)b.data);
	macro_offsets(c, f, (char *)b.data);
	declarations(c, f, f->tokens, f->tokens + f->n, "", NULL);
	statements(c, f);
	free(b.data);
}

static void source(const char *path, void *ctx)
{
	static const char *ext[] = {".c", ".cpp", ".cc", ".cxx", ".h", ".hh", ".hpp", ".hxx", ".inl", NULL};
	for (int i = 0; ext[i]; i++)
		if (ends_with_ci(path, ext[i])) {
			scan_file(path, ctx);
			break;
		}
}

static void scan(Check *c, int argc, char **argv)
{
	Blob b;
	char *path = path_join(repo_root(), "config/rules.tsv");
	if (read_file(path, &b)) die("cannot read %s", path);
	c->helpers = (char *)b.data;
	if (c->test)
		walk_files(path_join(repo_root(), "tools/c/tests/rules"), source, c);
	else if (argc)
		for (int i = 0; i < argc; i++) {
			if (is_dir(argv[i])) walk_files(argv[i], source, c);
			else scan_file(argv[i], c);
		}
	else {
		walk_files(path_join(repo_root(), "src"), source, c);
		walk_files(path_join(repo_root(), "include"), source, c);
	}
}

static int tests(Check *c)
{
	int bad = 0;
	if (!c->expected) die("rules: missing fixtures or expectations");
	for (int i = 0; i < c->n; i++) {
		Finding *x = &c->findings[i];
		Line *l = &x->file->lines[x->line];
		if (l->expected == x->rule && !l->seen) l->seen = 1;
		else {
			printf("%s:%d: unexpected R%d %s\n", x->file->path, x->line, x->rule, x->msg);
			bad++;
		}
	}
	for (File *f = c->files; f; f = f->next)
		for (int i = 1; i < f->tokens[f->n].line; i++) {
			Line *l = &f->lines[i];
			if (l->expected && !l->seen) {
				printf("%s:%d: missing R%d\n", f->path, i, l->expected);
				bad++;
			}
		}
	printf("rules tests: %d expected, %d findings, %d errors\n", c->expected, c->n, bad);
	return bad != 0;
}

typedef struct {
	File *file;
	int first, last;
	u64 pending;
	int original;
} Range;

static Range *ranges(Check *c, const Target *t)
{
	Range *r = xcalloc(t->nfuncs, sizeof *r);
	const char *root = config_get("source_root");
	for (int i = 0; i < t->nfuncs; i++) {
		int n;
		const LineRow *rows = target_line_rows(t, i, &n);
		/* Archive members usually lack DWARF. For C functions use the
		 * linkage name within that member, never a basename across archives. */
		const Func *target = &t->funcs[i];
		if (!n && target->unit && !_strnicmp(target->unit, "lib/", 4)) {
			for (File *f = c->files; f; f = f->next) {
				if (_stricmp(unit_owner(f->path), target->unit)) continue;
				for (int j = 1; j < f->tokens[f->n].line; j++) {
					Scope *fn = f->lines[j].fn;
					if (!fn || strcmp(fn->name, target->name)) continue;
					r[i].file = f;
					r[i].first = fn->first;
					r[i].last = fn->last;
					r[i].original = fn->original;
					fn->recorded = 1;
					break;
				}
			}
		}
		if (!n || !rows->file) continue;
		char *path = xstrdup(rows->file);
		if (!_strnicmp(path, root, strlen(root))) {
			path_slashes(path);
			for (File *f = c->files; f; f = f->next)
				if (!_strnicmp(f->path, "src/", 4) && !_stricmp(f->path + 4, path + strlen(root))) {
					r[i].file = f;
					break;
				}
		}
		else {
			for (File *f = c->files; f; f = f->next)
				if (!_strnicmp(f->path, "src/lib/Metrowerks/", 19) && !_stricmp(path_base(path), path_base(f->path)))
					r[i].file = f;
		}
		free(path);
		if (!r[i].file) continue;
		r[i].first = r[i].last = (int)rows[0].line;
		for (int j = 1; j < n; j++) {
			int line = (int)rows[j].line;
			if (line < r[i].first) r[i].first = line;
			if (line > r[i].last) r[i].last = line;
		}
		File *f = r[i].file;
		if (r[i].first < f->tokens[f->n].line) {
			Scope *fn = f->lines[r[i].first].fn;
			r[i].original = fn && fn->original;
			if (fn) fn->recorded = 1;
		}
	}
	return r;
}

static int member(const Func *f, Scope *cls)
{
	const char *s = f->demangled;
	if (s) {
		size_t n = strlen(cls->qualified);
		return !strncmp(s, cls->qualified, n) && (starts(s + n, "::") || s[n] == '<');
	}
	const char *p = strstr(f->name, "__");
	if (!p) return 0;
	if (p == f->name) p = strstr(p + 2, "__");
	if (!p) return 0;
	char *end;
	unsigned long len = strtoul(p + 2, &end, 10);
	return len == strlen(cls->name) && !strncmp(end, cls->name, len);
}

/* A declaration in a header belongs to each unit that includes it, even if
 * the header has no executable rows of its own. */
static void header_units(const char *path, void *ctx)
{
	Finding *x = ctx;
	if (!ends_with_ci(path, ".cpp") && !ends_with_ci(path, ".c")) return;
	LineMap m = {0};
	Str out = {0}, flags = {0}, err = {0};
	flatten_unit(path, 0, &out, &flags, &err, &m);
	for (int j = 0; j < m.nfiles; j++)
		if (!_stricmp(m.files[j], x->file->path)) {
			char *rel = path_rel(path);
			sb_printf(&x->file->owners, "\t%s\t", unit_owner(rel));
			free(rel);
			break;
		}
	linemap_free(&m);
	sb_free(&out);
	sb_free(&flags);
	sb_free(&err);
}

static int owner(Finding *x, const Func *fn)
{
	File *f = x->file;
	if (!fn->unit || (_strnicmp(f->path, "src/", 4) && _strnicmp(f->path, "include/", 8))) return 0;
	if (!f->header) return !_stricmp(fn->unit, unit_owner(f->path));
	if (!f->owners.s) {
		sb_putc(&f->owners, '\t');
		walk_files(path_join(repo_root(), "src"), header_units, x);
	}
	Str key = {0};
	sb_printf(&key, "\t%s\t", fn->unit);
	int found = contains_ci(f->owners.s, key.s);
	sb_free(&key);
	return found;
}

static int covers(Range *r, Finding *x)
{
	if (r->file != x->file) return 0;
	if (r->first <= x->line && x->line <= r->last) return 1;
	/* A definition-line marker can precede the first statement row. */
	Scope *fn = x->file->lines[x->line].fn;
	return fn && fn->first <= r->first && r->last <= fn->last;
}

static const char **attribute(Check *c, const Target *t, int print)
{
	Range *r = ranges(c, t);
	const char **status = xcalloc(t->nfuncs, sizeof *status);
	int matches = 0, adv = 0, original = 0;
	for (int j = 0; j < c->n; j++) {
		Finding *x = &c->findings[j];
		Line *l = &x->file->lines[x->line];
		/* R1 definitions are declarations of the type itself, even if its
		 * opening brace shares the line. A cast in a function still uses its rows. */
		Scope *cls = x->rule == 1 ? NULL : l->cls;
		const char *scope = l->fn ? l->fn->name : cls ? cls->qualified : path_base(x->file->path);
		int width = INT32_MAX;
		for (int i = 0; i < t->nfuncs; i++)
			if (covers(&r[i], x) && r[i].last - r[i].first < width) {
				width = r[i].last - r[i].first;
				scope = t->funcs[i].demangled ? t->funcs[i].demangled : t->funcs[i].name;
			}
		if (!x->advisory && x->rule > 0 && x->rule < 64) {
			for (int i = 0; i < t->nfuncs; i++) {
				int applies = width != INT32_MAX ? covers(&r[i], x) && r[i].last - r[i].first == width :
				              l->fn ? 0 : cls ? member(&t->funcs[i], cls) : owner(x, &t->funcs[i]);
				if (applies) r[i].pending |= (u64)1 << x->rule;
			}
		}
		if (print)
			printf("%s:%d: R%d [%s] %s: %s\n", x->file->path, x->line, x->rule,
			       x->advisory ? "advisory" : "match", scope, x->msg);
		if (x->advisory) adv++;
		else matches++;
	}
	for (int i = 0; i < t->nfuncs; i++) {
		status[i] = "ok";
		if (r[i].original) {
			status[i] = "asm";
			original++;
			if (print) printf("ORIGINAL-ASM %08x %s\n", t->funcs[i].addr, t->funcs[i].name);
		} else if (r[i].pending) {
			Str s = {0};
			for (int k = 1; k < 64; k++)
				if (r[i].pending & ((u64)1 << k)) sb_printf(&s, "%sR%d", s.len ? "," : "pending:", k);
			status[i] = s.s;
		}
	}
	if (print) {
		/* Explicit paths may be outside the recorded tree. */
		for (File *f = c->files; f; f = f->next)
			for (int line = 1; line < f->tokens[f->n].line; line++) {
				Scope *fn = f->lines[line].fn;
				if (fn && fn->first == line && fn->original && !fn->recorded) {
					printf("ORIGINAL-ASM %s:%d %s\n", f->path, line, fn->name);
					original++;
				}
			}
		printf("rules: %d match, %d advisory, %d original assembly\n", matches, adv, original);
	}
	free(r);
	return status;
}

const char **rules_scan(const Target *t)
{
	Check c = {0};
	scan(&c, 0, NULL);
	layout_views(&c);
	const char **status = attribute(&c, t, 0);
	for (int i = 0; i < t->nfuncs; i++)
		if (unit_assembly(t->funcs[i].unit))
			status[i] = "asm";
	return status;
}

/* R7: an enumerator that a source enum defines, where no enum of that name in the debug info records it, is an
 * invented name. Enums are matched by name across every unit's copy, so a nested enum's short name is enough. */
typedef struct {
	char **slot;
	u64 mask;
} NameSet;

static int nameset_find(NameSet *s, const char *a, const char *b, int add)
{
	char key[512];
	snprintf(key, sizeof key, "%s\x01%s", a, b);
	for (u64 i = fnv1a(key, strlen(key), 0) & s->mask;; i = (i + 1) & s->mask) {
		if (!s->slot[i]) {
			if (add) s->slot[i] = xstrdup(key);
			return 0;
		}
		if (!strcmp(s->slot[i], key)) return 1;
	}
}

static void enum_check(Check *c, const Target *t)
{
	Dwarf dw;
	Die d;
	u32 off = 0, vals[1024];
	const char *names[1024];
	NameSet s = {0};
	if (!c->enums) return;
	s.mask = ((u64)1 << 20) - 1;
	s.slot = xcalloc((size_t)s.mask + 1, sizeof *s.slot);
	dwarf_init(&dw, t);
	while (off + 4 <= dw.n) {
		int len = dwarf_die(&dw, off, &d), n;
		if (len <= 0) break;
		if (d.tag == 0x04 && *die_name(&d) && (n = dwarf_enum_elements(&d, names, vals, 1024)) >= 0) {
			nameset_find(&s, die_name(&d), "", 1);
			for (int i = 0; i < n; i++) nameset_find(&s, die_name(&d), names[i], 1);
		}
		off += (u32)len;
	}
	for (EnumDef *e = c->enums; e; e = e->next) {
		if (!nameset_find(&s, e->name->s, "", 0)) continue;
		for (int i = 0; i < e->nelems; i++)
			if (!nameset_find(&s, e->name->s, e->elems[i]->s, 0)) {
				Str m = {0};
				sb_printf(&m, "enumerator %s is not in the debug info's enum %s (dvc type %s)", e->elems[i]->s,
				          e->name->s, e->name->s);
				finding(c, e->file, e->elems[i]->line, 7, 1, m.s);
			}
	}
}

int cmd_rules(int argc, char **argv)
{
	Check c = {0};
	int strict = 0, n = 0;
	for (int i = 2; i < argc; i++) {
		if (!strcmp(argv[i], "--strict")) strict = 1;
		else if (!strcmp(argv[i], "--advisory")) c.advisory = 1;
		else if (!strcmp(argv[i], "--test")) c.test = 1;
		else if (*argv[i] == '-') die("unknown rules option: %s", argv[i]);
		else argv[n++] = argv[i];
	}
	if (c.test && (n || c.advisory || strict)) die("usage: dvc rules --test");
	scan(&c, n, argv);
	layout_views(&c);
	if (c.test) return tests(&c);
	{
		Target *t = target_load();
		if (c.advisory) enum_check(&c, t);
		attribute(&c, t, 1);
	}
	for (int i = 0; strict && i < c.n; i++)
		if (!c.findings[i].advisory) return 1;
	return 0;
}
