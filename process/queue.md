# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part F9: (lane 2) the form of the global pointers.** `process/leads/compiler.md`, `docs/compiler.md`. The game reads `pCamWork`, `g_Sce`, `g_SaveManager` and one or more globals of each of 28 rooms again after a store through a pointer. With the unchanged compiler, which is decided and stays,
an object that holds the pointer gives this; a plain pointer does not. (a) Which declarations a programmer would write give it: a class with a pointer and `operator->` or a conversion, a template of such, a member of a larger object, an array, a `static` member, `volatile`, a reference, an access through an inline getter? Search the game for proof of one:
initialisers of these globals, their size and place in `.bss`, neighbours, a constructor, how they are assigned and passed on, functions where two forms differ. (b) Test the best on at least 15 functions of five rooms and of main, also on functions that do NOT read again: a form that is right for one group must not break the other.
(c) Rule 2 (one constant of two widths): `Light_curent_set2`, `Del_LightData`. (d) Unit `classFADE` (0x307208 to 0x3078dc) of its own with `opt` 0 in `config/units.csv`; look for its neighbours at the same level. Output: the rule in `docs/compiler.md` and two lines for every agent in `process/guide.md`.

**Part F3b: (lane 3) C++ in the build of main, the rest.** F3 landed the linker step (`tools/deadstrip.py`) with `src/cRelSys.cpp`. Open: (a) blocker: `comparison()` in `tools/progress.py` refuses
a main file with a removed function ("C, but not compared"), because an empty answer of `not_compared` falls back to the old list. Accept exactly the names that `deadstrip.strip()` put into `unit['gone']` in this build, nothing else.
Tests that must stay red: a function of the game that is in the source but differs, one that is missing, one that is misnamed, a removed name that the game does have. (b) `tools/verify.sh` prints the wrong leftovers after the build
(`deadstrip.py --notes`), at every landing; they do not make it fail yet. (c) Prove a leftover, "WRONG after" and one complete file on real files of the game, not only in `test_deadstrip.py`: a small file with leftovers, all its functions in C++, landed.
(d) `newunit.py` opens a file of main in one step. You may change `progress.py` and `verify.sh` (`ALLOW_PROTECTED=1`), never so that a check becomes weaker.

**Part F4b: (lane 7) names of the virtual slots.** Open points in `process/leads/names.md`. A slot without a name in the game gets one of ours, once for all its classes, beginning with the most used: `cObj` 9 (187 functions), `cNode` 1,
`espWork` 2 and 4, `cOmBase` 19, `cCockBase` 1, 3, 4, `cOmThrow` 20, `cSubScrBase` 1 to 5, then the others. Read at least three implementations and one caller before naming; not understood: it stays open. Then the 6 constructors with arguments and the
return and argument types of all named slots (they decide the callers' code), written where the headers can take them.

**Part H1: (lane 5) headers of the object chain.** Tools and order: `process/leads/classes.md`. First `types.h` and `vec.h` (`VEC`, `MTX`, the integer types the game's mangled names imply), landed at once: every lane waits for them. Then `cParts`, `cModel`, `cObj`, `cObjBase`, `cGameObj`
(190 classes derive from them), then `cOmBase`, `cPlBase`, `cEmBase`. Start with `headers.py`, then read: members named by their use, sizes and virtual tables right, `check_headers.py` clean. Return types of the methods most called come before rare members. Land after each two or three classes.

**Part H2: (lane 9) the other shared headers.** `cNode`, `espWork`, `espBase`, `espStrip`, `espEmitter`; `cCockBase`, `cSubScrBase`; `cUnit`, `cManager<...>`, the `cCollision...` classes, `cDamageUnit`; `cCamera`; `cHeap` (there is a beginning); then the rest of `classes.py --top` that H1 does not have. Same rules as H1.
Last: why the class index lost the proven size of `cOl00` (0x860; `process/leads/classes.md`), as other sizes may be missing for the same reason.

**Part F6c: (lane 4) headers of the rooms, r703 complete.** `process/leads/rooms.md`, `process/leads/vec.md`, `process/parked/r703/r703.cpp` (all 5 functions match, only the headers are missing). Owner of `cScenario`, `cEvent`, `cSce`, `cTaskWork`, `cTaskManager`, `cRoomSave`, `cSaveManager`, `cEmWrap`, `cSnd`, `cCockpit` with `cCockMiddleBoss`.
First what r703 needs, then r703 landed as the model; then the methods that most rooms call, with proven return types; then r207 and r502. `types.h` and `vec.h` come from H1. The form of `g_Sce` (an object with the pointer) stands in one header; part F9 decides it finally.
The four operators of `operator_new` stand in main too (0x30f550 to 0x30f5f0, now inside the unit `dbObj`): prove the border and use the same source; only then they count.

**Part F6b: (lane 10) `Event`, `McPort` and `r6xx`.** `process/leads/rooms.md`. Split `Event` and `McPort` into their files (blocks found by `tools/modunits.py`, 7 each; names from the paths there), rows proven or marked as guesses, everything identical. Then `r6xx` (one source for r600 to r608: `waitEmAllDead`, `waitDevil`, ...), complete;
the headers it needs come from F6c and H1. Then the smallest file of `Event`.

**Part F7: work without agents** (after F3b). (a) `tools/sisters.py` maps names by address, not by demangling, and adds missing members; (b) `tools/propagate.py`: after a landing, every exact near-copy of the
new functions in all files is written, compiled, checked and landed as one commit, started by `land.sh` in the background; (c) `tools/retry_parked.py`: compiles all of `process/parked/` again when a shared
header changed, lands nothing, prints what improved. Tests in `selftest.py`. (d) `tools/units.py` lost its test that a type function stands in the file of its type name; put it back from
`process/tools/type_borders.py` (it holds for all 289 that can be checked).

**Part F8: (lane 6) landing.** `check_rules.py` refuses constructors of nested classes (`__Q27cRelSys4cRel`): allow them. In `land.sh`: before the join, a check of a few seconds for a type, `enum`, macro or global that two headers declare; a second automatic try when only the join failed. `check_rules.py`: catches words about the process in comments.
Measure: landing under 90 s with 10 lanes, refused under one in five.
You may change `land.sh`, `check_rules.py` and `selftest.py` (`ALLOW_PROTECTED=1`), never so that a check becomes weaker; each change with a test.

## Phase 1: pilots (after F1 to F5)

One file of each kind, small, complete with names and data: a player file, an enemy (`cEm..`), an object (`cOm..`/`cOl..`), an effect, a menu, the sound code (C or C++?), a camera or system file.
Each writes down what its kind has in common (`process/leads/<kind>.md`). Then compare `decomp-worker` with `decomp-wall` on two equal files and decide who does the mass work.

**Part P1: (lane 1) pilot, objects.** `cOl00`, then its near relatives `cOl01` to `cOl03`, then `cOm56` (`process/leads/small_files.md`; none has leftovers of removed functions). Complete with names and data; what objects have in common: `process/leads/objects.md`.

**Part P2: (lane 8) pilot, sound code.** It is C++ (11 files from 0x372c80). `sde_dir` (0x385a20), then `sde_acx`; test the guessed border between them first. The style, types and names of the sound code, its macros and error texts: `process/leads/sound.md`.

## Phase 2: mass work

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 8 to 12 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
