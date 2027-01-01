# The compiler

The game was written in C++. Of all compilers at hand **SN Systems' GCC 2.95.3 for the PlayStation 2, build 1.36**, comes nearest to its own: from this source it gives all of the game's 6,329 functions but seven. This project compiles every C++ file with
**a copy of build 1.36 in which two bytes are changed**, and with this copy those seven match too ([Two changed bytes](#two-changed-bytes)).

The options are `-O2 -G0 -fno-exceptions -fbyte-bool -mvu0-use-vf0-vf15` (the sound code without the last two), for the main program without its sound code also `-g -fno-static-dtors`. `tools/get_compilers.sh` fetches build 1.36, `tools/compiler_copy.py`
makes the copy, `config/compiler.json` holds the settings.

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

## Two changed bytes

The C++ files are compiled with a changed copy of `cc1plus.exe`, the program of build 1.36 that turns C++ into assembly. The original file stays as it is; the copy lies beside it in `tools/compilers/`, outside of Git. `tools/dk.sh` makes it when it is missing or
damaged, and the build uses it only when its SHA-1 is right. The copy is used for all C++ files, those of the main program, of its sound code and of the modules, without an exception. The preprocessor and the assembler of build 1.36 are not changed.

**What is changed.** The two bytes at 0x50ed43 of the program (0x10ed43 of the file): `74 0b`, a jump, became `90 90`, two instructions that do nothing. They stand in `gen_extzv`, the function of GCC that writes the instruction pattern `extzv`. This pattern
loads up to 8 bytes that need not be aligned to their size. The function refuses some operands; with the change it refuses all, so the compiler never uses the pattern and takes its general way, which puts the value together from two halves.

**What it does.** It shows where a structure of 8 bytes that is aligned to 4 is passed by value from a copy on the stack, for example in `__adjust_heap`:

| | instructions |
| --- | --- |
| build 1.36 | `ld a3, 0x10(sp)` |
| the game, and the copy | `lwu a3, 0x14(sp); lwu v0, 0x10(sp); dsll32 a3, a3, 0; or a3, a3, v0` |

**What needs it.** Seven functions, all in `src/cGameObj.cpp`: `__adjust_heap`, `__make_heap`, `sort_heap`, `__partial_sort`, `__introsort_loop`, `__insertion_sort` and `__unguarded_insertion_sort_aux`, 1,728 bytes. They are the parts of `sort()` of the
C++ library, written out for the list of points that `searchNearPoint` sorts. The whole source compiled with both programs:

| compiler of the C++ files | functions of the game that match |
| --- | --- |
| build 1.36, unchanged | 6,322 of 6,329 |
| the copy | 6,329 of 6,329: the same and these seven |

So no other function needs the change, and none speaks against it. With the unchanged program the seven are 83% to 95% alike, and each differs in this one place only.

**What is not known.** The change is a reconstruction, not a proven fact about the compiler of the game:

- No original build with this behaviour is known. The eight of the table above load the structure in one piece, and so do two more of SN's builds (2.95.2 build 2.74 and 2.95.3 build 1.07).
- No text of the source was found that gives the two halves with build 1.36, and none of the options that were tried does. That does not prove that there is none.
- The evidence is one cause in one file. No other place of the game was found where the two programs would give different code.
- Only the result is seen in the game. Whether the makers of the compiler changed this function, or something else with the same effect, cannot be said.

To compile with the unchanged program, for example to see the difference: `tools/dk.sh python3 tools/try.py src/cGameObj.cpp --all --profile ee-gcc2.95.3-136`.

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
- `-fbyte-bool`: `bool` has one byte (without it four). A `bool` function that returns `a && b` keeps its result in a register of a byte: `slti` into one register, a copy, `andi 0xff`.
  The game has this at 576 places; with a `bool` of four bytes no source gives it.
  The sound code was compiled without it: the flag in the header of a `std::string` is read as a word (`src/sde_dir.cpp`).
- `-mvu0-use-vf0-vf15` (an option of this build, "Specify the range of vu0 registers to use"): the compiler counts 15 registers more. Nothing uses them in plain C++, but the pass that takes constants and
  addresses out of loops measures with the number of registers: a constant that is used once leaves a loop with a call of up to 79 instructions, without the option of up to 64. Five loops of three functions of
  `classCFILTER_TAG` need exactly 79. Compiled without a change of their text, 17 functions of the main program and the modules that had only this difference match with it, among them `calcForce` of `Cloth`,
  `R0_break` of four objects, `R305Init` and `Tim2Load`; of about 8,000 functions that matched before, 18 do not, each with a form that had been chosen for the shorter loops.
  `-mvu0-use-vf0-vf31` (95) loses 9 of the 35 functions of `classCFILTER_TAG`. The file of `classFADE` (`-O0`) is the same with and without. The sound code was compiled without it: `SdeVoiceMain` and `SdeVoiceStatGet`
  match only without, no function of it needs the option. The setting is in `cflags` of the profile in `config/compiler.json`, the sound code's own under `units`.
- `-fno-static-dtors` (main program without its sound code): a static object is constructed at the start and never destroyed. The start functions of `cCollisionUnit`, `cHeatSys`, `cTaskManager`, `cCollisionScroll` and `cScenario` only construct,
  though the classes have a destructor; without the option the compiler adds the call of the destructor and a function `_GLOBAL_$D$...`. The module `McPort` has such a function, so the modules were compiled without the option,
  and `sde_system` calls the destructor of its static object: the sound code, which has no `-g` either, was compiled apart.
- `-fno-exceptions`: with exceptions, a function with a local object that has a destructor leaves an entry in `.gcc_except_table`. In the main program and all 81 modules only functions
  of the runtime library have one.
- `-fstrict-aliasing` makes two functions that read global pointers (0x2f3f30 and `cScenario::beginKurohukuBattle`, see "Global variables" below) worse (74% to 59%). `-fno-strict-aliasing` changes nothing in any sample: it is off by itself.

## Debug information: the main program has it, the modules do not

The information itself was taken out of the disc's files, but `-g` leaves two traces in the code:

1. **`nop` in front of a division.** With `-g` the compiler writes a label in front of the first instruction of every source line. The assembler keeps `div.s` and `sqrt.s` two instructions away
   from every label and conditional branch, since a label can be the target of one. So a division that begins a line gets `nop; nop`, one that is the second instruction of a line gets one `nop`, one
   further inside gets none. `v->x /= l; v->y /= l; v->z /= l;` in three lines has the padding three times; `m->a * (r / 255.0f) * (g / 255.0f)` has none.
2. **Inline functions and virtual tables** stand in `.text` and `.rodata` of their file. Without `-g` each one gets a section of its own, `.gnu.linkonce.*`. The sound code of the main program shows both: its
   inline functions (0x3bb058, `std::string` and `std::vector`) and the virtual table of `cAdx` (0x3bafe0) stand behind the libraries, and the removed ones left nothing in its `.text`.

| | main program | modules |
| --- | --- | --- |
| `div.s` / `sqrt.s` with one or more `nop` in front | 839 of 1121 | 11 of 54 |
| of these, two or more `nop` and no real label or branch within two instructions | 677, in 104 of the 149 files that divide | 0 (8 are next to one, 3 have the `nop` that `mtc1` needs) |
| `sqrt.s` right behind the delay slot of a call, without padding | none | 4 (0x107c of `r305`, 0x66f8 of `r501`, ...) |
| inline functions | among the others in `.text` | behind the runtime library, each one once |

No division of the main program stands within two instructions of a visible label or branch without padding, so nothing in the game speaks against it. With the same source:

| function | instructions | without `-g` | with `-g` |
| --- | --- | --- | --- |
| 0x1efd70 (three padded divisions) | 61 | 90.2% | **match** |
| 0x2b3190 (one padded, one not) | 26 | 92.3% | **match** |
| 0x2ba878 (`sqrtf` in an inline function) | 21 | 90.5% | **match** |
| 0x2a9c98, 0x2b2f38 | 11, 11 | match | match |

`-g1` writes no labels for lines and gives none of the padding. `-g`, `-g3`, `-gstabs` and `-gstabs+` give the same code in a test with four divisions. The setting is `main` in `config/compiler.json`.

What it means for the source: where a line begins changes the code. A division gets its padding when it is a statement, or comes from an inline function, on a line of its own.

The sound code (0x372c80 to 0x3874c0, `sde_...` and the file at 0x375860) was compiled without `-g`: 0x37c720 has two `div.s` that start a line; it matches without `-g` and has one `nop` too much with it. None of the 15 `div.s` of the range is padded,
the files whose functions match show no difference. The setting stands under `units` in `config/compiler.json`.
Without `-g` the inline functions keep sections of their own: the linker put those of the sound code behind the libraries (0x3bb058 to 0x3bbec0, the table `_vt$4cAdx` at 0x3bafe0) and removed the unused ones without a leftover (`tools/deadstrip.py`).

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

| function | instructions | global numbers in it | build 1.36, plain | build 1.36, each number through a reference or in an object of its own | the copy with late loads, plain |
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
  rule 1 below. Against the second explanation stands one function: 0x10f8 of `r100` matches with the reference and with no plain form (nine tried, 54% at best), also with the copy with late loads.

**Is there any place that needs the rule?** A search through all functions of the main program and the 81 modules, without the libraries, for a global value that is loaded, followed by a store of two bytes or
more through a pointer, and used again, with no call and no label in between:

| | kept over the store | loaded again | left inside a loop without a call that has such a store |
| --- | --- | --- | --- |
| numbers (57 variables) | 43, none found that needs the rule | 98 | 75 |
| pointers (52 variables) | 19, none found that needs the rule | 215 | 55 |
| constants (6 variables, in `.rodata`) | 7, and 2 moved out of a loop | 0 | 0 |

- The variables include members of global objects (`Sys`, `EventEnv`), which build 1.36 loads again too; the table alone therefore does not prove more than its first column. One value, 0xd208 of `Event`, is loaded in front of such a loop:
  it is a member of `EventEnv`, which neither compiler moves, so it was read into a local variable.
- 36 of the 43 kept numbers have a store of 8 bytes into a drawing packet behind the load (`DISPLAY_W`, 0x61b7a8): in the 11 places looked at it belongs to a later statement and was moved up, which every build does. Most of the 98 and 75 are packets too,
  where the type of the store is not known; 30 and 13 have a store of 2 or 4 bytes. The other seven: 0x2fe05c stores through a pointer parameter, three in 0x2fe8a0 fill a packet, two at 0x3f215e
  pass on the value just stored, one is library code. Of the 19 kept pointers 17 were looked at: one evaluation of the pointer (a member function or a copy of a vector
  that stands inline), and in `r003` a store that every form of the third piece below puts there.
- Six numbers that only one function uses are loaded again or stand below a store that build 1.36 moves them over: 0x3bd540, 0x3bd9d0, 0x3bf8b0, 0x3bf8b4, 0x3c3d20, 0x3c3d24 (the last four may belong to two arrays).
- A load that stands above an independent store of 2 or 4 bytes, with its value used only below it, is what the rule gives all the time. In the whole game there are 10 for global variables: five in 0x2fe8a0, three of a member of `Sys`, 0x2fe05c and one in library code; none of those looked at needs the rule. 187 loads stand below such a store although the
  upper half of their address was ready above it.
- Six pieces of the game compiled in three forms (0x2c4940, the end of 0x1f5c48, 0x1a0 of `r003`, and out of 0x268788, 0x139ff8 and 0x153b00 the statements with the numbers): with build 1.36 the plain form gives another order or number of loads than the game in all six.
  The copy with late loads and the plain form gives the same code as build 1.36 with a reference or an object, instruction for instruction, and that has the loads and stores of the game (in 0x1f5c48 only with a member function for the two stores).
- So no place was found where the rule shows, and no variable follows it in one place and not in another. That excludes plain variables together with build 1.36 as it is. It does not separate the other two explanations: they give the same code in all six.
- What could separate them is a number that the source cannot wrap: the hidden flag of a `static` object inside a function, tested after a store to a member. None of the flags found (0x466444, 0x4a6e00, 0x61b6f0, 0xfc0 of `r503`, 0x26b0 of `r607`,
  0x2140 of `r608`) stands so: they are tested at the start of the function or after a call. The order of their own stores is the same with both compilers.

"The copy with late loads" is another copy of build 1.36, with five bytes changed, made only to compare with. It is not part of this repository, nothing is compiled with it, and the two bytes of the copy that the build uses are not changed in it. With plain pointers it matches 8 of the 16,
one less than the unchanged compiler with the first form (0x10f8 of `r100`). The two rules it switches off:

1. Late loads: the rule above. This one alone gives these results.
2. One constant of two widths: inside a loop, build 1.36 may use one register for a constant that is stored into a byte and compared with an `int`. The copy uses two.
   No function needs it: `cWorldLight::Light_curent_set2` and `Del_LightData`, where the game has 0xFF in two registers, match with the unchanged compiler.

## How to compare

Write a few functions of the game in C++, each file with a line `//@ FUNC` that names what it holds, into a folder such as `scratch/samples`. Then:

    tools/dk.sh python3 tools/bakeoff.py scratch/samples --profile all --flags "-O2 -G0 -fno-exceptions" --flags "-O3 -G0 -fno-exceptions"

It compiles every sample with every setting and ranks the settings by how much of the game's code comes out. A setting counts as proven when functions match
under it and do not under the other one, with the same source.

## The assembler

The processor needs a minimum length for short loops, and the assembler fills up shorter ones with `nop`. The shortest loops of the game have 6 instructions. The
assembler that comes with build 1.36 fills up to 7; `tools/ps2as.py` corrects that.
