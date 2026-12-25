# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part A3: (lane 1) the real form of `a - b`.** 489 places in 235 functions. The game takes the addresses of the result and both operands first, then sets the result to {0, 0, 0, 1}, then subtracts; `operator-` of `include/vec.h` sets it earlier. `process/leads/asm_vec.md`, `asm_vec_review.md` (what the helpers do not explain), `process/parked/pad/setPad.cpp`. Find one form for `cVec()`, `operator-`, `operator+`, `-=` and the copies that explains all kinds of places. Proposal with samples; the main session changes `include/vu0.h`.

**Part A2: (lane 2) try to refute the assembly for the square root.** `process/leads/asm_sqrt.md`, `CLAUDE.md` 4. Result: `process/leads/asm_sqrt_review.md`; nothing of it lands in `include/`. Then the rest of `src/file_2b2438.cpp` (39 of 81 functions are done).

**Part F9f: missed samples** (open, low). (b) The seven samples of `docs/compiler.md` that match with no form: the real cause of each, at most 8 forms per function. (c) `Light_curent_set2`, `Del_LightData` (0xFF in two registers) with the unchanged compiler. (d) A natural source for the copy of a matrix (`cMatrix::operator=`, 5 places in 4 functions) or proof that there is none.

**Part F4d: names, the rest** (open). `process/leads/names.md`, `process/notes/signatures.csv` (119 most called functions with proof). Skipped so far because their class is not proven, and wanted most: `Getplayer`, `GetEm`, `SearchOM`, `CreateObj`, `getMeshPtr`. Then `cNode` slot 1, `espWork` 2, `cOmBase` 19, `cOmThrow` 20, the 6 constructors, the types of the slots.

**Part R8: (lane 4) the small rooms**, one after the other: r804, r805, r803, r407, r406, r402, r303, r203, r500, r800, r506, r007, r302, r503, r408. Whole files, compiled without `-g`. Rooms with `lexicographical_compare` (41, `process/parked/r400/stl_algobase.h`) keep `INCLUDE_DATA` until lane 9 has T1. `cE3::menu`, `movePlay` are parked (headers `cWorldTime`, `printf(int, ...)`).
**Part R9 and on:** the other rooms by size; r043, r04f, r6xx wait for `getEmNum` (no form found, far over the limit: leave it).

**Part H2e: left-overs of the headers** (open, low). `classflow.py` with the sizes of `cOl00` (0x860) and `cDvd` (0x88), `operator*(cMatrix, cVec)` from `cCollisionUnit.h` to `vec.h`, the operators at 0x30f550, the 12 contradictions that `check_headers.py` names (`process/leads/classes.md`).

**Part T1: (lane 9) tools, what costs the agents time.** (0) The two `lexicographical_compare` templates of the C++ library in 41 rooms: `tools/deadstrip.py`, `tools/progress.py` and `config/functions.csv` have to accept them in front of `.data` (r400 first, header drafted in `process/parked/r400/`). (1) The linker crashes instead of naming a function or variable that nobody defines (seen by lanes 1 and 10): find such names before linking (symbols of all objects against the table), print each with the file that uses it and the line of `config/symbols/` to add; test in the selftest. (2) `try.py` should say it too. (3) Read the last 15 reports in `process/leads/*.md` for other complaints about tools and mend the two most frequent.

**Part F7d: (lane 3) near-copies without an agent.** `tools/propagate.py` as designed in `process/leads/propagate.md`; `tools/sisters.py` has the part that writes and compares. After a landing it writes, compiles, checks and lands every exact copy and exact near-copy of the new functions as one commit, in a working copy of its own; what has no known class or name is held, not invented.
First the index: 1,242 exact copies in other files (122,676 bytes) are missing from `similar.py` (column `dup_of`). Then the tool, by hand on the functions that have landed until now; the call from `land.sh` comes from lane 6. Prove it with real copies, not only with made-up ones. Say how many bytes it can bring once the headers are there, and which held names would free the most.

## Phase 1: pilots (after F1 to F5)

One file of each kind, small, complete with names and data: a player file, an enemy (`cEm..`), an object (`cOm..`/`cOl..`), an effect, a menu, the sound code (C or C++?), a camera or system file.
Each writes down what its kind has in common (`process/leads/<kind>.md`). Then compare `decomp-worker` with `decomp-wall` on two equal files and decide who does the mass work.


**Part P2f: (lane 8)** the class of `sde_adx` from 0x37da28 (30 functions), then `sde_testmenu` (0x378540), `sde_system` (0x372c80), `file_375860`. The sound code is compiled without `-g`. Functions that need `std::string` stay `INCLUDE_ASM`.

## Phase 2: mass work

94 files of main (267,844 bytes) have no function with vector code. Each part: complete files with data, names and leftovers, landed file by file; types of called functions from `process/notes/signatures.csv`; the class header comes with its file, or its ownership passes to the part. **Header first, landed at once**: finished rooms wait for several of them.

**Part S1c:** `cRoomSave`: `initEm` (84.7%), `loadWait` (95.5%), parked, not tried with `-g`. `cEmWrap` (0x295978, 2,268; `process/leads/cEmWrap.md`; its headers are there but `cEma2`).
**Part S3b:** `cOtTag` (0x1f6ed8, 3,644; `process/leads/cOtTag.md`), then `cE3` (`process/parked/cE3/`, all 9 match with stand-ins), `cDataManager::load`, `move` (parked, 96% and 89%).
**Part S3c:** `scroll_set`, `PathFinding`, `cOtManager::getNo` (one register); `process/leads/system.md`.
**Part S4:** `cDir::init` (`process/parked/fileLoad/`, 80%), `texture` (0x1506f0, 7,320), `cFont` (0x2a4970, 1,396).
**Part S5b: (lane 10)** `cBgm` (0x2cc500, 4,296 bytes), then the movie player (0x2d36e8 on, now in `cSpline`, probably a file of its own; `cMoviePlayer.h`, `process/leads/cMovie.md`), `cMovie::Move` (parked, 95%).
**Part S6:** `JukeBox` (0x1f5a58, 5,064), `cHeatSys` (0x2a9498, 2,304), `cDoor` (0x1ffe00, 3,216).
**Part S7b: (lane 6)** `cIDParam` (0x308f18, 4,856), `dbClass` (0x2d9bc0, 804), 0x30e660 of `bg_mode` (1,688, reads a picture back; `process/leads/bg_mode.md`), `classFADE::move` (`process/leads/classFADE.md`).
**Part S8:** the sub screens `cSubScrBonus`, `cSubScrShopEntrance`, `cSubScrOption`, `cSubScrOptionT`, `cSubScrGodReel` (12,268 together, model `src/cSubScrBase.cpp`).
**Part S9:** the slot machine, `slot_reel` (0x1e7118, 3,268) and `slot_id` (0x1e7e18, 4,772).
**Part S10:** `cGame` (0x2a4f30, 9,176). **Part S11:** `ColiseumEmSelect` (0x1f3580, 9,364). **Part S12:** `cScrSpriteDraw` (0x2c53a8, 10,484).
**Part S13:** `cCockGetPoint`, `cCockActButton`, `cCockTutorial`, `cCockItem`, `cCockBossBar`; **S14:** `cCockMiddleBoss`, `cCockLastBossBar`.
**Large files:** `main` (0x30ac40, 14,664; one function of 4,652), `esp06` (0x2e8038, 6,944), `sde_testmenu`, `file_375860`, `sde_system` (sound; many functions wait for `std::string`).

**Object families** (`process/leads/objects.md`; models `src/cOl00.cpp` to `cOl03.cpp`, `src/cOm56.cpp`). Files of one family are near-copies: finish one completely with good names, then the others with `tools/sisters.py`, `tools/newunit.py`, a file each, landed in groups.
**Part O1: (lane 5)** the small `cOm` files, 5 functions and 500 to 800 bytes each: `cOm00`, 02, 03, 05, 06, 0d, 0e, 0f, 12 to 14, 17 to 1e, 20, 24, 26 to 2c, 2e, 30, 31, 33 to 3e, 40 to 45, 48 (about 50 files, 31 KB).
**Part O2b: (lane 11; model `src/cOm01.cpp`, three functions wait for the range check of lane 7)** the family of 13 functions, about 3,464 bytes: `cOm01`, 0a, 0b, 0c, 32, `cOl10`, `cOl1f` (same size), then `cOl11`, 19, 1a, 2e, `cOm08`, 09, 25, 3f (15 files, 52 KB). `cOm10`, `cOl2c`, `cOm04` are related.
**Part O3b: (lane 12)** `cOl16`, `cOl25`, `cOl26`, `cOm21`, `cOm55`, the parked `cOl18::Initialize` (two stores swapped); then part O6.
**Part O4b: (lane 7; `process/leads/cOl12.md`, first `startPiece` and `isInRange`)** the family of 12 functions, about 5,700 bytes: `cOl12`, 13, `cOm07`, 22, 23, then `cOm11`, 46, 47 (8 files, 46 KB). **Part O5:** `cOl29`, 22, 0c, 30, 1c, 21, `cOm57`, 50. **Part O6: (lane 12)** `cOmDoor2`, `cOmDoor`, `cOmGlass`, `cOmb2`, b6, bb, bd, bf, eb, `cOm71`, 58, 49, 2f, 15.
**Part O7:** `cOmBase`, the 7 parked functions (`process/parked/cOmBase/`), `cOmTrump`, `cOmThrow`. **Part O8:** `cOmItem`. **Later:** `cOmWeapon` (31 KB), `cOm59`, 5a, 5d, 1f, `cOl40`, 0e, `cOmb3`, b5, be, `cOmSetParam`.

## Phase 3: the large rest (sizes in bytes)

Shared base files first: their inline functions, types and names serve all others.
**B1:** `cGameObj` (8,084), `cParts` (2,012), `cNode` (2,208), `cModel`, `cObj`. **B2:** `cEvent` (6,304), `cScenario` (7,088). **B3:** `cSnd` (10,152), `cSceAtManager` (10,888). **B4:** `cEmManage` (18,928), `cEmSetParam` (3,424), `cEmWrap`. **B5:** `cCoreSave` (11,808), `cSaveManager` (4,460), `cMc` (5,660).
**B6:** `cCollisionUnit` (8,240), `cCollisionSolidManage` (3,532), `cCollisionSolid`. **B7:** `cCollisionScroll` (26,612). **B8:** `setScrollFlagScrollLayer` (18,264), `objScroll` (6,032). **B9:** `cDamageUnit`, `cCockBase` rest, `cockpit` (3,776), `cMotCamera` (2,688), `cCamera`, `cPlCamera` (8,124). **B10:** `cPadVib` (12,420), `cMessage` (14,264).
**Mathematics (after A2):** `mtx` (2,812), `mtx_scale` (4,992), `motion_math` (4,068), `cArea` (6,584), `Quaternion` (11,788), `Quaternion_2` (17,964), `cSpline` (7,600), `IK` (15,916).
**Enemies.** Pilot: `cEm53`, `cEm57`, `cEm7a`, `cEm7f`, `cEm12`, `cEmad` (2,500 to 2,900 each, related), then `cEm3f`, `cEm30`, `cEm66`, `cEma5`, `cEm32`; then `cEm00` (476,304 bytes, 390 functions, a fifth of the game: in slices of 20 functions, two lanes at most, one of them the owner of `cEm00.h`).
**Player:** `pl01`, `pl03` first, then `pl00` (150,796, in slices). **Effects:** `esp33`, 26, 30, 38, 35, 24, 16 (small, pilot), then the other 24 by size; `espSys` (7,672), `espStrip`, `classCFILTER_TAG` (46,380).
**Minigames, one lane each:** `BlackJackId`, `BlackJack`; `PokerId`, `Poker`; `slot_id`, `slot_reel`, `Slot1`, `Slot2`; `dogRaceDraw`, `DogRace`; `ColiseumEmSelect`. **Other:** `CustomIDWork`, `cIDBase`, `cSeData`, `cSescr`, `emCloth`, `HideModelMgr`, `file_1038e0`, `dbObj`, `McPort`, `Event`.

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 8 to 12 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
