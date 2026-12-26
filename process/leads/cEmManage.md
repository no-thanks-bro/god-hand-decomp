# cEmManage, cEmSetParam

- `EM_NODE` (0x14 bytes, 64 of them) and `EM_LIST` (top, last; `add`, `remove` inline) stand in `cEmManage.h`. The living enemies: `g_EmManage.m_List.m_pTop`, `m_pNext`, `m_pEm`. `cEmBase::setup`: its second argument is the third of `EntryEm`, a `cEmBase *` (its mangled name proves it), not a number; to be corrected in `cEmBase.h`; 24 = the enemy is made angry (0: it takes no notice).
- `SET_EM_DATA` (0x40): kind 0x00, place 0x10, angle 0x20, flags 0x24, `cGameObj::field_0x564` 0x28, 0x2C goes to `loadSeWait`, pattern 0x30, number 0x31.
- `cEmSetParam::m_Keep`: the enemies of the kinds 0x220 and 0x223 come along into the next room (`keepEm` when they are released; 0x295860 makes them again there).
- Test of an object number: call `isIdInRange()` directly in the `if`. Through a second inline function that returns `bool` the `andi 0xff` is gone.
- Open in cEmManage: 0x291010 (parked), 0x293c40, 0x294488 (both like `startPair270`: a group of the enemies of `m_pEm270` gets places and states; first tests like there), 0x294ae0, 0x294b18 (they come with `cEmManage g_EmManage;` when the file is complete).
- An absolute value in its own register: `height = absF(height); if (height > x)`. A constant in front of the loop, but later than the others: a local at the top of the loop's body (`SetEmAnger`).
- `cEm00::setRno(no)`: the state `no` from its first step. `cEm00::field_0x16d8` = `getNearRank`; `func_00273EE0`, `func_00273EB8`: the times 0x1724 and 0x1720 are over.
- Names of 0x291d48 to 0x294ad8 in `cEmManage` are guesses from their code (marked in the header); their callers are all in `cEm00` and `cOmWeapon`: correct them there.
- `SET_EM_DATA` has no members for the space of its alignment: the compiler would copy them.
- Open in cEmSetParam: `setEmAll`, 0x2951b0, `updateSetDataPos`, `getSetDataPos`, `keepEm`: all five wait for `asm_itof.md`, drafts in `process/parked/cEmSetParam/`. 0x295928 and 0x295958 are the start of the object `g_EmSet` (its constructor calls `roomInit`): `cEmSetParam g_EmSet;` when the file is complete. The same in `cEmManage`: 0x294ae0, 0x294b18.
- `cEm00` keeps a copy of its `SET_EM_DATA` at 0x1620 (`keepEm`). `cEmWrap`: all 28 functions are written.
- `xori v0,1` or `xori v0,2` in front of a branch: the test is an inline function that returns `bool` (`isIdFrom`, `cCoreSave::isHard`). An absolute value with a branch, whose argument stays alive: `absF(const f32 &)`.
