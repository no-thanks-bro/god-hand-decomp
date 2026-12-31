# `cSnd` (0x2c9c88), `cSe`, `cSeData`

- The file begins its `.data` at 0x3c2fb8 (15 rows of enemy numbers that end with 0x2FF, then at 0x3c30c0 the pointers to them); its `.bss` at 0x5fee00
  with `Snd` itself (0x1F0), then `cSeData` [52] 0x5feff0, `cBgmData` [2] 0x5ffcf0, `cSe` [64] 0x5ffd80, `cBgm` [16] 0x601180, the work of ADXF 0x601f80 (0x668, aligned to 64).
- `.rodata`: `SEH` and `BMH` stand in front of `SndEfxTbl`, so they come from inline functions of the class, whose bodies stand in this file, not in `cSnd.h` (other files have no such texts); `SndEfxTbl` (0x44ccc0) is 4 lines of 2 effects of 6 `short`, the two ends of their memory at 0x44ce40.
- `GetSeData` and `GetSe` stand behind the start function of the file (0x2cc3b8, written by the compiler): inline functions whose body comes after their use.
- `cSnd::m_SuspendFlag`: 0x100000 the demo of the death, 0x400000 until the room starts, 0x800000 while the room ends, 0x4000000 sounds are stopped.
- `isLevelSet` of `src/cBgm.cpp`: not begun, both FAKE marks are open. In this file only `InitRoom` writes `m_LevelBlk`, `m_LevelNo` (-1, -2); next: the users in `cSnd_2` (0x2d22f0, 0x2d2cf0).
- `src/cSnd.cpp` defines the rows of enemy numbers and `Snd` with its four arrays, and `SndEfxTbl`, `SndEfxEnd`: its `.rodata` is the game's.
- `cSe::IsPlay()` gives the 1 that a flag is compared with; a number changed by a test is one variable: `if (seId <= 0) seId = id;`.
- `cSescr` (`include/cSescr.h`), `cSpuHeap` (0x2cd638 on, `include/cSpuHeap.h`, names are guesses), `SubScr` (0x3bd930, first member a pointer, `include/cSubScr.h`): only what this file proves.
- `m_ListenerPos` is a `sceVu0FVECTOR`: 16 bytes are copied at once (`memcpy` gives lq, sq). Open: `InitAdx` (`process/parked/cSnd/`).

## `cSnd_2` (0x2d0500 on)

- `MoveBgmHit`, `InitRoom` match. Their registers hung on the number of instructions in front of the pass gcse (its table has the size `(n + 2) / 2`, made odd; `tools/gcse.py` prints it): calculate the size that gives the order of
  the game, then look for inline functions (`bool` getter: about 4 more each) or parameters (1 less for each that goes) that bring it. `BGM_HEAD`, `BGM_HIT` (the areas of the music) and `BGM_ROOM` (44 rooms, 0x3c3138) are written; `cSndTransferList` (`SndTransferList`, 0x603a40) stands in `cSndTransfer.h`.
- What solved it: `cBgm::Suspend(flag, time)` and `Resume(set, clear, time)` with the time last; `checkFlag(bgm, flag)`, not a method (the leftovers of `cBgm` have none), for two tests in a row that the compiler must not join; `int GetUser(no)`; `cSys::getStage()`; `!hit->isOut()` for `lbu; xori 1; andi 1; bnez`.
- `cSnd::GetBgmVolAdd` (0x2d2cf0) is the default of `m_DefVolAdd`; `InitRoom` calls it.
- For the end of the file: its "BMH" (0x44d100) stands in front of the table of `SetBgmTbl` (0x44d110), in ours behind it: a function further up or an inline one has the text first.
- `InitAdx`, calculated once more: the first scheduling picks among the four `addiu` by rank, then by weight (+1 for a new register, -1 for each that ends), then by their order in the source. The game needs weight 1 for the `addiu` of `SndFcache`, that is, its `lui` register does not end there
  (used once more by something that is gone later), or an instruction between that disappears. Also excluded: member of a larger object with an offset, element of an array, weak, volatile, a reference, an inline function with an index. `do { } while (0)` around any of the stores adds a `nop` (89%).
- `MoveRoomBgm` matches, all functions of `cSnd_2` are written: the first loop had to have 93 to 95 instructions in the first pass (`2` goes out in the second one only, `8`, 50 and 30 never); the four reasons to suspend a piece as
  `if .. else if ..` with the same call in each bring 95. "BMH" stands in front of the table of `SetBgmTbl` because an inline function at the top of the file has it (`compareHeadName`).
- `InitAdx`, 31 December 2026: the block of the four stores alone (`mini_variants.py`) shows the same wrong order as the whole function. It does not depend on the declaration of `SndFcache`: 8,496 forms (static, extern or defined here, seven
  element types, aligned or not, struct, two dimensions, constant pointer, reference; six types of `m_pWork`; all 24 orders) give 25 texts, none of them the one of the game. 2,880 forms with a helper or locals (all orders of parameters and stores) and 1,980
  where the address is made in two steps: never behind the constants. A `volatile` member brings it behind them, but spreads the rest (0.61). Fits the game: a register that is both source and result of the `addiu` (weight 1), or a store that has to wait for the other three.
- `SE_AREA` is a `cSceHitArea` like `BGM_HIT`; `CheckSeArea` calls its `HitCheck`.
- `cSnd_2` has no wrong leftover (31 December 2026, `deadstrip.py -v` on the file). Seven places of the game hold the end of removed functions that the source does not have: behind `GetTblPtr` [27bd0040], `GetBgmRoomAttr` [27bd0030],
  `SetBgmTblNo` [27bd0010], `GetBgmAttr` [2c420001] and `ClearBgmDefAttr` [2c420001 ac82005c ac830058] (two tests, a setter of 0x5C and one of 0x58), `BgmEvIsReady` [27bd0010], `SetBgmLevel` [27bd0050 27bd0030 27bd0050].
