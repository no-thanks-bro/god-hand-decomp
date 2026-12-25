# What the objects prove about the shared classes (`cOl00` to `cOl03`, `cOm56`, all compared)

- The corrections of `cGameObj.h` and `cObj.h` are in, `cOmBase.h` stands. The files in `process/parked/objects/` compare as MATCH with them after four changes:
  in `cOmScrfix.h` `vfunc_20` -> `setBreak`; in the `.cpp` files `(void *)(m_pData[3] + (u32)m_pData)`, `field_0x5a0` -> `m_GameObjFlag`, `eSeBlk_2` -> `SE_BLK_2`.
- Flags that are tested with `lwu; dsra N; andi 1` and changed with `ori` / `addiu -9; and`: `bitTest(flag, N)`, `bitOn`, `bitOff` of `bit.h`. `u32 &= ~8` gives `lui; ori` instead, `int &= ~8` loads with `lw`.
  A `bool` function that only returns one: `if (bitTest(f, N)) return true; return false;` (`return bitTest(..) != 0` adds `dsll32; dsra32`). `cOmBase::canCarry`, `setOmData`, `Move`, `setPos`, `setRot`, `setBreak`, `dieCommon` and
  `cGameObj::isClip`, `setSuspend` match in this way.
- `cOmBase::m_OmStat` bit 0 (broken) is set by `setBreak`; nothing in 0x16e000 to 0x1c9000 sets bit 1, which `setBreak`, `canItemDrop` and `canTarget` ask for. `m_OmFlag` bit 6 is set by `Initialize`; its meaning is open.
- `process/parked/cOmBase/cOmBase.cpp` holds 8 functions of `src/cOmBase.cpp` that are finished. `cVec::operator==` of `vec.h` (`moveEnd` matches with it) tests for "different" and returns `false`; the form `return x == o.x && ...` does not match.
- `cEmBase`: the parameters and return values of its virtual functions 19 to 28 are read from the code only (19: a record with the position at 0x10 and the angle at 0x20); 22 to 26 and 28 return 0. `cPlBase` has no members of its own.
- Virtual table pointer at 0x214, `cParts` ends at 0x220 (aligned to 16). `cParts` 0x80: a `cMatrix` (given to the collision functions as the matrix of the object).
- Order of the virtual functions: `cParts` destructor; `cModel` Trans, Trans_screen, Tag_set_scr, Tag_set_rate, isClip, Trans_Extra; `cObj` Initialize, Release, Move; `cObjBase` R0_scenario;
  `cGameObj` setSuspend, getLockOnPos, setPos, setRot, getPos, getRot, getHitCheckPos; `cOmBase` slots 19, 20; `cOmScrfix` setDamageEffect, setBreakEffect, callDamageSe, callBreakSe.
- `cObj` 0x2F4: u8 `m_Rno0` (0x2F5 to 0x2F7 the next three); 0x304: `u32 *`, the data file, offsets from its start.
- `cGameObj` 0x548 s16 `m_HpMax`, 0x54A s16 `m_Hp`. They are set by the inline function `initHp`: with it all four `Initialize()` match.
  `cOl00` never matched with two plain assignments (900 orders). `cOl03` matches both ways. 0x5A0: u32 flags, `|= 0x10` in `cOl01`, `cOl02`.
- `cOmBase` 0x5E4 `eEffId m_DamageEffId`, 0x5E8 `eEffDataType m_DamageEffType`, 0x5EC `eEffId m_BreakEffId`, 0x5F0 `eEffDataType m_BreakEffType`, 0x5F4 s16 `m_DamageSe`, 0x5F6 s16 `m_BreakSe` (-1 = none).
  `int Initialize()`, `int moveBegin()` 0x1b76b0 (0 while the game stands still), `void moveEnd()` 0x1b76d8, `void dieCommon()`.
- `cDamageUnit`: `int AddDamageCollBox(const cMatrix &, const cVec &, const cVec &, const cVec &)` 0x1fd9d8, `AddDamageCollCylinder(const cMatrix &, const cVec &, const cVec &, f32, f32)`.
  `cDamageManage`: `cDamageTake *CreateDamageTake(cGameObj *, DMG_KIND)`, kind 2; `int ReleaseDamageTake(cDamageTake *)` 0x1fe278, `extern cDamageManage g_DmgManage`. The two names with an address are ours.
- `cSnd`: `SeCall(eSeBlk, short, cObj &, cObj *, cParts *, unsigned int, int)`, `extern cSnd Snd`, block 2 in `cOl03`.
