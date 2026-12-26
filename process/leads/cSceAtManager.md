# cSceAtManager (0x2c0a98 to 0x2c3280)
- `include/cSceAtManager.h` holds the whole class, the units, the files (`SCA`, `MEH`, `SCI`, `SCL`, `JMP` in the data of the room) and the meaning of the flags. Draft of all functions: `process/parked/cSceAtManager/cSceAtManager.cpp`.
- `m_HitFlag` is counted from the highest bit: `bitCkTop(&m_HitFlag, HIT_BIT_...)`. The units hang in 16 lists, `getTop()` / `getNext()`; the loop is `while ((unit = getNext(unit)) != 0)`.
- `g_SceAt` stands at 0x5fea60 (0x94 bytes) and belongs to this file; the table of the 14 functions at 0x3c2650 (0x70 bytes) too.
- `SceRoomTable` (0x3c26c0, 112 rows), a number 112 at 0x3c2f80 and `g_Sce` belong to `cScenario`.
- `cSceHitArea` (GUESS) is used by `cSnd` (0x2cae10, 0x2d22f0).
- Open: `AreaSet`, `hitCheckAll`, `hitCheckUnit`, `getWorldArea`, `messTask`, `getJumpUpPoint` and the data (table at 0x3c2650); causes and next ideas at the head of the draft.
- The functions of the single kinds take a pointer to their part of the unit first: `cSceAtUnit::Jump *jump = &unit->m_Jump;`.
- Not begun: the 6 open functions of `cScenario` (`process/parked/cScenario/`).
