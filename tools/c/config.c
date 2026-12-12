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

char *input_path(const char *file)
{
	const char *dir = getenv("DVC_INPUTS");
	char *d = dir ? xstrdup(dir) : path_join(repo_root(), "inputs");
	char *p = path_join(d, file);
	free(d);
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
