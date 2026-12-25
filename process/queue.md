# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part F9c: (lane 2) what the compiler still leaves open.** `docs/compiler.md`, `process/leads/compiler.md`; samples in the lane under `scratch/forms` and `scratch/mix`. Decided: the unchanged compiler, global pointers through `inline T *&X() { return g_X; }`. Open: (a) global numbers that the game seems to load again (0x3bd540 in 0x139ff8, 0x586b80 in 0x2fe8a0; look for more):
are they members of an object or an array (neighbours in `.data`/`.bss`, who uses them together), or read through a reference too? If one natural explanation covers the pointers and the numbers, it is the better one. (b) The seven samples that match with no form: find the real cause of each, at most 8 forms per function; a cause that they share is worth more than a match.
(c) Rule 2: `Light_curent_set2`, `Del_LightData` (0xFF in two registers) with the unchanged compiler. (d) A second function that tells `X()->` from `g_X.p->`: a loop that stores through a global pointer. Results in `docs/compiler.md`; causes that hold everywhere in `process/idioms/`. Matching functions whose file and headers are there are landed.

**Part F4c: (lane 7) names, the rest.** `process/leads/names.md`. 283 virtual functions without a name are left (most used first: `cNode` 1, `espWork` 2, `cOmBase` 19, `cOmThrow` 20), then the 6 constructors with arguments, then the return and argument types of all named slots and of the 100 most called functions of main without a type
(they decide the callers' code): a table `process/notes/signatures.csv` with the proof for each, which the owners of the headers take over. After that: the most called functions of main without a name, by what they do (memory, files, sound, random numbers, vectors, flags).

**Part A1: (lane 11) try to refute the assembly in the vector class.** `process/leads/asm_vec.md`, `CLAUDE.md` §4. The claim: seven small blocks of the vector unit in `cVec` and `cMatrix` were written by hand by the original programmers, and C++ cannot give them. Do not trust the note: count anew, with a script of your own. For **each block apart** (a verdict for each: refuted, in doubt, not refuted):
(1) Is it one unchanged block in independent places, or are there variants (other registers, other order, other instructions in between, a part of a larger block counted twice)? (2) Can the unchanged compiler give it from C++, above all the two without arithmetic: `sqc2 $vf0` and the copy `lqc2` / `sqc2`? Try variables of its vector register class,
`register` variables, 128-bit modes, aligned structs, builtins, all options. (3) Does it hold exactly these instructions, nothing that C++ could do (`mfc1`, the load of an address, `w = 1`)? (4) Is there a function that the helper cannot explain? Compile at least 15 functions that the note does not name, from main and from three rooms, with the
helpers and in natural C++. Then the member or operator each block belongs to: which proof is there, what is a guess. Which names (`capVu0Length`, ...) stand on the disc? Nothing of this lands in `include/`; the result goes to `process/leads/asm_vec_review.md`.

**Part H1b: (lane 5) `cOmBase`, `cPlBase`, `cEmBase`.** `process/leads/classes.md`; evidence for `cOmBase` in `process/leads/cGameObj.md`, `cOm*` files and lane 1's results. First what the most derived classes use: virtual functions in their order, return and argument types, proven offsets; `check_headers.py` clean, also for the five of the chain. Then give the members `field_0x..` of the chain
names where three or more functions show their use. A member of type `cVec` shows as `sqc2 $vf0` in the constructor. `include/vec.h` stays as it is until part A1 is decided.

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

**Part P3: (lane 1) system files.** They need almost nothing from others. `memory` (0x31d2b8, 9 functions, 1,868 bytes) with `cHeap` complete (its header is yours now); then the seven functions of `cRelSys` that are left; then `pad` (0x31a088) and `classPAD_WORK` (0x31af40, 5,052 bytes). Complete with data, names and leftovers. What system files have in common: `process/leads/system.md`.

**Part P1b: the finished objects** (waits for `cOmBase.h`, `cDamageUnit.h`, `cSnd.h`, corrections of `cGameObj.h` and `espSys.h`; whoever lands the last of them says so in `MAIN:`). `process/parked/objects/`: 28 functions, steps in the README there. Then `cOl04` on, with the four constructors once `cVec()` is decided. `cVec boxSize = size;` becomes `cVec boxSize(size.x, size.y, size.z);`.

**Part P2b: (lane 8) sound code, second part.** `process/leads/sound.md`, model `src/sde_acx.cpp`. First, landed at once: (a) `config/symbols.csv` has four outer `ADXT_` names on the inner functions (0x32ae50, 0x32b0e8, 0x32b340, 0x32d0f8; outer 0x32ae10, 0x32b0b0, 0x32b300, 0x32d0c0): prove it by the texts and calls, correct it;
(b) the C++ library begins at 0x3874c0, not at 0x3875a8: prove it, correct the range (`tools/inventory.py`, `units.py`), say how the total changes; (c) the borders of `sde_acx`, `sde_dir` and the file from 0x386d48. Then the file from 0x386d48 (plain functions), complete, then `sde_afs` and `sde_aix` without the functions that need `std::string`.
The one `FAKE` in `sde_acx.cpp` (`goto vol`): one more look with a fresh eye, at most 5 forms.

## Phase 2: mass work

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 8 to 12 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
