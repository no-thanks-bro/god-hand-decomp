# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part S9d: (lane 2)** `mtx_scale` from 0x148358 on (another file: a model and its pool: split it), `cArea` from 0x1f8ad8 on with the scaled `hitCheckQuad`, the parked ones of `motion_math`, then the rest of `src/file_2b2438.cpp` (39 of 81 functions are done); `process/leads/mtx.md`.

**Numbers without their fraction** (`process/leads/asm_trunc.md`): **no helper**, no function matches with it (decided 25 December 2026). The four functions wait: `RoundFloat`, 0x149220, 0x159ad0, 0x3035d0. To look at again when one of them matches in everything else.

**Part A5: (lane 12) the rare vector operations**: try to refute each: a scalar added (`vaddx.xyz`, 6 places) or subtracted (0x1bbc08), `vmul.xyz`, the copy of a matrix, the product of two matrices; `process/leads/asm_vec.md`. The main session decides after it.

**Part F9f: missed samples** (open, low). (b) The seven samples of `docs/compiler.md` that match with no form: the real cause of each, at most 8 forms per function. (c) `Light_curent_set2`, `Del_LightData` (0xFF in two registers) with the unchanged compiler.

**Part F4d: names, the rest** (open). `process/leads/names.md`, `process/notes/signatures.csv` (119 most called functions with proof). Skipped so far because their class is not proven, and wanted most: `Getplayer`, `GetEm`, `SearchOM`, `CreateObj`, `getMeshPtr`. Then `cNode` slot 1, `espWork` 2, `cOmBase` 19, `cOmThrow` 20, the 6 constructors, the types of the slots.

**Part R8d: (lane 4) the small rooms**, one after the other: r043, r04f, r6xx (`getEmNum` matches now, drafts in `process/parked/`), r408 (needs `cEma2.h`, `cCockGetPoint`), r007 (needs `Poker.h`, `BlackJack.h`), then by size; the two parked functions of r500 (`QuoitsEventHuman`, `QuoitsEventEnemy`). Whole files, compiled without `-g`. Rooms with `lexicographical_compare` include `<stl_algobase.h>` (model `src/modules/r400.cpp`). `cE3::menu`, `movePlay` are parked (headers `cWorldTime`, `printf(int, ...)`).
**Part R9 and on:** the other rooms by size.

**Part H2e: left-overs of the headers** (open, low). `classflow.py` with the sizes of `cOl00` (0x860) and `cDvd` (0x88), `operator*(cMatrix, cVec)` from `cCollisionUnit.h` to `vec.h`, the operators at 0x30f550, the 12 contradictions that `check_headers.py` names (`process/leads/classes.md`).

**Part T2: tools** (open, next free lane, first `rename_func.py`: it takes a constructor of a nested class for the class and renamed `struct Entry`; a test for both faults): `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `esp15::~esp15` is tried again each time; `rename_func.py` needs a lock (two at once damaged a file); `sisters.py --write` should bring the `#include`s of the pattern; `classflow.py` gives wrong class sizes (an allocator must not get a class by its return value).

**Near-copies by script:** `tools/propagate.py` works (17 functions so far). Decided: it is **not** started after each landing (much load, small gain, no check sees a wrong parameter name). The main session runs it once at each checkpoint and reads its commits; `process/leads/propagate.md`.

## Phase 1: pilots (after F1 to F5)

One file of each kind, small, complete with names and data: a player file, an enemy (`cEm..`), an object (`cOm..`/`cOl..`), an effect, a menu, the sound code (C or C++?), a camera or system file.
Each writes down what its kind has in common (`process/leads/<kind>.md`). Then compare `decomp-worker` with `decomp-wall` on two equal files and decide who does the mass work.


**Part P2i: (lane 8)** the 17 drafts of `sde_ssq` (`process/parked/sde_ssq/`, one to three forms each so far), `sde_testmenu` (0x378540, 14,340 bytes), the parked ones of `sde_system` (4) and `SdeChannelGetPrio`. The sound code is compiled without `-g`. Functions that need `std::string` stay `INCLUDE_ASM`.

## Phase 2: mass work

94 files of main (267,844 bytes) have no function with vector code. Each part: complete files with data, names and leftovers, landed file by file; types of called functions from `process/notes/signatures.csv`; the class header comes with its file, or its ownership passes to the part. **Header first, landed at once**: finished rooms wait for several of them.

**Part S1c:** `cRoomSave`: `initEm` (84.7%), `loadWait` (95.5%), parked, not tried with `-g`. `cEmWrap` (0x295978, 2,268; `process/leads/cEmWrap.md`; its headers are there but `cEma2`).
**Part P5: (lane 10) measure all parked drafts again** with one-byte `bool` and the real `a - b`, finish what is near.
**Part S3b:** `cOtTag` (0x1f6ed8, 3,644; `process/leads/cOtTag.md`), then `cE3` (`process/parked/cE3/`, all 9 match with stand-ins), `cDataManager::load`, `move` (parked, 96% and 89%).
**Part S3c:** `scroll_set`, `PathFinding`, `cOtManager::getNo` (one register); `process/leads/system.md`.
**Part S4:** `cDir::init` (`process/parked/fileLoad/`, 80%), `texture` (0x1506f0, 7,320), `cFont` (0x2a4970, 1,396).
**Part S5c:** the movie player (0x2d36e8 on, now in `cSpline`, probably a file of its own; `process/leads/cMovie.md`), `cBgm::UpdateLevel` (parked, 90%), `cMovie::Move` (parked, 95%).
**Part S6:** `JukeBox` (0x1f5a58, 5,064), `cHeatSys` (0x2a9498, 2,304), `cDoor` (0x1ffe00, 3,216).
**Part S7c:** `tim2` (4 parked functions, `process/leads/tim2.md`), `dbClass` (0x2d9bc0, 804), 0x30e660 of `bg_mode` (1,688; `process/leads/bg_mode.md`), `classFADE::move` (`process/leads/classFADE.md`).
**Part S8:** the sub screens `cSubScrBonus`, `cSubScrShopEntrance`, `cSubScrOption`, `cSubScrOptionT`, `cSubScrGodReel` (12,268 together, model `src/cSubScrBase.cpp`).
**Part S9:** the slot machine, `slot_reel` (0x1e7118, 3,268) and `slot_id` (0x1e7e18, 4,772).
**Part S10:** `cGame` (0x2a4f30, 9,176). **Part S11:** `ColiseumEmSelect` (0x1f3580, 9,364). **Part S12:** `cScrSpriteDraw` (0x2c53a8, 10,484).
**Part S13:** `cCockGetPoint`, `cCockActButton`, `cCockTutorial`, `cCockItem`, `cCockBossBar`; **S14:** `cCockMiddleBoss`, `cCockLastBossBar`.
**Large files:** `main` (0x30ac40, 14,664; one function of 4,652), `esp06` (0x2e8038, 6,944).

**Object families** (`process/leads/objects.md`; models `src/cOl00.cpp` to `cOl03.cpp`, `src/cOm56.cpp`). Files of one family are near-copies: finish one completely with good names, then the others with `tools/sisters.py`, `tools/newunit.py`, a file each, landed in groups.
**Part O4d** (lane 7)**:** `Initialize` of `cOl12` and `cOl13` (with `getPartsNum()`), `cOm11`, 46, 47; `process/leads/cOl12.md`. `cOl18::Initialize` (parked). **Part O5** (lane 7)**:** `cOl29`, 22, 0c, 30, 1c, 21, `cOm57`, 50. **Part O6c** (open)**:** the 6 parked functions of `cOmDoor`, then `cOmb2`, b6, bb, bd, bf, eb, `cOm71`, 58, 49, 2f, 15.
**Part O7:** `cOmBase`, the 7 parked functions (`process/parked/cOmBase/`), `cOmTrump`, `cOmThrow`. **Part O8:** `cOmItem`. **Later:** `cOmWeapon` (31 KB), `cOm59`, 5a, 5d, 1f, `cOl40`, 0e, `cOmb3`, b5, be, `cOmSetParam`.

## Phase 3: the large rest (sizes in bytes)

Shared base files first: their inline functions, types and names serve all others.
**B1c: (lane 5)** the rest of `cModel` and `cObj` with `SearchOM`, then the three parked functions of `cGameObj` (`searchNearPoint` brings `sort()` of the C++ library with it). **B2b: (lane 11)** `cScenario` (7,088), then the 9 open functions of `cEvent`. **B3:** `cSnd` (10,152), `cSceAtManager` (10,888). **B4: (lane 1)** `cEmManage` (18,928), `cEmSetParam` (3,424), `cEmWrap`. **B5:** `cCoreSave` (11,808), `cSaveManager` (4,460), `cMc` (5,660).
**B6b: (lane 3)** `cManager::release` (92%, holds back all of `cCollisionUnit`), `cCollisionUnit`, the rest of `cCollisionSolidManage`, `cCollisionSolid`. **B7:** `cCollisionScroll` (26,612). **B8:** `setScrollFlagScrollLayer` (18,264), `objScroll` (6,032). **B9:** `cDamageUnit`, `cCockBase` rest, `cockpit` (3,776), `cMotCamera` (2,688), `cCamera`, `cPlCamera` (8,124). **B10:** `cPadVib` (12,420), `cMessage` (14,264).
**Mathematics (after S9c):** `Quaternion` (11,788), `Quaternion_2` (17,964), `cSpline` (7,600), `IK` (15,916).
**Enemies.** (`process/leads/enemies.md`) First (lane 6): `cEmad` as the first real enemy, which proves `cEmBase.h`; the skeleton of an enemy, the first slices of `cEm00`; the parked ones of `cEmBase` and the `Move` of `cEm12`, 53, 7a (97%); then `cEm3f`, `cEm30`, `cEm66`, `cEma5`, `cEm32`; then `cEm00` (476,304 bytes, 390 functions, a fifth of the game: in slices of 20 functions, two lanes at most, one of them the owner of `cEm00.h`).
**Player:** `pl01`, `pl03` first, then `pl00` (150,796, in slices). **Effects** (lane 9; `process/leads/effects.md`; whole: `esp16`, 24, 26, 33)**:** the parked rest of `esp30`, 38, 35, then `esp29`, 21, 05, 25, then the others by size; `espSys` (7,672), `espStrip`, `classCFILTER_TAG` (46,380).
**Minigames, one lane each:** `BlackJackId`, `BlackJack`; `PokerId`, `Poker`; `slot_id`, `slot_reel`, `Slot1`, `Slot2`; `dogRaceDraw`, `DogRace`; `ColiseumEmSelect`. **Other:** `CustomIDWork`, `cIDBase`, `cSeData`, `cSescr`, `emCloth`, `HideModelMgr`, `file_1038e0`, `dbObj`, `McPort`, `Event`.

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 8 to 12 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
