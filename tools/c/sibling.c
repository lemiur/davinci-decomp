/* dvc shh: the Silent Hill: Homecoming project's source for a function's namesake.
 *
 * SHH (lemiur/shh-decomp, CC0) is a matching decompilation of a later build of the same engine (PC, 2008). Its
 * source marks each function with "// FUNCTION: SHH 0x<VA>", trailing on the definition line, or on a line of
 * its own followed by a decorated name ("??1TFoo@@QAE@XZ") or "static Name". Its config/ledger.tsv gives each
 * VA's status. A DVC function is paired with SHH functions of the same qualified name (parameters, template
 * arguments and spaces dropped), and candidates are ranked by their parameter types.
 *
 * The result is a draft and a hint about shape, never evidence for this build: names, layouts and lines come
 * from DVC's own debug info, and DVC's bytes decide (AGENTS.md, "Evidence"). */
#include "walk.h"

typedef struct {
	char *key;    /* normalized qualified name */
	char *params; /* normalized parameter types, comma-separated; NULL when unknown */
	char *decl;   /* the declarator as written */
	char *file;   /* relative to SHH's root */
	u32 line, end, va;
	const char *status;
} Entry;

typedef struct {
	char *root;
	Entry *e;
	int n, cap;
	u32 *lva; /* ledger VAs, sorted, with their statuses */
	char **lst;
	int nl;
} Index;

/* ---------- names ---------- */

static int ident(int c)
{
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

static char *strip_templates(const char *s)
{
	char *o = xmalloc(strlen(s) + 1), *p = o;
	int d = 0;
	for (; *s; s++) {
		if (*s == '<')
			d++;
		else if (*s == '>' && d)
			d--;
		else if (!d && *s != ' ' && *s != '\t')
			*p++ = *s;
	}
	*p = 0;
	return o;
}

/* "operator" as a word in s, or -1 */
static int find_operator(const char *s, size_t n)
{
	const char *p = s;
	while ((p = strstr(p, "operator")) != NULL && (size_t)(p - s) < n) {
		if ((p == s || !ident(p[-1])) && !ident(p[8]))
			return (int)(p - s);
		p += 8;
	}
	return -1;
}

/* the '(' that opens the parameter list of a declarator or a demangled name, or -1 */
static int params_open(const char *s)
{
	int op = find_operator(s, strlen(s)), j;
	const char *q;
	if (op >= 0) {
		j = op + 8;
		while (s[j] == ' ')
			j++;
		if (s[j] == '(' && s[j + 1] == ')')
			j += 2;
		q = strchr(s + j, '(');
	} else
		q = strchr(s, '(');
	return q ? (int)(q - s) : -1;
}

static const char *op_symbols[] = {"()", "[]", "->*", "->", "<<=", ">>=", "<<", ">>", "<=", ">=", "==", "!=",
                                   "&&", "||", "++", "--", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=",
                                   "new[]", "delete[]", "new", "delete", "+", "-", "*", "/", "%", "^", "&", "|",
                                   "~", "!", "=", "<", ">", ","};

/* the normalized key of a qualified name: "TString::operator ==" -> "TString::operator==",
   "detail::TArrayImpl<T>::Add" -> "detail::TArrayImpl::Add" */
static char *name_key(const char *s, size_t n)
{
	char *cut = xstrndup(s, n), *key;
	int op = find_operator(cut, n);
	if (op < 0) {
		key = strip_templates(cut);
	} else {
		char *pre = xstrndup(cut, (size_t)op), *ps = strip_templates(pre), *rest = cut + op + 8, sym[64] = "";
		size_t k;
		Str b = {0};
		while (*rest == ' ')
			rest++;
		for (k = 0; k < sizeof op_symbols / sizeof *op_symbols; k++)
			if (!strncmp(rest, op_symbols[k], strlen(op_symbols[k]))) {
				snprintf(sym, sizeof sym, "%s", op_symbols[k]);
				break;
			}
		if (!*sym) { /* a conversion operator: its type */
			char *t = strip_templates(rest);
			snprintf(sym, sizeof sym, " %s", t);
			free(t);
		}
		sb_printf(&b, "%soperator%s", ps, sym);
		key = b.s;
		free(pre);
		free(ps);
	}
	free(cut);
	return key;
}

static int type_word(const char *w, size_t n)
{
	static const char *kw[] = {"int", "char", "short", "long", "float", "double", "bool", "void", "unsigned",
	                           "signed", "const", "volatile", "wchar_t"};
	size_t k;
	for (k = 0; k < sizeof kw / sizeof *kw; k++)
		if (strlen(kw[k]) == n && !strncmp(kw[k], w, n))
			return 1;
	return 0;
}

/* parameter types from the text between a declarator's parentheses; names, defaults and spaces dropped */
static char *param_types(const char *s, size_t n, int named)
{
	Str out = {0};
	size_t i = 0;
	int nparams = 0;
	while (i <= n) {
		size_t st = i, en;
		int d = 0;
		char *p, *q;
		while (i < n && (d || s[i] != ',')) {
			if (s[i] == '<' || s[i] == '(' || s[i] == '[')
				d++;
			else if ((s[i] == '>' || s[i] == ')' || s[i] == ']') && d)
				d--;
			i++;
		}
		en = i++;
		p = xstrndup(s + st, en - st);
		if ((q = strchr(p, '=')) != NULL)
			*q = 0;
		for (q = p + strlen(p); q > p && (q[-1] == ' ' || q[-1] == '\t' || q[-1] == '\r' || q[-1] == '\n');)
			*--q = 0;
		if (named) {
			int array = 0;
			if (q > p && q[-1] == ']' && (q = strchr(p, '[')) != NULL) {
				*q = 0;
				array = 1;
				for (; q > p && q[-1] == ' '; )
					*--q = 0;
			}
			q = p + strlen(p);
			if (q > p && ident(q[-1])) {
				char *w = q;
				while (w > p && ident(w[-1]))
					w--;
				if (w > p && !type_word(w, (size_t)(q - w))) {
					char *b = w;
					while (b > p && (b[-1] == ' ' || b[-1] == '\t'))
						b--;
					if (b > p)
						*w = 0;
				}
			}
			if (array)
				strcat(p, "*"); /* room: the '[' removed was at least one byte */
		}
		{
			char *c;
			Str one = {0};
			for (c = p; *c; c++)
				if (*c != ' ' && *c != '\t' && *c != '\r' && *c != '\n')
					sb_putc(&one, *c);
			if (one.len && strcmp(one.s, "void")) {
				if (nparams++)
					sb_putc(&out, ',');
				sb_puts(&out, one.s);
			}
			sb_free(&one);
		}
		free(p);
		if (en >= n)
			break;
	}
	if (!out.s)
		sb_puts(&out, "");
	return out.s;
}

/* "??1TFoo@Outer@@QAE@XZ" -> "Outer::TFoo::~TFoo"; "?Bar@TFoo@@..." -> "TFoo::Bar"; NULL for templates and
   compiler-generated names */
static char *msvc_name(const char *s)
{
	char *parts[16];
	int np = 0, kind = 0, i;
	const char *p;
	Str b = {0};
	if (strstr(s, "?$"))
		return NULL;
	if (s[0] == '?' && s[1] == '?' && (s[2] == '0' || s[2] == '1')) {
		kind = s[2] == '0' ? 1 : 2;
		p = s + 3;
	} else if (s[0] == '?' && s[1] != '?')
		p = s + 1;
	else
		return NULL;
	while (*p && *p != '@' && np < 16) {
		const char *e = strchr(p, '@');
		if (!e)
			break;
		parts[np++] = xstrndup(p, (size_t)(e - p));
		p = e + 1;
	}
	if (!np)
		return NULL;
	for (i = np - 1; i >= 1; i--)
		sb_printf(&b, "%s::", parts[i]);
	if (kind == 1)
		sb_printf(&b, "%s::%s", parts[0], parts[0]);
	else if (kind == 2)
		sb_printf(&b, "%s::~%s", parts[0], parts[0]);
	else
		sb_puts(&b, parts[0]);
	if (kind && np == 1) { /* ??0X@@: X::X */
		sb_clear(&b);
		sb_printf(&b, kind == 1 ? "%s::%s" : "%s::~%s", parts[0], parts[0]);
	}
	for (i = 0; i < np; i++)
		free(parts[i]);
	return b.s;
}

/* ---------- the SHH index ---------- */

static const char *ledger_status(const Index *x, u32 va)
{
	int lo = 0, hi = x->nl;
	while (lo < hi) {
		int mid = (lo + hi) / 2;
		if (x->lva[mid] < va)
			lo = mid + 1;
		else
			hi = mid;
	}
	return lo < x->nl && x->lva[lo] == va ? x->lst[lo] : "?";
}

static void load_ledger(Index *x)
{
	Blob b;
	char *p = path_join(x->root, "config/ledger.tsv"), *line, *next;
	int cap = 0, i, j;
	if (read_file(p, &b))
		die("cannot read %s", p);
	free(p);
	for (line = (char *)b.data; line && *line; line = next) {
		char *f[5];
		int k;
		next = strchr(line, '\n');
		if (next)
			*next++ = 0;
		if (strncmp(line, "0x", 2))
			continue;
		/* va, unit, name, kind, status */
		f[0] = line;
		for (k = 1; k < 5; k++)
			f[k] = f[k - 1] && strchr(f[k - 1], '\t') ? strchr(f[k - 1], '\t') + 1 : NULL;
		if (!f[4])
			continue;
		if (x->nl == cap) {
			cap = cap ? cap * 2 : 1 << 16;
			x->lva = xrealloc(x->lva, sizeof *x->lva * cap);
			x->lst = xrealloc(x->lst, sizeof *x->lst * cap);
		}
		x->lva[x->nl] = (u32)strtoul(line, NULL, 16);
		x->lst[x->nl] = xstrndup(f[4], strcspn(f[4], "\t\r"));
		x->nl++;
	}
	free(b.data);
	/* insertion into order (the ledger is already sorted by VA; keep this cheap and safe) */
	for (i = 1; i < x->nl; i++)
		if (x->lva[i] < x->lva[i - 1]) {
			u32 v = x->lva[i];
			char *s = x->lst[i];
			for (j = i; j > 0 && x->lva[j - 1] > v; j--) {
				x->lva[j] = x->lva[j - 1];
				x->lst[j] = x->lst[j - 1];
			}
			x->lva[j] = v;
			x->lst[j] = s;
		}
}

/* the end line of a definition starting at text p (its line is line): the line of the brace closing its body,
   or the line itself when it is only a declaration */
static u32 body_end(const char *p, u32 line)
{
	int paren = 0, seen = 0, brace = 0;
	for (; *p; p++) {
		if (*p == '\n') {
			line++;
			continue;
		}
		if (p[0] == '/' && p[1] == '/') {
			while (*p && *p != '\n')
				p++;
			p--;
			continue;
		}
		if (p[0] == '/' && p[1] == '*') {
			for (p += 2; *p && !(p[0] == '*' && p[1] == '/'); p++)
				if (*p == '\n')
					line++;
			if (*p)
				p++;
			continue;
		}
		if (*p == '"' || *p == '\'') {
			char q = *p;
			for (p++; *p && *p != q && *p != '\n'; p++)
				if (*p == '\\' && p[1])
					p++;
			continue;
		}
		if (!brace) {
			if (*p == '(') {
				paren++;
				seen = 1;
			} else if (*p == ')' && paren)
				paren--;
			else if (!paren && seen && *p == ';')
				return line;
			else if (!paren && *p == '{')
				brace = 1;
		} else if (*p == '{')
			brace++;
		else if (*p == '}' && !--brace)
			return line;
	}
	return line;
}

static void add_entry(Index *x, const char *key, char *params, const char *decl, const char *file, u32 line,
                      u32 end, u32 va)
{
	Entry *e;
	if (x->n == x->cap) {
		x->cap = x->cap ? x->cap * 2 : 1 << 16;
		x->e = xrealloc(x->e, sizeof *x->e * x->cap);
	}
	e = &x->e[x->n++];
	e->key = xstrdup(key);
	e->params = params;
	e->decl = xstrdup(decl);
	e->file = xstrdup(file);
	e->line = line;
	e->end = end;
	e->va = va;
	e->status = ledger_status(x, va);
}

/* index one declarator: text from its line start to the marker on that line, continued while its parameter
   list is open */
static void add_declarator(Index *x, const char *file, const char *linestart, u32 line, u32 va)
{
	Str decl = {0};
	const char *p = linestart;
	int depth = 0, lines = 0, open, start, d;
	char *s, *key;
	for (; *p && lines < 12; p++) {
		if (p[0] == '/' && p[1] == '/') {
			while (*p && *p != '\n')
				p++;
		}
		if (!*p)
			break;
		if (*p == '\n') {
			lines++;
			if (decl.len && strchr(decl.s, '(') && depth <= 0)
				break;
			sb_putc(&decl, ' ');
			continue;
		}
		if (*p == '(')
			depth++;
		else if (*p == ')')
			depth--;
		sb_putc(&decl, *p == '\t' ? ' ' : *p);
		if (depth == 0 && *p == ')' && strchr(decl.s, '('))
			break;
	}
	if (!decl.s)
		return;
	s = decl.s;
	open = params_open(s);
	if (open < 0) {
		sb_free(&decl);
		return;
	}
	/* the qualified name ends at the '(' (or at "operator"), and starts where a space, '*' or '&' outside
	   template arguments stops it */
	{
		int op = find_operator(s, (size_t)open);
		int stop = op >= 0 ? op : open;
		start = stop;
		d = 0;
		while (start > 0) {
			char c = s[start - 1];
			if (c == '>')
				d++;
			else if (c == '<' && d)
				d--;
			else if (!d && !(ident(c) || c == ':' || c == '~'))
				break;
			start--;
		}
	}
	key = name_key(s + start, (size_t)(open - start));
	{
		int close = open, dd = 0;
		for (; s[close]; close++) {
			if (s[close] == '(')
				dd++;
			else if (s[close] == ')' && !--dd)
				break;
		}
		add_entry(x, key, param_types(s + open + 1, (size_t)(close > open ? close - open - 1 : 0), 1), s + start,
		          file, line, body_end(linestart, line), va);
	}
	free(key);
	sb_free(&decl);
}

typedef struct {
	Index *x;
	size_t rootlen;
	int failed;
} ScanCtx;

static void scan_file(const char *path, void *vctx)
{
	ScanCtx *c = vctx;
	Index *x = c->x;
	static const char *mark = "// FUNCTION: SHH 0x";
	const char *rel;
	Blob b;
	char *text, *p, *ls;
	u32 line = 1;
	if (!(ends_with_ci(path, ".cpp") || ends_with_ci(path, ".c") || ends_with_ci(path, ".h") ||
	      ends_with_ci(path, ".hpp") || ends_with_ci(path, ".inl") || ends_with_ci(path, ".cc")))
		return;
	if (read_file(path, &b)) {
		c->failed = 1;
		return;
	}
	rel = path + c->rootlen;
	while (*rel == '/' || *rel == '\\')
		rel++;
	text = (char *)b.data;
	ls = text;
	for (p = text; (p = strstr(p, mark)) != NULL; p += strlen(mark)) {
		const char *q, *before;
		u32 va = (u32)strtoul(p + strlen(mark), NULL, 16);
		for (q = ls; q < p; q++)
			if (*q == '\n') {
				line++;
				ls = (char *)q + 1;
			}
		for (before = ls; before < p && (*before == ' ' || *before == '\t'); before++)
			;
		if (before < p) {
			add_declarator(x, rel, ls, line, va);
			continue;
		}
		/* a marker on its own line: "static Name" (the definition follows) or a decorated name */
		q = p + strlen(mark);
		while (*q && *q != ' ' && *q != '\n')
			q++;
		while (*q == ' ')
			q++;
		if (!strncmp(q, "static ", 7)) {
			const char *nm = q + 7, *e = nm, *l = strchr(q, '\n');
			int k;
			u32 ln = line;
			while (ident(*e) || *e == ':')
				e++;
			char *want = xstrndup(nm, (size_t)(e - nm));
			for (k = 0; l && *want && k < 8; k++) {
				const char *next = strchr(l + 1, '\n');
				size_t len = next ? (size_t)(next - l - 1) : strlen(l + 1);
				char *row = xstrndup(l + 1, len);
				int found = strchr(row, '(') && strstr(row, want);
				free(row);
				ln++;
				if (found) {
					add_declarator(x, rel, l + 1, ln, va);
					break;
				}
				l = next;
			}
			free(want);
		} else {
			char *dec = xstrndup(q, strcspn(q, " \t\r\n")), *nm = msvc_name(dec);
			if (nm) {
				char *key = name_key(nm, strlen(nm));
				add_entry(x, key, NULL, dec, rel, line, line, va);
				free(key);
				free(nm);
			}
			free(dec);
		}
	}
	free(b.data);
}

/* a key of the unversioned config/local.tsv: this checkout's, or in a linked worktree the main checkout's */
static char *local_value(const char *key)
{
	char *paths[2] = {path_join(repo_root(), "config/local.tsv"), NULL}, *val = NULL;
	Blob g;
	int i;
	char *gp = path_join(repo_root(), ".git");
	if (!read_file(gp, &g)) { /* "gitdir: <main>/.git/worktrees/<name>" */
		char *d = (char *)g.data, *cut;
		if (!strncmp(d, "gitdir:", 7)) {
			d += 7;
			while (*d == ' ')
				d++;
			d[strcspn(d, "\r\n")] = 0;
			path_slashes(d);
			if ((cut = strstr(d, "/.git/worktrees/")) != NULL) {
				*cut = 0;
				paths[1] = path_join(d, "config/local.tsv");
			}
		}
		free(g.data);
	}
	free(gp);
	for (i = 0; i < 2 && !val; i++) {
		Blob b;
		char *line, *next;
		if (!paths[i] || read_file(paths[i], &b))
			continue;
		for (line = (char *)b.data; line && *line && !val; line = next) {
			size_t kl = strlen(key);
			next = strchr(line, '\n');
			if (next)
				*next++ = 0;
			if (!strncmp(line, key, kl) && line[kl] == '\t')
				val = xstrndup(line + kl + 1, strcspn(line + kl + 1, "\r"));
		}
		free(b.data);
	}
	free(paths[0]);
	free(paths[1]);
	return val;
}

static const char *shh_root(void)
{
	static char *root;
	const char *env = getenv("DVC_SHH");
	if (root)
		return root;
	if (env && *env)
		root = xstrdup(env);
	else if (!(root = local_value("shh_root")))
		die("no Silent Hill: Homecoming checkout: add a line 'shh_root<TAB><path>' to config/local.tsv, or set "
		    "DVC_SHH");
	path_slashes(root);
	return root;
}

/* Store declarators only. Status always comes from the current ledger and
 * print_body reads the selected source. A short or stale cache is a miss. */
static void save_index(const Index *x, const char *path, u64 stamp)
{
	Str b = {0};
	sb_putn(&b, (const char *)&stamp, sizeof stamp);
	for (int i = 0; i < x->n; i++) {
		const Entry *e = &x->e[i];
		u32 fields[] = {e->line, e->end, e->va, e->params != NULL};
		const char *strings[] = {e->key, e->decl, e->file, e->params};
		sb_putn(&b, (const char *)fields, sizeof fields);
		for (int j = 0; j < 4 && strings[j]; j++)
			sb_putn(&b, strings[j], strlen(strings[j]) + 1);
	}
	u64 hash = fnv1a(b.s, b.len, 0);
	sb_putn(&b, (const char *)&hash, sizeof hash);
	write_file(path, b.s, b.len);
	sb_free(&b);
}

static int read_index(Index *x, const char *path, u64 stamp)
{
	Blob b;
	if (read_file(path, &b) || b.size < 2 * sizeof(u64))
		goto miss;
	char *p = (char *)b.data, *end = p + b.size - sizeof(u64);
	if (memcmp(p, &stamp, sizeof stamp))
		goto miss;
	u64 hash = fnv1a(p, b.size - sizeof hash, 0);
	if (memcmp(end, &hash, sizeof hash))
		goto miss;
	p += sizeof stamp;
	while (p < end) {
		u32 fields[4];
		char *strings[4] = {0};
		if ((size_t)(end - p) < sizeof fields)
			goto miss;
		memcpy(fields, p, sizeof fields);
		p += sizeof fields;
		for (int j = 0; j < (fields[3] ? 4 : 3); j++) {
			char *zero = memchr(p, 0, (size_t)(end - p));
			if (!zero)
				goto miss;
			strings[j] = p;
			p = zero + 1;
		}
		add_entry(x, strings[0], strings[3] ? xstrdup(strings[3]) : NULL, strings[1], strings[2],
		          fields[0], fields[1], fields[2]);
	}
	free(b.data);
	return 1;
miss:
	free(b.data);
	x->n = 0;
	return 0;
}

static Index *index_load(void)
{
	Index *x = xcalloc(1, sizeof *x);
	ScanCtx c = {0};
	const char build[] = __DATE__ " " __TIME__;
	u64 stamp = fnv1a(build, sizeof build, 0);
	char *cache = path_join(repo_root(), "build/shh.idx");
	x->root = xstrdup(shh_root());
	load_ledger(x);
	char *src = path_join(x->root, "src");
	int valid = tree_stamp(src, &stamp);
	if (!valid || !read_index(x, cache, stamp)) {
		c.x = x;
		c.rootlen = strlen(x->root);
		walk_files(src, scan_file, &c);
		if (valid && !c.failed)
			save_index(x, cache, stamp);
	}
	free(cache);
	free(src);
	return x;
}

/* ---------- queries ---------- */

typedef struct {
	const Entry *e;
	int score;
} Cand;

static int cmp_cand(const void *a, const void *b)
{
	const Cand *x = a, *y = b;
	int mx = !strcmp(x->e->status, "MATCH"), my = !strcmp(y->e->status, "MATCH");
	if (x->score != y->score)
		return y->score - x->score;
	if (mx != my)
		return my - mx;
	return strcmp(x->e->file, y->e->file);
}

static int count_params(const char *p)
{
	int n = 0, d = 0;
	if (!*p)
		return 0;
	for (n = 1; *p; p++) {
		if (*p == '<' || *p == '(')
			d++;
		else if ((*p == '>' || *p == ')') && d)
			d--;
		else if (*p == ',' && !d)
			n++;
	}
	return n;
}

/* the key and parameter types of a DVC function, from the map's demangled name */
static void dvc_key(const Func *f, char **key, char **params)
{
	const char *dm = f->demangled ? f->demangled : f->name;
	int open = params_open(dm), close, d = 0;
	if (open < 0) {
		*key = name_key(dm, strlen(dm));
		*params = xstrdup("");
		return;
	}
	*key = name_key(dm, (size_t)open);
	for (close = open; dm[close]; close++) {
		if (dm[close] == '(')
			d++;
		else if (dm[close] == ')' && !--d)
			break;
	}
	*params = param_types(dm + open + 1, (size_t)(close > open ? close - open - 1 : 0), 0);
}

static int candidates(const Index *x, const Func *f, Cand **out, int loose)
{
	char *key, *params;
	const char *leaf;
	int i, n = 0, np;
	Cand *c = NULL;
	dvc_key(f, &key, &params);
	np = count_params(params);
	leaf = strrchr(key, ':') ? strrchr(key, ':') + 1 : key;
	for (i = 0; i < x->n; i++) {
		const Entry *e = &x->e[i];
		int score;
		if (loose) {
			const char *el = strrchr(e->key, ':') ? strrchr(e->key, ':') + 1 : e->key;
			if (strcmp(el, leaf))
				continue;
		} else if (strcmp(e->key, key))
			continue;
		score = !e->params ? 0 : !strcmp(e->params, params) ? 2 : count_params(e->params) == np ? 1 : -1;
		c = xrealloc(c, sizeof *c * (n + 1));
		c[n].e = e;
		c[n].score = score;
		n++;
	}
	qsort(c, n, sizeof *c, cmp_cand);
	free(key);
	free(params);
	*out = c;
	return n;
}

static void print_body(const Index *x, const Entry *e, u32 max)
{
	Blob b;
	char *p = path_join(x->root, e->file), *s;
	u32 ln = 1, last = e->end < e->line ? e->line : e->end;
	if (read_file(p, &b)) {
		printf("  (cannot read %s)\n", p);
		free(p);
		return;
	}
	free(p);
	for (s = (char *)b.data; *s && ln <= last; ln++) {
		char *nl = strchr(s, '\n');
		size_t len = nl ? (size_t)(nl - s) : strlen(s);
		if (len && s[len - 1] == '\r')
			len--;
		if (ln >= e->line) {
			if (ln - e->line >= max) {
				printf("  ... (%u more lines; --full prints them)\n", last - ln + 1);
				break;
			}
			printf("%6u | %.*s\n", ln, (int)len, s);
		}
		if (!nl)
			break;
		s = nl + 1;
	}
	free(b.data);
}

static const Func *resolve_func(const Target *t, const char *arg)
{
	int first, n, i, hit = -1, hits = 0;
	if (!strncmp(arg, "0x", 2)) {
		const Func *f = target_func_containing(t, (u32)strtoul(arg, NULL, 16));
		if (!f)
			die("no function at %s", arg);
		return f;
	}
	if ((n = target_lookup(t, arg, &first)) > 0)
		return &t->funcs[t->names[first].func];
	for (i = 0; i < t->nfuncs; i++) {
		const char *dm = t->funcs[i].demangled;
		if (dm && contains_ci(dm, arg)) {
			if (!hits++)
				hit = i;
			if (hits <= 10)
				fprintf(stderr, "  %08x  %s\n", t->funcs[i].addr, dm);
		}
	}
	if (hits == 1)
		return &t->funcs[hit];
	if (hits)
		die("%d functions match '%s': give one's address or mangled name", hits, arg);
	die("no function matches '%s'", arg);
}

int cmd_shh(int argc, char **argv)
{
	const char *unit = NULL, *arg = NULL;
	int i, full = 0, loose = 0, all = 0;
	Target *t;
	Index *x;
	for (i = 2; i < argc; i++) {
		if (!strcmp(argv[i], "--unit") && i + 1 < argc)
			unit = argv[++i];
		else if (!strcmp(argv[i], "--full"))
			full = 1;
		else if (!strcmp(argv[i], "--loose"))
			loose = 1;
		else if (!strcmp(argv[i], "--all"))
			all = 1;
		else
			arg = argv[i];
	}
	if (!unit && !arg)
		die("usage: dvc shh <function | 0xaddress> [--full] [--loose] [--all] | dvc shh --unit <File.cpp>");
	t = target_load();
	x = index_load();
	if (unit) {
		int total = 0, found = 0, matched = 0;
		for (i = 0; i < t->nfuncs; i++) {
			const Func *f = &t->funcs[i];
			Cand *c;
			int n;
			if (!f->unit || _stricmp(f->unit, unit))
				continue;
			total++;
			n = candidates(x, f, &c, 0);
			if (n && c[0].score >= 0) {
				found++;
				matched += !strcmp(c[0].e->status, "MATCH");
				printf("%08x %5u  %-6s %s:%u  %s\n", f->addr, f->size, c[0].e->status, c[0].e->file, c[0].e->line,
				       f->demangled ? f->demangled : f->name);
			} else
				printf("%08x %5u  -      -  %s\n", f->addr, f->size, f->demangled ? f->demangled : f->name);
			free(c);
		}
		printf("%s: %d functions, %d with an SHH namesake (%d of them matched in SHH)\n", unit, total, found,
		       matched);
		return total ? 0 : 1;
	}
	{
		const Func *f = resolve_func(t, arg);
		Cand *c;
		int n = candidates(x, f, &c, loose), k;
		printf("DVC  %08x %5u  %s  (%s)\n", f->addr, f->size, f->demangled ? f->demangled : f->name,
		       f->unit ? f->unit : "?");
		printf("     SHH (PC, 2008; CC0) is a draft for this function, not evidence: names, layout and lines come "
		       "from DVC's debug info, and DVC's bytes decide.\n");
		if (!n || c[0].score < 0) {
			int m;
			Cand *lc;
			printf("no SHH namesake%s\n", loose ? " (loose)" : "");
			free(c);
			if (!loose && (m = candidates(x, f, &lc, 1)) > 0) {
				printf("same name in other classes (--loose):\n");
				for (k = 0; k < m && k < 8; k++)
					printf("  %-6s %s:%u  %s\n", lc[k].e->status, lc[k].e->file, lc[k].e->line, lc[k].e->decl);
				free(lc);
			}
			return 1;
		}
		printf("SHH  %s:%u-%u  0x%08x  %s  %s\n", c[0].e->file, c[0].e->line, c[0].e->end, c[0].e->va,
		       c[0].e->status, c[0].score == 2 ? "(same parameter types)" : c[0].score == 1 ? "(same parameter count)" : "");
		print_body(x, c[0].e, full ? 0xffffffffu : 120);
		for (k = 1; k < n && (all || k < 6); k++)
			if (c[k].score >= 0 || all)
				printf("also %-6s %s:%u  %s\n", c[k].e->status, c[k].e->file, c[k].e->line, c[k].e->decl);
		free(c);
	}
	return 0;
}
