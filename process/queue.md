# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.

## Phase 0: foundation (`decomp-wall`; F1 to F5 start at once, one lane each)

**Part A2: (lane 2) try to refute the assembly for the square root.** `process/leads/asm_sqrt.md`, `CLAUDE.md` 4. Result: `process/leads/asm_sqrt_review.md`; nothing of it lands in `include/`. Then the rest of `src/file_2b2438.cpp` (39 of 81 functions are done).

**Part F9f: missed samples** (open, low). (b) The seven samples of `docs/compiler.md` that match with no form: the real cause of each, at most 8 forms per function. (c) `Light_curent_set2`, `Del_LightData` (0xFF in two registers) with the unchanged compiler. (d) A natural source for the copy of a matrix (`cMatrix::operator=`, 5 places in 4 functions) or proof that there is none.

**Part F4d: names, the rest** (open). `process/leads/names.md`, `process/notes/signatures.csv` (119 most called functions with proof). Skipped so far because their class is not proven, and wanted most: `Getplayer`, `GetEm`, `SearchOM`, `CreateObj`, `getMeshPtr`. Then `cNode` slot 1, `espWork` 2, `cOmBase` 19, `cOmThrow` 20, the 6 constructors, the types of the slots.

**Part R7: (lane 4) land the parked rooms.** All headers are there but `KeyStop()` (`classPAD_WORK`, lane 1). `process/parked/r*/`, list in `process/leads/rooms.md`: r04e, r202, r400, r401, r704, r403, r801, r023: swap the last stand-ins for the includes, move the file, land in groups. Then `cE3` (`process/parked/cE3/`), then `r000` (13,768 bytes, 50 functions).

**Part H2d: (lane 9) tools and left-overs of the headers.** `check_headers.py` prints OK for a class whose virtual functions are all inline without comparing them, and no longer compiles most shape functions of `cCollisionUnit.h`: make it say so, then solve what shows (two `getSize`, `updateCenter`, three `updateBoundRadius`). `config/functions.csv` cuts `R043Init` at 0x1b4, it goes to 0x1e4: correct the rule, not the line.
`cCollisionScroll`, `cCollisionSolidManage`, `espBase`; `classflow.py`: an allocator must not get a class by its return value (then the proven size 0x860 of `cOl00` should come back). The four operators in main (0x30f550 to 0x30f5f0, now inside `dbObj`): prove the border, use the source of `operator_new`.

**Part T1: tools, what costs the agents time** (open). (1) The linker crashes instead of naming a function or variable that nobody defines (seen by lanes 1 and 10): find such names before linking (symbols of all objects against the table), print each with the file that uses it and the line of `config/symbols/` to add; test in the selftest. (2) `try.py` should say it too. (3) Read the last 15 reports in `process/leads/*.md` for other complaints about tools and mend the two most frequent.

**Part R6: `r6xx`, r043, r04f, r801** (after F6e): `getEmNum` (76%, the same in three rooms), `checkBattle` of r801 (one register); `process/parked/`. Then the smallest file of `Event`.

**Later rooms**, by size. With `lexicographical_compare` from `<string>` (stays `INCLUDE_ASM` until the headers of the C++ library are there): `r508`, `r509`, `r005`, `r101`. The vector operations are in `include/vec.h` now, so all other rooms are open too.

**Part F7d: (lane 3) near-copies without an agent.** `tools/propagate.py` as designed in `process/leads/propagate.md`; `tools/sisters.py` has the part that writes and compares. After a landing it writes, compiles, checks and lands every exact copy and exact near-copy of the new functions as one commit, in a working copy of its own; what has no known class or name is held, not invented.
First the index: 1,242 exact copies in other files (122,676 bytes) are missing from `similar.py` (column `dup_of`). Then the tool, by hand on the functions that have landed until now; the call from `land.sh` comes from lane 6. Prove it with real copies, not only with made-up ones. Say how many bytes it can bring once the headers are there, and which held names would free the most.

## Phase 1: pilots (after F1 to F5)

One file of each kind, small, complete with names and data: a player file, an enemy (`cEm..`), an object (`cOm..`/`cOl..`), an effect, a menu, the sound code (C or C++?), a camera or system file.
Each writes down what its kind has in common (`process/leads/<kind>.md`). Then compare `decomp-worker` with `decomp-wall` on two equal files and decide who does the mass work.


**Part P2e: (lane 8) `sde_adx`** (0x37be98, 18,796 bytes): the 14 parked drafts, then the other 43 with the class from 0x37da28; 0x37c720 (two `div.s` without `nop`) decides whether the sound code had `-g`. Functions that need `std::string` stay `INCLUDE_ASM`.

## Phase 2: mass work

94 files of main (267,844 bytes) have no function with vector code. Each part: complete files with data, names and leftovers, landed file by file; types of called functions from `process/notes/signatures.csv`; the class header comes with its file, or its ownership passes to the part. **Header first, landed at once**: finished rooms wait for several of them.

**Part S1c:** `cRoomSave`: `initEm` (84.7%), `loadWait` (95.5%), parked, not tried with `-g`. `cEmWrap` (0x295978, 2,268; `process/leads/cEmWrap.md`; its headers are there but `cEma2`).
**Part S3b:** `cOtTag` (0x1f6ed8, 3,644; `process/leads/cOtTag.md`), then `cE3` (`process/parked/cE3/`, all 9 match with stand-ins), `cDataManager::load`, `move` (parked, 96% and 89%).
**Part P3c: (lane 1)** `cOtManager` and `pad` (19 functions match, unlanded in the lane; `classPAD_WORK` is part of `pad`), then pad `move`, `scroll_set`.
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
**Part O2: (lane 11)** the family of 13 functions, about 3,464 bytes: `cOm01`, 0a, 0b, 0c, 32, `cOl10`, `cOl1f` (same size), then `cOl11`, 19, 1a, 2e, `cOm08`, 09, 25, 3f (15 files, 52 KB). `cOm10`, `cOl2c`, `cOm04` are related.
**Part O3: (lane 12)** the small `cOl` files: `cOl04` to 09, 0a, 0d, 14 to 18, 1d, 20, 23 to 26, 28, 2d, 2f, 31, 32, `cOm21`, 54, 55, 5f, 81 (27 files, 16 KB).
**Part O4: (lane 7)** the family of 12 functions, about 5,700 bytes: `cOl12`, 13, `cOm07`, 22, 23, then `cOm11`, 46, 47 (8 files, 46 KB). **Part O5:** `cOl29`, 22, 0c, 30, 1c, 21, `cOm57`, 50. **Part O6:** `cOmDoor2`, `cOmDoor`, `cOmGlass`, `cOmb2`, b6, bb, bd, bf, eb, `cOm71`, 58, 49, 2f, 15.
**Part O7:** `cOmBase`, the 7 parked functions (`process/parked/cOmBase/`), `cOmTrump`, `cOmThrow`. **Part O8:** `cOmItem`. **Later:** `cOmWeapon` (31 KB), `cOm59`, 5a, 5d, 1f, `cOl40`, 0e, `cOmb3`, b5, be, `cOmSetParam`.

Written by the main session from `tools/similar.py --clusters` and `tools/units.py --list`, in parts of 8 to 12 KB, owners of shared types first. `0x30fe68` (10,400 bytes, one `switch` that makes objects) and the 38 other functions of more
than 1,000 instructions are parts of their own, begun early.
