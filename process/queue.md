# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part F9d: (lane 2) the padding in front of `div.s` and `sqrt.s`.** `process/leads/compiler.md`, "Padding". The game has `nop; nop` in front of 147 of 155 `sqrt.s` and 623 of 967 `div.s`, our build writes almost none: several hundred functions cannot match before this is solved. First the rule, from all places of the game with a script: what stands before a padded
division and before an unpadded one (distance to the last label, branch, call, other FPU or multiply instruction, delay slot, begin of the function, also over the border of a function)? A rule that explains all 1,122 is the goal, before any compiling. Then what in our chain gives it: every assembler at hand and its options, `#line` or label output of the compiler
(`-g` kinds), one section for all functions, the order of functions. The chance matches (the address of the last branch in another section) are a trap: compile whole files. The result goes into `config/compiler.json` for all files, or the exact missing piece is named. An assembler that is changed by us: only the main session decides that.

**Part F9e: (lane 9) does the game's compiler ever keep a plain global number?** `docs/compiler.md`, "Global variables are loaded again". Build 1.36 keeps the value of a plain global over a store to a member through a pointer; in the functions seen so far the game loads it again. The decisive test, over all functions of main and modules with a script (addresses `%hi/%lo` in the assembly):
is there any function where a global scalar is read, then something is stored through a pointer into a struct member (no call, no label in between), and the global is used again **without** a second load? And the other direction: a member kept over a store to a global scalar? Check at least 20 candidates by hand, sort out `const`, arrays, members of global objects, stores the compiler can tell apart by their address.
Never anywhere, with enough places where it would show = the compiler; for some variables yes and others no = the source. Then compile the best 6 candidates in both forms with both compilers. Say how large the evidence is on each side; the main session decides. Then (b) the seven missed samples and (c) `Light_curent_set2`, `Del_LightData` as they stand in `docs/compiler.md`.

**Part F4d: names, the rest** (open). `process/leads/names.md`, `process/notes/signatures.csv` (119 most called functions with proof). Skipped so far because their class is not proven, and wanted most: `Getplayer`, `GetEm`, `SearchOM`, `CreateObj`, `getMeshPtr`. Then `cNode` slot 1, `espWork` 2, `cOmBase` 19, `cOmThrow` 20, the 6 constructors, the types of the slots.

**Part F6e: (lane 4) the numbers and managers of the rooms.** `process/leads/rooms.md`, all sections about headers; users: the parked rooms (`process/parked/r*/`, stand-ins there). First `objId.h`: `eObjId` (the numbers that rooms use, named by what they make) and `ZeroVec`, `ZeroMat` (out of `cCollisionUnit.h`, so that `cEvent.h` needs no collision header). Then `cEmManage`, `cEmSetParam`,
`cSceAtUnit` with `cSceAtManager`, `cSce`, the free functions `KeyStop()`, `displayScrollLayer`, `cCollisionScroll::SetLayerCollEnable`. Land after each header. As soon as a parked room has all its headers: move it to `src/modules/` and land it, that is what the part is measured by.

**Part F6f: (lane 10) what else the rooms wait for.** As F6e. `cCoreSave`, `ColiseumBattle` (0xCE0 bytes), `CasinoWork`, `cObjBaseArray` with `SearchOM`, the inline functions of `cPlBase` and `cEmBase` that the rooms use; the parts of `cCockpit` (`cCockScroll`, `cCockBossBar`, `cCockLastBossBar`, `cCockMiddleBoss`) and `Cockpit` in the form with a reference. Then the rooms that become complete by it (r400, r023, r202, r401, r704, r04e, r104, r403, r806, r110),
in agreement with lane 4: r1xx and r8xx belong to lane 4, the others to lane 10.

**Part H2d: tools and left-overs of the headers** (open). `check_headers.py` prints OK for a class whose virtual functions are all inline without comparing them, and no longer compiles most shape functions of `cCollisionUnit.h`: make it say so, then solve what shows (two `getSize`, `updateCenter`, three `updateBoundRadius`). `config/functions.csv` cuts `R043Init` at 0x1b4, it goes to 0x1e4: correct the rule, not the line.
`cCollisionScroll`, `cCollisionSolidManage`, `espBase`; `classflow.py`: an allocator must not get a class by its return value (then the proven size 0x860 of `cOl00` should come back). The four operators in main (0x30f550 to 0x30f5f0, now inside `dbObj`): prove the border, use the source of `operator_new`.

**Part R6: `r6xx`, r043, r04f, r801** (after F6e): `getEmNum` (76%, the same in three rooms), `checkBattle` of r801 (one register); `process/parked/`. Then the smallest file of `Event`.

**Later rooms**, by size, without vector code or strings: `r000` (13,768 bytes, 50 functions). With `lexicographical_compare` from `<string>` (stays `INCLUDE_ASM` until the headers of the C++ library are there): `r508`, `r509`, `r005`, `r101`. The vector operations are in `include/vec.h` now, so all other rooms are open too.

**Part F7d: (lane 3) near-copies without an agent.** `tools/propagate.py` as designed in `process/leads/propagate.md`; `tools/sisters.py` has the part that writes and compares. After a landing it writes, compiles, checks and lands every exact copy and exact near-copy of the new functions as one commit, in a working copy of its own; what has no known class or name is held, not invented.
First the index: 1,242 exact copies in other files (122,676 bytes) are missing from `similar.py` (column `dup_of`). Then the tool, by hand on the functions that have landed until now; the call from `land.sh` comes from lane 6. Prove it with real copies, not only with made-up ones. Say how many bytes it can bring once the headers are there, and which held names would free the most.

## Phase 1: pilots (after F1 to F5)

One file of each kind, small, complete with names and data: a player file, an enemy (`cEm..`), an object (`cOm..`/`cOl..`), an effect, a menu, the sound code (C or C++?), a camera or system file.
Each writes down what its kind has in common (`process/leads/<kind>.md`). Then compare `decomp-worker` with `decomp-wall` on two equal files and decide who does the mass work.

**Part P3b: (lane 1) `scroll_set`, `pad`, `classPAD_WORK`.** `process/leads/system.md`. `scroll_set` starts at 0x31d1b0 or before (now in `rnd`: agree on the border with lane 6, who has `rnd`); its allocator functions of the C++ library stay `INCLUDE_ASM`. Then `pad` (0x31a088) and `classPAD_WORK` (0x31af40, 5,052 bytes), complete with data and names.

**Part P1b: (lane 5) the finished objects.** Everything they waited for is there. `src/cOl00.cpp` to `cOl03`, `cOm56` from `process/parked/objects/` (28 functions, steps in the README there, four small edits in `process/leads/cGameObj.md`), with the four constructors (`cVec()` is live). `process/parked/cOmBase/` (8 functions) into `src/cOmBase.cpp`, then the rest of that file as far as it goes. Then `cOl04` on.
`cSnd.h` calls the block `SE_BLK_2`. `cVec boxSize = size;` becomes `cVec boxSize(size.x, size.y, size.z);`. What the objects have in common: `process/leads/objects.md`. Names for `field_0x..` of the chain where three or more functions show their use.

**Part P2c: (lane 8) sound code, `sde_afs` and `sde_aix`.** `process/leads/sound.md`, models `src/sde_acx.cpp` and `src/sde_str.cpp`. First 12 more `ADXT_` names that belong to the outer functions (list in `sound.md`; `config/symbols.csv`), landed at once. Then `sde_afs` (0x382d30, 7,968 bytes), then `sde_aix` (0x381940, 5,052); functions that need `std::string` stay `INCLUDE_ASM`.

**Part P2d: `sde_adxt`** (0x3808a0, 4,232), then `sde_adx` (0x37be98, 18,796) without the functions that need `std::string` (after P2c).

## Phase 2: mass work

94 files of main (267,844 bytes) have no function with vector code. Each part: complete files with data, names and leftovers, landed file by file; types of called functions from `process/notes/signatures.csv`; the class header comes with its file, or its ownership passes to the part. **Header first, landed at once**: finished rooms wait for several of them.

**Part S1b: (lane 7)** `cRoomSave` (0x2be968, 3,752 bytes; layout in `process/leads/cRoomSave.md`; needs more members of `Sys.h`, 0x584 to 0x5ec). `cEmWrap` (0x295978, 2,268) waits for `cEm00`, `cEma2`, `cEmManage` (F6e; `process/leads/cEmWrap.md`).
**Part S2: (lane 6)** `rnd` (0x31ceb8, 976), `fileLoad` (0x1ff800, 1,508), `cIDManager` (0x2acc70, 1,472), `cDvd` (0x200ab0, 4,052).
**Part S3:** (lane 11; `cDataManager.h` and `cE3.h` first) `cOtTag` (0x1f6ed8, 3,644), `cDataManager` (0x1fe6b8, 4,260), `cE3` (0x201ad0, 1,216).
**Part S4:** `texture` (0x1506f0, 7,320), `cFont` (0x2a4970, 1,396).
**Part S5:** (`cMovie.h` first) `cMovie` (0x2b48a0, 4,904), `cBgm` (0x2cc500, 4,296).
**Part S6:** (`cHeatSys.h` first) `JukeBox` (0x1f5a58, 5,064), `cHeatSys` (0x2a9498, 2,304), `cDoor` (0x1ffe00, 3,216).
**Part S7:** (lane 12; `classFADE.h` and `bg_mode.h` first) `cIDParam` (0x308f18, 4,856), `bg_mode` (0x30e5c0, 2,336), `classFADE` (0x307208, 1,728, compiled with `-O0`), `dbClass` (0x2d9bc0, 804).
**Part S8:** the sub screens `cSubScrBonus`, `cSubScrShopEntrance`, `cSubScrOption`, `cSubScrOptionT`, `cSubScrGodReel` (12,268 together, model `src/cSubScrBase.cpp`).
**Part S9:** the slot machine, `slot_reel` (0x1e7118, 3,268) and `slot_id` (0x1e7e18, 4,772).
**Part S10:** `cGame` (0x2a4f30, 9,176). **Part S11:** `ColiseumEmSelect` (0x1f3580, 9,364). **Part S12:** `cScrSpriteDraw` (0x2c53a8, 10,484).
**Part S13** (after F6f): `cCockGetPoint`, `cCockActButton`, `cCockTutorial`, `cCockItem`, `cCockBossBar`; **S14:** `cCockMiddleBoss`, `cCockLastBossBar`.
**After P1b, part S15:** `cOl06` to `cOl09`, `cOl16`, `cOl25`, `cOl26`, `cOl31`, `cOm0e`, `cOm26`, `cOm30`, `cOm34`, `cOm35`, `cOm55`.
**Large files:** `main` (0x30ac40, 14,664; one function of 4,652), `esp06` (0x2e8038, 6,944), `sde_testmenu`, `file_375860`, `sde_system` (sound; many functions wait for `std::string`).

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 8 to 12 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
