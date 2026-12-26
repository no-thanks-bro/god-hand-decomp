# `cSnd` (0x2c9c88), `cSe`, `cSeData`

- The file begins its `.data` at 0x3c2fb8 (15 rows of enemy numbers that end with 0x2FF, then at 0x3c30c0 the pointers to them); its `.bss` at 0x5fee00
  with `Snd` itself (0x1F0), then `cSeData` [52] 0x5feff0, `cBgmData` [2] 0x5ffcf0, `cSe` [64] 0x5ffd80, `cBgm` [16] 0x601180, the work of ADXF 0x601f80 (0x668, aligned to 64).
- `.rodata`: `SEH` and `BMH` stand in front of `SndEfxTbl`, so they come from inline functions of the class, whose bodies stand in this file, not in `cSnd.h` (other files have no such texts); `SndEfxTbl` (0x44ccc0) is 4 lines of 2 effects of 6 `short`, the two ends of their memory at 0x44ce40.
- `GetSeData` and `GetSe` stand behind the start function of the file (0x2cc3b8, written by the compiler): inline functions whose body comes after their use.
- `cSnd::m_SuspendFlag`: 0x100000 the demo of the death, 0x400000 until the room starts, 0x800000 while the room ends, 0x4000000 sounds are stopped.
- `isLevelSet` of `src/cBgm.cpp`: not begun, both FAKE marks are open. In this file only `InitRoom` writes `m_LevelBlk`, `m_LevelNo` (-1, -2); next: the users in `cSnd_2` (0x2d22f0, 0x2d2cf0).
- `src/cSnd.cpp` defines the rows of enemy numbers and `Snd` with its four arrays; `SndEfxTbl`, `SndEfxEnd` (`.rodata`) are only declared: values in the first lines above, write them when the file closes.
- `cSescr` (`include/cSescr.h`), `cSpuHeap` (0x2cd638 on, `include/cSpuHeap.h`, names are guesses), `SubScr` (0x3bd930, first member a pointer, `include/cSubScr.h`): only what this file proves.
- Not begun: `SeCall` with an object, `MoveListener` (it needs `cMatrix`), the empty functions 0x2cabe0 and 0x2cb200, 0x2ca690 (calls 0x325dc0 with 0). The ten older drafts in `process/parked/cSnd/` were not tried again.
