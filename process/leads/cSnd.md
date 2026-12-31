# `cSnd` (0x2c9c88), `cSe`, `cSeData`

- The file begins its `.data` at 0x3c2fb8 (15 rows of enemy numbers that end with 0x2FF, then at 0x3c30c0 the pointers to them); its `.bss` at 0x5fee00
  with `Snd` itself (0x1F0), then `cSeData` [52] 0x5feff0, `cBgmData` [2] 0x5ffcf0, `cSe` [64] 0x5ffd80, `cBgm` [16] 0x601180, the work of ADXF 0x601f80 (0x668, aligned to 128: `cBgm` ends at 0x601f40).
- `.rodata`: `SEH` and `BMH` stand in front of `SndEfxTbl`, so they come from inline functions of the class, whose bodies stand in this file, not in `cSnd.h` (other files have no such texts); `SndEfxTbl` (0x44ccc0) is 4 lines of 2 effects of 6 `short`, the two ends of their memory at 0x44ce40.
- `GetSeData` and `GetSe` stand behind the start function of the file (0x2cc3b8, written by the compiler): inline functions whose body comes after their use.
- `cSnd::m_SuspendFlag`: 0x100000 the demo of the death, 0x400000 until the room starts, 0x800000 while the room ends, 0x4000000 sounds are stopped.
- `isLevelSet` of `src/cBgm.cpp`: not begun, both FAKE marks are open. In this file only `InitRoom` writes `m_LevelBlk`, `m_LevelNo` (-1, -2); next: the users in `cSnd_2` (0x2d22f0, 0x2d2cf0).
- `src/cSnd.cpp` defines the rows of enemy numbers and `Snd` with its four arrays, and `SndEfxTbl`, `SndEfxEnd`: its `.rodata` is the game's.
- `cSe::IsPlay()` gives the 1 that a flag is compared with; a number changed by a test is one variable: `if (seId <= 0) seId = id;`.
- `cSescr` (`include/cSescr.h`), `cSpuHeap` (0x2cd638 on, `include/cSpuHeap.h`, names are guesses), `SubScr` (0x3bd930, first member a pointer, `include/cSubScr.h`): only what this file proves.
- `m_ListenerPos` is a `sceVu0FVECTOR`: 16 bytes are copied at once (`memcpy` gives lq, sq).

## `cSnd_2` (0x2d0500 on)

- `MoveBgmHit`, `InitRoom` match. Their registers hung on the number of instructions in front of the pass gcse (its table has the size `(n + 2) / 2`, made odd; `tools/gcse.py` prints it): calculate the size that gives the order of
  the game, then look for inline functions (`bool` getter: about 4 more each) or parameters (1 less for each that goes) that bring it. `BGM_HEAD`, `BGM_HIT` (the areas of the music) and `BGM_ROOM` (44 rooms, 0x3c3138) are written; `cSndTransferList` (`SndTransferList`, 0x603a40) stands in `cSndTransfer.h`.
- What solved it: `cBgm::Suspend(flag, time)` and `Resume(set, clear, time)` with the time last; `checkFlag(bgm, flag)`, not a method (the leftovers of `cBgm` have none), for two tests in a row that the compiler must not join; `int GetUser(no)`; `cSys::getStage()`; `!hit->isOut()` for `lbu; xori 1; andi 1; bnez`.
- `cSnd::GetBgmVolAdd` (0x2d2cf0) is the default of `m_DefVolAdd`; `InitRoom` calls it.
- For the end of the file: its "BMH" (0x44d100) stands in front of the table of `SetBgmTbl` (0x44d110), in ours behind it: a function further up or an inline one has the text first.
- `InitAdx` matches: `ADXPS2_LoadFcacheDvd` returns a value (`process/idioms/order.md`, "Around a call"). The size of the work of the list, 0x668, is 40 directories of 32 + 9 bytes (`dvCiLoadFcache` divides by the number of files + 9).
- `MoveRoomBgm` matches, all functions of `cSnd_2` are written: the first loop had to have 93 to 95 instructions in the first pass (`2` goes out in the second one only, `8`, 50 and 30 never); the four reasons to suspend a piece as
  `if .. else if ..` with the same call in each bring 95. "BMH" stands in front of the table of `SetBgmTbl` because an inline function at the top of the file has it (`compareHeadName`).
- `SE_AREA` is a `cSceHitArea` like `BGM_HIT`; `CheckSeArea` calls its `HitCheck`.
- `cSnd_2` has no wrong leftover (31 December 2026, `deadstrip.py -v` on the file). Seven places of the game hold the end of removed functions that the source does not have: behind `GetTblPtr` [27bd0040], `GetBgmRoomAttr` [27bd0030],
  `SetBgmTblNo` [27bd0010], `GetBgmAttr` [2c420001] and `ClearBgmDefAttr` [2c420001 ac82005c ac830058] (two tests, a setter of 0x5C and one of 0x58), `BgmEvIsReady` [27bd0010], `SetBgmLevel` [27bd0050 27bd0030 27bd0050].
- `process/tools/callee_types.py SRC FUNC FILE` declares each called function `int` or `void` in turn and compares: no hit for the marks of `cEm00::Move` (`isCollision`, 57 changes) and `cOmWeapon::R1_parent` (3 changes). Not yet run: `cSubScr::moveMovie`, `cR301CannonGame::CreateCannonBall`, `esp07::Trans`.
