# Wanted for the rooms

- `cVec(f32, f32, f32)` that sets w = 1.0f (r703 0x300: 0, 0.02, 142, 1 on the stack), 16 bytes, aligned to 16.
- Small classes that no part owns: `cRoomSave` (`u32 *getFree(u32)` or a reference, pointer at 0), `cSaveManager` (`setCheckPoint(bool, const cVec *, const cVec *)`), `cEmWrap` (constructor sets the byte at 0, `isDead()`),
  `cTaskWork` / `cTaskManager`, `cSnd::SetBgmState(eBgmState)`, `cCockMiddleBoss::roomInit()` (a member of `*Cockpit` at 0x1e90).
