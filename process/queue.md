# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part F9: (lane 2) the form of the global pointers.** `process/leads/compiler.md`, `docs/compiler.md`. The game reads `pCamWork`, `g_Sce`, `g_SaveManager` and one or more globals of each of 28 rooms again after a store through a pointer. With the unchanged compiler, which is decided and stays,
an object that holds the pointer gives this; a plain pointer does not. (a) Which declarations a programmer would write give it: a class with a pointer and `operator->` or a conversion, a template of such, a member of a larger object, an array, a `static` member, `volatile`, a reference, an access through an inline getter? Search the game for proof of one:
initialisers of these globals, their size and place in `.bss`, neighbours, a constructor, how they are assigned and passed on, functions where two forms differ. (b) Test the best on at least 15 functions of five rooms and of main, also on functions that do NOT read again: a form that is right for one group must not break the other.
(c) Rule 2 (one constant of two widths): `Light_curent_set2`, `Del_LightData`. (d) Unit `classFADE` (0x307208 to 0x3078dc) of its own with `opt` 0 in `config/units.csv`; look for its neighbours at the same level. Output: the rule in `docs/compiler.md` and two lines for every agent in `process/guide.md`.

**Part F4c: (lane 7) names, the rest.** `process/leads/names.md`. 283 virtual functions without a name are left (most used first: `cNode` 1, `espWork` 2, `cOmBase` 19, `cOmThrow` 20), then the 6 constructors with arguments, then the return and argument types of all named slots and of the 100 most called functions of main without a type
(they decide the callers' code): a table `process/notes/signatures.csv` with the proof for each, which the owners of the headers take over. After that: the most called functions of main without a name, by what they do (memory, files, sound, random numbers, vectors, flags).

**Part H1: (lane 5) headers of the object chain.** Tools and order: `process/leads/classes.md`. First `types.h` and `vec.h` (`VEC`, `MTX`, the integer types the game's mangled names imply), landed at once: every lane waits for them. Then `cParts`, `cModel`, `cObj`, `cObjBase`, `cGameObj`
(190 classes derive from them), then `cOmBase`, `cPlBase`, `cEmBase`. Start with `headers.py`, then read: members named by their use, sizes and virtual tables right, `check_headers.py` clean. Return types of the methods most called come before rare members. Land after each two or three classes.

**Part H2b: (lane 9) the other shared headers, second half.** `process/leads/classes.md`, `process/leads/effects.md`. Landed: `cNode`, `espWork`, `espSys`, `espEmitter`, `espStrip`; check these five again as soon as `vec.h` is there. Open, in this order: `cDamageUnit`, `cCollision...`, `cUnit`, `cManager<...>`, `cCockBase`, `cCamera`,
`cHeap`, `espBase`, then the rest of `classes.py --top` that H1 and F6c do not have. Land after each two or three classes. Last: an allocator must not get a class by its return value in `classflow.py` (then the proven size 0x860 of `cOl00` should come back).

**Part F6c: (lane 4) headers of the rooms, r703 complete.** `process/leads/rooms.md`, `process/leads/vec.md`, `process/parked/r703/r703.cpp` (all 5 functions match, only the headers are missing). Owner of `cScenario`, `cEvent`, `cSce`, `cTaskWork`, `cTaskManager`, `cRoomSave`, `cSaveManager`, `cEmWrap`, `cSnd`, `cCockpit` with `cCockMiddleBoss`.
First what r703 needs, then r703 landed as the model; then the methods that most rooms call, with proven return types; then r207 and r502. `types.h` and `vec.h` come from H1. The form of `g_Sce` (an object with the pointer) stands in one header; part F9 decides it finally.
The four operators of `operator_new` stand in main too (0x30f550 to 0x30f5f0, now inside the unit `dbObj`): prove the border and use the same source; only then they count.

**Part F6b: (lane 10) `Event`, `McPort` and `r6xx`.** `process/leads/rooms.md`. Split `Event` and `McPort` into their files (blocks found by `tools/modunits.py`, 7 each; names from the paths there), rows proven or marked as guesses, everything identical. Then `r6xx` (one source for r600 to r608: `waitEmAllDead`, `waitDevil`, ...), complete;
the headers it needs come from F6c and H1. Then the smallest file of `Event`.

**Part F7a: (lane 3) one library header; work without agents.** (a) `include/new` (written for the modules) and `include/new.h` (for main) declare the same types: make one of them, the form that both main and the modules prove (`#include <new>`, namespace, `#pragma interface`, the names in the type information), used by `cSubScrBase`, `operator_new` and all later files. Land at once.
(b) `tools/units.py` lost its test that a type function stands in the file of its type name; put it back from `process/tools/type_borders.py` (it holds for all 289 that can be checked), remove that file. (c) `tools/sisters.py` maps names by address, not by demangling, and adds missing members;
(d) `tools/propagate.py`: after a landing, every exact near-copy of the new functions in all files is written, compiled, checked and landed as one commit, started by `land.sh` in the background (lane 6 owns `land.sh`: agree on the call through `process/leads/propagate.md`). Tests in `selftest.py`.

**Part F10: (lane 6) tests at the landing, parked functions.** (a) A landing that changes `tools/` or `config/compiler.json` also has to pass `tools/selftest.py`, on the snapshot, at the same time as the check, not after it. Split the selftest into groups that do not depend on each other and run them side by side (`tools/heavy.py` for the memory):
all 536 checks stay, the aim is under a minute. (b) In e68749b the selftest group about leftovers was changed instead of a tool: look at it with fresh eyes, prove which of the two was wrong. (c) `tools/retry_parked.py`: compiles all of `process/parked/` again when a shared header changed, lands nothing, prints what improved; with a test.
(d) `check_headers.py` on the current main: 0 contradictions, or each one explained to the owner of the header in `process/leads/`. You may change `land.sh`, `check_rules.py` and `selftest.py` (`ALLOW_PROTECTED=1`), never so that a check becomes weaker.

## Phase 1: pilots (after F1 to F5)

One file of each kind, small, complete with names and data: a player file, an enemy (`cEm..`), an object (`cOm..`/`cOl..`), an effect, a menu, the sound code (C or C++?), a camera or system file.
Each writes down what its kind has in common (`process/leads/<kind>.md`). Then compare `decomp-worker` with `decomp-wall` on two equal files and decide who does the mass work.

**Part P1: (lane 1) pilot, objects.** `cOl00`, then its near relatives `cOl01` to `cOl03`, then `cOm56` (`process/leads/small_files.md`; none has leftovers of removed functions). Complete with names and data; what objects have in common: `process/leads/objects.md`.

**Part P2b: (lane 8) sound code, second part.** `process/leads/sound.md`, model `src/sde_acx.cpp`. First, landed at once: (a) `config/symbols.csv` has four outer `ADXT_` names on the inner functions (0x32ae50, 0x32b0e8, 0x32b340, 0x32d0f8; outer 0x32ae10, 0x32b0b0, 0x32b300, 0x32d0c0): prove it by the texts and calls, correct it;
(b) the C++ library begins at 0x3874c0, not at 0x3875a8: prove it, correct the range (`tools/inventory.py`, `units.py`), say how the total changes; (c) the borders of `sde_acx`, `sde_dir` and the file from 0x386d48. Then the file from 0x386d48 (plain functions), complete, then `sde_afs` and `sde_aix` without the functions that need `std::string`.
The one `FAKE` in `sde_acx.cpp` (`goto vol`): one more look with a fresh eye, at most 5 forms.

## Phase 2: mass work

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 8 to 12 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
