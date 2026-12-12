/* Map owners keep archive identity even when two libraries use the same filename. */
#include "dvc.h"

int unit_assembly(const char *unit)
{
	return unit && (ends_with_ci(unit, ".s") || ends_with_ci(unit, ".dsm"));
}

const char *unit_owner(const char *relative)
{
	if (!_strnicmp(relative, "src/lib/", 8) && _strnicmp(relative, "src/lib/Metrowerks/", 19))
		return relative + 4;
	return path_base(relative);
}

static int matches(const char *pattern, const char *name)
{
	const char *star = strchr(pattern, '*');
	if (!star)
		return !_stricmp(pattern, name);
	size_t n = (size_t)(star - pattern);
	if (_strnicmp(name, pattern, n))
		return 0;
	name += n;
	do {
		if (matches(star + 1, name))
			return 1;
	} while (*name++);
	return 0;
}

const char *unit_compiler(const char *path, Str *flags)
{
	const char *id = config_get("compiler"), *options = config_get("cflags");
	char *relative = path_rel(path), *file = path_join(repo_root(), "config/units.tsv");
	const char *name = !_strnicmp(relative, "src/", 4) ? relative + 4 : relative;
	Blob table, source = {0};
	char *line, *next;
	if (read_file(file, &table))
		die("cannot read %s", file);
	for (line = (char *)table.data; line; line = next) {
		char *compiler, *args;
		next = strchr(line, '\n');
		if (next)
			*next++ = 0;
		line[strcspn(line, "\r")] = 0;
		if (!*line || *line == '#')
			continue;
		if (!(compiler = strchr(line, '\t')) || !(args = strchr(compiler + 1, '\t')))
			die("bad config/units.tsv row: %s", line);
		*compiler++ = 0;
		*args++ = 0;
		if (!matches(line, name) && !matches(line, path_base(name)))
			continue;
		if (strcmp(compiler, "-"))
			id = compiler;
		if (strcmp(args, "-"))
			options = args;
		break;
	}
	sb_puts(flags, options);
	if (!read_file(path, &source)) {
		line = (char *)source.data;
		for (int i = 0; line && i < 40; i++, line = next) {
			next = strchr(line, '\n');
			if (next)
				*next++ = 0;
			line += strspn(line, " \t");
			if (!strncmp(line, "// compiler:", 12)) {
				line += 12;
				line += strspn(line, " \t");
				line[strcspn(line, " \t\r")] = 0;
				if (!*line)
					die("%s: empty compiler id", path);
				id = line;
				break;
			}
		}
	}
	id = xstrdup(id);
	free(source.data);
	free(table.data);
	free(relative);
	free(file);
	return id;
}
