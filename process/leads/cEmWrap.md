# cEmWrap: waits for the headers of `cEmBase`, `cEm00`, `cEma2` and `cEmManage`

Nothing is written yet. What the code shows (0x295978 to 0x2962a4):
- First literal "bad_alloc", so `#include <new>`; then "cEm00" (0x44a870) and "cEma2" (0x44a878).
- `searchEm()`: `m_pEm = g_EmManage.GetEm(m_No); return m_pEm != 0;`. Every method begins with it. The kind of an enemy is tested with `strcmp("cEm00", m_pEm->m_pClassName) == 0`.
- Virtual calls on the enemy: slot 12 `setSuspend`, 14 `setPos`, 15 `setRot`, 27 `StartAction`. `setPos` ends with `calcParts()`.
- `cGameObj`: `0x54c` time for which it cannot be hurt, `0x560` the item it leaves, `0x531` its kind on the radar, bit 2 of `0x5a0` = no collision with the scenery, 0x548 largest and 0x54a present strength. `setAlphaMode` writes 6000 (off) or 600 (on) to the `u16` at 0x2ae.
- `cEmBase`: 0x28fb08 marks the enemy as dead in `g_RoomSave` (its number is the `u16` at 0x640, 0xff: none); `checkDeadFlag`.
- `cEm00`: 0x276090 `setLockOff(bool)` (flag 0x200000 of 0x16d4), 0x26ecc0 active (flag 2 of 0x16d0), 0x26ea28 goto at its end (0x16c0 <= 0), 0x26e7a8 `SetKeepPos` (`cVec` at 0x1660), 0x26e7a0 `SetKeepLength` (0x16c8), 0x2736f8 `clearNoMove`. `cEma2`: 0x289028 `StartEscape` (flag 8 of 0x15b0).
