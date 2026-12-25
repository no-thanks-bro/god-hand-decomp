# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part F1: (lane 1) file borders of main.** Output: `config/units.csv`, `config/sections.csv`, `tools/units.py` checks them. Evidence, strongest first: the initialisers
(table at 0x3fc880, each one is the last function of its file), the blocks of literals (`process/notes/literal_blocks.csv`; 346 "bad_alloc"), weak and template
functions behind the ordinary ones of a file, leftovers of removed functions, type information, static functions and data used by one file only. Mark each border proven or
guessed; a guessed one is tested before its file is opened. Names: the main class of the file, else what it does. Expect about 350 files.
Also: `sound` (0x372c80 to 0x3875a8) and `main_game2`. `units.py` reports 1,895 contradictions now, because main is still three large pieces. Done when it has none and `verify.sh` passes with the new table.

**Part F2: (lane 2) compiler and flags.** `tools/compilers/` holds one build (1.36); fetch the others with `tools/get_compilers.sh --candidates` (allowed). Compile small sure functions (getters, constructors, matrix and list helpers; from main, the sound code and three rooms) with it and the usual flags (`-O2`, `-G0`, `-fno-exceptions`, `-fno-rtti`, ...) by `tools/bakeoff.py`; write at least 40 samples yourself. Test both rules of
`tools/late_loads.py` apart. Look for files with other levels (`-O0`, `-O1`). Output: `config/compiler.json`, `docs/compiler.md` with the numbers. The changed
compiler is the last resort: first every original build and flag; terms in `CLAUDE.md` §4. If only it matches some samples, report them in `MAIN:` with the numbers for each build.

**Part F3b: (lane 3) C++ in the build of main, the rest.** F3 landed the linker step (`tools/deadstrip.py`) with `src/cRelSys.cpp`. Open: (a) blocker: `comparison()` in `tools/progress.py` refuses
a main file with a removed function ("C, but not compared"), because an empty answer of `not_compared` falls back to the old list. Accept exactly the names that `deadstrip.strip()` put into `unit['gone']` in this build, nothing else.
Tests that must stay red: a function of the game that is in the source but differs, one that is missing, one that is misnamed, a removed name that the game does have. (b) `tools/verify.sh` prints the wrong leftovers after the build
(`deadstrip.py --notes`), at every landing; they do not make it fail yet. (c) Prove a leftover, "WRONG after" and one complete file on real files of the game, not only in `test_deadstrip.py`: a small file with leftovers, all its functions in C++, landed.
(d) `newunit.py` opens a file of main in one step. You may change `progress.py` and `verify.sh` (`ALLOW_PROTECTED=1`), never so that a check becomes weaker.

**Part F4b: (lane 7) names of the virtual slots.** Open points in `process/leads/names.md`. A slot without a name in the game gets one of ours, once for all its classes, beginning with the most used: `cObj` 9 (187 functions), `cNode` 1,
`espWork` 2 and 4, `cOmBase` 19, `cCockBase` 1, 3, 4, `cOmThrow` 20, `cSubScrBase` 1 to 5, then the others. Read at least three implementations and one caller before naming; not understood: it stays open. Then the 6 constructors with arguments and the
return and argument types of all named slots (they decide the callers' code), written where the headers can take them.

**Part F5: (lane 5) class layouts without names.** `tools/classflow.py`, `classes.py`, `abi.py`, `headers.py`, `card.py` take the class of `this` and the argument types from mangled names. Feed them instead
from virtual tables, type information, constructors, `new` sizes, F4's names and the flow of `this` through calls; a type that is a guess stays marked. Watch the memory: one index
for all lanes in the store, never one per lane. Output: first headers of the 40 most used classes, compiling, `check_headers.py` clean (it reports one contradiction now, not looked into).

**Part F6a: (lane 4) the first room.** Compiler and flags are proven (`docs/compiler.md`). Study what the 79 rooms have in common: one source file per room or more, order inside a file, the helpers that many rooms share (`waitEmAllDead`, `waitDevil`, ...:
one header with inline functions, or copied?), the globals and strings. Then one small room complete, all functions and data in C++, as the model for the others; headers of `cScenario`, `cEvent`, `cSce` as far as it needs them. What the kind has in common goes to
`process/leads/rooms.md` (one page: how to open a room, the skeleton, the shared helpers, the traps).

**Part F6b: `Event` and `McPort`, and a second, larger room** (after F6a).

**Part F7: work without agents** (after F3b). (a) `tools/sisters.py` maps names by address, not by demangling, and adds missing members; (b) `tools/propagate.py`: after a landing, every exact near-copy of the
new functions in all files is written, compiled, checked and landed as one commit, started by `land.sh` in the background; (c) `tools/retry_parked.py`: compiles all of `process/parked/` again when a shared
header changed, lands nothing, prints what improved. Tests in `selftest.py`.

**Part F8: (lane 6) landing.** `check_rules.py` refuses constructors of nested classes (`__Q27cRelSys4cRel`): allow them. In `land.sh`: before the join, a check of a few seconds for a type, `enum`, macro or global that two headers declare; a second automatic try when only the join failed. `check_rules.py`: catches words about the process in comments.
Measure: landing under 90 s with 10 lanes, refused under one in five.
You may change `land.sh`, `check_rules.py` and `selftest.py` (`ALLOW_PROTECTED=1`), never so that a check becomes weaker; each change with a test.

## Phase 1: pilots (after F1 to F5)

One file of each kind, small, complete with names and data: a player file, an enemy (`cEm..`), an object (`cOm..`/`cOl..`), an effect, a menu, the sound code (C or C++?), a camera or system file.
Each writes down what its kind has in common (`process/leads/<kind>.md`). Then compare `decomp-worker` with `decomp-wall` on two equal files and decide who does the mass work.

## Phase 2: mass work

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 8 to 12 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
