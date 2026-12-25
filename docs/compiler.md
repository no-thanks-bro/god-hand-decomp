# The compiler

What is known so far, and what is not.

- The game was written in C++ and compiled with a GCC of the 2.95 family made by SN Systems for the PlayStation 2. The names in its symbol tables
  have the form of that family (`calcParts__6cModel`, `_vt$6cMcSys`, `_GLOBAL_$I$...`), and so do its runtime library and its modules.
- The exact build and the options are **not proven yet**. The build uses SN's GCC 2.95.3, build 1.36, which `tools/get_compilers.sh` fetches.

The settings are in `config/compiler.json`. Two variants of the compiler for C++ can be used:

| profile | what it is |
| --- | --- |
| `ee-gcc2.95.3-136` | build 1.36 as it is |
| `ee-gcc2.95.3-136-late-loads` | a copy in which two rules are switched off, five bytes in all (`tools/late_loads.py`) |

The two rules:

1. Late loads. Build 1.36 takes it that a store through a pointer cannot change a plain global variable, and may read the variable before the store or keep
   the value it has. The copy reads it after the store.
2. One constant of two widths. Inside a loop, build 1.36 may use one register for a constant that is stored into a byte and compared with an `int`.
   The copy uses two.

Which of the two the game follows has to be shown with functions of the game. The same goes for the options, for example `-O2` or `-O3`, `-fno-exceptions`,
`-fno-rtti`, `-fstrict-aliasing`. The default in `config/compiler.json` is a starting point, not a result.

## How to compare

Write a few functions of the game in C++, each file with a line `//@ FUNC` that names what it holds, into a folder such as `scratch/samples`. Then:

    tools/dk.sh python3 tools/bakeoff.py scratch/samples --profile all --flags "-O2 -G0 -fno-exceptions" --flags "-O3 -G0 -fno-exceptions"

It compiles every sample with every setting and ranks the settings by how much of the game's code comes out. A setting counts as proven when functions match
under it and do not under the other one, with the same source.

## The assembler

The processor needs a minimum length for short loops, and the assembler fills up shorter ones with `nop`. The shortest loops of the game have 6 instructions. The
assembler that comes with build 1.36 fills up to 7; `tools/ps2as.py` corrects that.
