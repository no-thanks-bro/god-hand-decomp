# `cSnd` (0x2c9c88), `cSe`, `cSeData`

- The file begins its `.data` at 0x3c2fb8 (15 rows of enemy numbers that end with 0x2FF, then at 0x3c30c0 the pointers to them), not at 0x3c30c0 as `config/sections.csv` says; its `.bss` at 0x5fee00
  with `Snd` itself (0x1F0), then `cSeData` [52] 0x5feff0, `cBgmData` [2] 0x5ffcf0, `cSe` [64] 0x5ffd80, `cBgm` [16] 0x601180, the work of ADXF 0x601f80 (0x668, aligned to 64).
- `.rodata`: `SEH` and `BMH` stand in front of `SndEfxTbl`, so they come from inline functions of the class; `SndEfxTbl` (0x44ccc0) is 4 lines of 2 effects of 6 `short`, the two ends of their memory at 0x44ce40.
- `GetSeData` and `GetSe` stand behind the start function of the file (0x2cc3b8, written by the compiler): inline functions whose body comes after their use.
- `cSnd::m_SuspendFlag`: 0x100000 the demo of the death, 0x400000 until the room starts, 0x800000 while the room ends, 0x4000000 sounds are stopped.
- 0x2cd638 on: a class (0x390 bytes, objects at 0x602f80, 0x603310, 0x6036a0) for the memory of the sound processor; no name yet.
- `isLevelSet` of `src/cBgm.cpp`: not moved yet, both FAKE marks are open.
- Not written yet: constructor, `LoadModule` (0x2be240 of `g_ps2` loads a module, again until it works), `InitWork`, `End`, `InitAdx`, `SetEfx`, `MoveDriver`, `Move`, `EndRoom`, `FadeOutRoom`, `InitRoom`, `CheckSeArea`,
  `MoveVol`, `SetSescr`, `MoveSescr`, `IsSescrStop`, `SeCall` with an object, `MoveListener`.
