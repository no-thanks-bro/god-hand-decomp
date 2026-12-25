# What the objects prove about the shared classes (`cOl00` to `cOl03`, `cOm56`, all compared)

- The corrections of `cGameObj.h` and `cObj.h` are in, `cOmBase.h` stands.
- Flags that are tested with `lwu; dsra N; andi 1` and changed with `ori` / `addiu -9; and`: `bitTest(flag, N)`, `bitOn`, `bitOff` of `bit.h`. `u32 &= ~8` gives `lui; ori` instead, `int &= ~8` loads with `lw`.
  A `bool` function that only returns one: `if (bitTest(f, N)) return true; return false;` (`return bitTest(..) != 0` adds `dsll32; dsra32`). `cOmBase::canCarry`, `setOmData`, `Move`, `setPos`, `setRot`, `setBreak`, `dieCommon` and
  `cGameObj::isClip`, `setSuspend` match in this way.
- `cOmBase::m_OmStat` bit 0 (broken) is set by `setBreak`; nothing in 0x16e000 to 0x1c9000 sets bit 1, which `setBreak`, `canItemDrop` and `canTarget` ask for. `m_OmFlag` bit 6 is set by `Initialize`; its meaning is open.
- `src/cOmBase.cpp`: 7 functions are open, each with its reason in `process/parked/cOmBase/`. `cVec::operator==` of `vec.h` (`moveEnd` matches with it) tests for "different" and returns `false`; the form `return x == o.x && ...` does not match.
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
- `getMeshPtr` returns `MESH *` (`cModel.h`): a list by 0x404, layer at 0x40C, flags at 0x380 (1: not drawn, 0x2000: `cModel::Trans` leaves it out), colour at 0x3A0.
- `cParts` is complete, its members have names. `calcLocalMtx` makes `m_LocalMtx` from place, `m_Rot` + `m_RotAdd` and scale; `calcWorldMtx` multiplies it with `m_pParentParts->m_Mtx`, or, with 0x40000 and not 4
  in `m_ModelFlag`, keeps the scale apart (`m_WorldScale`). `field_0x14c`: another part of the same model, from the s16 at 0xC of a joint in the data file (itself if negative; perhaps the one on the other side).
- `SCR_HEADER`: 0x4 offset of the joints, 0x8 u16 their number; a joint is 16 bytes: position, s16 at 0xC, s16 parent at 0xE (negative: the model). Read in 0x149c20, which makes the parts with `newParts`; 0x149e60 deletes them,
  0x149be8 gives the part with a number by walking `m_pNext`.
- `cClassPool<T>` (`cClassPool.h`, all four functions match): the pool of the parts. The pool of the meshes (0x1492c8 to 0x149580, end of `mtx`) is the same template and the same six small functions; its flag is `FLAG594_NO_MESH`.
- `cMatrix * cVec` is `return cVec(v) *= m;` (`mtx.h`): the result is copied behind the call. A result variable in the operator needs one saved register more.
- `setTextureExchange` fills 16 bytes at 0x2D4 (`cObj::field_0x2d4`) with 0xFF: they belong to `cModel`, or its size is larger than 0x2D0. Not settled.
- `cObj`: `setId` (0x14e690) sets `m_IdFlag` by the group of the number: 0x80000000 player, 0x40000000 enemy, 0x20000000 `cOm` and `cOl`, 0x10000000 0x500, 0x800000 0x600; each test is the open inline range check, as in
  `cObjBaseArray::SearchOM`. The destructor releases the number in `g_EmdManager` if it `isLoaded` there (== 1), else in `g_DataManager`. 0x14e818: turns `m_Rot.y` to a place, at most by the given angle. 0x14e778: 0x155d60 for each mesh, with 0 and 1.
- `src/cGameObj.cpp`: the net of ways (`PathFinding.h`: points, lines, `Game.m_Path`); `searchRoute` fills `m_RoutePointNo`, `m_RoutePos`, `m_RouteDirect`. Its three searches are parked, each with its reason.
  0x2a8a08 to 0x2a9300 are the eleven functions of the C++ library's `sort()` for `NEAR_POINT` (`stl_algo.h`, nine match); they stay assembly until `searchNearPoint` matches, because only that call makes them.
- `CamManager` is declared as a `cCamera`; its real class is open.
- `initHp` is a free inline function: as a member it leaves `sh $a1, 0x548($a0)` behind `getHitCheckPos`, where the game has `sltiu $v0, $v0, 1`, the end of a removed one-line test (something `== 0`); not written, nothing shows of what.
- `cModel` (`src/cModel.cpp`): the file of a model, its meshes and parts are types in `cModel.h`. Read, not written yet:
  `setupModel` (for each mesh: `newMesh`, 0x148420 with a `cBoundingBox`, `addMesh`; the errors are bits of `Sys.m_Flag584`: 0x800000 no part, 0x400000 no mesh, 0x200000 no memory; tex begins with "T?3": mesh flag 0x8000000, or 0x4000000 when its word at 0xC is set);
  `setTextureExchange` (magic, u16 number, u16 number of names, u64 names, then for each exchange a count and pairs (new number, name); fills 16 bytes at 0x2D4);
  `createParts` (two loops over the joints, then the inverse of each `m_Mtx` into `m_InvBasePos`); `calcParts`, `calcWorldParts` (0x156d70 blends two matrices by `m_BlendRate`; the scale is copied to `m_WorldScale`);
  `setMeshMaterial`, `getPrgNoRate`, `getPrgNoScr` use `getAlpha()`; `Tag_set_scr` calls 0x155ae8 with the program, and for the last mesh of a program again without 0x80000000. `Sys` 0x608: a word that stands for a texture.
- `cObj` is complete. The frame of the packets in `addOtMeshScr` is `flagTest(Sys.m_FrameNo, 0)`, written twice; with an `int` in a local the two addresses become one. The other functions of `cModel` match with the `int`.
- The three searches of `cGameObj`: `process/parked/cGameObj/`; the head of `searchNearPoint` has the form of the comparison for `sort()` and what is left.
