/* Group both images by map owner, using DWARF for original source paths. */
#include "dvc.h"

typedef struct {
	const char *name;
	char *path;
	unsigned funcs, bytes, matched, mbytes;
	const char **headers;
	int nh;
} Unit;

static const char *sort_by = "path";

static int compare_units(const void *a, const void *b)
{
	const Unit *x = a, *y = b;
	int d = 0;
	if (!strcmp(sort_by, "size"))
		d = (int)y->bytes - (int)x->bytes;
	if (!strcmp(sort_by, "funcs"))
		d = (int)y->funcs - (int)x->funcs;
	if (!strcmp(sort_by, "matched"))
		d = (int)y->matched - (int)x->matched;
	return d ? d : _stricmp(x->path, y->path);
}

static char *source_path(const char *file)
{
	static const char root[] = "C:\\Slayer\\DVC\\";
	char *p = !_strnicmp(file, root, sizeof root - 1) ? path_join("src", file + sizeof root - 1) : xstrdup(file);
	path_slashes(p);
	return p;
}

static void find_paths(const Target *t, Unit *units, int n)
{
	Dwarf dw;
	Die d;
	u32 off = 0;
	int i;
	const char *root = config_get("source_root");
	dwarf_init(&dw, t);
	while (off < dw.n) {
		int len = dwarf_die(&dw, off, &d);
		if (len <= 0)
			break;
		if (d.tag == 0x11) {
			const char *file = die_name(&d), *base = path_base(file);
			const Attr *sib = die_attr(&d, 0x0012);
			if (unit_is_code(base))
				for (i = 0; i < n; i++)
					if (!units[i].path && !_stricmp(base, units[i].name))
						units[i].path = _strnicmp(file, root, strlen(root)) ?
						                path_join("src/lib/Metrowerks", base) : source_path(file);
			if (sib && sib->val > off) {
				off = sib->val;
				continue;
			}
		}
		off += len;
	}
	for (i = 0; i < n; i++)
		if (!units[i].path)
			units[i].path = path_join("src", units[i].name);
}

static void add_headers(Unit *u, const Target *t, int index)
{
	int n, i, j;
	const LineRow *rows = target_line_rows(t, index, &n);
	for (i = 0; i < n; i++) {
		const char *p = rows[i].file;
		if (!p || (i && rows[i-1].file == p) || unit_is_code(p))
			continue;
		for (j = 0; j < u->nh && _stricmp(u->headers[j], p); j++)
			;
		if (j == u->nh) {
			u->headers = xrealloc(u->headers, sizeof *u->headers * (j + 1));
			u->headers[u->nh++] = p;
		}
	}
}

static int read_matches(const Target *t, u8 *matched)
{
	char *path = path_join(repo_root(), "build/report.tsv"), *line;
	Blob b;
	int rc = read_file(path, &b);
	free(path);
	if (rc)
		return 0;
	for (line = strtok((char *)b.data, "\n"); line; line = strtok(NULL, "\n")) {
		unsigned addr, size;
		char status[32];
		const Func *f;
		if (sscanf(line, "%x %u %31s", &addr, &size, status) == 3 && !strcmp(status, "match") &&
		    (f = target_func_at(t, addr)) && size == f->size)
			matched[f - t->funcs] = 1;
	}
	free(b.data);
	return 1;
}

int cmd_units(int argc, char **argv)
{
	int i, j, n = 0, todo = 0, headers = 0, shown = 0, sources = 0, report;
	const char *text = "";
	Target *t;
	Unit *units, total = {0};
	u8 *matched;
	for (i = 2; i < argc; i++) {
		if (!strcmp(argv[i], "--todo"))
			todo = 1;
		else if (!strcmp(argv[i], "--headers"))
			headers = 1;
		else if (!strcmp(argv[i], "--sort") && i + 1 < argc) {
			sort_by = argv[++i];
			if (strcmp(sort_by, "size") && strcmp(sort_by, "funcs") &&
			    strcmp(sort_by, "matched") && strcmp(sort_by, "path"))
				die("sort must be size, funcs, matched or path");
		} else if (*argv[i] != '-' && !*text)
			text = argv[i];
		else
			die("usage: dvc units [text] [--sort size|funcs|matched|path] [--todo] [--headers]");
	}
	t = target_load();
	matched = xcalloc(t->nfuncs, 1);
	report = read_matches(t, matched);
	units = xcalloc(t->nfuncs, sizeof *units);
	for (i = 0; i < t->nfuncs; i++) {
		const Func *f = &t->funcs[i];
		Unit *u;
		if (!f->unit || !unit_is_code(f->unit))
			continue;
		for (j = n - 1; j >= 0 && _stricmp(units[j].name, f->unit); j--)
			;
		if (j < 0)
			units[j = n++].name = f->unit;
		u = units + j;
		u->funcs++;
		u->bytes += f->size;
		if (matched[i]) {
			u->matched++;
			u->mbytes += f->size;
		}
		if (headers)
			add_headers(u, t, i);
	}
	find_paths(t, units, n);
	qsort(units, n, sizeof *units, compare_units);
	if (!report)
		puts("No build/report.tsv, treating all functions as unmatched.");
	puts(" funcs    bytes matched   mbytes source  path");
	for (i = 0; i < n; i++) {
		Unit *u = units + i;
		char *path;
		int present;
		if ((todo && u->matched == u->funcs) || !contains_ci(u->path, text))
			continue;
		path = path_join(repo_root(), u->path);
		present = file_exists(path);
		free(path);
		printf("%6u %8u %7u %8u %-7s %s\n", u->funcs, u->bytes, u->matched, u->mbytes,
		       present ? "yes" : "no", u->path);
		for (j = 0; j < u->nh; j++) {
			char *h = source_path(u->headers[j]);
			printf("    %s\n", h);
			free(h);
		}
		shown++;
		sources += present;
		total.funcs += u->funcs;
		total.bytes += u->bytes;
		total.matched += u->matched;
		total.mbytes += u->mbytes;
	}
	printf("%6u %8u %7u %8u total   %d units, %d with source\n", total.funcs, total.bytes,
	       total.matched, total.mbytes, shown, sources);
	return 0;
}

/* ---------- progress: an objdiff report for progress trackers ---------- */

/* Trackers such as bytematch.dev read objdiff's report.json (objdiff-core/protos/report.proto, report version 2,
   JSON with the proto field names; 64-bit counts as strings, as objdiff writes them). The counts are dvc report's:
   a function is matched when it is matched under the rules, original assembly is left out, and every function
   without source counts as unmatched. There is no partial credit: a function is 100% or 0%. A unit is complete when
   all of its functions match. Data is not measured. */

#define PROGRESS_VERSION "SLUS_200.01" /* the prototype disc's boot file, which names the build */

typedef struct {
	unsigned long long total_code, matched_code, complete_code;
	unsigned total_functions, matched_functions, total_units, complete_units;
} Measures;

static void json_string(Str *o, const char *s)
{
	sb_putc(o, '"');
	for (; *s; s++) {
		unsigned char c = (unsigned char)*s;
		if (c == '"' || c == '\\')
			sb_printf(o, "\\%c", c);
		else if (c < 0x20 || c >= 0x7f)
			sb_printf(o, "\\u%04x", c);
		else
			sb_putc(o, (char)c);
	}
	sb_putc(o, '"');
}

static double percent(unsigned long long part, unsigned long long whole)
{
	return whole ? 100.0 * (double)part / (double)whole : 0.0;
}

static void json_measures(Str *o, const Measures *m)
{
	double code = percent(m->matched_code, m->total_code);
	sb_printf(o, "{\"fuzzy_match_percent\": %.6g, \"total_code\": \"%llu\", \"matched_code\": \"%llu\", "
	          "\"matched_code_percent\": %.6g, \"total_data\": \"0\", \"matched_data\": \"0\", \"matched_data_percent\": 0, "
	          "\"total_functions\": %u, \"matched_functions\": %u, \"matched_functions_percent\": %.6g, "
	          "\"complete_code\": \"%llu\", \"complete_code_percent\": %.6g, \"complete_data\": \"0\", "
	          "\"complete_data_percent\": 0, \"total_units\": %u, \"complete_units\": %u}",
	          code, m->total_code, m->matched_code, code, m->total_functions, m->matched_functions,
	          percent(m->matched_functions, m->total_functions), m->complete_code,
	          percent(m->complete_code, m->total_code), m->total_units, m->complete_units);
}

static void measures_add(Measures *a, const Measures *b)
{
	a->total_code += b->total_code;
	a->matched_code += b->matched_code;
	a->complete_code += b->complete_code;
	a->total_functions += b->total_functions;
	a->matched_functions += b->matched_functions;
	a->total_units += b->total_units;
	a->complete_units += b->complete_units;
}

static char *head_commit(void)
{
	char buf[128], *out = NULL, cmd[600];
	FILE *p;
	snprintf(cmd, sizeof cmd, "git -C \"%s\" rev-parse HEAD 2>nul", repo_root());
	if ((p = _popen(cmd, "r")) != NULL) {
		if (fgets(buf, sizeof buf, p)) {
			buf[strcspn(buf, "\r\n")] = 0;
			if (strlen(buf) == 40)
				out = xstrdup(buf);
		}
		_pclose(p);
	}
	return out;
}

/* Matched under the rules, by target function index, from a report.tsv: status "match" and rules "ok". */
static void read_clean(const Target *t, const char *tsv, u8 *clean, u8 *assembly)
{
	Blob b;
	char *line, *next;
	if (read_file(tsv, &b))
		die("cannot read %s: run 'dvc report' first", tsv);
	for (line = (char *)b.data; line && *line; line = next) {
		char *field[8];
		int n = 0;
		unsigned addr;
		const Func *f;
		next = strchr(line, '\n');
		if (next)
			*next++ = 0;
		line[strcspn(line, "\r")] = 0;
		if (*line == '#')
			continue;
		for (char *p = line; n < 8; p++) {
			field[n++] = p;
			if (!(p = strchr(p, '\t')))
				break;
			*p = 0;
		}
		if (n < 8 || sscanf(field[0], "%x", &addr) != 1 || !(f = target_func_at(t, addr)))
			continue;
		if (!strcmp(field[7], "asm"))
			assembly[f - t->funcs] = 1;
		else if (!strcmp(field[2], "match") && !strcmp(field[7], "ok"))
			clean[f - t->funcs] = 1;
	}
	free(b.data);
}

/* Runs a git command in dir; returns its exit status. */
static int git_in(const char *dir, const char *args)
{
	Str cmd = {0};
	int rc;
	sb_printf(&cmd, "git -C \"%s\" %s", dir, args);
	rc = system(cmd.s);
	sb_free(&cmd);
	return rc;
}

/* --publish: commit the report to the orphan branch "progress" (one commit per main commit, "progress @ <sha>")
   in its own worktree, and push it. bytematch.dev reads that branch. HEAD must be gated (build/reports/<HEAD>.tsv)
   and already on origin/main, so the numbers always describe a pushed main commit. */
static void publish_worktree(const char *wt)
{
	const char *root = repo_root();
	char args[600];
	if (!is_dir(wt)) {
		if (!git_in(root, "show-ref --verify --quiet refs/heads/progress"))
			snprintf(args, sizeof args, "worktree add \"%s\" progress", wt);
		else if (!git_in(root, "ls-remote --exit-code --heads origin progress >nul") &&
		         !git_in(root, "fetch -q origin progress:progress"))
			snprintf(args, sizeof args, "worktree add \"%s\" progress", wt);
		else
			snprintf(args, sizeof args, "worktree add --orphan -b progress \"%s\"", wt);
		if (git_in(root, args))
			die("cannot create the progress worktree %s", wt);
	}
}

static void publish(const char *wt, const char *commit)
{
	char args[160];
	if (git_in(wt, "add report.json reports.json"))
		die("git add failed in %s", wt);
	if (!git_in(wt, "diff --cached --quiet")) {
		printf("progress: nothing new to publish\n");
		return;
	}
	snprintf(args, sizeof args, "commit -q -m \"progress @ %.12s\"", commit);
	if (git_in(wt, args))
		die("git commit failed in %s", wt);
	if (git_in(wt, "push -q -u origin progress"))
		die("git push of the progress branch failed");
	printf("progress: published to the progress branch for %.12s\n", commit);
}

int cmd_progress(int argc, char **argv)
{
	const char *out = "build/progress";
	int publishing = 0;
	Target *t;
	const char **rules;
	u8 *clean, *assembly;
	Unit *units;
	int *owner, n = 0, i, j, k;
	char *commit, *tsv, *dir, *path;
	Str json = {0}, manifest = {0};
	Measures total = {0}, cats[2] = {{0}};
	static const char *cat_id[2] = {"corec", "main"};
	static const char *cat_name[2] = {"COREC.BIN (game code overlay)", "SLUS_200.01 (boot ELF)"};
	for (i = 2; i < argc; i++) {
		if (!strcmp(argv[i], "--out") && i + 1 < argc)
			out = argv[++i];
		else if (!strcmp(argv[i], "--publish"))
			publishing = 1;
		else
			die("usage: dvc progress [--out <folder> | --publish]   (writes <folder>/report.json and <folder>/reports.json)");
	}
	t = target_load();
	commit = head_commit();
	/* the report of this very commit, as the merge saved it; the last report otherwise */
	tsv = NULL;
	if (commit) {
		char name[64];
		snprintf(name, sizeof name, "build/reports/%s.tsv", commit);
		tsv = path_join(repo_root(), name);
		if (!file_exists(tsv)) {
			free(tsv);
			tsv = NULL;
		}
	}
	if (publishing) {
		char args[160], *wt;
		static char full[600];
		if (!tsv)
			die("progress: HEAD has no build/reports/<HEAD>.tsv: gate it and merge it first");
		if (git_in(repo_root(), "fetch -q origin main"))
			die("progress: cannot fetch origin/main");
		snprintf(args, sizeof args, "merge-base --is-ancestor %s refs/remotes/origin/main", commit);
		if (git_in(repo_root(), args))
			die("progress: HEAD is not on origin/main yet: push main first");
		/* the slots' folder beside the checkout */
		wt = path_join(repo_root(), "../davinci-decomp-wt/progress");
		if (!_fullpath(full, wt, sizeof full))
			die("progress: bad worktree path %s", wt);
		path_slashes(full);
		out = full;
		publish_worktree(out);
	}
	if (!tsv) {
		tsv = path_join(repo_root(), "build/report.tsv");
		fprintf(stderr, "progress: no build/reports/<HEAD>.tsv; using build/report.tsv, which may not describe HEAD\n");
	}
	clean = xcalloc(t->nfuncs, 1);
	assembly = xcalloc(t->nfuncs, 1);
	read_clean(t, tsv, clean, assembly);
	rules = rules_scan(t);
	for (i = 0; i < t->nfuncs; i++)
		if (!strcmp(rules[i], "asm"))
			assembly[i] = 1;
	/* units, as 'dvc units' groups them; a function with no code unit gets its own catch-all */
	units = xcalloc(t->nfuncs + 1, sizeof *units);
	owner = xcalloc(t->nfuncs, sizeof *owner);
	for (i = 0; i < t->nfuncs; i++) {
		const Func *f = &t->funcs[i];
		const char *name = f->unit && unit_is_code(f->unit) ? f->unit : "(no unit)";
		owner[i] = -1;
		if (assembly[i])
			continue;
		for (j = n - 1; j >= 0 && _stricmp(units[j].name, name); j--)
			;
		if (j < 0)
			units[j = n++].name = name;
		owner[i] = j;
		units[j].funcs++;
		units[j].bytes += f->size;
		if (clean[i]) {
			units[j].matched++;
			units[j].mbytes += f->size;
		}
	}
	for (j = 0; j < n; j++)
		if (!strcmp(units[j].name, "(no unit)"))
			units[j].path = xstrdup("(no unit)");
	find_paths(t, units, n);
	sb_printf(&json, "{\"measures\": @MEASURES@, \"units\": [");
	for (j = 0; j < n; j++) {
		Unit *u = units + j;
		Measures m = {0};
		int cat = 0, first = 1, present;
		char *name = xstrdup(!_strnicmp(u->path, "src/", 4) ? u->path + 4 : u->path), *dot = strrchr(name, '.');
		if (dot && !strchr(dot, '/'))
			*dot = 0;
		for (i = 0; i < t->nfuncs; i++)
			if (owner[i] == j) {
				cat = t->funcs[i].addr < t->corec_base;
				break;
			}
		m.total_code = u->bytes;
		m.matched_code = u->mbytes;
		m.total_functions = u->funcs;
		m.matched_functions = u->matched;
		m.total_units = 1;
		m.complete_units = u->matched == u->funcs;
		m.complete_code = m.complete_units ? u->bytes : 0;
		measures_add(&total, &m);
		measures_add(&cats[cat], &m);
		path = path_join(repo_root(), u->path);
		present = file_exists(path);
		free(path);
		sb_puts(&json, j ? ",\n{\"name\": " : "\n{\"name\": ");
		json_string(&json, name);
		sb_puts(&json, ", \"measures\": ");
		json_measures(&json, &m);
		sb_puts(&json, ", \"functions\": [");
		for (i = 0; i < t->nfuncs; i++) {
			const Func *f = &t->funcs[i];
			if (owner[i] != j)
				continue;
			sb_puts(&json, first ? "\n  {\"name\": " : ",\n  {\"name\": ");
			first = 0;
			json_string(&json, f->name);
			sb_printf(&json, ", \"size\": \"%u\", \"fuzzy_match_percent\": %d, \"metadata\": {", f->size,
			          clean[i] ? 100 : 0);
			if (f->demangled) {
				sb_puts(&json, "\"demangled_name\": ");
				json_string(&json, f->demangled);
				sb_puts(&json, ", ");
			}
			sb_printf(&json, "\"virtual_address\": \"%u\"}}", f->addr);
		}
		sb_printf(&json, "], \"metadata\": {\"complete\": %s, ", m.complete_units ? "true" : "false");
		if (present) {
			sb_puts(&json, "\"source_path\": ");
			json_string(&json, u->path);
			sb_puts(&json, ", ");
		}
		sb_printf(&json, "\"progress_categories\": [\"%s\"]}}", cat_id[cat]);
		free(name);
	}
	sb_puts(&json, "\n], \"version\": 2, \"categories\": [");
	for (k = 0; k < 2; k++) {
		sb_printf(&json, "%s{\"id\": \"%s\", \"name\": \"%s\", \"measures\": ", k ? ", " : "", cat_id[k], cat_name[k]);
		json_measures(&json, &cats[k]);
		sb_putc(&json, '}');
	}
	sb_puts(&json, "]}\n");
	{
		/* the overall measures go first in the file; they are known only now */
		Str m = {0}, whole = {0};
		char *at = strstr(json.s, "@MEASURES@");
		json_measures(&m, &total);
		sb_putn(&whole, json.s, (size_t)(at - json.s));
		sb_puts(&whole, m.s);
		sb_puts(&whole, at + 10);
		sb_free(&json);
		sb_free(&m);
		json = whole;
	}
	sb_printf(&manifest, "{\n  \"default\": \"%s\",\n", PROGRESS_VERSION);
	if (commit)
		sb_printf(&manifest, "  \"commit\": \"%s\",\n", commit);
	sb_printf(&manifest, "  \"versions\": {\n    \"%s\": { \"report\": \"report.json\" }\n  }\n}\n", PROGRESS_VERSION);
	/* a relative folder is the checkout's */
	dir = out[0] && (out[1] == ':' || out[0] == '/' || out[0] == '\\') ? xstrdup(out) : path_join(repo_root(), out);
	path = path_join(dir, "report.json");
	if (write_file(path, json.s, json.len))
		die("cannot write %s", path);
	free(path);
	path = path_join(dir, "reports.json");
	if (write_file(path, manifest.s, manifest.len))
		die("cannot write %s", path);
	free(path);
	printf("progress: %u of %u functions (%.2f%%), %llu of %llu bytes (%.2f%%) matched under the rules, %u of %u units "
	       "complete\n", total.matched_functions, total.total_functions,
	       percent(total.matched_functions, total.total_functions), total.matched_code, total.total_code,
	       percent(total.matched_code, total.total_code), total.complete_units, total.total_units);
	printf("  from %s, for commit %s\n  wrote %s/report.json and %s/reports.json (version %s)\n", tsv,
	       commit ? commit : "(unknown)", dir, dir, PROGRESS_VERSION);
	fflush(stdout);
	if (publishing)
		publish(dir, commit);
	return 0;
}
