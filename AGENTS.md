# The Da Vinci Code (PS2) matching decompilation: agent guide

Write C++ source that, compiled with the original compiler and flags, emits object code identical to the game
code in `COREC.BIN` and `SLUS_200.01` of the April 18, 2006 prototype, function by function. Correct structure outranks any score:
classes, types, member layout, control flow and referents.

The point is source a reader can understand. Every function must pass the reader test of the `decomp-code-rules`
skill: would a programmer on the original team have typed this? Source that matches through tricks is not a
match. The skills `matcher`, `wall-identifier`, `helper-recovery` and `permute` use the verbs below. **This file
takes precedence over them.**

## Project adapter

All tools are subcommands of one C program, `build\tools\dvc.exe` (sources in `tools/c`, built by
`tools\build-tools.cmd`). It works on the checkout around the current directory, or on `DVC_ROOT`. In a linked git
worktree it reads the inputs from the main checkout's `inputs/` when its own has none.

**Tooling is written in C** (owner preference): new tools are `dvc` subcommands in `tools/c`. Avoid Python; a
one-off check while investigating is fine, but nothing that others depend on.

| verb | command |
|---|---|
| `build` / `report` | `dvc report [--units]`: compiles every unit under `src/`, reports rule and byte matches per image and in total, lists assembly separately, writes `build/report.tsv`, and rebuilds `build/COREC.BIN` and `build/SLUS_200.01` (see "What counts as a match"). Also prints `match`'s `DATA` lines, with a `data (R38)` summary by kind: such functions count as pending, stay in "bytes matched", are left out of the rebuild (`data` in the rebuild column) and don't fail the gate |
| `match <unit>` | `dvc match src/<path> [--lines] [--all]`: `--lines` sets each function's line rows beside the recorded ones (from the compile without `#line`, where `__LINE__` and `__FILE__` keep their original values); `--all` also lists functions the object has and the target doesn't. A matched function is followed by a `DATA` line for each anonymous datum it references (string literal, `@N` constant, jump table, other `@`-named data) whose bytes differ from retail's at the address retail's own instruction reaches, and is then `MATCH-PENDING` (R38) |
| `diff <function>` | `dvc match src/<path> --diff <name substring or 0xaddress>` |
| `disasm` and function evidence | `dvc func <mangled name, demangled substring or 0xaddress>`: unit, defining file, parameters and locals with their registers or stack slots, line table, disassembly with relocations and VU0 macro-mode operands |
| `class` | `dvc type <Class|Enum> [--all]` (members, offsets, bases; an enum's enumerator names and values; `--all` lists every distinct definition) |
| `layout` | `dvc layout <Class> [<File.h>]` compiles the header defining Class and compares the layout our compiler gives it (size, bases, member offsets) with the debug info's. Use it before and after changing a class, instead of inferring a layout from matched offsets. Exit 1 on a difference. |
| unit evidence | `dvc unit <file>` or `dvc unit "Libkernl.a tlbfunc.o"`: the unit's source path and every function with its defining file, first line and match status |
| lane planning | `dvc units [text] [--sort size\|funcs\|matched\|path] [--todo] [--headers]` lists EE and VU units, source presence, byte matches from the last report and optional line-table headers |
| data | `dvc data <symbol \| 0xaddress> [bytes]` shows annotated words and strings. `dvc global <name>` shows located DWARF globals and statics with initial contents |
| references | `dvc refs <function>` shows relocations with inline data. `dvc xref <function \| global \| 0xaddress>` lists referring functions in both images by unit |
| R13 | `dvc vtables <src/...cpp> [--class <Name>]` compares emitted tables with retail (two head words, then four-byte slots). Differences exit 1 |
| file layout | `dvc defs <File.h \| File.cpp>`: every function the debug info defines in that file, with its recorded first and last line |
| source frames | `dvc skeleton <File.cpp \| File.h> [--write]`: print commented frames or fill only blank ranges under src/. `dvc skeleton --check <file>` compares existing definitions' declarator and brace lines. Placement outside recorded rows is inferred. |
| class draft | `dvc header <Class>... [--out <file>]`: distinct layouts, dependencies, gaps, inferred vptr placement and method declarations. Null slots have no recorded target. |
| virtual slots | `dvc vtable <Class \| __vt symbol \| 0xaddress>`: ELF table words, symbols and map names |
| lookup | `dvc find <text>`, `dvc files [text]` |
| sibling source | `dvc shh <function \| 0xaddress> [--full] [--loose]`: the Silent Hill: Homecoming project's matched source for the function's namesake (same qualified name, ranked by parameter types; `--loose` matches the method name in any class, for classes renamed since 2006); `dvc shh --unit <File.cpp>` lists a unit's functions with their namesakes. Needs `shh_root<TAB><path>` in the unversioned `config/local.tsv` (a worktree reads the main checkout's) or `DVC_SHH`. Caches declarators in `build/shh.idx` by tool build, source paths, sizes and write times. A draft, never evidence ("Evidence") |
| machine check | `dvc doctor` |
| `gate` | `dvc report`: exits with 1 when a unit fails to compile, a function is a `REFERENT`, or either rebuilt file fails its pinned SHA-256 check. In a worktree it also lists (`LOST`) the functions main matched where the branch left it (the main checkout keeps each report as build/reports/<commit>.tsv; `git merge-base HEAD main` picks it) and this tree doesn't: a match must never be lost. Without a saved base it falls back to main's latest report, which may be ahead of the branch |
| referent evidence | `dvc rebuild`: the same as `report`, also listing each spliced function with its referents, including pooled literals checked at the linked GP address and statics from the mapped unit, and explaining any omissions |
| `rules` | `dvc rules [<file | folder>...] [--advisory] [--strict]` checks source rules in those files and folders (default src/ and include/). Strict exits 1 for match findings. `dvc rules --test` checks fixtures. |
| progress | `dvc progress [--out <folder> \| --publish]` writes objdiff's `report.json` (report version 2) and a `reports.json` manifest for HEAD from `build/reports/<HEAD>.tsv`; `--publish` commits them to the `progress` branch and pushes it (see "Public progress") |
| `permute` | none yet |

## Target

**Scope (owner ruling 2026-12-12): every function of the game's two EE binaries, everything that isn't data.**

| code | where | functions | bytes | compiler |
|---|---|---|---|---|
| studio C/C++ units | COREC overlay | 24,959 | 5.38 MB | CodeWarrior PS2 3.0 b52 |
| Parsifal XML parser (`Parsifall.a`) | COREC | 50 | 29,308 | CodeWarrior compatible, version to prove |
| VU microcode (`ps2shaders.dsm`) | COREC, from `0x00721380` | 31 programs | 35,944 | VIF/VU assembler needed |
| studio C/C++ (`ps2main.cpp`, `ps2exceptions.cpp`, `ps2_iop.cpp`, `StdMalloc.cpp`, ...) | `SLUS_200.01` main segment | 79 | 17,092 | CodeWarrior |
| Metrowerks runtime (`mwUtils_PS2.c`, `gcc_wrapper.c`, `local_MSLGCC_PS2.LIB`) | main | 14 | 1,476 | CodeWarrior, version to prove |
| Sony SDK libraries (libkernl, libcdvd, libpad, libmc, libdma, libgraph, ...) | main | 647 | 86,804 | Sony ee-gcc 2.x and assembly, version to prove |
| GNU libgcc, libm, libg | main | 146 | 54,720 | ee-gcc, version to prove |
| RAD Bink (`binkps2.a`) | main | 240 | 104,176 | ee-gcc 2.x, version to prove |
| `boot.s` | main | 3 | 464 | CodeWarrior EE assembler compatible |

- Assembly (`boot.s`, the VU microcode, any library function the evidence shows was written in assembly) is
  reconstructed as assembler source, checked byte for byte by the gate, and reported as `ORIGINAL-ASM`, apart from
  the two numbers ("Code rules").
- The IOP modules (`.IRX`) on the disc are not targets. Data (`CORED.BIN`, the main segment's data sections) is not
  a target; the gate compares the data that matched functions reference.
- The 1,129 main functions are the sized `.text` entries in XMAP's `# .main`, excluding the section itself.
  The ELF supplies linkage names, aliases, file-backed `main` bytes and 85,801 `.relmain` relocations (including
  data). Both images use the same relocation and referent checks. `doctor` retains its overlay-only inventory.

- `inputs/COREC.BIN` is the overlay: a 0x40-byte CodeWarrior "MWo3" header, then text from `0x001d4b40`. It loads
  at `0x001d4b00`, so file offset = address − `0x001d4b00`. All 98,065 `R_MIPS_26` relocations in the symbol ELF
  land on their targets in these bytes.
- `inputs/SLUS_200.01` is the same link's boot ELF. Its `corec.bin` section is empty, but it keeps the symbol
  table, the relocations of both images and DWARF 1 debug info. For units with DWARF these record parameters and
  locals (with registers or stack slots), class layouts and line tables.
- `inputs/XMAP.TXT` lists linked symbols with their demangled names and object owners
  (`(StdString.cpp)`). That source file is the **unit**.
- The 25,009 overlay functions include 50 from the prebuilt `Parsifall.a` (public domain, with a request in
  `COPYING` to keep the copyright notice and document changes). VU programs are counted separately.
- COREC holds the units' `.text`. The main segment of `SLUS_200.01` holds vtables (`TFile::__vt` at
  `0x00190280`), small data and literals. BSS has no file contents.
- `inputs/CORED.BIN` loads at `0x0078db00` and ends before `0x007e9c80`. After its MWo3 header and padding,
  unit data starts at `0x0078dc00`, including `.data`, `.rodata` (strings and tables), `.init` and `.ctor`.

## Toolchain

- **Compiler:** Metrowerks CodeWarrior for PS2, "3.0 build 52" (July 2003), `mwcps2-3.0b52-030722` in
  `config/target.tsv`. The evidence:
  - The 3.0.1 line (builds 44 to 210), 3.0, 3.0.1, 3.0.3, 2.4 and 2.3 fail functions that match on 3.0 builds
    22–52: `RemoveCharacter`, `TVector2::Normalize`, `Normal`.
  - Build 22 calls `__clear(&tmp, 1)` to value-initialise an empty temporary. Later builds store
    `sb zero, N(sp)`. Retail has no `__clear` and passes `opt::detail::IsPODTag<0>` with `sb zero`.
  - Build 38 keeps the loop-invariant stack address `&data.m_dSpheres.pData` in `fp` in
    `TXMLPropertyTextStreamReader::XML_ElementList<TBumpCollection>`; retail and builds 50 and 52 recompute it
    in the loop. That function matches on 50 and 52 under every flag set tried, and never on 38.
  - Build 50 (May 2003) emits the same code as 52 almost everywhere, but six functions match only on 52 and none
    only on 50: `TMaterial::TMaterial`, `TPolyRenderer_Implement::TPolyRenderer_Implement`, `TSFXManager::Init`,
    `TIF_Render_Ext_Implement::Font_CreateFromFile` and `Font_CreateFixedWidth`, and
    `TCinematicSubtitleInstance::DoCreate`. In `TMaterial::TMaterial` build 50 converts the float to unsigned once
    and stores the result four times; retail and build 52 repeat the conversion for each store. The two builds
    also number local classes differently (`TInline$1453` against `$1445`).
  - Star Wars: Episode III (PS2, 2005, same engine) has build 52's form of `TMaterial::TMaterial` and was built
    with build 52 too, but with `-O4,p` instead of `-O4` (see "Flags"). No other build reproduces any of its
    functions that build 52 misses.
- **Flags** (`cflags`): `-O4 -char unsigned -inline auto,level=8 -inline bottomup -Cpp_exceptions off -RTTI off -str pool -g -lang=c++`.
  - `-g`: retail was compiled with debug info (its DWARF names `C:\Slayer\DVC\...` sources). It leaves the code
    of every matched function unchanged and gives each function a line table to compare. It also makes the
    compiler emit unreferenced inline functions; retail's linker dead-strips those (`mwldps2 -deadstrip` is its
    default), so `match` lists them as not in the target.
  - `-Cpp_exceptions off`: with exceptions on, no build emits `j` tail calls; retail has 3,416 of them
    (`TFile::SeekStart`).
  - `-RTTI off`: retail has 1,474 vtables (`__vt__`) and no `__RTTI__` symbol or `__dynamic_cast`, and its vtables'
    first head word is 0. With RTTI on, every emitted vtable points its head at a `__RTTI__` record (`dvc vtables`).
    The engine has its own RTTI (`rtti_cast`, `StdRtti.h`).
  - `-str pool`: a unit's string literals are one `@stringBase0` object, as in 441 units of the map. It changes
    code where a function uses several strings (one base load): `TFileText::Write`, `TTextReader::AddString`,
    `TTimer::TTimer` and `MakePakFilename` match only with it, and none is lost. The rebuild resolves a reference into
    the pool by the string's contents in retail's pool, so a function's strings check before the unit is complete.
  - `-char unsigned`: `RemoveCharacter` and `IsSeparator` compare chars as unsigned.
  - `-inline auto,level=8`: small functions are inlined without the keyword (`Normal` expands `Normalize`), and
    `XML_ElementList<TBumpCollection>` needs the destroy loop inlined 5 levels down. Levels 5 to 8 give the same
    output on every function so far.
  - `-inline bottomup`: the inliner decides callees before callers. As the default it matched 128 more functions
    (gensound.cpp, INewGuiManager.cpp, IBloomManager.cpp, PathNode.cpp and others) and lost 3; 32 units had already
    set it one by one. The three units that lose a match with it keep top-down inlining in `config/units.tsv`.
  - `-O4`: scheduling and tail calls. `-O3` and `-O4,s` give the same output on every function tried;
    `-O4,p` changes `XML_ElementList<TBumpCollection>` and no longer matches. Star Wars: Episode III was built
    with `-O4,p`, which leaves more branch delay slots as `nop`. Compile with `// flags: -O4,p` before comparing a
    function with its bytes.
  - Enums are 4 bytes with no enum option, even when every value fits in a byte: a compile probe shows it, and the
    debug info records `TTextureMaterialType` (values -1 to 25) as 4 bytes. Not settled yet: anything no matched
    function exercises.
- `config/units.tsv` selects per-unit defaults. Each row has three tab-separated fields (pattern, compiler ID,
  flags). The first case-insensitive match against the path below `src/` or its basename wins. `*` matches any
  sequence and `-` inherits that field from `target.tsv`. A unit's first 40 lines may set `// compiler: <cromper id>`
  and append `// flags: ...`. Both effective settings enter the C/C++ object cache key. Prove exceptions from the bytes.
- The ELF's single `.comment` says `MW MIPS C Compiler (2.4.1.01)` without an object attribution. Parsifal has
  CodeWarrior-style `@N` constants and b52 reproduces `BufferedIStream_Free` in C mode. The SDK and Bink have
  `gcc2_compiled.` and `__gnu_compiled_c` labels. Try Sony ee-gcc 2.95.3 for these and the GNU archives.
  The exact release and flags remain unproven. `ee-gcc` in the table is a placeholder until cromper offers an ID.
- `.s` files use CodeWarrior's EE function assembler through cromper. Declare external calls with `.extern name`,
  wrap each function in `.ent name` and `.end name`, and put each instruction or label on its own line.
  `dvc` supplies C linkage, records the instruction lines and creates MIPS HI16/LO16 relocations for
  `%hi(symbol)` and `%lo(symbol)`. No scheduling or automatic delay slots. The assembler runs on each build.
- `src/ps2shaders.dsm` is one VIF/VU unit with a `.vutext` section. Keep the map's `VU..._Begin` and
  `_$VU..._End` labels around each program, excluding alignment between programs. The index uses these ranges.
  No VU assembler is exposed by local cromper or on PATH. Building a `.dsm` fails explicitly until a DVP
  assembler is connected. The EE disassembler does not decode VIF/VU instructions.

### How a unit is compiled

cromper compiles one text with `-nostdinc` and no include folders, so `dvc` flattens the unit first: each
`#include` becomes the file's text between `#line` directives, so `__LINE__` and error positions stay right.
Lookup follows CodeWarrior's recursive access paths:

- for a quoted name, the including file's folder first;
- then any file under `include/` or `src/` whose path ends with the name. A name that matches several files is
  reported.

An include that resolves nowhere is left in place, and the compiler reports it.

Each C/C++ unit is compiled twice:

- **for the bytes**, with the `#line` directives, so `__LINE__` and error positions are the original ones;
- **for the line tables**, without them: under `#line` CodeWarrior drops most line rows of template instances.
  `dvc` maps each row's flattened line back to its file and line.

Objects are cached in `build/obj` by the hash of the flattened text, compiler and flags (`.o` and `.lines.o`).
The text that was sent is kept beside each object as `.i`.

## What CodeWarrior does with source (observed)

- **Function order:** a unit's functions are emitted in **reverse** source order. `dvc unit` shows addresses
  rising as source lines fall. Keep functions in source order (ascending lines) in the file.
- **Vtable pointer placement:** the pointer goes where the class's first virtual function is declared. Data
  members declared before it come first (`TArchive`: members at +0x0..+0xc, pointer at +0x10). Declaration
  order in a header is therefore layout.
- **Vtable words:** the primary table starts with two zero words (RTTI/offset), then 32-bit function addresses
  from +0x8 (slot 0). `TFile::SeekStart` is slot 7 at +0x24. Null slots occur inside abstract tables, so use
  the ELF symbol size to find the end.
- **Template instances** are local to each unit (the map shows `(func,local)`), so one instance can exist
  several times at different addresses. `match` compares against the copy the map gives to the unit's own
  object when there is more than one.
- **Implicit members** are emitted where the unit needs them: destructors, the vtable's functions, and inline
  functions whose address is taken (`TCollisionParams_Cylinder::GetRTTI`). They show in `match` output, and
  they match only once the class is complete.
- **Debug info quirks:** `bool` is recorded as `unsigned char`. The `const` on a pointer's target is dropped
  (`name : char*` for a `const char*` parameter). Template classes are named without arguments (`TArray`).
  Typedefs are not recorded. Only files that define a function appear in `dvc files`.
- **Mangling:** a `bool` template argument mangles as `<0>`/`<1>`, as retail's `IsPODTag<0>` shows.
- **Inline assembly:** `asm { sqrt.s retVal, value }` in `MSqrt` reproduces retail's `sqrt.s` plus two nops.
  `asm volatile { }` keeps the code around a block in source order: the VU0 blocks in `ps2StdMathVector.h` are
  volatile, which matched 23 functions at once and lost none. Without it the scheduler moves loads and stores
  across them.
- **Line rows:** most functions' first row is the `{` line and the last is the `}` line. Some put the first
  row on the first statement instead (`Normal`). A one-line function has a single row. `dvc func` prints the
  recorded rows; trust them over these patterns.

## Source conventions

- **Units mirror the original tree.** A unit's path is its recorded path below `C:\Slayer\DVC\`
  (`C:\Slayer\DVC\Slayer\Standard\StdString.cpp` becomes `src/Slayer/Standard/StdString.cpp`; `dvc unit` prints
  it). Headers go where the debug info names them (`dvc files`, or `defined in` from `dvc func`). A header the
  debug info doesn't name goes beside its users, under the name the engine's later code uses.
- **Archives** use `src/lib/<archive>/<member>.c` with the map's spelling, dropping ar padding, trailing slash
  and `.o` or `.obj`. For example `dvc unit lib/Parsifall.a/parsifal.c` and `dvc unit "Parsifall.a parsifal.o"`
  identify the same member. No Parsifal source path survives in the debug info. Preserve truncated names and use
  `offset-19.c` for the unresolved ar name `/19`. Libkernl's syscall stubs and exception handlers are `klib.s` and
  `tlbtrap.s`. Loose CodeWarrior support sources outside the game tree go under `src/lib/Metrowerks/`.
- **Names come from the debug info:** classes, members, parameters, locals. A name that reaches the bytes
  (mangled names) is never changed.
- **Placeholders:**
  - `unk<HEX>` is a member span at that offset whose type is not reconstructed yet. Its comment lists the
    recorded member names it stands for.
  - A class whose later members aren't declared yet says so in a comment.

  Both are open work.
- **Files are line-faithful** (owner ruling, 2026-12-12). Every line-table row of every function falls on its
  recorded line, in units and in headers alike:
  - `dvc defs <file>` lists the line ranges the debug info records for a file. Place each function there, and
    fill the gaps with blank lines.
  - Lines with no recorded row (includes, class bodies, declarations, comments) go wherever they fit, as long as
    they don't move a recorded row.
  - `match` checks the rows. A function whose bytes match but whose rows don't is not finished: `dvc unit`
    shows it as `MATCH*`, and `report` counts it outside "on their recorded lines".
- **SDK headers:** `include/` holds stand-ins written here with only the declarations the source uses (for
  example `sifdev.h`, `eetypes.h`). Sony's headers are not copied in.
- **Explicit template instantiation** stands in for an original caller that is not reconstructed yet, with a
  comment saying so (`TBoneBumpLibrary.cpp`).

## What counts as a match

`MATCH` from `match` or `report` means:

- the same size and every word equal;
- every relocated field masked, with the relocation's type equal;
- the relocation's referent equal by name (compiler counters `$N` ignored).

Referents without a stable name (`@N` labels, string pools, `@STRING@` and `@LOCAL@` objects, section symbols) are
matched for being anonymous on both sides, and their contents are checked instead (R38). **Owner ruling 2026-12-18:
a function whose referenced strings or constants differ from retail counts as open until they are fixed; the code
bytes alone don't make it matched.** `match` and `report` compare each anonymous datum a matched function references
with retail's bytes at the address retail's own instruction reaches: a pooled string as one NUL-terminated string
(the pool's order is the unit's), other data in full with its size from the map, a jump table's cases by the
instruction they reach. Each one that differs is a `DATA` line naming the referent and both contents; the function
is `MATCH-PENDING` with `pending:R38`, out of "matched under the rules" but still in "bytes matched", and left out
of the rebuild. Not compared: data without contents (`.bss`), named data (the rebuild compares it, below), a LO16
whose `lui` isn't found, and a section-relative reference to data that isn't a string (it has no extent).

`report` rebuilds `build/COREC.BIN` and `build/SLUS_200.01` from retail copies. It writes each
matched function's code at its address, with every relocation resolved against retail's addresses:

- an archive section-relative reference through the member's unique input section start in the map,
- a named referent through the symbol ELF's symbol table, preferring the copy that the map gives to the same
  unit;
- a constant or file static whose name carries a compiler counter (`@123`, `name$123`) through the map's entries
  for the unit, by section, size and contents.

Data the unit defines (constants, tables) is also compared with retail's bytes where both sides have them, the
sizes are equal and the data holds no relocations. This check reads the main segment of `SLUS_200.01` and
`CORED.BIN`; the COREC hash covers neither.

- A function whose relocated code, or whose named data, differs from retail's is **not a match**: `report` prints
  it as `REFERENT`, marks it `referent` in `build/report.tsv`, and exits with 1. A wrong constant (`Add(0)` where
  retail passes 1) is caught this way. Anonymous data that differs is R38 above: pending, not a gate failure, and
  not `LOST`.
- A function with a referent that can't be resolved yet (a section-relative reference) is left out of the
  rebuild and still counts as a match. `dvc rebuild` lists these with the reason.

Both rebuilt files are hashed in full against `config/inputs.tsv`. Until every function matches, the other
functions' bytes are retail's, and so are the header, the VU code from `ps2shaders.dsm` and the padding. So an
equal hash says that no matched function is wrong; it does not prove the source builds the overlay. Relinking
it from source is future work: CodeWarrior's own linker (`mwldps2.exe`, "3.0 build 27") is in the build-52
compiler folder in WSL and runs in the cromper container.

A function is finished when it matches, its referents are right, **and** any recorded rows are on their original
lines (`[lines ok]`). Stripped archive members have no recorded rows to check. The percentages are navigation; the goal is every function exact.

## Code rules

The catalogue is the `decomp-code-rules` skill; this section is its project profile and overrides it.

1. **The bytes win.** A change made for style must not change what the compiler emits. When a rule and the bytes
   disagree, keep the bytes and write `// RULE-EXCEPTION: <rule>, <reason the bytes give>` at the code.
2. **Identical bytes alone are not a match.** A function counts as matched only when its bytes match *and* it
   passes every [match] rule (R1, R2, R4, R13, R17, R18, and the project's R38). Byte-exact but failing one is `MATCH-PENDING`: kept as
   the best-known source, counted in "bytes matched" and not in "matched under the rules", and open work. A
   function the evidence shows was written in assembly is `ORIGINAL-ASM`, listed apart and counted neither way.
3. **Two numbers, always:** **matched under the rules** (the headline) and **bytes matched**.

### Project profile

| item | this project |
|---|---|
| dialect (R22) | CodeWarrior PS2 3.0 C++ (C++98 era, with CW extensions). In use and accepted: namespaces (`opt::detail`), class templates with partial specialisation, `bool`, `asm { }` blocks (`MSqrt`), `-char unsigned`. Exceptions are off (`-Cpp_exceptions off`); the engine's own RTTI (`rtti_cast`, `StdRtti.h`) stands in for C++ RTTI. Enums are 4 bytes (see the flags above). Not settled: the width of `long`; prove it from the bytes before relying on it. |
| naming (R7, R8) | **From the debug info and the Slayer engine (owner ruling 2026-12-12).** Recorded names are evidence and keep their spelling: classes, members, parameters, locals (`dvc func`, `dvc type`) and mangled names. Names the debug info doesn't record follow the engine's style, as this binary and the Silent Hill sibling show it: classes PascalCase with a `T` prefix for concrete and engine types (`TString`, `TFile`) and `I` for game-object interfaces and systems (`IObject`, `ICharacter`); members `m_` plus a type tag plus camelCase (`m_pParams`, `m_dItem` for dynamic arrays, `m_bFlag`, `m_fValue`), and the original's untagged or bare names (`pData`) where recorded; methods PascalCase, verb first; globals `g` prefix, static members `sm_`. |
| layout (R23, R32, R33) | **Line-faithful** (see "Source conventions"): every recorded row on its recorded line. Allman braces, tab indent. A one-statement body sits on the line after its `if`/`else`/loop without braces where the rows leave no line for a brace (`RemoveCharacter`: `if` on 1663, `return 0;` on 1664); that braceless form is the original's and R35 does not flag it. Banners and comments go only in line gaps; never shift a recorded row to fit one. R33 (function header comments) is advisory. |
| placeholders (R7) | `unk<HEX>` for a member span at that offset (`unk5C`), and any name with no evidence that copies a placeholder pattern (`field_`, `var\d+`, `param_`, `local_`, `sub_`, `FUN_`, `DAT_`). Open work, reported as advisory. `dvc rules --advisory` also reports an enumerator the debug info's enum of that name doesn't record (`dvc type <Enum>` gives the recorded names). |
| source lines in the binary | **Yes:** the DWARF line tables record a row per statement, so layout is [checked], never free. `dvc match --lines` checks it. |
| parking | **Leave in place (owner ruling 2026-12-12).** A function that compiles but doesn't match stays in its unit with its complete body, so `match` keeps comparing it, and carries a trailing `// NONMATCHING: <reason>` on its definition line (a trailing comment adds no line). A unit always compiles: never commit a body that doesn't. |
| template emission | A unit may hold explicit instantiations (`template class THashString<cvar*, 37>;`) so it emits the template instances retail's object did while the code that used them isn't written yet, with a comment saying so; as Silent Hill: Homecoming does (its docs/tools.md, `harvest`). They go once the unit's own code emits those instances. A per-unit build setting is a `// flags:` line (`-inline deferred`, `-O0`) with the evidence in a comment beside it, never a `#pragma` in the source. |
| one definition (R1) | A type is defined once, in a header every user includes: `dvc rules` flags a type defined in two files even when the copies agree. Before defining a type, look for it (`grep -rn "class Name"`): Sony and RAD types live in the include/ stand-ins (`ThreadParam` in kernel.h, for C and C++ alike), Parsifal's public types in src/lib/Parsifall.a/parsifal.h. A type the debug info places in no recorded header goes in the lowest recorded header all its users reach, with the reason beside it (`qwd128`, in ps2_vu0.h), and moves when evidence shows its real home. Never copy a type into your own header to avoid an include. |
| referenced data (R38) | **Project rule, owner ruling 2026-12-18:** the strings and constants a function references are part of it. A function whose referenced anonymous data (string literals, `@N` float and double constants, jump tables and other tables) differs from retail's bytes at the relocated address is open until the data is fixed: `match` and `report` print a `DATA` line per referent and give it `pending:R38`. Fix the literal or the constant in the source; a string an inline function shares across units (`@STRING@<function>`) is fixed in that function's header. See "What counts as a match". |
| markers | `// NONMATCHING: <reason>` (parked); `// MATCH-PENDING: <rule>, <reason>` (bytes exact, a [match] rule fails); `// RULE-EXCEPTION: <rule>, <reason the bytes give>` (a style rule the bytes defeat); `// ORIGINAL-ASM` (written in assembly); `// BUG: <what the original did>` or `// QUIRK: <...>` labels a genuine quirk of the original (R36: an unused local holding a real value, a shipped bug), and the merge review checks its evidence; a padding-named member (`pad`) that the debug info records carries `// DWARF: <what it records>` (R17), not a `RULE-EXCEPTION`, which never excuses a [match] rule. Each goes as a trailing comment on the definition line, or on the line of the code it excuses. |
| `rules` command | `dvc rules` checks the mechanical rows. List evidenced asm helpers in `config/rules.tsv`. `dvc report` counts rule matches before byte matches and records `ok`, `pending:R...` or `asm` in the rules column. |
| tightened or relaxed rules | None. |

## Evidence

In order of trust:

1. the overlay bytes;
2. the symbol ELF's symbols, relocations and DWARF;
3. the map;
4. other builds of the same engine.

The Xbox build of this game (`.xbe` and map), Wrath Unleashed's PS2 symbol ELF, and the Silent Hill:
Homecoming project's reconstructed source (`E:\Silent Hill Homecoming`) are a later version of the same engine.
Use them for names and shapes only; the bytes here decide. SHH's own source is CC0 and may be adapted (`dvc shh`
shows it): about 6,900 DVC functions have an SHH-matched namesake, but two years of changes mean most need reshaping,
and its names, layouts and lines are 2008's, not this build's. Its vendored third-party code keeps its own licence.

A CodeWarrior install on this machine (`C:\Program Files (x86)\Metrowerks\CodeWarrior`) holds Metrowerks' MSL and
runtime sources. They are proprietary: never open, copy or paraphrase them into the repo. MSL code linked into the
binary (`std::sort`, `__sort132` and the like, in include/`algorithm`, `functional`) is reconstructed from the
bytes and the debug info, like every other function.

## Repository hygiene

- Inputs never enter git (`.gitignore`). Generated output goes in `build/`.
- Docs describe current usage and contracts only: no diaries or score snapshots.
- Commit messages name the change: `match: StdString RemoveCharacter`, `tools: dvc files`. Stage only your own
  unit of work.

## Public progress

The repository is public on GitHub (`lemiur/davinci-decomp`, only `main` and `progress` are pushed), and
bytematch.dev tracks it from the `progress` branch: an orphan branch with one commit per main commit
(`progress @ <sha>`), each holding objdiff's `report.json` and the `reports.json` manifest that names the main
commit and the version (`SLUS_200.01`). Its worktree is `E:\davinci-decomp-wt\progress`.

- After each merge into main: push main, then run `dvc progress --publish` in the main checkout. It refuses when
  HEAD has no gated report (`build/reports/<HEAD>.tsv`) or is not on `origin/main` yet.
- The report counts as `dvc report` does: a function is matched when it is matched under the rules (pending and
  byte-only matches count as unmatched), original assembly is left out, and there is no partial credit. A unit is
  complete when all of its functions match. Data is not measured. Categories split the two images.
- Never push lane branches, `work/direct` or anything untracked (`deepseek.env` holds an API key).

## Lanes and worktrees

- Slots are worktrees beside the main checkout, `E:\davinci-decomp-wt\slot1` to `slot3`, one lane branch each,
  parked at `main` between lanes. Build the tools in each slot (`tools\build-tools.cmd`); a slot reads the inputs
  from the main checkout.
- Lanes are disjoint by unit. A lane that changes a shared header owns that header until it merges.
- **Workers (owner ruling 2026-12-12):** GPT-6.3 Astra at medium effort through `codex exec -m gpt-6.3-astra -c
  model_reasoning_effort="medium" -s workspace-write -C <slot>`. If GPT-6.3 Astra doesn't work, the only fallback
  is GPT-6.2 Sol at high effort (`-m gpt-6.2-sol -c model_reasoning_effort="high"`). Never use GPT-6.2 Astra. Its
  sandbox cannot write the worktree's git metadata or start WSL, so the orchestrator commits for it and keeps the
  compile service running. Codex reads only the first 32 KB of this file.
- **CommandCode lanes (owner rulings 2026-12-12 and 2026-12-13):** DeepSeek V4.1 Flash Fast only
  (`deepseek/deepseek-v4.1-flash-fast`), at `--effort max`. No Muse Ember: its lane was stopped after three
  checkpoints and the owner dropped it. Headless (`-p`) with `--yolo` in the lane's worktree slot:
  CommandCode has no sandbox, and its print mode runs shell commands and file edits only with `--yolo`. It needs
  Node 22 or newer (run its `dist/index.mjs` with `C:\Program Files\nodejs\node.exe`). Every tool call is
  logged (`--output-format json`) and audited; a write outside the slot, a git write, a download or install, a web
  tool or a read of the CodeWarrior install stops the lane. The orchestrator commits for these lanes too.
- **DeepSeek Harness lanes (owner request 2026-12-17):** DeepSeek-V4.1-Flash through the DeepSeek Harness's own
  headless CLI (`dsh --profile headless`, distinct from CommandCode), route `deepseek-official`, model
  `deepseek-flash`, reasoning effort `max`, key from `DEEPSEEK_API_KEY`. They run in the harness's workspace-write
  sandbox, which needs the user to have full control of the worktree root: on this drive that holds only for fresh
  worktrees `E:\davinci-decomp-wt\dsh1` to `dsh3` with an explicit full-control grant, not for `slot1` to `slot3`.
  The sandbox confines writes only; git metadata lies outside the worktree, so the orchestrator commits. Web tools
  and subagents are disabled for workers; every tool call is logged and audited as for CommandCode lanes.
- **Opus lanes (owner request 2026-12-18):** each lane is led by Claude Opus 5.5 at xhigh effort, which runs
  headless Claude Haiku 5.5 workers at high effort (`claude -p --model claude-haiku-5-5 --effort high`), as many
  as the lane needs, each with its context kept under 100k tokens. Effort may go down to high, never below (owner
  ruling 2026-12-18): a worker's thinking stays in its context, and one reconstruction step thought about 98k
  tokens at max, 84k at xhigh and 40k at high. Workers work in small steps (decode about 30 instructions, write
  them into the file, check with `match`, repeat), which kept the largest step near 13k. Workers never compact:
  auto-compaction is off, and
  a context-watch hook makes a worker stop and hand off to its lead (a "CONTEXT LOW: HANDOFF" report) when its
  context runs low; the lead continues from the handoff in a fresh worker. Workers edit only the files
  their job names, never run `report` and never write git. The lead checks every job before committing it: an
  audit of its tool calls, its diff read against the reader test, and `match --lines` and `rules --strict` rerun
  by the lead.
- The compile service is shared by every slot. When `dvc` reports that cromper is not answering, stop and report
  it; don't work around it.
