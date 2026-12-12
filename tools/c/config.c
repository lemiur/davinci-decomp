/* config/target.tsv and the inputs folder. */
#include "dvc.h"

typedef struct {
	char *key, *val;
} Kv;

static Kv *kv;
static int nkv;

void config_load(void)
{
	Blob b;
	char *path = path_join(repo_root(), "config/target.tsv");
	char *line, *next;
	if (kv)
		return;
	if (read_file(path, &b))
		die("cannot read %s", path);
	for (line = (char *)b.data; line && *line; line = next) {
		char *tab, *end;
		next = strchr(line, '\n');
		if (next)
			*next++ = 0;
		end = line + strlen(line);
		while (end > line && (end[-1] == '\r' || end[-1] == ' '))
			*--end = 0;
		if (!*line || *line == '#')
			continue;
		tab = strchr(line, '\t');
		if (!tab)
			continue;
		*tab = 0;
		kv = xrealloc(kv, sizeof *kv * (nkv + 1));
		kv[nkv].key = xstrdup(line);
		kv[nkv].val = xstrdup(tab + 1);
		nkv++;
	}
	free(path);
}

const char *config_get_opt(const char *key)
{
	int i;
	config_load();
	if (!strcmp(key, "cromper") && getenv("DVC_CROMPER"))
		return getenv("DVC_CROMPER");
	for (i = 0; i < nkv; i++)
		if (!strcmp(kv[i].key, key))
			return kv[i].val;
	return NULL;
}

const char *config_get(const char *key)
{
	const char *v = config_get_opt(key);
	if (!v)
		die("config/target.tsv has no '%s'", key);
	return v;
}

/* The main checkout of a git worktree, from the worktree's ".git" file ("gitdir: <main>/.git/worktrees/<name>"),
   or NULL when the checkout is not a linked worktree. */
static char *main_checkout(void)
{
	Blob b;
	char *p = path_join(repo_root(), ".git"), *dir, *end, *cut, *main = NULL;
	if (read_file(p, &b)) {
		free(p);
		return NULL;
	}
	free(p);
	dir = (char *)b.data;
	if (!strncmp(dir, "gitdir:", 7)) {
		dir += 7;
		while (*dir == ' ')
			dir++;
		for (end = dir; *end && *end != '\r' && *end != '\n'; end++)
			;
		*end = 0;
		path_slashes(dir);
		cut = strstr(dir, "/.git/worktrees/");
		if (cut) {
			*cut = 0;
			main = xstrdup(dir);
		}
	}
	free(b.data);
	return main;
}

/* An input file: in DVC_INPUTS when that is set, else in the checkout's inputs folder, else, in a linked worktree,
   in the main checkout's. */
char *input_path(const char *file)
{
	const char *dir = getenv("DVC_INPUTS");
	char *d = dir ? xstrdup(dir) : path_join(repo_root(), "inputs");
	char *p = path_join(d, file);
	free(d);
	if (!dir && !file_exists(p)) {
		char *main = main_checkout();
		if (main) {
			char *md = path_join(main, "inputs"), *mp = path_join(md, file);
			free(md);
			free(main);
			if (file_exists(mp)) {
				free(p);
				return mp;
			}
			free(mp);
		}
	}
	return p;
}

int input_expected_sha256(const char *file, char hex[65])
{
	Blob b;
	char *p = path_join(repo_root(), "config/inputs.tsv"), *line, *next;
	int rc = -1;
	if (read_file(p, &b))
		die("cannot read %s", p);
	free(p);
	for (line = (char *)b.data; line && *line; line = next) {
		char name[128], want[80];
		next = strchr(line, '\n');
		if (next)
			*next++ = 0;
		if (*line == '#' || sscanf(line, "%127[^\t]\t%79[^\t\r]", name, want) != 2 || strcmp(name, file) || strlen(want) != 64)
			continue;
		memcpy(hex, want, 65);
		rc = 0;
		break;
	}
	free(b.data);
	return rc;
}

char *main_checkout_dir(void)
{
	return main_checkout();
}
