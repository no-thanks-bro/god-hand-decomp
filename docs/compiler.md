# The compiler

The game was written in C++ and compiled with **SN Systems' GCC 2.95.3 for the PlayStation 2, build 1.36, with `-O2 -G0 -fno-exceptions`**. `tools/get_compilers.sh` fetches it,
`config/compiler.json` holds the settings.

## The build

Small functions of the main program, of its sound code and of the modules were written in C++ and compiled with every build of this family that is at hand, each at its best
level (`-O2`). The same source, 48 functions; "match" = every instruction and operand is the game's:

| build | match | mean likeness |
| --- | --- | --- |
| **SN GCC 2.95.3, build 1.36** | **39** | **94.8%** |
| SN GCC 2.95.3, build 1.14 | 11 | 78.2% |
| SN GCC 2.95.2, build 2.73a | 11 | 77.8% |
| GCC 2.9-ee-990721 | 10 | 65.5% |
| GCC 2.9-ee-991111 | 9 | 65.8% |
| GCC 2.9-ee-991111-01 (two editions) | 9 | 65.8% |
| GCC 2.96-ee-001003-1 | 2 | 40.6% |

No other build matches a function that 1.36 misses. What tells them apart is in almost every function that calls another one:

- the game saves the return address with `sd` at the bottom of the frame and the other registers with `sq` above it: only build 1.36 does that. 1.14 and 2.73a use `sq` for all of
  them, with the return address on top, the builds of GCC 2.9 `sd` for all;
- the game never ends a function with a jump into another one (`j` instead of `jal`), which the builds of GCC 2.9 do.

## The options

The same functions with build 1.36:

| options | match |
| --- | --- |
| **`-O2`** or `-O3` | **39** |
| `-O2 -fno-gcse` | 38 |
| `-O2 -fno-strength-reduce` or `-fno-force-mem` or `-funroll-loops` | 37 |
| `-O2 -fforce-addr` or `-fno-expensive-optimizations` or `-fargument-noalias` | 36 |
| `-O2 -fno-cse-follow-jumps -fno-cse-skip-blocks` | 35 |
| `-O2 -fno-inline` | 33 |
| `-Os` | 25 |
| `-O2 -fno-schedule-insns`, `-O2 -mno-split-addresses` | 24 |
| `-O2 -fopt-stack` (an option of this build only) | 20 |
| `-O2 -fno-schedule-insns2` | 12 |
| `-O1` | 8 |

Not told apart by these functions: `-O2` and `-O3`, `-fexceptions`, `-fno-strict-aliasing`, and the two rules below.

## A copy with two rules switched off

`ee-gcc2.95.3-136-late-loads` is a copy of build 1.36 with five bytes changed (`tools/late_loads.py`), only to compare with. Nothing is compiled with it. The two rules:

1. Late loads. Build 1.36 takes it that a store through a pointer cannot change a plain global variable, and may read the variable before the store or keep
   the value it has. The copy reads it after the store.
2. One constant of two widths. Inside a loop, build 1.36 may use one register for a constant that is stored into a byte and compared with an `int`.
   The copy uses two.

Whether the game follows them has to be shown with functions of the game.

## How to compare

Write a few functions of the game in C++, each file with a line `//@ FUNC` that names what it holds, into a folder such as `scratch/samples`. Then:

    tools/dk.sh python3 tools/bakeoff.py scratch/samples --profile all --flags "-O2 -G0 -fno-exceptions" --flags "-O3 -G0 -fno-exceptions"

It compiles every sample with every setting and ranks the settings by how much of the game's code comes out. A setting counts as proven when functions match
under it and do not under the other one, with the same source.

## The assembler

The processor needs a minimum length for short loops, and the assembler fills up shorter ones with `nop`. The shortest loops of the game have 6 instructions. The
assembler that comes with build 1.36 fills up to 7; `tools/ps2as.py` corrects that.
