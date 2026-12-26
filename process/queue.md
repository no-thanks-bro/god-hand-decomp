# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part S9f:** `cArea` from 0x1f8ad8 on with the scaled `hitCheckQuad` (93%), the 4 parked of `mesh`, `MtxInterpolate`, the 10 parked of `messScript` (`process/leads/messScript.md`, `mtx.md`).

**Part A6:** `ftoi` and `fpuTruncate` are allowed (`include/fpu.h`). Now possible: `cRoomSave::initEm` (sample `process/leads/asm_conv/cRoomSave.cpp`), 0x2fa350 and 0x2fa3e0 (`effEvent`, no file yet), and the other places in `process/leads/asm_conv_review.md`.
Open: `fpuFraction` in r505 or r501 (12 places; one full match there decides it, then `RoundFloat`), `abs.s` (`asm_abs.md`: `cEmad::checkEnter`, `cSceAtManager::hitCheckUnit`): a fresh agent tries to refute it. `getSetDataPos` waits (`itof` refused).

**Part F9f: missed samples** (open, low). (b) The seven samples of `docs/compiler.md` that match with no form: the real cause of each, at most 8 forms per function. (c) `Light_curent_set2`, `Del_LightData` (0xFF in two registers) with the unchanged compiler.

**Part F4d: names, the rest** (open). `process/leads/names.md`, `process/notes/signatures.csv` (119 most called functions with proof). Skipped so far because their class is not proven, and wanted most: `Getplayer`, `GetEm`, `SearchOM`, `CreateObj`, `getMeshPtr`. Then `cNode` slot 1, `espWork` 2, `cOmBase` 19, `cOmThrow` 20, the 6 constructors, the types of the slots.

**Part R9:  the small rooms**, by size; the two parked functions of r500 (`QuoitsEventHuman`, `QuoitsEventEnemy`). Whole files, compiled without `-g`. Rooms with `lexicographical_compare` include `<stl_algobase.h>` (model `src/modules/r400.cpp`). `cE3::menu`, `movePlay` are parked (headers `cWorldTime`, `printf(int, ...)`).
**Later:** the large rooms.

**Part H2e: left-overs of the headers** (open, low). `classflow.py` with the sizes of `cOl00` (0x860) and `cDvd` (0x88), `operator*(cMatrix, cVec)` from `cCollisionUnit.h` to `vec.h`, the operators at 0x30f550, the 12 contradictions that `check_headers.py` names (`process/leads/classes.md`).

**Part T2: tools** (open; `rename_func.py` is done): `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `esp15::~esp15` is tried again each time; `sisters.py --write` should bring the `#include`s of the pattern; `classflow.py` gives wrong class sizes (an allocator must not get a class by its return value).

**Near-copies by script:** `tools/propagate.py` works (17 functions so far). Decided: it is **not** started after each landing (much load, small gain, no check sees a wrong parameter name). The main session runs it once at each checkpoint and reads its commits; `process/leads/propagate.md`.

## Phase 1: pilots (after F1 to F5)

One file of each kind, small, complete with names and data: a player file, an enemy (`cEm..`), an object (`cOm..`/`cOl..`), an effect, a menu, the sound code (C or C++?), a camera or system file.
Each writes down what its kind has in common (`process/leads/<kind>.md`). Then compare `decomp-worker` with `decomp-wall` on two equal files and decide who does the mass work.


**Part P2j: sound drafts** (open, low: three agents were at them): 17 of `sde_ssq` (13% to 97%, nearest `SdeSsqCmdNoteOff`, `SdeSsqReqMain`, `SdeStrFadeTrk`), 6 of `sde_testmenu`, 4 of `sde_system`, `SdeChannelGetPrio`. Compiled with `-g0 -fstatic-dtors`. Functions that need `std::string` stay `INCLUDE_ASM`.

## Phase 2: mass work

**First of all: near-copies of finished functions** (`tools/similar.py --clusters`; 622 groups hold 2,465 functions, 329 KB follow from a finished member). One agent takes several groups, 20 to 30 KB: 0x18f858 (5 of 17 open, 916 bytes each), 0x1a34c0 (6 of 15),
0x1aedb0 (18 of 23), 0x1afe10 (4 of 13), 0x1aa188 (3 of 7), 0x1b39d0 (6 of 32), 0x172850 (1 of 5). Then groups without a finished member, the largest gain first: 0x118b68 (7), 0x3139e0 (56), `Event:0xa960` (13), 0x111750 (8), 0x1e2008 (9), 0x1a8b38 (4).
**Headers next:** `cEm63`, `cEm66`, `cEm6b`, `cEm6c`, `cOm60`, `cOmWeapon` (whole class): one part, before the rest of `cEm00`.
The parts below were cut to 8 to 12 KB: hand out two or three neighbours together.

94 files of main (267,844 bytes) have no function with vector code. Each part: complete files with data, names and leftovers, landed file by file; types of called functions from `process/notes/signatures.csv`; the class header comes with its file, or its ownership passes to the part. **Header first, landed at once**: finished rooms wait for several of them.

**Part S1c:** `cRoomSave`: `initEm` (84.7%), `loadWait` (95.5%), parked, not tried with `-g`. `cEmWrap` (0x295978, 2,268; `process/leads/cEmWrap.md`; its headers are there but `cEma2`).
**Parked drafts, not tried again since `-g`, `bool` and the vector operators:** `Tim2LoadClut` (94%), `Tim2LoadTexture`, `TexPackLoad` (S7c), `cDataManager::load` (S3b), `cMovie::Move` (S5c), `loadWait` (S1c), `getNo` (S3c), `checkDamage` (O7): measure first when the part is worked on.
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
`R0_wait` of `cOl0c`, 1c, 30, `cOm57` waits for `Quaternion`. **Part O6e** (open)**:** `cOl21`, then `cOmItem` (O8). 0x133bc8 waits for the inline product of two matrices.
**Part O7:** `cOmBase`, the 7 parked functions (`process/parked/cOmBase/`), `cOmTrump`, `cOmThrow`. **Part O8:** `cOmItem`. **Later:** `cOmWeapon` (31 KB), `cOm59`, 5a, 5d, 1f, `cOl40`, 0e, `cOmb3`, b5, be, `cOmSetParam`.

## Phase 3: the large rest (sizes in bytes)

Shared base files first: their inline functions, types and names serve all others.
**B1e:** `cModel` (26 functions are done, some open), the three parked functions of `cGameObj` (`searchNearPoint` brings `sort()` of the C++ library with it). **B2d: (open)** `cSceAtManager` (6 open, the table at 0x3c2650), then the 6 parked of `cScenario`. **B3b: (open)** the rest of `cSnd` (17 open, `InitAdx` 98.9%, `InitRoom` 96.4%; `process/leads/cSnd.md`) and the two FAKE places of `cBgm::UpdateLevel`; with it the two FAKE places of `cBgm::UpdateLevel` (its inline function `isLevelSet` belongs into `cSnd.h`). **B4d: (open)** the open functions of `cEmManage` (10; `process/leads/cEmManage.md`). **B5b: (open)** `cSaveManager` (4,460), `cMc` (5,660), `initEm` and `loadWait` of `cRoomSave`; 5 of `cCoreSave` are parked.
**B6e: (lane 3 holds it, not landed: `STATE.md`)** `cCollisionSolidManage`, `cCollisionSolid`; then `cDamageGive::checkHit` (parked, 93.5%), **B7:** `cCollisionScroll` (26,612). **B8:** `setScrollFlagScrollLayer` (18,264), `objScroll` (6,032). **B9:** `cCockBase` rest, `cockpit` (3,776), `cMotCamera` (2,688), `cCamera`, `cPlCamera` (8,124). **B10:** `cPadVib` (12,420), `cMessage` (14,264).
**Mathematics (after S9c):** `Quaternion` (11,788), `Quaternion_2` (17,964), `cSpline` (7,600), `IK` (15,916).
**Enemies.** (`process/leads/enemies.md`) `cEm00`: file and class are there; open of S35 (9, notes there), S38 (6), S39 (13), then S19, S36 and on: **one agent takes one third of the file and keeps it**; `cEmad` (2 open), the parked ones of `cEmBase` and the `Move` of `cEm12`, 53, 7a (97%); then `cEm3f`, `cEm30`, `cEm66`, `cEma5`, `cEm32`; then `cEm00` (476,304 bytes, 390 functions, a fifth of the game: in slices of 20 to 30 functions, up to four lanes; lane 6 owns `cEm00.h`).
**Player:** `pl01`, `pl03` first, then `pl00` (150,796, in slices). **Effects** (`espStrip::Trans` 66%, then `TransSmooth`, its copy; `esp31` 2, `esp19`, `esp35::setup`; `process/leads/effects.md`; whole: `esp16`, 24, 26, 33)**:** the parked rest of `esp30`, 38, 35, then `esp29`, 21, 05, 25, then the others by size; `espSys` (7,672), `espStrip`, `classCFILTER_TAG` (46,380).
**Minigames, one lane each:** `BlackJackId`, `BlackJack`; `PokerId`, `Poker`; `slot_id`, `slot_reel`, `Slot1`, `Slot2`; `dogRaceDraw`, `DogRace`; `ColiseumEmSelect`. **Other:** `CustomIDWork`, `cIDBase`, `cSeData`, `cSescr`, `emCloth`, `HideModelMgr`, `file_1038e0`, `dbObj`, `McPort`, `Event`.

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 20 to 30 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
