# The Da Vinci Code (PS2): matching decompilation

C++ source that compiles, with the original compiler and flags, to the same bytes as the game code of *The Da
Vinci Code* for PlayStation 2 (Collective, 2006, Slayer engine). The target is the code overlay `COREC.BIN` of
the **April 18, 2006 prototype**, whose disc also carries the symbol ELF `SLUS_200.01` (symbols, DWARF 1 debug
info and relocations for the overlay) and the linker map `XMAP.TXT`.

Matching is function by function. `dvc report` prints the current count.

## Requirements

- **Windows** with Visual Studio's C++ tools (any recent x64 MSVC) to build the tools.
- **The local decomp.me compile service in WSL** (`~/decompme` in the `Ubuntu` distro). It runs decomp.me's
  cromper with the 23 PS2 CodeWarrior builds on `127.0.0.1:8888`. The compilers stay inside WSL: `dvc` sends
  source text to cromper's `/compile` and gets the object back. When the distro has stopped (WSL stops it when
  nothing in it is in use), `dvc` runs `decompme start` through `wsl.exe` and retries. This takes a few
  seconds.
- **The inputs**, from the prototype's disc image: see [inputs/README.md](inputs/README.md). They are never
  committed.

## Setting up

```
tools\build-tools.cmd
build\tools\dvc.exe doctor
build\tools\dvc.exe report
```

`doctor` checks the four inputs against `config/inputs.tsv`, reads the overlay, and asks cromper for the
configured compiler. `report` compiles every unit under `src/` and counts matched functions and bytes. It
then rebuilds `build/COREC.BIN` from a copy of retail's overlay, with every matched function written in at its
address and its references resolved against retail's addresses, and compares its sha256 with retail's.
`dvc rebuild` does the same and lists how each reference was resolved.

## Working on a function

```
dvc find RemoveCharacter                       where a function is and which unit owns it
dvc unit StdString.cpp                         every function of that unit, with source lines and status
dvc func RemoveCharacter__12TOpCharArrayFPcc   parameters, locals, line table and disassembly
dvc type TBumpSphere                           a class layout from the debug info
dvc files Standard                             source files the debug info names
dvc match src/Slayer/Standard/StdString.cpp    compile one unit and compare its functions
dvc match src/Slayer/Standard/StdString.cpp --diff RemoveCharacter
dvc match src/Slayer/Standard/StdString.cpp --lines   line rows beside the recorded ones
dvc defs StdDynArray.hpp                       the line ranges the debug info records for one file
```

Source files are line-faithful: every function sits on the lines the debug info records for it.

[AGENTS.md](AGENTS.md) has the conventions, the toolchain evidence, and what a match means.

## Layout

| path | contents |
|---|---|
| `src/` | reconstructed source, at the original paths below `C:\Slayer\DVC\` |
| `include/` | stand-ins for the PS2 SDK headers (only the declarations the source uses) |
| `config/` | `target.tsv` (compiler, flags, compile service), `inputs.tsv` (input hashes) |
| `tools/` | `build-tools.cmd` and the C sources of `dvc` (`tools/c`) |
| `inputs/` | the four input files (ignored by git) |
| `build/` | the tool binary, compiled objects, the compile cache and `report.tsv` (ignored by git) |
