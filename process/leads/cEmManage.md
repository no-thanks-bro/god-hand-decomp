# cEmManage, cEmSetParam

- `EM_NODE` (0x14 bytes, 64 of them) and `EM_LIST` (top, last; `add`, `remove` inline) stand in `cEmManage.h`. The living enemies: `g_EmManage.m_List.m_pTop`, `m_pNext`, `m_pEm`. `cEmBase::setup`: its second argument is the third of `EntryEm`, a `cEmBase *` (its mangled name proves it), not a number; to be corrected in `cEmBase.h`; 24 = the enemy is made angry (0: it takes no notice).
- `SET_EM_DATA` (0x40): kind 0x00, place 0x10, angle 0x20, flags 0x24, `cGameObj::field_0x564` 0x28, 0x2C goes to `loadSeWait`, pattern 0x30, number 0x31.
- `cEmSetParam::m_Keep`: the enemies of the kinds 0x220 and 0x223 come along into the next room (`keepEm` when they are released; 0x295860 makes them again there).
- Test of an object number: call `isIdInRange()` directly in the `if`. Through a second inline function that returns `bool` the `andi 0xff` is gone.
- Open in cEmManage: 0x291010, 0x2917f8, 0x291d48, 0x2920b0, `CreateItem`, 0x292f70, 0x293138, 0x2937c0, 0x293c40, 0x294488 and the parked ones; `setSuspend` calls virtual 12 of all enemies.
- Functions that are still named by address take the manager as first argument (`extern "C"`). 0x294968 / 0x294970: time at 0x544, counted down with the speed rate; 0x292018: wait at 0x510; 0x2949e8: one time in about n true.
- Open in cEmSetParam: `setData`, `setEmAll`, 0x294f70, 0x295860, `keepEm`; drafts of 0x2951b0, `updateSetDataPos`, `getSetDataPos` in `process/parked/cEmSetParam/`.
- `cEmWrap`: not begun. `cEma2.h` is there now with `setDamage` and `SetEscPos` only.
- For the owner of `cEmManage.h`: `SET_EM_DATA::field_0x04[0xC]` and `field_0x32[0xE]` are no members, only the space of the alignment: `cEmad::setup` (0x28e0e0) copies the struct with `=` and touches neither. Without the two arrays the copy has the game's code, the size stays 0x40. `cEmBase.h` has the parent pointer now.
