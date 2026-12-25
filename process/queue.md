# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part F9c: (lane 2) what the compiler still leaves open.** `docs/compiler.md`, `process/leads/compiler.md`; samples in the lane under `scratch/forms` and `scratch/mix`. Decided: the unchanged compiler, global pointers through `inline T *&X() { return g_X; }`. Open: (a) global numbers that the game seems to load again (0x3bd540 in 0x139ff8, 0x586b80 in 0x2fe8a0; look for more):
are they members of an object or an array (neighbours in `.data`/`.bss`, who uses them together), or read through a reference too? If one natural explanation covers the pointers and the numbers, it is the better one. (b) The seven samples that match with no form: find the real cause of each, at most 8 forms per function; a cause that they share is worth more than a match.
(c) Rule 2: `Light_curent_set2`, `Del_LightData` (0xFF in two registers) with the unchanged compiler. (d) A second function that tells `X()->` from `g_X.p->`: a loop that stores through a global pointer. Results in `docs/compiler.md`; causes that hold everywhere in `process/idioms/`. Matching functions whose file and headers are there are landed.

**Part F4d: names, the rest** (open, after the first files of phase 2). `process/leads/names.md`, `process/notes/signatures.csv` (119 most called functions with proof). Skipped so far because their class is not proven, and wanted most: `Getplayer`, `GetEm`, `SearchOM`, `CreateObj`, `getMeshPtr`. Then `cNode` slot 1, `espWork` 2, `cOmBase` 19, `cOmThrow` 20, the 6 constructors, the types of the slots.

**Part A1: (lane 11) try to refute the assembly in the vector class.** `process/leads/asm_vec.md`, `CLAUDE.md` §4. The claim: seven small blocks of the vector unit in `cVec` and `cMatrix` were written by hand by the original programmers, and C++ cannot give them. Do not trust the note: count anew, with a script of your own. For **each block apart** (a verdict for each: refuted, in doubt, not refuted):
(1) Is it one unchanged block in independent places, or are there variants (other registers, other order, other instructions in between, a part of a larger block counted twice)? (2) Can the unchanged compiler give it from C++, above all the two without arithmetic: `sqc2 $vf0` and the copy `lqc2` / `sqc2`? Try variables of its vector register class,
`register` variables, 128-bit modes, aligned structs, builtins, all options. (3) Does it hold exactly these instructions, nothing that C++ could do (`mfc1`, the load of an address, `w = 1`)? (4) Is there a function that the helper cannot explain? Compile at least 15 functions that the note does not name, from main and from three rooms, with the
helpers and in natural C++. Then the member or operator each block belongs to: which proof is there, what is a guess. Which names (`capVu0Length`, ...) stand on the disc? Nothing of this lands in `include/`; the result goes to `process/leads/asm_vec_review.md`.

**Part H1b: (lane 5) `cOmBase`, `cPlBase`, `cEmBase`.** `process/leads/classes.md`; evidence for `cOmBase` in `process/leads/cGameObj.md`, `cOm*` files and lane 1's results. First what the most derived classes use: virtual functions in their order, return and argument types, proven offsets; `check_headers.py` clean, also for the five of the chain. Then give the members `field_0x..` of the chain
names where three or more functions show their use. A member of type `cVec` shows as `sqc2 $vf0` in the constructor. `include/vec.h` stays as it is until part A1 is decided.

**Part H2c: (lane 9) `cCockBase`, `cCamera`, collision.** `process/leads/classes.md`. First the 10 contradictions of `cCollisionUnit.h` (`process/leads/cCollisionUnit.md`); then `cCockBase` (19 classes derive from it), `cCamera` with `pCamWork`, `cCollisionScroll`, `cCollisionSolidManage`. Land after each class. The global pointers in the form of `docs/compiler.md`.

**Part H2d: the rest of `classes.py --top`** (after H2c): `espBase`, what is left without an owner, and `classflow.py`: an allocator must not get a class by its return value (then the proven size 0x860 of `cOl00` should come back).

**Part F6d: (lane 4) the rest of the room headers.** `process/leads/rooms.md`, last section, and what lanes 10 and 12 ask for in `process/leads/`. In this order: `cEvent` with its inline functions (as far as they do not need the copy of a `cVec`), `cSnd` with `eBgmPt` and `eBgmReqNo`, `eObjId` (the numbers that the rooms use, named by what they make), `cEmManage`, `cSceAtUnit`, `cSce`;
`cCockpit` with its 17 parts and `cCockMiddleBoss` once `cCockBase.h` is there (lane 9). The four operators in main (0x30f550 to 0x30f5f0, now inside `dbObj`): prove the border, use the source of `operator_new`; only then they count.

**Part R1: (lane 10) rooms `r04e`, `r043`, `r400`, `r023`, `r04f`, `r202`, `r401`, `r801`, `r704`.** Each complete, one source file, landed in groups of three. Pattern and skeleton: `process/leads/rooms.md`, model `src/modules/r703.cpp`. They have no vector code and need no C++ library. What rooms have in common and is not in the lead yet goes there in a line.

**Part R2: (lane 12) rooms `r403`, `r104`, `r806`, then `r002`, `r004`, `r008`, `r110`.** As R1. The last four are near-copies of each other (`tools/sisters.py`); one function of 28 bytes in each copies a `cVec` and stays `INCLUDE_ASM` until part A1 is decided.

**Later rooms**, by size, without vector code or strings: `r000` (13,768 bytes, 50 functions). With `lexicographical_compare` from `<string>` (stays `INCLUDE_ASM` until the headers of the C++ library are there): `r508`, `r509`, `r005`, `r101`. All others have one or more functions with vector code: 407 of the 532 KB of the modules have none, so begin them where the rest of the room is worth it.

**Part R6: `r6xx`** (`process/parked/r6xx/`, 9 of 12 functions match): needs `cEmManage`, `cSceAtUnit` (F6d), `cEmBase` (H1b), the copy of `cVec` (A1). Then the smallest file of `Event`.

**Part F7d: (lane 3) near-copies without an agent.** `tools/propagate.py` as designed in `process/leads/propagate.md`; `tools/sisters.py` has the part that writes and compares. After a landing it writes, compiles, checks and lands every exact copy and exact near-copy of the new functions as one commit, in a working copy of its own; what has no known class or name is held, not invented.
First the index: 1,242 exact copies in other files (122,676 bytes) are missing from `similar.py` (column `dup_of`). Then the tool, by hand on the functions that have landed until now; the call from `land.sh` comes from lane 6. Prove it with real copies, not only with made-up ones. Say how many bytes it can bring once the headers are there, and which held names would free the most.

**Part F10: (lane 6) tests at the landing, parked functions.** (a) A landing that changes `tools/` or `config/compiler.json` also has to pass `tools/selftest.py`, on the snapshot, at the same time as the check, not after it. Split the selftest into groups that do not depend on each other and run them side by side (`tools/heavy.py` for the memory):
all 536 checks stay, the aim is under a minute. (b) In e68749b the selftest group about leftovers was changed instead of a tool: look at it with fresh eyes, prove which of the two was wrong. (c) `tools/retry_parked.py`: compiles all of `process/parked/` again when a shared header changed, lands nothing, prints what improved; with a test.
(d) `check_headers.py` on the current main: 0 contradictions, or each one explained to the owner of the header in `process/leads/`. You may change `land.sh`, `check_rules.py` and `selftest.py` (`ALLOW_PROTECTED=1`), never so that a check becomes weaker.

## Phase 1: pilots (after F1 to F5)

One file of each kind, small, complete with names and data: a player file, an enemy (`cEm..`), an object (`cOm..`/`cOl..`), an effect, a menu, the sound code (C or C++?), a camera or system file.
Each writes down what its kind has in common (`process/leads/<kind>.md`). Then compare `decomp-worker` with `decomp-wall` on two equal files and decide who does the mass work.

**Part P3: (lane 1) system files.** They need almost nothing from others. `memory` (0x31d2b8, 9 functions, 1,868 bytes) with `cHeap` complete (its header is yours now); then the seven functions of `cRelSys` that are left; then `pad` (0x31a088) and `classPAD_WORK` (0x31af40, 5,052 bytes). Complete with data, names and leftovers. What system files have in common: `process/leads/system.md`.

**Part P1b: the finished objects** (waits for `cOmBase.h` and corrections of `cGameObj.h`; `cDamageUnit.h`, `cSnd.h` and `espSys.h` are there; whoever lands the last of them says so in `MAIN:`). `process/parked/objects/`: 28 functions, steps in the README there. Then `cOl04` on, with the four constructors once `cVec()` is decided. `cSnd.h` calls the block `SE_BLK_2`, not `eSeBlk_2`. `cVec boxSize = size;` becomes `cVec boxSize(size.x, size.y, size.z);`.

**Part P2b: (lane 8) sound code, second part.** `process/leads/sound.md`, model `src/sde_acx.cpp`. First, landed at once: (a) `config/symbols.csv` has four outer `ADXT_` names on the inner functions (0x32ae50, 0x32b0e8, 0x32b340, 0x32d0f8; outer 0x32ae10, 0x32b0b0, 0x32b300, 0x32d0c0): prove it by the texts and calls, correct it;
(b) the C++ library begins at 0x3874c0, not at 0x3875a8: prove it, correct the range (`tools/inventory.py`, `units.py`), say how the total changes; (c) the borders of `sde_acx`, `sde_dir` and the file from 0x386d48. Then the file from 0x386d48 (plain functions), complete, then `sde_afs` and `sde_aix` without the functions that need `std::string`.
The one `FAKE` in `sde_acx.cpp` (`goto vol`): one more look with a fresh eye, at most 5 forms.

## Phase 2: mass work

94 files of main (267,844 bytes) have no function with vector code; they need no decision of part A1. Each part: complete files with data, names and leftovers, landed file by file; types of called functions from `process/notes/signatures.csv`; the class header comes with its file, or its ownership passes to the part.

**Part S1: (lane 7)** `cRoomSave` (0x2be968, 3,752 bytes), `cTaskManager` (0x2d5070, 3,132), `cEmWrap` (0x295978, 2,268). Their headers exist (lane 4 wrote them); they are yours now.
**Part S2:** `rnd` (0x31ceb8, 976), `fileLoad` (0x1ff800, 1,508), `cIDManager` (0x2acc70, 1,472), `cDvd` (0x200ab0, 4,052).
**Part S3:** `cOtTag` (0x1f6ed8, 3,644), `cDataManager` (0x1fe6b8, 4,260), `cE3` (0x201ad0, 1,216).
**Part S4:** `texture` (0x1506f0, 7,320), `cFont` (0x2a4970, 1,396).
**Part S5:** `cMovie` (0x2b48a0, 4,904), `cBgm` (0x2cc500, 4,296).
**Part S6:** `JukeBox` (0x1f5a58, 5,064), `cHeatSys` (0x2a9498, 2,304), `cDoor` (0x1ffe00, 3,216).
**Part S7:** `cIDParam` (0x308f18, 4,856), `bg_mode` (0x30e5c0, 2,336), `classFADE` (0x307208, 1,728, compiled with `-O0`), `dbClass` (0x2d9bc0, 804).
**Part S8:** the sub screens `cSubScrBonus`, `cSubScrShopEntrance`, `cSubScrOption`, `cSubScrOptionT`, `cSubScrGodReel` (12,268 together, model `src/cSubScrBase.cpp`).
**Part S9:** the slot machine, `slot_reel` (0x1e7118, 3,268) and `slot_id` (0x1e7e18, 4,772).
**Part S10:** `cGame` (0x2a4f30, 9,176). **Part S11:** `ColiseumEmSelect` (0x1f3580, 9,364). **Part S12:** `cScrSpriteDraw` (0x2c53a8, 10,484).
**After `cCockBase.h` (H2c), part S13:** `cCockGetPoint`, `cCockActButton`, `cCockTutorial`, `cCockItem`, `cCockBossBar`; **S14:** `cCockMiddleBoss`, `cCockLastBossBar`.
**After P1b, part S15:** `cOl06` to `cOl09`, `cOl16`, `cOl25`, `cOl26`, `cOl31`, `cOm0e`, `cOm26`, `cOm30`, `cOm34`, `cOm35`, `cOm55`.
**Large files:** `main` (0x30ac40, 14,664; one function of 4,652), `esp06` (0x2e8038, 6,944), `sde_testmenu`, `file_375860`, `sde_system` (sound; many functions wait for `std::string`).

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 8 to 12 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
