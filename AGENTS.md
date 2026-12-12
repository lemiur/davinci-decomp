# The Da Vinci Code (PS2) matching decompilation: agent guide

Write C++ source that, compiled with the original compiler and flags, emits object code identical to the game
code in `COREC.BIN` of the April 18, 2006 prototype, function by function. Correct structure outranks any score:
classes, types, member layout, control flow and referents.

The point is source a reader can understand. Every function must pass the reader test of the `decomp-code-rules`
skill: would a programmer on the original team have typed this? Source that matches through tricks is not a
match. The skills `matcher`, `wall-identifier`, `helper-recovery` and `permute` use the verbs below. **This file
takes precedence over them.**

## Project adapter

All tools are subcommands of one C program, `build\tools\dvc.exe` (sources in `tools/c`, built by
`tools\build-tools.cmd`). It works on the checkout around the current directory, or on `DVC_ROOT`.

| verb | command |
|---|---|
| `build` / `report` | `dvc report [--units]`: compiles every unit under `src/`, counts matched functions and bytes of the C/C++ units, writes `build/report.tsv`, and rebuilds `build/COREC.BIN` (see "What counts as a match") |
| `match <unit>` | `dvc match src/<path>.cpp [--lines] [--all]`: `--lines` sets each function's line rows beside the recorded ones; `--all` also lists functions the object has and the target doesn't |
| `diff <function>` | `dvc match src/<path>.cpp --diff <name substring or 0xaddress>` |
| `disasm` and function evidence | `dvc func <mangled name, demangled substring or 0xaddress>`: unit, defining file, parameters and locals with their registers or stack slots, line table, disassembly with relocations |
| `class` | `dvc type <Class> [--all]` (members, offsets, bases; `--all` lists every distinct definition) |
| unit evidence | `dvc unit <File.cpp>`: the unit's source path and every function with its defining file, first line and match status |
| file layout | `dvc defs <File.h \| File.cpp>`: every function the debug info defines in that file, with its recorded first and last line |
| lookup | `dvc find <text>`, `dvc files [text]` |
| machine check | `dvc doctor` |
| `gate` | `dvc report`: exits with 1 when a unit fails to compile, a function is a `REFERENT`, or the rebuilt `COREC.BIN` differs from retail's |
| referent evidence | `dvc rebuild`: the same as `report`, also listing each spliced function with every referent and how it was resolved, and the functions left out with the reason |
| `rules`, `permute` | none yet |

## Target

- `inputs/COREC.BIN` is the overlay: a 0x40-byte CodeWarrior "MWo3" header, then text from `0x001d4b40`. It loads
  at `0x001d4b00`, so file offset = address − `0x001d4b00`. All 98,065 `R_MIPS_26` relocations in the symbol ELF
  land on their targets in these bytes.
- `inputs/SLUS_200.01` is the same link's boot ELF. Its `corec.bin` section is empty, but it keeps the symbol
  table, the relocations of the overlay and DWARF 1 debug info. These record every function's parameters and
  locals (with registers or stack slots), class layouts and line tables.
- `inputs/XMAP.TXT` lists every overlay symbol with its demangled name and the source file of its object
  (`(StdString.cpp)`). That source file is the **unit**.
- 25,009 functions are in the overlay; 24,959 of them come from C/C++ units, which are the targets. The rest
  come from assembler files (`ps2shaders.dsm`).
- The overlay holds only the units' `.text` (and their `.bss`, which the file doesn't store). Their vtables,
  strings and other data are linked into the main segment (`0x00100000`-`0x001d4b00`) of `SLUS_200.01`
  (`TFile::__vt` at `0x00190280`).

## Toolchain

- **Compiler:** Metrowerks CodeWarrior for PS2, "3.0 build 50" (May 2003) or "build 52" (July 2003). They emit
  identical code for every function tested; `config/target.tsv` uses build 52 (`mwcps2-3.0b52-030722`). The
  evidence:
  - The 3.0.1 line (builds 44 to 210), 3.0, 3.0.1, 3.0.3, 2.4 and 2.3 fail functions that match on 3.0 builds
    22–52: `RemoveCharacter`, `TVector2::Normalize`, `Normal`.
  - Build 22 calls `__clear(&tmp, 1)` to value-initialise an empty temporary. Later builds store
    `sb zero, N(sp)`. Retail has no `__clear` and passes `opt::detail::IsPODTag<0>` with `sb zero`.
  - Build 38 keeps the loop-invariant stack address `&data.m_dSpheres.pData` in `fp` in
    `TXMLPropertyTextStreamReader::XML_ElementList<TBumpCollection>`; retail and builds 50 and 52 recompute it
    in the loop. That function matches on 50 and 52 under every flag set tried, and never on 38.
  - Builds 50 and 52 differ only in a counter inside local-class names (`TInline$1453` against `$1445`).
- **Flags** (`cflags`): `-O4 -char unsigned -inline auto,level=8 -Cpp_exceptions off -g -lang=c++`.
  - `-g`: retail was compiled with debug info (its DWARF names `C:\Slayer\DVC\...` sources). It leaves the code
    of every matched function unchanged and gives each function a line table to compare. It also makes the
    compiler emit unreferenced inline functions; retail's linker dead-strips those (`mwldps2 -deadstrip` is its
    default), so `match` lists them as not in the target.
  - `-Cpp_exceptions off`: with exceptions on, no build emits `j` tail calls; retail has 3,416 of them
    (`TFile::SeekStart`).
  - `-char unsigned`: `RemoveCharacter` and `IsSeparator` compare chars as unsigned.
  - `-inline auto,level=8`: small functions are inlined without the keyword (`Normal` expands `Normalize`), and
    `XML_ElementList<TBumpCollection>` needs the destroy loop inlined 5 levels down. Levels 5 to 8 give the same
    output on every function so far.
  - `-O4`: scheduling and tail calls. `-O3` and `-O4,s` give the same output on every function tried;
    `-O4,p` changes `XML_ElementList<TBumpCollection>` and no longer matches.
  - Not settled yet: the enum size option, and anything no matched function exercises.
- A unit that needs other options says so in a `// flags: ...` line in its first 40 lines. That is a fact to
  prove, not a lever.

### How a unit is compiled

cromper compiles one text with `-nostdinc` and no include folders, so `dvc` flattens the unit first: each
`#include` becomes the file's text between `#line` directives, so `__LINE__` and error positions stay right.
Lookup follows CodeWarrior's recursive access paths:

- for a quoted name, the including file's folder first;
- then any file under `include/` or `src/` whose path ends with the name. A name that matches several files is
  reported.

An include that resolves nowhere is left in place, and the compiler reports it.

Each unit is compiled twice:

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
- **Line rows:** most functions' first row is the `{` line and the last is the `}` line. Some put the first
  row on the first statement instead (`Normal`). A one-line function has a single row. `dvc func` prints the
  recorded rows; trust them over these patterns.

## Source conventions

- **Units mirror the original tree.** A unit's path is its recorded path below `C:\Slayer\DVC\`
  (`C:\Slayer\DVC\Slayer\Standard\StdString.cpp` becomes `src/Slayer/Standard/StdString.cpp`; `dvc unit` prints
  it). Headers go where the debug info names them (`dvc files`, or `defined in` from `dvc func`). A header the
  debug info doesn't name goes beside its users, under the name the engine's later code uses.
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

Referents without a stable name (`@N` labels, string pools, section symbols) are only checked for being
anonymous on both sides.

`report` then rebuilds the overlay as `build/COREC.BIN`. It starts from a copy of retail's file and writes each
matched function's code at its address, with every relocation resolved against retail's addresses:

- a named referent through the symbol ELF's symbol table, preferring the copy that the map gives to the same
  unit;
- a constant or file static whose name carries a compiler counter (`@123`, `name$123`) through the map's entries
  for the unit, by section, size and contents.

Data the unit defines (constants, tables) is also compared with retail's bytes where both sides have them, the
sizes are equal and the data holds no relocations. Such data lives in the main segment of `SLUS_200.01`, so the
overlay's hash can't see it.

- A function whose relocated code, or whose data, differs from retail's is **not a match**: `report` prints it as
  `REFERENT`, marks it `referent` in `build/report.tsv`, and exits with 1. A wrong constant (`Add(0)` where retail
  passes 1) is caught this way.
- A function with a referent that can't be resolved yet (a section-relative reference) is left out of the
  rebuild and still counts as a match. `dvc rebuild` lists these with the reason.

The rebuilt file's sha256 is compared with `config/inputs.tsv`. Until every function matches, the other
functions' bytes are retail's, and so are the header, the VU code from `ps2shaders.dsm` and the padding. So an
equal hash says that no matched function is wrong; it does not prove the source builds the overlay. Relinking
it from source is future work: CodeWarrior's own linker (`mwldps2.exe`, "3.0 build 27") is in the build-52
compiler folder in WSL and runs in the cromper container.

A function is finished when it matches, its referents are right, **and** its line rows are on their recorded
lines (`[lines ok]`). The percentages are navigation; the goal is every function exact.

## Evidence

In order of trust:

1. the overlay bytes;
2. the symbol ELF's symbols, relocations and DWARF;
3. the map;
4. other builds of the same engine.

The Xbox build of this game (`.xbe` and map), Wrath Unleashed's PS2 symbol ELF, and the Silent Hill:
Homecoming project's reconstructed source (`E:\Silent Hill Homecoming`) are a later version of the same engine.
Use them for names and shapes only; the bytes here decide.

## Repository hygiene

- Inputs never enter git (`.gitignore`). Generated output goes in `build/`.
- Docs describe current usage and contracts only: no diaries or score snapshots.
- Commit messages name the change: `match: StdString RemoveCharacter`, `tools: dvc files`. Stage only your own
  unit of work.
