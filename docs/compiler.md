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

- `-O3` puts small functions of a file into their callers by itself. The game does not: in `src/cRelSys.cpp` nine functions match with `-O2`, eight with `-O3` (`linkNoAlloc` calls
  `cRel::linkNoAlloc`, which stands above it).
- `-fno-exceptions`: with exceptions, a function with a local object that has a destructor leaves an entry in `.gcc_except_table`. In the main program and all 81 modules only functions
  of the runtime library have one.
- `-fstrict-aliasing` makes the two functions of the next section worse (74% to 59%). `-fno-strict-aliasing` changes nothing in any sample: it is off by itself.

## Files with another level

The file of `classFADE` in the main program, 0x307208 to 0x3078dc, is compiled with `-O0`: its functions keep a frame pointer, store their arguments on the stack and have empty branches to the end.
`status`, `setOt` and 0x3077b0 match with `-O0`, none of them with `-O1` or `-O2`. No other function of the game looks like that. A search for files with `-O1` (registers saved in one run, nothing
moved between) found none. It has no literals and no data. The next file, `objId` (0x3078e0: `FileNameFromObjId`, `ZeroVec`), is `-O2` again.

C or C++ makes no difference to the code: three functions of the sound code give the same result with both. Its functions with a name (`SdeSystemOutModeSet`, ...) have C names.

## Global pointers: a copy with two rules switched off

Build 1.36 takes it that a store to a member through a pointer cannot change a plain global variable, and keeps the value it has. The game loads its global pointers again after such a store,
in the main program (`pCamWork`, `g_Sce`, `g_SaveManager`) and in 28 rooms (a pointer of their own). Two functions show it, 0x2f3f30 and `cScenario::beginKurohukuBattle`:

| the global pointers are | build 1.36 | `ee-gcc2.95.3-136-late-loads` |
| --- | --- | --- |
| plain, `cCamWork *pCamWork;` | 0 of 2 | 2 of 2 |
| objects that hold a pointer, `struct { cCamWork *p; }` | **2 of 2** | 2 of 2 |

So the unchanged compiler can give the game's code, and it stays the default. The code does not show which of the two the original source was.

`ee-gcc2.95.3-136-late-loads` is a copy of build 1.36 with five bytes changed (`tools/late_loads.py`), only to compare with. Nothing is compiled with it. The two rules it switches off:

1. Late loads: the rule above. This one alone gives the results in the table.
2. One constant of two widths: inside a loop, build 1.36 may use one register for a constant that is stored into a byte and compared with an `int`. The copy uses two.
   No sample has shown a difference yet. `cWorldLight::Light_curent_set2` and `Del_LightData` are the places to look at: the game has 0xFF in two registers there.

## How to compare

Write a few functions of the game in C++, each file with a line `//@ FUNC` that names what it holds, into a folder such as `scratch/samples`. Then:

    tools/dk.sh python3 tools/bakeoff.py scratch/samples --profile all --flags "-O2 -G0 -fno-exceptions" --flags "-O3 -G0 -fno-exceptions"

It compiles every sample with every setting and ranks the settings by how much of the game's code comes out. A setting counts as proven when functions match
under it and do not under the other one, with the same source.

## The assembler

The processor needs a minimum length for short loops, and the assembler fills up shorter ones with `nop`. The shortest loops of the game have 6 instructions. The
assembler that comes with build 1.36 fills up to 7; `tools/ps2as.py` corrects that.
