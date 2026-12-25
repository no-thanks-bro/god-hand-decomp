# Matching guide

How to do one function and one file here. "(open)" = not proven for this game yet: whoever proves it removes the mark. Max 110 lines.

## The game's build

- One main program and 81 loadable modules (`Event`, `McPort`, 79 rooms `r000` to `r806`), C++, SN GCC 2.95.3, `-O2 -G0 -fno-exceptions`, the main program also `-g` (`config/compiler.json`, `docs/compiler.md`).
  Name mangling of GCC 2.9x, rtti on, no gp-relative access. Level and flags of single files: (open); when nothing fits in a whole file, try `try.py --flags "-O1 ..."`.
- Types: `bool` is 4 bytes, `long` 8, `long long` 16; `float` constants need the `f`. Virtual tables: entries of 8 bytes {delta, index, function}, entry 0 is the type function.
- **Names**: only about 16% of the functions of the main program have one (virtual functions, those that a module uses, ...). Static functions and those that nothing refers to by name
  are `func_ADDRESS`. In the modules most functions have their name, class and parameter types: read a room first when you need the name of something in the main program.
- **The main program was dead-stripped.** The linker removed unused functions in units of 8 bytes: one with an odd number of instructions left its last word and a zero word.
  Inline and template functions stand in `.text` with the first file that has them; later copies were removed in the same way. Literals and tables of removed functions stay in `.rodata`.
- **The modules were not stripped**: every function that the compiler writes is there, and no more. Inline functions stand behind the runtime. One source file per room, as far as known (open).
- Libraries of Sony and others, the C library and the compiler's runtime (`kind` = `lib` in `config/functions.csv`) stay assembly and are not counted.

## One function

All tools run as `tools/dk.sh python3 tools/X.py`; each explains itself at the top of its file. FUNC = mangled or demangled name, address of main, `r001:0x100`, `r001:NAME`.

1. `card.py FUNC`: arguments, class, callees, data, callers, similar finished functions, assembly. Shorter: `--only asm,calls`, `--skip near,callers`. The rest of a cut output is in `build/last/card.txt`.
2. `similar.py FUNC --text`: the source of the nearest function that matches. Start from it, not from an empty page.
3. The mangled name gives the parameters exactly, never the return type. Without a name: `abi.py FUNC` (arguments and return value from the code), the callers, the member offsets.
4. Members: `classes.py CLASS`, `--at 0x1a0`, `--fields`. A type belongs in one header only: `cppscan.py NAME`, `headers.py --owner TYPE`.
5. Write it as a programmer would, with real names. Then `try.py src/x.cpp -f FUNC`; `--diff` side by side, `--short` only the rows that differ.
6. A miss: the class in brackets -> its file in `process/idioms.md`. Fix `referent` and `calls` first, `regs` and `order` last.
7. Several ideas at once: a file with versions behind `//== NAME` lines, `try.py src/x.cpp -f FUNC --variants scratch/v.cpp`; `variants.py T.cpp` makes such a file from a template.
   A version that does not compile gives no match: look whether all of them are listed.
8. Only registers left: calculate with `lreg.py SRC "f32 Func("`, `gcse.py SRC FUNC` (stack places), `loops.py SRC FUNC` (constants of loops). Then `permute.py SRC -f FUNC --from F --minutes 5`.
9. `STALLED` = four runs without a better score: change the idea, not the spelling. After 8 tries save the best text in `process/parked/<unit>/` with a head comment (score, what was tried).
10. A match: `sisters.py FUNC` writes and tests its near-copies; `--write` puts the exact ones in.

## One file

1. `newunit.py UNIT` (a module's file: `newunit.py modules/UNIT`) makes `src/<unit>.cpp` with one `INCLUDE_ASM(name);` per ordinary function, in address order. The build is the same after it.
2. Read the whole file first, draft all functions with their class, then compile: `try.py src/x.cpp --all`. Replace one `INCLUDE_ASM` line after the other. The order of the functions is that of the addresses.
3. As long as one `INCLUDE_ASM` is left, `.data`, `.rodata` and `.bss` come from the game's file, so any function can land alone. `INCLUDE_DATA` keeps a file open when only data or inline functions are missing.
4. Data: `try.py src/x.cpp --all --data`. Places, sizes and leftovers only show in the build: `tools/verify.sh`. Causes: `process/idioms/data.md`.
5. The borders of the files of the main program are guesses at first (`config/units.csv`, `sections.csv`). Signs of a border: literals of headers begin again, a run of inline functions ends,
   `_GLOBAL_$I$...`, alignment of `.rodata`, a class's functions end. Code, `.rodata`, `.data` and `.bss` must follow the same order of files.
6. A function without a name: `tools/rename_func.py main:0xADDRESS NAME` gives it one (mangled as the compiler writes it) everywhere. It stands in `config/symbols/<unit>.csv` (head line `image,addr,name,from`; `from` is `ours`, or `static` for a static function; a module: `config/symbols/modules/<unit>.csv`); use the same name in `INCLUDE_ASM` lines and calls.
   More than one name: `tools/rename_func.py --list FILE` with a line `main:0xADDRESS NAME` for each (6 seconds for 390 names; checked together first, nothing is written when one is refused; `--dry` only shows).
   In a module a static function needs no line: its place counts. Still assembly but called from C++: declare it without `static` until it is written.
7. Land: `tools/land.sh "<what was done>"` from the lane.

## Leftovers and inline functions (main program)

- Write classes complete, with their unused inline functions: the file that defines the first ordinary virtual function of a class writes all of them, the linker removes the unused ones and
  the leftovers come out by themselves. `deadstrip.py OBJ --unit U -v -o OUT` compares them.
- The same group of leftovers in several files = the same header. The first literals of a file name its headers too. Which `#include` gives which mark: write it into `process/leads/`.
- An inline function that several files use is in the text of the first of them. A small function in the middle of a file that belongs to another class is such a copy: it goes into that class's header.
- Do not invent a removed function unless its literals are needed; mark it `/* GUESS: why */`.

## Rooms and the other modules

- `modunits.py r001` = the source files of a module, `image.py r001 --info` = its sections and imports, `inventory.py r001` = its functions with the first copy of each.
- `newunit.py modules/r001`, then as above. Rooms are alike: `similar.py --clusters`, `similar.py FUNC`; one finished room is the pattern for the others.
- The names that a room imports are functions and variables of the main program with their full type: `refs.py NAME` shows who uses them. Each one found is a sure name for a `func_ADDRESS`.
- All functions the compiler writes must be there: an extra inline or type function = a class or header too many, a missing one = too few. Their order = the order of the class definitions and `#include`s.
- `try.py ... --image r001,r002` compares one source with several modules.

## Headers

- One header per source file; a class stands in the header of the file that owns it. `headers.py UNIT` writes a first version, `--merge UNIT` adds what is missing and keeps names and bodies.
- Sure: names, parameters, `const`, bases, what is virtual. Not sure: return types, whether a constructor or destructor was written.
- Members in order with their offset: `u16 m_Parent; /* 0x88 */`, unknown stretches `u8 field_0x0c[0x58]; /* 0x0C */`, one per line. Real names when the use is read; `members.py CLASS.OLD`, `--rename CLASS.OLD=NEW`.
- After a change: `check_headers.py NAME` (sizes, places, virtual tables, inline functions). A shared header is landed at once.
  `NOT COMPARED`: the compiler wrote no virtual table of that class, so nothing is known about its functions. `X::~X() stands behind X type_info function, in the game before it`: the destructor of `X` is not written in the source, take the line away.

## C++ to look for before anything clever

- Repeated groups of instructions are a small inline (accessor, constructor, vector operator, flag test): find it once, in the class header.
- Virtual call = load of the table, load of the entry with its `this` adjustment, `jalr`. The slot number gives the function: `classes.py CLASS`.
- **Global pointers** (`g_Sce`, `pCamWork`, `g_SaveManager`, a room's own): the game loads them again after a store through a pointer. In the header of the owner: `extern cScenario *g_Sce; inline cScenario *&Sce() { return g_Sce; }`, and every use is `Sce()->...`.
  Not for `CoreSave`, `g_RoomSave`, `objbaseArray`, `scrArray`: these are objects whose first member is a pointer. Never `volatile`. Why: `docs/compiler.md`.
- An implicit constructor, destructor or copy comes from the class, not by hand.
- Struct copies: size and alignment decide between word, double and quad moves.
- `asm`: only the main session adds it, when it is certain (`CLAUDE.md` §4). A helper that exists already in `include/vu0*.h` may be used where the game has exactly its instructions.

## Before you report

`tools/verify.sh` ends with `VERIFY PASS`. `check_rules.py --list` shows the `FAKE` and `GUESS` places. What another agent can use goes to `process/leads/<unit>.md`, a general fact about the compiler to `process/idioms/`.
