/* dvc: tools for the Da Vinci Code (PS2) matching decompilation. Shared declarations. */
#ifndef DVC_H
#define DVC_H

#define _CRT_SECURE_NO_WARNINGS
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

/* ---- util.c ---- */
__declspec(noreturn) void die(const char *fmt, ...);
void warn(const char *fmt, ...);
void *xmalloc(size_t n);
void *xcalloc(size_t n, size_t m);
void *xrealloc(void *p, size_t n);
char *xstrdup(const char *s);
char *xstrndup(const char *s, size_t n);

typedef struct {
	u8 *data;
	size_t size;
} Blob;
int read_file(const char *path, Blob *out); /* 0 on success; data is NUL-terminated */
int write_file(const char *path, const void *data, size_t size);
int file_exists(const char *path);
void make_parent_dirs(const char *path);

typedef struct {
	char *s;
	size_t len, cap;
} Str;
void sb_putc(Str *b, char c);
void sb_putn(Str *b, const char *s, size_t n);
void sb_puts(Str *b, const char *s);
void sb_printf(Str *b, const char *fmt, ...);
void sb_clear(Str *b);
void sb_free(Str *b);

u64 fnv1a(const void *p, size_t n, u64 h);
int sha256_file(const char *path, char hex[65]);

const char *repo_root(void);
char *path_join(const char *a, const char *b);
char *path_dir(const char *p);
const char *path_base(const char *p);
char *path_rel(const char *path); /* relative to the repo root, forward slashes */
void path_slashes(char *p);       /* backslashes to forward slashes */
int ends_with_ci(const char *s, const char *suffix);
int contains_ci(const char *hay, const char *needle);

typedef void (*WalkFn)(const char *path, void *ctx);
void walk_files(const char *dir, WalkFn fn, void *ctx); /* sorted, recursive */
int is_dir(const char *path);

/* ---- config.c ---- */
void config_load(void);
const char *config_get(const char *key);     /* dies when missing */
const char *config_get_opt(const char *key); /* NULL when missing */
char *input_path(const char *file);
char *main_checkout_dir(void); /* the main checkout of a linked worktree, or NULL */

/* ---- elf.c ---- */
typedef struct {
	u32 name, type, flags, addr, offset, size, link, info, align, entsize;
	const char *nm;
} Shdr;
typedef struct {
	const char *name;
	u32 value, size;
	u8 info, other;
	u16 shndx;
} Sym;
typedef struct {
	u32 offset;
	u32 sym;
	u8 type;
} Rel;
typedef struct {
	Blob b;
	int nsec;
	Shdr *sec;
	int nsym;
	Sym *sym;
} Elf;
#define STT_FUNC 2
#define STT_SECTION 3
int elf_parse(Elf *e, Blob b, const char *what);
int elf_section(const Elf *e, const char *name);
Rel *elf_rels(const Elf *e, int sec, int *count); /* sorted by offset */
const char *elf_sym_name(const Elf *e, u32 sym);
const char *reloc_type_name(u8 type);
u32 reloc_mask(u32 word, u8 type);

/* ---- target.c ---- */
typedef struct {
	u32 addr, size;
	const char *name;      /* mangled, from the symbol table */
	const char *demangled; /* from the map, or NULL */
	const char *unit;      /* source file basename from the map, or NULL */
} Func;
typedef struct {
	const char *name;
	int func; /* index into funcs */
} NameRef;
typedef struct {
	u32 addr, size;
	char *demangled, *unit;
} MapEnt;
typedef struct {
	u32 addr, size;
	char *sect, *name, *unit; /* name as the map prints it (demangled for C++ names) */
} DataEnt;
typedef struct {
	Elf elf;
	Blob corec;
	u32 corec_base, corec_end;
	Blob cored; /* the data overlay CORED.BIN, loaded at cored_base */
	u32 cored_base;
	Func *funcs;
	int nfuncs;
	NameRef *names;
	int nnames;
	Rel *rels;
	int nrels;
	MapEnt *map; /* the overlay's functions */
	int nmap;
	DataEnt *dmap; /* every symbol line of the map, all sections, by address */
	int ndmap;
	int *dmap_by_unit; /* indices into dmap, by unit and then address */
	int *symidx;       /* named symbols of the ELF, by name */
	int nsymidx;
	u32 gp;       /* _gp */
	int main_sec; /* the ELF's "main" section (its contents are in the file), or -1 */
} Target;
Target *target_load(void);
const Func *target_func_at(const Target *t, u32 addr);
const Func *target_func_containing(const Target *t, u32 addr);
int target_lookup(const Target *t, const char *name, int *first); /* count of functions with this name */
const Rel *target_rel_at(const Target *t, u32 addr);
const u8 *target_code(const Target *t, u32 addr, u32 size);
const u8 *target_bytes(const Target *t, u32 addr, u32 size); /* COREC, main-segment or CORED contents, or NULL */
const DataEnt *target_map_at(const Target *t, u32 addr);   /* a map entry at addr that names its unit */
int target_unit_entries(const Target *t, const char *unit, int *first); /* t->dmap[t->dmap_by_unit[first + i]] */
int target_syms_named(const Target *t, const char *name, int *first); /* t->elf.sym[t->symidx[first + i]] */
int unit_is_code(const char *unit);

/* ---- dwarf.c ---- */
typedef struct {
	u16 at;
	u8 form;
	u32 val;
	const u8 *blk;
	u32 blen;
	const char *str;
} Attr;
typedef struct {
	u32 off, len;
	u16 tag;
	int nattr;
	Attr attr[32];
} Die;
typedef struct {
	const u8 *d;
	u32 n;
	const u8 *line;
	u32 nline;
} Dwarf;
void dwarf_init(Dwarf *dw, const Target *t);
int dwarf_die(const Dwarf *dw, u32 off, Die *out);
const Attr *die_attr(const Die *d, u16 at);
const char *die_name(const Die *d);
void dwarf_type_name(const Dwarf *dw, const Die *d, Str *out, int depth);
void dwarf_location(const Attr *a, Str *out);
int dwarf_member_offset(const Attr *a, u32 *off);
const char *dwarf_tag_name(u16 tag);
char *dwarf_unit_path(const Dwarf *dw, const char *unit); /* the CU path whose basename is unit, or NULL */
void cmd_func_dwarf(const Dwarf *dw, const Func *f);
int dwarf_enum_elements(const Die *td, const char **names, u32 *vals, int max); /* -1: no element list */
int cmd_type(int argc, char **argv);
int cmd_layout(int argc, char **argv);

/* ---- lines.c ---- */
typedef struct {
	u32 off, line;
	const char *file; /* the source file the row's line is in, or NULL when unknown */
} LineRow;
const LineRow *target_line_rows(const Target *t, int func, int *n); /* line-0 rows left out, by offset */
int object_line_rows(const u8 *tab, u32 size, u32 func_size, LineRow **out);
int lines_compare(const LineRow *t, int nt, const LineRow *o, int no, char *msg, size_t n); /* 1 when equal */

/* ---- mips.c ---- */
#define NO_BASE 0xffffffffu
void mips_dis(u32 w, u32 pc, u32 base, char *out, size_t n);

/* ---- cromper.c ---- */
int cromper_compile(const char *code, size_t len, const char *flags, Blob *obj, Str *err);
int cromper_check(Str *report);

/* ---- flatten.c ---- */
typedef struct {
	char **files;    /* repo-relative paths */
	int nfiles;
	int *file;       /* per output line: index into files, -1 for a #line directive */
	u32 *line;       /* per output line: its line in that file */
	int n, cap;
} LineMap;
int flatten_unit(const char *path, int directives, Str *out, Str *flags, Str *err, LineMap *map);
const char *linemap_at(const LineMap *m, u32 out_line, u32 *line);
void linemap_free(LineMap *m);

/* ---- rebuild.c ---- */
/* Writes an object function's code to out with every relocation resolved against retail's addresses.
 * 0 on success; -1 with why set when a referent cannot be resolved; -2 when a referent's data differs from
 * retail's. trace, when given, gets one line per relocation. */
int relocate_function(const Target *t, const Elf *oe, int sec, const Rel *rels, int nrels, u32 value, u32 size,
                      const char *unit, u8 *out, Str *why, Str *trace);
enum { DATA_STRING = 1, DATA_FLOAT = 2, DATA_OTHER = 4 };
enum { DATA_NO_PAIR, DATA_NO_SIZE, DATA_OUTSIDE }; /* why a datum can't be compared */
/* Compares the anonymous data a function matched at tf references with retail's at the addresses retail's code
 * reaches: a DATA line in out for each that differs, and a bit per kind that differs. */
int data_check(const Target *t, const Func *tf, const Elf *oe, int sec, const Rel *rels, int nrels, u32 value,
               u32 size, Str *out, int *compared, int unchecked[3]);

/* ---- config.c (inputs) ---- */
int input_expected_sha256(const char *file, char hex[65]); /* from config/inputs.tsv; 0 when found */

/* ---- match.c ---- */
int cmd_match(int argc, char **argv);
/* Our object's symbols in retail's spelling: anonymous namespaces and local classes are named after the file the
   compile service compiles ("code.cpp"), not the unit. */
void object_retail_names(Elf *e, const char *unit_path, const Target *t);
int cmd_report(int argc, char **argv); /* also 'rebuild' */
int cmd_unit(int argc, char **argv);

/* ---- rules.c ---- */
int cmd_rules(int argc, char **argv);
const char **rules_scan(const Target *t); /* by target function index: ok, pending:R..., asm */

/* ---- data.c, vtcheck.c, units.c ---- */
int cmd_evidence(int argc, char **argv);
int cmd_vtables(int argc, char **argv);
int cmd_units(int argc, char **argv);
int cmd_progress(int argc, char **argv);
/* ---- evidence generators: dwarf.c, skeleton.c, header.c, vtable.c ---- */
typedef struct {
	const char *file;
	u32 off;
} FunctionDie;
FunctionDie *dwarf_functions(const Target *t, const Dwarf *dw); /* indexed like t->funcs */
u32 dwarf_next(const Die *d);
u32 dwarf_field(const Dwarf *dw, const Die *d, Str *type, Str *suffix);
void dwarf_signature(const Dwarf *dw, u32 off, const Func *f, const char *owner, Str *out);
/* The demangled name decoded from f->name, for names the map cuts off at its fixed width. */
int cw_demangle(const Func *f, Str *out);
typedef struct {
	u32 word;
	const char *symbol, *name;
} VSlot;
typedef struct {
	const Sym *sym;
	VSlot *slots; /* includes the two leading words, caller frees */
	int count;
} VTable;
int vtable_read(const Target *t, const char *key, VTable *vt);
int cmd_vtable(int argc, char **argv);
int cmd_header(int argc, char **argv);
int cmd_skeleton(int argc, char **argv);

/* ---- sibling.c ---- */
int cmd_shh(int argc, char **argv);

/* ---- unit toolchain and EE assembly ---- */
void target_overlay_only(void);
char *map_owner(char *raw);
const char *unit_compiler(const char *path, Str *flags);
int compile_with(const char *compiler, const char *code, size_t len, const char *flags, Blob *obj, Str *err);
const char *unit_owner(const char *relative);
int unit_assembly(const char *unit);
typedef struct {
	const char *name, *symbol;
	u32 line, off;
	u8 type;
} AsmLine;
int assemble_ee(const char *path, Blob *obj, AsmLine **lines, int *count);
void assembly_rels(Elf *e, Rel **rels, int *counts, const Sym *fn, const AsmLine *line);

#endif
