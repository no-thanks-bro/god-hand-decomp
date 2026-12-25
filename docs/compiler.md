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

## Global variables are loaded again after a store: two explanations

Build 1.36 takes it that a store to a member through a pointer cannot change a plain global variable, and keeps the value it has. The game loads its global pointers again after such a store,
in the main program (`pCamWork`, `g_Sce`, `g_SaveManager`) and in 28 rooms (a pointer of their own). With the unchanged compiler this form gives the game's code:

    extern cScenario *g_Sce;
    inline cScenario *&Sce() { return g_Sce; }          // every use: Sce()->...

16 functions, 7 of the main program and 9 of nine rooms, written once and compiled with each form. Three of the matches do not need the second load, so a plain pointer gives them too. Seven match with none of the forms, for other reasons:

| the global pointer is | match |
| --- | --- |
| **a plain pointer, read through an inline function that returns a reference to it** | **9** |
| a member of an object, `struct { T *p; }`, read as `g.p->`; or an element of an array | 8 |
| the same object, read through a member function that returns the pointer | 7 |
| an object with `operator->` and a conversion | 7 (one sample does not compile) |
| a plain pointer; or read through an inline function that returns its value | 3 |
| `volatile` | 0 |

- No function matches with another form and not with the first one. Only one tells the first two apart: 0x10f8 of `r100`, a loop that stores through the room's pointer. With the member it is 54% alike, whatever the kind of loop.
  Of the forms for pointers alone the first is the best supported one. No name of the game shows such a function.
- `volatile` is excluded by the game too: 0x2c4ef0 tests a member of `g_Sce` and passes three more to a function with one load of the pointer.
- `operator->` changes the order of instructions in `cScenario::beginKurohukuBattle`. A class with a constructor is excluded for `g_Sce` and `g_SaveManager`: they have their value in `.data`, and no
  initialiser writes them.
- `CoreSave`, `g_RoomSave`, `objbaseArray` and `scrArray` are something else: objects of a class whose first member is a pointer. Their own member functions get their address.

**The same happens with plain numbers.** The pointers are not a special case. Three functions of the main program, each compiled with the same source, match completely:

| function | instructions | global numbers in it | build 1.36, plain | build 1.36, each number through a reference or in an object of its own | the copy below, plain |
| --- | --- | --- | --- | --- | --- |
| 0x1344a0 | 31 | an `int` (0x460d18), counted down | 71% | match | **match** |
| 0x2f11f0 | 50 | two `int` (0x61b674, 0x3c3bb4); two bytes (0x61b670, 0x3c3bb0), which prove nothing | 80% | match | **match** |
| 0x163840 | 261 | two `float` (0x3bd9d0, 0x3bd9d4) that no other function uses | 85% | match | **match** |

- It works in both directions: a number is loaded again after a store to a member (0x163840), and a member is loaded again after a store to a number (0x1344a0, 0x2f11f0).
- No other build at hand gives one of the three with plain variables. Of the options of build 1.36 that take no value, each one tried alone on a small function, only `-fvolatile-global` and `-fvolatile-static`
  load again (`-fcheck-memory-usage` too, with calls that the game does not have). `-fvolatile-global` gives none of the three; in 0x163840 the game goes on with a value that it has just stored, without a load.
- 0x3bd540 in 0x139ff8 (a number that only this function uses, loaded again after each of six stores) fits too, but has no sample. 0x586b80 and `DISPLAY_W` in 0x2fe8a0 prove nothing: stores through an `int *`
  make every compiler load again.
- So either every global variable of the game, down to a number that a single function uses, was read through a reference or stood in an object of its own; or the compiler of the game did not have
  rule 1 below. The second explanation is the simpler one. Against it stands one function: 0x10f8 of `r100` matches with the reference and with no plain form (nine tried, 54% at best), also with the copy.
  The code of the game alone does not decide it: every function above has a form that matches with the unchanged build.

`ee-gcc2.95.3-136-late-loads` is a copy of build 1.36 with five bytes changed (`tools/late_loads.py`), only to compare with. Nothing is compiled with it. With plain pointers it matches 8 of the 16,
one less than the unchanged compiler with the first form (0x10f8 of `r100`). The two rules it switches off:

1. Late loads: the rule above. This one alone gives these results.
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
