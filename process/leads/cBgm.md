# Music: `cBgm` (0x2cc500), with `cSnd`

- `cBgm` is derived from `cAdx` (type information), the class of the three players of the sound driver: `include/cAdx.h`. `cAdx` works on an ADX file (one track) or an AIX file (more than one), a union at 0x00.
  0x3735e0 is `setFade(volume, frames, track)`, not a pitch. `setMasterVol(volume, 1)` sets at once, 0 lets it follow.
- `cSnd` has 16 `cBgm` (0x2d2db0 gives one, 0x2d2228 a free one), 2 `cBgmData` of 0x44 bytes, 64 objects of 0x50 (0x2cda08) and 52 `cSeData` of 0x40. The pieces in use are a list from `cSnd::m_pBgmTop`.
- Kinds: 2 = volumes of the tracks by level, 3 = plays on one level only, 1 and 5 = scenes, 4 = plays to its end. `m_Attr` against `cSnd::GetBgmAttr()` decides whether it plays. The names of the kinds are guesses.
- `eBgmPt`, `eBgmReqNo`: this file does not use them. `cSnd::BgmEventSet` and `BgmEventStart` give the request number on as the number of the sound in block 0 (valid below 0x38), attribute 0xFFFFFFFF, kind 5.
- `cSnd_2`: 0x2d0578, 0x2d0598, 0x2d05b8 give a level, a track table and its volumes from the header at `cSnd` 0x30.
- Leftovers behind the type function: `ClearFlag`, `GetBlk`, `GetUser` explain the last three. Two with a frame of 0x10 in front of them are open.
- Missing: `UpdateLevel` (parked, 90%).
- `isLevelSet` in `src/cBgm.cpp` is probably an inline method of `cSnd` (it reads `m_LevelBlk` and `m_LevelNo`); move it when `cSnd.h` is free. A copy of a comparison's result (`sltiu v0; move a2,v0`) came from
  comparing in 64 bits inside a nested inline function; the `nop` in front of the last label from an empty loop. Both are marked FAKE: the natural form is not known.
