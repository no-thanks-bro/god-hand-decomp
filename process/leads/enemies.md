# Enemies: what the pilot shows

## Two families
- `cEm12`, `cEm53`, `cEm57`, `cEm7a`, `cEm7f` are no enemies: they derive from `cGameObj` and are cloth or hair hung on another object by `SetParent(obj, joint)`. `cEm00::0x2022d0` and `0x28b190` (of another enemy) create them.
  Skeleton: tables, `ClothCollision[]`, Initialize, isClip, destructor, Move, initCloth, moveCloth, SetParent. `CLOTH_INFO`, `PEN_INFO`, `ClothInit`, `ClothMove`, `ClothReset`: `emCloth.h`. The same types serve `emCloth` and `clothMove`.
- `cEmBase` and its 12 classes (`cEm00 30 32 3f 63 66 6b 6c a2 a5 a6 ad`) are the enemies. `cEmad` is written: 10 of 12 functions; `setup` and `checkEnter` are parked (`process/parked/cEmad/`).

## Traps (all proven by a match)
- A static table of structs with `cVec`: written with braces, `{ 0, 17, 17, 1.0f, 0.15f, cVec(..), cVec(..) }`. The `memset` in front of each entry is the compiler's own.
- The tables of the cloth files are not `const`: they stand in `.data`.
- `V0001` (`vec.h`) is an array of four numbers; `vec = V0001` has no test for "the same object" (`operator=(const f32 *)`).
- `wind.x = ..; wind.y = ..; wind.z = ..;` and then `wind *= mtx` matches where `wind.set(..)` keeps the address in a saved register.
- `if (cModel::isClip()) return true; return false;`, not `return cModel::isClip();` (gives no `sltu`).
- Data addresses: `(const SCR_HEADER *)(m_pData[1] + (u32)m_pData)`; the pointer form swaps the operands of the `addu`.

## cEmBase: the header is proven, the names of the slots are ours
Signatures: read from the overrides and from about a dozen of some 50 virtual calls, not from every one. In the calls that were read nobody masks the result with `andi 0xff`, so the return types are `int` until a call shows a one-byte `bool`.
`cEmad` compiles with this table: `isClip`, `Release`, `Move`, `vfunc_20` and both destructors match, and `setup` is called on the base by name. It proves no other slot of its own.

| slot | name | who has its own | proof |
| --- | --- | --- | --- |
| 19 | `setup(const SET_EM_DATA *, cEmBase *pParent)` | cEm00 30 32 a2 a5 a6 ad | `cEmManage::EntryEm` takes the enemy away again when it gives 0, and hands on its own third argument (`cEmBase *` by its mangled name); it is kept at 0x628. The other five call it from `Initialize` |
| 20 | `vfunc_20()` | all 12, all empty | nothing calls it for an enemy |
| 21 | `decHp(damage, pFrom, stageRate, noHeat)` | none | some 30 calls in cEm00, two in cEm63; it gives back `m_Hp` |
| 22 | `getDamageTake()` | cEm00 (0x698) | five calls in cEm00 |
| 23 | `vfunc_23()` | none | no call |
| 24 | `setAnger()` | cEm00 | `cEmManage::SetEmAnger` |
| 25 | `isDamage()` | cEm00: state 1, or state 2 without step 2 | `GetTargetNear`, 0x291010 |
| 26 | `vfunc_26()` | cEm00: flag 0x100000 of 0x16D0 | no call |
| 27 | `StartAction()` | cEm00 32 | name of the game |
| 28 | `isDeadHit()` | cEm00: bit 4 of 0x3AC | asked when `m_Hp` is 0: 0x291010, 0x124c30 |

- **Free for the states**: `m_WorkVec[2]`, `m_WorkF[4]`, `m_WorkI[4]`, `m_WorkTime[4]` (0x5C0 to 0x60F). Each state uses them in its own way; do not rename them for one state.
- `m_Stun` (0x5B4): `addStun`, `decStun`; 0x26f120 stuns from 200 on, 99,999 is "at once".
- Bar above the head: all `m_HpBar...` members. `m_HpBarType` and `m_IsBoss` are set by kind in `cEm00::setup`.
- `cIDBase.h` has `setWorldPos`, `setOffset`, `setOtNo` with parameters by value (proven by `drawHpBar`), `cParts::getWorldTranslation()` gives a `cVec` by value.
- Open: 0x5B0, 0x610, 0x620, 0x621, 0x623, 0x624 (a number by the kind, up to 4000: 0x273230), 0x62E.
- **0x28fe58 to the end is another file** (GUESS `cEmdManager.cpp`: it stands between `cEmBase` and `cEmManage` in the alphabet): the inline functions of `cEmBase` end before it, and it makes
  `g_EmdManager` with 32 `cDataHolder` (0x585960). It is done: `getLoadedNum`, `getLoadedId`.
- `(flags & 1) == 0` gives the `lhu; andi 1; bnez` of the game, `!(flags & 1)` gives `lbu; andi; xori 1`.
- `if (p != 0) { return p->x == 1; } return true;` and `if (p == 0) { return true; } return p->x == 1;` differ: the game has the first (`checkDeadFlag`).

## Skeleton of an enemy (from `cEmad`, `cEmBase`)
- **Header**: class from `cEmBase`; own members from 0x670 on, the size from `operator new`. Order in the text: constructor, destructor, `setup`, `Release`, `Move`, the functions of the states, `isClip`, `vfunc_20` (empty), helpers.
- **Constructor**: only `m_pClassName = "cEm.."`. A member `SET_EM_DATA m_Set` alone gives the store of 0xFF at +0x31 and the `sqc2 $vf0`.
- **Destructor**: `KillMotionEffect(this)`, `EspSys.effDataRelease`, `Snd.SeStop`, `Release()`.
- **setup**: keeps `*pSet`; `effDataRegist(type, offset 4 of m_pData)`; model from `SearchData(m_pData, "MD", 0)` and `"TM3"`; `cEmBase::setup(pSet, pParent)`; `m_Scale`; `SetMotion(this, offset 3 of m_pData, ..)`; `moveMotion`, `calcParts`, `m_IK.InverseKinematics(this)`, `calcWorldParts`; `KageInit(m_KageWork, HUMAN_SHADOWLIST)`; returns 1, or 0 when it shall not be there.
- **Move**: returns at `Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE`; the state; `SetSeqEffect`, `calcParts`, IK, `calcWorldParts`, `fadeNearCamera(0)`, at the end `m_PosOld = *m_pPos`. The `switch (m_Rno2)` falls from 0 (start the motion) into 1 (turn, `moveMotion`).
- **isClip**: the same 23 instructions in 12 places: `if (stopCk(1)) return true; if (cGameObj::isClip()) return true; return bitCkTop(Sys.m_Flag58c, 9);`. Take the text from `src/cEmad.cpp`. With `Sys.m_StopFlag2 & cSys::STOPFLAG2_EM_DISP` it does not match.
- **Shadow**: `GP_KAGE_WORK` has 0x750 bytes, an object has two (`cObjBase.h`). `cObjBase::m_IK` is at 0x448 (`IK.h`).
- Traps: `if (tex) { return setupModel(..); } return 0;`, not the early `return 0`. A task that shall run on while the others stand still: `Sce()->setTaskNoStop(no)`, always through the inline function (it loads `g_Sce` before the test).

## cEm00: the first four slices to hand out
Chosen by a script (many small functions, few callees without a name, no overlap); their code was not read. The offsets are those of every pointer in the slice, so some belong to other classes. Nothing of them is begun.
- **S35** 0x268068 to 0x26b23c, 23 functions, 12,696 bytes, the largest 3320 (few unknown callees). Callees without a name: 0x1b15c8, 0x1b1928, 0x1d04d0, 0x1d0798, 0x273c38, 0x273f08. Members of `cEm00` used most (offset x uses): 0x16D4 x34, 0x16F0 x34, 0x16D0 x16, 0x16FC x14, 0x1869 x10, 0x16F4 x10, 0x1774 x7, 0x1700 x6, 0x760 x5, 0x1784 x5, 0x17B9 x4, 0x1778 x4.
- **S38** 0x271410 to 0x2744e0, 32 functions, 12,436 bytes, the largest 1756 (32 small functions). Callees without a name: 0x12c748, 0x1c2328, 0x1d0ad0, 0x1d0b08, 0x26af20, 0x26b1e8, 0x2920b0, 0x2c2490, 0x2ddab0. Members of `cEm00` used most (offset x uses): 0x173C x17, 0x16D4 x15, 0x16D0 x13, 0x698 x12, 0x700 x12, 0x1794 x5, 0x1860 x4, 0x1734 x4, 0x186A x3, 0x1710 x2, 0x6EC x2, 0x6F0 x2.
- **S39** 0x2744e0 to 0x276808, 29 functions, 8,932 bytes, the largest 2100 (the end of the file). Callees without a name: 0x1c2378, 0x1cf3a8, 0x25fe30, 0x26f1d8, 0x274150, 0x27d300, 0x27dd00, 0x27e950, 0x280db8, 0x283070, 0x2c2638. Members of `cEm00` used most (offset x uses): 0x16D4 x16, 0x1680 x7, 0x698 x7, 0x16D0 x6, 0x740 x5, 0x744 x5, 0x6F0 x4, 0x6F8 x4, 0x6FC x4, 0x700 x4, 0x704 x4, 0x708 x4.
- **S19** 0x237ab0 to 0x23aad0, 18 functions, 12,268 bytes, the largest 1612. Callees without a name: 0x129718, 0x1d0580, 0x2609a8, 0x260b30, 0x262750, 0x2705d8, 0x270db0, 0x271148, 0x274fe8, 0x276468, 0x27dce8, 0x2db770. Members of `cEm00` used most (offset x uses): 0x1864 x30, 0x16D0 x11, 0x16E4 x5, 0x16D4 x4, 0xC20 x3, 0x800 x2, 0x804 x2, 0xC24 x2, 0x1550 x1, 0x1554 x1, 0x6F0 x1, 0x146C x1.

## cEm00: states
`Move` (0x208be0) calls through the table 0x3bf1a0 (pointers to members, 8 bytes each) by `m_Rno0`:

| m_Rno0 | function | its own table by m_Rno1 | entries |
| --- | --- | --- | --- |
| 0 and 3 | 0x20f3c0 | 0x3bf1c8 | up to 174 |
| 1 | 0x24c0f0 | 0x3bf738 | up to 40 |
| 2 | 0x25e600 | 0x3bf878 | up to 6 |

GUESS by the pattern of the objects: 0 acts, 1 is hurt, 2 dies. The sizes are the distances between the tables. State number = (place in the table - start - 4) / 8, with the place given below.

## cEm00: slices
By address, whole functions, at most 12,800 bytes; a larger function is a slice of its own. The borders are drawn by size only: shift them where functions call each other.
First 0x208be0, 0x20f3c0 and the small functions called by many (names and members for all others), then the rest by table; the seven functions of more than 7,000 bytes last.
"uses" lists the first four named functions that it calls.

| slice | from | functions | bytes |
| --- | --- | --- | --- |
| S01 | 0x201fa0 | 2 | 812 |
| S02 | 0x2022d0 | 1 | 23564 |
| S03 | 0x207ee0 | 5 | 8848 |
| S04 | 0x20a178 | 4 | 12228 |
| S05 | 0x20d140 | 8 | 10848 |
| S06 | 0x20fbb8 | 4 | 12356 |
| S07 | 0x212c08 | 7 | 12580 |
| S08 | 0x215d40 | 8 | 12020 |
| S09 | 0x218c48 | 2 | 6380 |
| S10 | 0x21a538 | 1 | 22552 |
| S11 | 0x21fd50 | 1 | 14112 |
| S12 | 0x223470 | 9 | 12248 |
| S13 | 0x226450 | 13 | 12392 |
| S14 | 0x2294e0 | 13 | 12020 |
| S15 | 0x22c3f8 | 5 | 9696 |
| S16 | 0x22e9e8 | 6 | 12496 |
| S17 | 0x231ac0 | 6 | 12080 |
| S18 | 0x2349f8 | 13 | 12432 |
| S19 | 0x237ab0 | 18 | 12268 |
| S20 | 0x23aad0 | 8 | 11496 |
| S21 | 0x23d7d0 | 6 | 11632 |
| S22 | 0x240548 | 11 | 11948 |
| S23 | 0x243408 | 15 | 12480 |
| S24 | 0x2464e0 | 19 | 12508 |
| S25 | 0x2495e0 | 19 | 11704 |
| S26 | 0x24c3c8 | 2 | 11396 |
| S27 | 0x24f050 | 3 | 12320 |
| S28 | 0x252070 | 3 | 9176 |
| S29 | 0x254450 | 4 | 12552 |
| S30 | 0x257560 | 9 | 11904 |
| S31 | 0x25a3e8 | 14 | 11436 |
| S32 | 0x25d0b8 | 12 | 12720 |
| S33 | 0x260278 | 13 | 10268 |
| S34 | 0x262aa8 | 1 | 21948 |
| S35 | 0x268068 | 23 | 12696 |
| S36 | 0x26b240 | 10 | 12296 |
| S37 | 0x26e258 | 35 | 12652 |
| S38 | 0x271410 | 32 | 12436 |
| S39 | 0x2744e0 | 29 | 8932 |

## cEm00: several people in one file
- `cEm00.h` is the whole class: size 0x1980, all offsets checked by the compiler, the vectors, `m_Set`, `m_Cloth` proven by the constructor. Widths come from every load and store; `int` against `u32`, and the class
  a pointer points to, are read from the use only (the seven `MESH *` and the `cObj *` are the least certain).
- Rename or retype only the member that your function proves; no other clean-up in the header. One landing per change of the header, at once; `tools/lane.sh sync N` before it, and again before you begin the next function.
- Work only between the two border comments of your slice. Never move or reorder other lines of `src/cEm00.cpp`.
- All functions from 0x201fa0 are methods, except 0x276618 and 0x2767e8 (static initialisation). They are declared by address: `void R0_act();` in the class. The types of the parameters come from the callers, their
  names (`a`, `b`) say nothing; `int` as return type can still be `bool` or a pointer.
- `config/symbols/cEm00.csv` has all of them with their class and parameters (`R0_act__5cEm00`), and the `INCLUDE_ASM` lines use these names. A changed parameter type: change the line in the table, the header and
  the `INCLUDE_ASM` line together (`tools/rename_func.py` refuses names of the form `func_ADDRESS__...`; a real name goes through it).
  0x2022d0 is `setup`, 0x268500 `vfunc_20`, 0x26f200 `setAnger`, 0x26f2b8 `isDamage`, 0x26f2f0 `vfunc_26`, 0x26f318 `isDeadHit`, 0x2767e0 `getDamageTake` (inline).
- A test of the kind with `xori; bnez` is `isKind(OBJ_ID_EM11)` (inline, `cEm00.h`); `m_EmKind == x` gives `li; bne`.
- `getParts(n)` whose result is copied once more (`lw v0; daddu a0,v0`), the last one of a row not: one variable `pParts` for all, filled by `getBodyParts(n)` (inline, `cEm00.h`).
- `slti 0x216; beqz; slti 0x214` (the upper limit first) is a `switch` with the two kinds. `objId.h` has all kinds from `OBJ_ID_EM00` to `OBJ_ID_EM7E` and those of `cOmWeapon`.
- A static number loaded again after each store to a member: an inline function with `const f32 &` parameters (`mixColor`).
- `setAttack(damage?, ..)` fills both records at 0x1870 and 0x1884 (4 `int`, 1 `s16`), 0x2609e0 the first, 0x2609f8 the second; `moveAttack` reads them.
- `m_Flag` (0x16d0), `m_Flag2` (0x16d4): flags, tested in more than 170 functions. A bit gets its name in one `enum` in the class, by whoever proves it.
- **Small functions that everybody calls** (names in `cEm00.h`): `canGetWeapon`, `setGotoWeapon`, `searchItem3D1`, `isBackFree` (then the callers begin state 10, a jump back), `checkFall` (1: it fell down, the callers begin state 137, back to `field_0x6c0`),
  `canLostHead`, `dropItem`, `initCloth` / `moveCloth` / `releaseCloth`; `setGuard(a)` begins state 105 with the time `field_0x173c` by kind and level of the game. The front of an enemy is +z, `m_Mtx` turns a point from it into the room.
- `m_pHandWeapon`, `field_0x6f0`, `field_0x700`, `field_0x704`: what it holds; all four 0 means that its hands are free. `cOmWeapon.h` has the class of the weapons; `reserve()` keeps other enemies away from one.
- A vector for a place near something: `v.x = ..; v.y = ..; v.z = ..; v *= m_Mtx;` matches, `v.set(..)` does not. `*p++` in a loop over `objbaseArray`: `pNow = p++; .. *pNow`, with `m_pEnd` in a local; `isId(id)` of `cObj` gives the `xori; bnez`.
- Kinds are `OBJ_ID_EM00` to `OBJ_ID_EM7F` (`objId.h`). Long `switch` lists over them: read the numbers from the jump table with a script, not by hand.
- S38 still open: 0x271810 (effects and sounds of a blow; draft of 91% in `process/parked/cEm00/`), 0x271eb0 (1 or 2: he hits a wall and changes to state 1, 3; not begun); parked: `CkDevilEvent`, `setGotoPlayerSide`, `checkFall`.
- 0x271eb0, read but not written: two `ChkLine` (right and left in front of him, mask 1, without 0x124); the same block stands twice, probably an inline function: room 0x409, a bit of the save, 7.5 to 12 m from (-33, -17, -4).
- `setLostHead`, `moveLostHead`: the head is the part 29, 30 or 31 by the kind; it uses `m_pLocalPos` of the part as its speed and `m_RotAdd` of the enemy as its turning.
- Many constants by kind and level (0x273230): equal arms of the `switch`es join only when they fill a local, `value = 50; break;` and one store at the end.
- Three kinds that are tested one by one (`beq 0x264; slti 0x265`) although 0x264 and 0x265 do the same: each `case` has its own copy of the body.

- **S35, the open functions (read, not one written yet; `cOm60.h` is complete, constructor and `ckParent` match with it)**. `field_0x6e4[2]` of `cEm00` are the two `cOm60` in its hands, number 0 on part 10, number 1 on part 16.
  - 0x26a638(no): nothing for `no >= 2` (a one-byte `bool`, `slti; xori; bnez`) or a full hand; place (-0.1 or 0.1, -0.2, -0.05); part by `getParts(n)`; `CreateObj` 0x364, `Initialize()`, place and `m_PosOld` from the part, `m_Rot` 0;
    then 0x1b1928(1, `GetSeqSEBase(this) + 0x11` as `s16`) and 0x1b15c8(this, part, place, zero vector) of `cOm60`; `m_BombWait` = 150.
  - 0x26a838(no) throws it forward: z = `fpuSqrt(field_0x618) - 3.0f`, times 0.02, at least 0.05; x = `fRand1_1() * 0.02f`, y = `fRand1_1() * 0.01f + 0.3f`; `capVu0ApplyMatrixXYZ(v, m_Mtx, v)`; `setThrow(v, 150.0f)`.
  - 0x26a938(no, b) drops it: x, z = `fRand1_1() * 0.02f`, y = `fRand1_1() * 0.01f + 0.2f`; time 0 if `b`, else 150. In both the hand is emptied first.
  - 0x1b15c8 is a `setParent(holder, part, const cVec &, const cVec &)`, 0x1b1928 keeps 0x660 and 0x664 and clears 0x666; nobody reads 0x660 and 0x664 in the functions of the class that were read. Both have no name yet.
  - 0x26ab20(weapon, id) puts a weapon into the hand: `switch (id)` from 0x361 (87 cases) for place, angle and part 16; then `switch` over the kind of the enemy (0x21F, 0x209: as it is; 0x223 part 18, 0x279 part 16, others part 10, all three with x and angle y negated);
    `setParent`; `switch (id)` from 0x366 (19 cases) for the member: 0x366 0x1d04d0 and `field_0x6f0`, 0x369 0x1d0798 and `field_0x734`, 0x36D `field_0x6f4`, 0x375, 0x377, 0x378 `field_0x704`, others `m_pHandWeapon`.
    0x1d04d0 and 0x1d0798 of `cOmWeapon` set `m_Rno1` to 6 and 8, the other three to 0.
  - 0x26adf8(weapon, right): kinds 0x225 and 0x24D have their own place; part 10, with `right` part 16. 0x26af20(weapon, n): `switch (n)` with 11 cases, `default` = case 0. 0x26b1e8: gives up `m_pHandWeapon`, kind 0x279 by `SetBreak`, others by `setFall`.
  - 0x268068, 0x268dc8 and all of S36: not begun.
- State numbers of `m_Rno1` while it acts stand in the enum `ACT_...` of the class; 0x9A is the function 0x247b18.
- `getMotionFlag()` (0x276468) gives 0 or 2; all callers put it into a `u16`.
- `field_0x740`, 744, 748 are a `cEm63 *`, `cEm66 *`, `cEm6b *`, 0x74C and 0x750 `cEm6c *` (0x276228 calls 0x27d300, 0x27e950, 0x280db8, 0x283070 of these classes). 0x6EC, 6F0, 6F4, 6F8, 6FC, 700, 704, 708, 734 are all
  `cOmWeapon *` (0x1cf3a8). `setPos`, `setSuspend` and 0x275d68 wait for the headers of these classes; they are plain lists of calls.
- Read, not written yet: `setPos` (0x276228) copies the position to `*m_pPos`, 0x490 and 0xB0, then `calcParts`, `m_IK.InverseKinematics(this)`, `calcWorldParts`; then for each object that is there its "follow" function and `calcParts`, in this order:
  0x6EC, 6F0, 6F8, 6FC, 700, 704, 708, 734, 6F4 (0x1cf3a8), 70C (0x1c2378), 740 (0x27d300), 744 (0x27e950), 748 (0x280db8), 74C, 750 (0x283070).
  0x275d68: only for the kind 0x264 (`OBJ_ID_EM64`) and with 0x740 set: `return cEm63::0x27dd00() != 0`, else 0 (called by 0x139ff8, which reads the result).
- The "follow" functions 0x27d300, 0x27e950, 0x280db8, 0x283070 have the same code (also 0x279b20, 0x279ff0); 0x1cf3a8 begins alike. In `cEm6c`: 0x1580 the object it hangs on, 0x1584 the number of its part, 0x1590 the place relative to that part;
  it takes the rotation (0x100), 0x24C and the bit 0x10 of 0x250 from that object. The offsets in the three other classes are not read yet.
- `tools/card.py` finds the named functions of `cEm00` that are still assembly (`setPos`, `setSuspend`) only by address.
- 0x276618 and 0x2767e8 are the initialisation of two `static cVec` arrays at 0x585040 (7 places of the room, 0x242b68) and 0x5850b0 (the origin, seven users): write them with the first user.

## cEm00: how the states are written (all matched)
- **Drafts**: `tools/dk.sh python3 process/tools/em_draft.py 0x229268 ...` writes the draft of m2c with the members, names, constants and motions of `cEm00` put in (`scratch/d/ADDR.c`). Then only locals and jumps are left by hand.
- `flag = getMotionFlag();` with `u16 flag` stands before the numbers of the motion are read; `SetMotion(this, m_pData[n] + (u32)m_pData, m_pData[n + 1] + (u32)m_pData, 10, 0.0f, flag, 0)`.
  Is something stored between the load of `m_pData` and the call (`m_WorkI[0] = 15`)? Then `motion = ..; seq = ..;` (`u32`) stand in front of it. Level 5 has a sequence of its own: `if (CoreSave.getGameLevel() == 5) seq = ..;`.
- Time to turn: `m_WorkI[0]`; `scaleTurnTime()` (inline) is the `switch` with 0.75, 0.8, 0.9. `m_Rot.y += ang; m_Rot.y = Adjust_theta(m_Rot.y);`.
- `(field_0x3ac & SEQ_NEXT) && setNextAttack()` with `return;`, then the two `if` for `m_WorkI[3]` and `FLAG2_BEFORE_BLOW`: the end of most attacks. `field_0x3ac` holds what the motion marks: `SEQ_BLOW1`, `SEQ_BLOW2`, `SEQ_NEXT`.
- A `switch` whose arms end in the same call with another number: the call stands in each arm (`shoot(10, 0); break;`).
- `(u32)(kind - 0x250) < 2` is `kind == OBJ_ID_EM50 || kind == OBJ_ID_EM51`. A range test and then the default's body: the kinds stand in front of `default:`.
- `setAttack(damage, part, type, d, e)` both blows, `setAttack1`, `setAttack2` one of them (0x1870, 0x1884); `moveAttack()` switches them on; `ckAttackHit()` sets `m_IsAttackHit`.
- An absolute angle: `absF(ang)` (`turn.h`), in all states. The game negates into another register (`mov.s f3,f2; neg.s f3,f2`)? The variable is used once more behind the test: the next `Turn_dest` or a distance goes into the same variable (0x217560, 0x216760, 0x224a28).
- `if (level == 5) x = m_MotionSpeed * 0.6f; else x = m_MotionSpeed * 0.3f;`: both arms whole. The arm with the `b` in front of the other stands first in the source.
- `beq kind,0x21E; slti kind,0x21F; bnez default; beq 0x22F`: a `switch` with a third kind below that does the same as the default: `case OBJ_ID_EM00: default: .. case OBJ_ID_EM1E: case OBJ_ID_EM2F:` (0x216b58; which kind it is, nobody can see).
- `field_0x330 = m_WorkVec[0] * m_MotionSpeed;` and `m_StateVec * m_MotionSpeed` are the speed of a run or jump. The start of a jump: `x = 0; y = ..; z = ..;` of `m_StateVec` in this order, `m_WorkTime[0]` and `m_WorkI[0]` behind it.
- `setAttack` (a call) between `getMotionFlag()` and `SetMotion`: the numbers of the motion stand in the call of `SetMotion`; only plain stores between want `motion = ..; seq = ..;` in front.
- `tagEFF_PARAM param; param.field_0x40 = m_Scale.y;` is the group of stores at the top of 0x224a28 (the effects of a big enemy).
- `canAttackAtLevel()` (inline) is the `switch` over the level with `sltiu m_NearerNum, 2 / 3 / 3 / 100`; before `setNextAttack()` in the waiting and turning states.
- First third, open: `Move` 0x208be0 (99.42%, one instruction at another place) is parked with its notes; 0x21fd50 (14 KB): 99.55%, parked, one `switch` over the weapon is left; 0x214de0: 99.8%, parked.
- Two states of one object compared in one 64-bit test (`ld 0x2f0; and; li 0x8080 << 26`): `m_Rno0 == 2 && m_Rno1 == 2`; bits 32 to 39 are m_Rno0, 40 to 47 m_Rno1. `nor; beqz` on a sound block: `if (~blk)`. Pointers and numbers whose address is taken get their place at the end of the frame, behind all vectors.
- **`process/tools/em_short.py`**: write a state in the short form of `em_view.py` (`K 02 03: M38 BR`), it expands, compiles and prints only the rows that really differ. The order of work that matched 0x217980 and 0x218c48 (5 KB each) in 4 and 5 rounds:
  draft by `em_view.py`; the parts with vectors, `goto` and `temp_` once from the assembly; then compile. Lists of kinds that stand 2, 3 or 6 times behind one `case` in a draft (`K 65 65 65`): the same case with the same body in as many `switch`es of the function.
- **0x21a538 (`R1_attack`, 22.5 KB, state 21) in 8 rounds, 0x21fd50 to 99.5% in 8**: the attacks of all kinds. `em_view.py` now prints `L80; F2757; W50; A1(..) TURN;`, `em_short.py` takes them and `E13,14,3379;`. What the draft hides behind a `goto`, write
  out whole in every arm (`A(..); M99 L101; W50;`), also `m_WorkI[0]`, `m_WorkTime[1] = 30.0f` and `SetMotionEffect`: then the compiler joins them as in the game. Left after the first compile (96%):
  a store that stands behind the arms in the game stands in the arms (or the other way round, seen at which end the `b` goes); `effectId = 13; if (level 5) { 14; seq }` against `E` (the constant in the delay slot of the test);
  the order of `effectType`, `effectId`, `erase`, `pParent`; one random number of the function (`no`) or one of the block (`u32 type`): saved register against `a2`; the order of the kinds in the short switches is the order of the code.
  The number of cases of a `switch` over a weapon follows from its pivot: count (ranges twice) + 1, halved, is the place of the first test; cases that do the default's work are found this way.
- 0x20f3c0 (`R0_act`) is done: it runs the states by `m_Rno1` below 174 from `R1_act_func` (0x3bf1c8, `extern` until all states have their names; the numbers of the states can be read from it). `m_NearerNum`: how many of the others are nearer to the player.
- 0x20fbb8 (`R1_wait`) is done. A constant compared by `xori; beqz` though it is no `isKind`: `hasEffect = effectType != 1250; if (hasEffect)`. `motion = seq = m_pData[1007] + ..` (one number for both) is an `addu; daddu`, a draft shows only `motion`.
  States of waiting 0x2112f0 and 0x211c08: the draft of `em_post.py` is right but for these: `fabsf` is always `ang = Turn_dest(..); ang = absF(ang);` with one `ang` for the function; the `switch` of the second arm
  (`case X: case Y: case X: case Y:`) holds bodies that belong to both arms; angles are `20.0f * (PI / 180.0f)`; `searchRoute(goal, 1)`; a `goto` web behind the switch is one plain sequence of `if .. return;`.
- 0x20cd00 and 0x20da18 are done (each may answer a blow with another state: 10 or 18; 9, for `OBJ_ID_EM60` 10). What held them, to try first in the others with a 1 that is copied:
  `if (irand() % 6 == 0) { isOk = 1; } else { isOk = 0; }`, both arms written out, never `? 1 : 0` nor a plain `==`: the 1 of `case 1:` stays in a saved register and is copied (`daddu a1,s1; movn a1,zero,..`).
  The level is asked the other way round, `getGameLevel() >= 2` first; `xori` in front of the `movn` is a comparison with 3, none is `== 0`; a last block `isOk = 0` that only the table reaches: `default:` last.
- Tools, still open: `tools/rename_func.py --list` drops the ending `__5cEm00` of a name; the merged `em_draft.py` was run on one function only.
- **`em_draft.py` now shows the `switch`es** (`tools/switches.py` turns every tree of comparisons into a table for m2c), writes out joined ends of blocks, `setRno`, `setHp`. A draft of 1 to 2 KB is C++ but for the declarations; four of twelve
  matched at the first compile. What it cannot know: a chain `bne x,30; bne x,31; bne x,33` without `slti` is a row of `if`, not a `switch` (0x20dcf0).
- A `switch` with a table on an `s16` member: `lh` alone is a getter that gives `int` (`getNo46()`), the member itself gives `lhu; sll; sra`. The game has a table where ours has tests: equal cases stood with a body each (`case 3: .. case 4: .. case 5: ..`).
- The tables of the blows go up to 85: `case 28: case 44: case 48: case 54: case 82: case 85:` stand in front of the `default:` with the same body.
- `ang = Turn_dest(..); ang = absF(ang);` (0x224090) against `if (absF(ang) < x)` (0x224a28): in the first the result goes back into the variable.
- `field_0x186b` is the stage whose energy and damage count: `Sys.m_Stage`, in the arena and in an extra game `g_EmManage.field_0x5b4`. `m_Set.field_0x30` is the way an enemy starts (0 to 35), `field_0x76c` its rate of damage by kind and stage.
  Bits of `m_Set.m_Flag`, from `setup`: 1, 2, 4, 0x10, 0x20, 8, 0x40, 0x80 a weapon in the hand; 0x20000 no `setAlphaMode`; 0x80000 `StartAction`; 0x4000000 never, 0x8000000 always `FLAG_DEVIL`; 0x20000000 mirrored motions.
- State numbers for `m_Rno1`: 108 comes after an attack from far away, 0x69 blocks, 0x6F has blocked, 19 goes back to a place.

- **Second pass**: `process/tools/em_post.py 0xADDR ...` writes `scratch/f/ADDR.cpp`; `process/tools/em_batch.py scratch/f` compiles all of them in groups of 12, tells what does not compile and compares the rest;
  `em_batch.py scratch/f --put 0xADDR ...` puts what matches into the file. Both scripts keep what m2c wrote in `scratch/d/ADDR.raw`: then a second run over 60 functions takes seconds.
- What was left by hand in 26 states (0x23a138 to 0x24bf20): two `m_Flag |= ..` in a row (`lui 0x30000` is one); `motion = ..; seq = ..;` in front of `getMotionFlag()` or of the stores behind it, `motion` first;
  a `switch` over the kind whose arms are all equal (0x23d410); `case 0: break;` that is only seen as a `slti 2` (0x2457d0); `ang` used again later gives `neg.s f1,f0` (`ckClimbWall`);
  a test of three neighbouring kinds with two `slti` is a `switch`; `*R..` in a draft is a vector whose pointer nobody could read, `SCALAR` its number.
- `ArenaCenter` (0x5850b0) is `extern` until the destructor is C++; the definitions of it and of the seven places at 0x585040 wait in `process/parked/cEm00/static_init.cpp` (they match). The three `..ArenaEdge(ang)` keep him on the circle of 26 m around the middle.
- Near: `ckJumpUp` (90%, one more `absF` in the other form, the second `return 0` in front of the good case), 0x249960 (94%: the game keeps the address of `g_HeatSys` in a register, `lbu 0x10`).
- A static vector `= cVec(..)` and `(..)` differ in the initialisation: `sw $zero` for each 0 needs the first form.
- `pPl->m_Rno2` and `m_Hp` are read in the states that hold the player (0x235db8 to 0x2397c0): `setEscapeActBtn()` shows the button, `m_Pad[0].m_Push` takes 1 (buttons) or 4 (sticks) from `m_StateTimer`, `m_StateCount` frames he is moved by `m_FramePosDiff` of the player.

## cEm00: functions
address, size in bytes, what is visible

**S01**
- 0x201fa0 184: -
- 0x202058 628: in the table 0x4479d4; uses espSys::effDataRelease

**S02**
- 0x2022d0 23564: in the table 0x447a64; uses espSys::effDataRegist, cParts::setRotationOrder, cCoreSave::getGodItemNum, cCoreSave::getGameDifficulty

**S03**
- 0x207ee0 892: called by 1 here
- 0x208260 8: called by 1 here
- 0x208268 1520: called by 1 here; uses GetEm00CharIndex, SearchData, cModel::setTextureExchange, cModel::setupModel
- 0x208858 904: in the table 0x447a14; called by 1 here; uses cDamageManage::ReleaseDamageGive, cOmBase::dieCommon, ReleaseObj, cCollisionSolidManage::ReleaseUnit
- 0x208be0 5524: in the table 0x447a1c; uses cDamageManage::CkHitStop, Getplayer, Turn_dest, cCoreSave::addGameLevelPoint

**S04**
- 0x20a178 10576: called by 1 here; uses Getplayer, cSnd::SeCall, cHeatSys::AddHeatGage, cCoreSave::getGameLevel
- 0x20cac8 564: called by 3 here; uses Getplayer, irand, cCoreSave::getGameLevel
- 0x20cd00 1080: called by 3 here; uses Getplayer, cCoreSave::getGameLevel, irand
- 0x20d138 8: called by 3 here

**S05**
- 0x20d140 600: called by 3 here; uses Getplayer, cCoreSave::getGameLevel, irand
- 0x20d398 1660: called by 3 here; uses Getplayer, cCoreSave::getGameLevel, fRand0_1, irand
- 0x20da18 724: called by 1 here; uses Getplayer, irand
- 0x20dcf0 1936: called by 1 here; uses Getplayer, Turn_dest, irand, cCoreSave::getGameLevel
- 0x20e480 2692: called by 1 here; uses Getplayer, Turn_dest, irand, cSnd::SeCall
- 0x20ef08 1028: called by 1 here; uses Getplayer, Turn_dest
- 0x20f310 172: called by 1 here; uses cDamageUnit::SetDamageCollActive
- 0x20f3c0 2036: in the table 0x3bf1a4; uses cEmManage::DarkWorldCk, cCoreSave::getGameLevel, Getplayer, ChkLine

**S06**
- 0x20fbb8 4908: in the table 0x3bf1d4; uses irand, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x210ee8 1028: in the table 0x3bf1dc; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x2112f0 2324: in the table 0x3bf1e4; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, Getplayer
- 0x211c08 4096: in the table 0x3bf1cc; uses irand, moveMotion, Getplayer, cObjBase::addNullSpeed_Rotation

**S07**
- 0x212c08 1216: in the table 0x3bf1ec; uses Getplayer, moveMotion, cCamManager::setPartsCamera, cPartsCamera::SetParts
- 0x2130c8 1604: in the table 0x3bf1f4; uses irand, GetSeqSEBase, cSnd::SeCall, cGameObj::SetTgtTurn
- 0x213710 1940: in the table 0x3bf1fc; uses irand, GetSeqSEBase, cSnd::SeCall, cGameObj::SetTgtTurn
- 0x213ea8 1004: in the table 0x3bf204; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x214298 1336: in the table 0x3bf20c; uses Turn_dest, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x2147d0 1548: in the table 0x3bf214; uses Getplayer, irand, cGameObj::SetTgtTurn, moveMotion
- 0x214de0 3932: in the table 0x3bf21c; uses Rnd, irand, Getplayer, cGameObj::SetTgtTurn

**S08**
- 0x215d40 820: in the table 0x3bf224; uses irand, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x216078 1764: in the table 0x3bf22c; uses irand, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x216760 1016: in the table 0x3bf234; uses irand, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x216b58 1372: in the table 0x3bf23c; uses cCoreSave::getGameLevel, Getplayer, Turn_dest, Adjust_theta
- 0x2170b8 596: in the table 0x3bf244; uses cCoreSave::getGameLevel, Getplayer, Turn_dest, Adjust_theta
- 0x217310 588: in the table 0x3bf24c; uses cCoreSave::getGameLevel, Getplayer, Turn_dest, Adjust_theta
- 0x217560 1056: in the table 0x3bf254; uses Getplayer, Turn_dest, cGameObj::SetTgtTurn, moveMotion
- 0x217980 4808: in the table 0x3bf25c; uses Getplayer, Turn_dest, Adjust_theta, MtxInitRotY

**S09**
- 0x218c48 5580: in the table 0x3bf264; uses GetSeqSEBase, cSnd::SeCall, Turn_dest, cGameObj::SetTgtTurn
- 0x21a218 800: in the table 0x3bf26c; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation

**S10**
- 0x21a538 22552: in the table 0x3bf274; uses Getplayer, cCoreSave::getGameLevel, irand, Rnd

**S11**
- 0x21fd50 14112: in the table 0x3bf27c; uses irand, cCoreSave::getGameLevel, Getplayer, Turn_dest

**S12**
- 0x223470 632: in the table 0x3bf28c; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x2236e8 2472: in the table 0x3bf294; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x224090 2452: in the table 0x3bf29c; uses SetEffect, cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn
- 0x224a28 1764: in the table 0x3bf2a4; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x225110 1464: in the table 0x3bf2ac; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x2256c8 504: in the table 0x3bf2bc; uses Getplayer, Turn_dest, Adjust_theta, moveMotion
- 0x2258c0 1392: in the table 0x3bf2b4; uses cGameObj::SetTgtTurn, moveMotion, cCoreSave::getGameLevel, cObjBase::addNullSpeed_Rotation
- 0x225e30 920: in the table 0x3bf2c4; uses cCoreSave::getGameLevel, irand, Getplayer, cGameObj::SetTgtTurn
- 0x2261c8 648: in the table 0x3bf2cc; uses cCoreSave::getGameLevel, irand, Getplayer, cGameObj::SetTgtTurn

**S13**
- 0x226450 668: in the table 0x3bf2d4; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x2266f0 764: in the table 0x3bf2dc; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x2269f0 2736: in the table 0x3bf2e4; uses Getplayer, cCoreSave::getGameLevel, irand, Turn_dest
- 0x2274a0 524: in the table 0x3bf2ec; uses cCoreSave::getGameLevel, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x2276b0 1276: in the table 0x3bf2f4; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x227bb0 244: in the table 0x3bf2fc; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x227ca8 828: in the table 0x3bf304; uses irand, cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn
- 0x227fe8 716: in the table 0x3bf30c; uses irand, cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn
- 0x2282b8 528: in the table 0x3bf314; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x2284c8 1260: in the table 0x3bf31c; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cCoreSave::getGameLevel
- 0x2289b8 1120: in the table 0x3bf324; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x228e18 1100: in the table 0x3bf32c; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x229268 628: in the table 0x3bf334; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion

**S14**
- 0x2294e0 1244: in the table 0x3bf33c; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x2299c0 840: in the table 0x3bf344; uses Getplayer, ChkLine, MtxInitRotY, fRand1_1
- 0x229d08 1360: in the table 0x3bf34c; uses Getplayer, cGameObj::SetTgtTurn, cCoreSave::getGameLevel, moveMotion
- 0x22a258 416: in the table 0x3bf354; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x22a3f8 1236: in the table 0x3bf35c; uses Getplayer, Turn_dest, Adjust_theta, moveMotion
- 0x22a8d0 1036: in the table 0x3bf364; uses Getplayer, Turn_dest, Adjust_theta, moveMotion
- 0x22ace0 688: in the table 0x3bf36c; uses irand, cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn
- 0x22af90 964: in the table 0x3bf374; uses Getplayer, Turn_dest, Adjust_theta, Turn_dest_dir
- 0x22b358 1076: in the table 0x3bf37c; uses cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x22b790 588: in the table 0x3bf384; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x22b9e0 812: in the table 0x3bf38c; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x22bd10 1172: in the table 0x3bf394; uses irand, cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn
- 0x22c1a8 588: in the table 0x3bf39c; uses irand, cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn

**S15**
- 0x22c3f8 1996: in the table 0x3bf3a4; uses GetSeqSEBase, cSnd::SeCall, cGameObj::SetTgtTurn, moveMotion
- 0x22cbc8 3436: in the table 0x3bf3ac; uses GetSeqSEBase, cSnd::SeCall, cGameObj::SetTgtTurn, moveMotion
- 0x22d938 1720: in the table 0x3bf3b4; uses cCollisionSolidManage::SetActive, cGameObj::SetTgtTurn, Turn_dest, Adjust_theta
- 0x22dff0 1708: in the table 0x3bf3bc; uses cCollisionSolidManage::SetActive, cGameObj::SetTgtTurn, moveMotion, MtxInitRotY
- 0x22e6a0 836: in the table 0x3bf3c4; uses cCollisionSolidManage::SetActive, cGameObj::SetTgtTurn, Getplayer, MtxInitRotY

**S16**
- 0x22e9e8 3248: in the table 0x3bf3cc; uses cCollisionSolidManage::SetActive, cGameObj::SetTgtTurn, Getplayer, moveMotion
- 0x22f698 1096: in the table 0x3bf3d4; uses cCollisionSolidManage::SetActive, cGameObj::SetTgtTurn, Getplayer, MtxInitRotY
- 0x22fae0 5180: in the table 0x3bf284; uses fRand0_1, cCoreSave::getGameLevel, irand, Getplayer
- 0x230f20 648: in the table 0x3bf3dc; uses cGameObj::SetTgtTurn, Getplayer, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x2311a8 340: in the table 0x3bf4f4; uses GetSeqSEBase, cSnd::SeCall, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x231300 1984: in the table 0x3bf3e4; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation

**S17**
- 0x231ac0 2620: in the table 0x3bf3ec; uses Adjust_theta, cCoreSave::getGameLevel, Getplayer, Turn_dest
- 0x232500 3400: in the table 0x3bf3f4; uses cCoreSave::getGameLevel, irand, Getplayer, Turn_dest
- 0x233248 1264: in the table 0x3bf3fc; uses cCoreSave::getGameLevel, Getplayer, Turn_dest, Adjust_theta
- 0x233738 1692: in the table 0x3bf404; uses cCoreSave::getGameLevel, irand, Getplayer, cGameObj::SetTgtTurn
- 0x233dd8 1424: in the table 0x3bf40c; uses irand, cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn
- 0x234368 1680: in the table 0x3bf414; uses irand, Getplayer, cGameObj::SetTgtTurn, moveMotion

**S18**
- 0x2349f8 820: in the table 0x3bf41c; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x234d30 4232: in the table 0x3bf424; uses cCoreSave::getGameLevel, irand, Getplayer, sqrtf
- 0x235db8 980: in the table 0x3bf42c; uses Getplayer, cCoreSave::getGameLevel, cCollisionSolidManage::SetActive, moveMotion
- 0x236190 596: in the table 0x3bf434; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, moveMotion
- 0x2363e8 980: in the table 0x3bf43c; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, moveMotion
- 0x2367c0 1180: in the table 0x3bf444; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, moveMotion
- 0x236c60 308: in the table 0x3bf44c; uses Getplayer, cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x236d98 308: in the table 0x3bf454; uses Getplayer, cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x236ed0 420: in the table 0x3bf45c; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x237078 824: in the table 0x3bf464; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, moveMotion
- 0x2373b0 784: in the table 0x3bf46c; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, moveMotion
- 0x2376c0 12: -
- 0x2376d0 988: in the table 0x3bf474; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, irand

**S19**
- 0x237ab0 988: in the table 0x3bf47c; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, irand
- 0x237e90 260: in the table 0x3bf484; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x237f98 308: in the table 0x3bf48c; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x2380d0 764: in the table 0x3bf494; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, moveMotion
- 0x2383d0 996: in the table 0x3bf49c; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, SetMotionStep
- 0x2387b8 224: in the table 0x3bf4a4; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x238898 952: in the table 0x3bf4ac; uses Getplayer, cCoreSave::getGameLevel, cCollisionSolidManage::SetActive, moveMotion
- 0x238c50 704: in the table 0x3bf4b4; uses Getplayer, cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x238f10 812: in the table 0x3bf4bc; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, moveMotion
- 0x239240 812: in the table 0x3bf4c4; uses Getplayer, cCoreSave::getGameLevel, cCollisionSolidManage::SetActive, moveMotion
- 0x239570 292: in the table 0x3bf4cc; uses Getplayer, cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x239698 292: in the table 0x3bf4d4; uses Getplayer, cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x2397c0 968: in the table 0x3bf4dc; uses Getplayer, cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, moveMotion
- 0x239b88 1156: in the table 0x3bf4e4; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cCollisionSolidManage::SetActive
- 0x23a010 292: in the table 0x3bf4ec; uses Getplayer, cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x23a138 452: in the table 0x3bf734; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x23a300 1612 `cEm00::GetPlMotion`: in the table 0x41565c; uses Getplayer
- 0x23a950 384: in the table 0x3bf4fc; uses irand, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed

**S20**
- 0x23aad0 740: in the table 0x3bf504; uses moveMotion, Getplayer, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x23adb8 544: in the table 0x3bf50c; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x23afd8 1692: in the table 0x3bf514; uses GetSeqSEBase, cSnd::SeCall, irand, Getplayer
- 0x23b678 748: in the table 0x3bf51c; uses GetSeqSEBase, cSnd::SeCall, Getplayer, cGameObj::SetTgtTurn
- 0x23b968 3252: in the table 0x3bf524; uses irand, GetSeqSEBase, cSnd::SeCall, Getplayer
- 0x23c620 3564: in the table 0x3bf52c; uses irand, GetSeqSEBase, cSnd::SeCall, Rnd
- 0x23d410 340: in the table 0x3bf534; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x23d568 616: in the table 0x3bf53c; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed

**S21**
- 0x23d7d0 3804: in the table 0x3bf544; uses irand, SetEffectPos, cSnd::SeCall, cGameObj::SetTgtTurn
- 0x23e6b0 2424: in the table 0x3bf54c; uses irand, cCoreSave::getGameLevel, cGameObj::SetTgtTurn, moveMotion
- 0x23f028 1440: in the table 0x3bf554; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, Getplayer
- 0x23f5c8 932: in the table 0x3bf55c; uses irand, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x23f970 280: in the table 0x3bf564; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x23fa88 2752: in the table 0x3bf56c; uses MtxInitRotY, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed

**S22**
- 0x240548 2648: in the table 0x3bf574; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, ChkLine
- 0x240fa0 776: in the table 0x3bf57c; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, ChkLine
- 0x2412a8 596: in the table 0x3bf584; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x241500 1028: in the table 0x3bf58c; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x241908 784: in the table 0x3bf594; uses cCoreSave::getGameLevel, Turn_dest_dir, Adjust_theta, moveMotion
- 0x241c18 664: in the table 0x3bf59c; uses Turn_dest_dir, Adjust_theta, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x241eb0 1236: in the table 0x3bf5a4; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, ChkLine
- 0x242388 788: in the table 0x3bf5ac; uses Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x2426a0 480: in the table 0x3bf5b4; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x242880 740: in the table 0x3bf5bc; uses cCollisionSolidManage::SetActive, cCoreSave::getGameLevel, cSnd::SeCall, SetEffect
- 0x242b68 2208: in the table 0x3bf5c4; uses cCollisionSolidManage::SetActive, Getplayer, cGameObj::SetTgtTurn, moveMotion

**S23**
- 0x243408 1432: in the table 0x3bf5cc; uses cCollisionSolidManage::SetActive, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x2439a0 1536: in the table 0x3bf5d4; uses cCollisionSolidManage::SetActive, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x243fa0 1016: in the table 0x3bf5dc; uses cCollisionSolidManage::SetActive, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x244398 632: in the table 0x3bf5e4; uses cCollisionSolidManage::SetActive, KillEffect, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x244610 248: in the table 0x3bf5ec; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x244708 468: in the table 0x3bf5f4; uses cCollisionSolidManage::SetActive, cSnd::SeCall, Getplayer, cGameObj::SetTgtTurn
- 0x2448e0 1048: in the table 0x3bf5fc; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x244cf8 720: in the table 0x3bf604; uses cCollisionSolidManage::SetActive, moveMotion, Getplayer, cObjBase::addNullSpeed_Rotation
- 0x244fc8 1388: in the table 0x3bf60c; uses cCollisionSolidManage::SetActive, moveMotion, Turn_dest, Adjust_theta
- 0x245538 664: in the table 0x3bf614; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, cGameObj::SetTgtTurn
- 0x2457d0 584: in the table 0x3bf61c; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x245a18 1644: in the table 0x3bf624; uses cCollisionSolidManage::SetActive, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x246088 356: in the table 0x3bf62c; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x2461f0 380: in the table 0x3bf634; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x246370 364: in the table 0x3bf63c; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation

**S24**
- 0x2464e0 440: in the table 0x3bf644; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x246698 1664: in the table 0x3bf64c; uses irand, fRand1_1, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x246d18 552: in the table 0x3bf654; uses moveMotion
- 0x246f40 272: in the table 0x3bf65c; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x247050 452: in the table 0x3bf664; uses fRand1_1, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x247218 264: in the table 0x3bf66c; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x247320 616: in the table 0x3bf674; uses cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x247588 380: in the table 0x3bf684; uses Getplayer, cCamManager::setPartsCamera, cPartsCamera::SetParts, moveMotion
- 0x247708 232: in the table 0x3bf68c; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x2477f0 200: in the table 0x3bf67c; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x2478b8 28: -
- 0x2478d8 572: in the table 0x3bf694; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, cActionButton::set
- 0x247b18 836: in the table 0x3bf69c; uses Getplayer, cModel::getMeshPtr, cCamManager::setPartsCamera, cPartsCamera::SetParts
- 0x247e60 500: in the table 0x3bf6a4; uses ReleaseObj, SetEffect, cModel::getMeshPtr, moveMotion
- 0x248058 1756: in the table 0x3bf6ac; uses Getplayer, cGameObj::SetTgtTurn, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x248738 1480: in the table 0x3bf6b4; uses fRand1_1, Adjust_theta, MtxInitRotY, Getplayer
- 0x248d00 732: in the table 0x3bf6bc; uses MtxInitRotY, ChkLine, Rnd, Getplayer
- 0x248fe0 620: in the table 0x3bf6c4; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, KillEffect
- 0x249250 912: in the table 0x3bf6cc; uses fRand1_1, cCollisionSolidManage::SetActive, moveMotion, cObjBase::addNullSpeed_Rotation

**S25**
- 0x2495e0 396: called by 3 here; uses Adjust_theta, MtxInitRotY, Turn_dest_dir
- 0x249770 312: called by 1 here; uses Adjust_theta, MtxInitRotY, Turn_dest_dir
- 0x2498a8 180: called by 1 here; uses Adjust_theta, MtxInitRotY
- 0x249960 336: in the table 0x3bf6d4; uses Getplayer, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x249ab0 1096: in the table 0x3bf6dc; uses Getplayer, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x249ef8 436: in the table 0x3bf6e4; uses cCoreSave::getGameLevel, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x24a0b0 1124: in the table 0x3bf6ec; uses cCoreSave::getGameLevel, MtxInitRotY, Getplayer, moveMotion
- 0x24a518 592: in the table 0x3bf6f4; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x24a768 768: in the table 0x3bf6fc; uses moveMotion, cCoreSave::getGameLevel, irand, cObjBase::addNullSpeed_Rotation
- 0x24aa68 344: in the table 0x3bf704; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x24abc0 652: in the table 0x3bf70c; uses cCoreSave::getGameLevel, moveMotion, irand, cObjBase::addNullSpeed_Rotation
- 0x24ae50 964: in the table 0x3bf714; uses Getplayer, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x24b218 436: in the table 0x3bf71c; uses cCoreSave::getGameLevel, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x24b3d0 652: in the table 0x3bf724; uses cCoreSave::getGameLevel, Getplayer, cGameObj::SetTgtTurn, moveMotion
- 0x24b660 1284: in the table 0x3bf72c; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, irand
- 0x24bb68 564: called by 5 here; uses Turn_dest, ChkLine, MtxInitRotY
- 0x24bda0 380: called by 5 here; uses Turn_dest, Turn_dest_dir
- 0x24bf20 464: called by 1 here; uses ChkLine, MtxInitRotY
- 0x24c0f0 724: in the table 0x3bf1ac; uses KillEffect

**S26**
- 0x24c3c8 5812: in the table 0x3bf73c; uses irand, Turn_dest, GetSeqSEBase, cSnd::SeCall
- 0x24da80 5584: in the table 0x3bf744; uses irand, Turn_dest, GetSeqSEBase, cSnd::SeCall

**S27**
- 0x24f050 1512: in the table 0x3bf74c; uses GetSeqSEBase, cSnd::SeCall, cCoreSave::getGameLevel, irand
- 0x24f638 4768: in the table 0x3bf754; uses irand, Adjust_theta, cSnd::SeCall, GetSeqSEBase
- 0x2508d8 6040: in the table 0x3bf75c; uses irand, Turn_dest_dir, Adjust_theta, GetSeqSEBase

**S28**
- 0x252070 4052: in the table 0x3bf764; uses Turn_dest, Getplayer, Adjust_theta, cGameObj::SetTgtTurn
- 0x253048 3488: in the table 0x3bf76c; uses Getplayer, Turn_dest, Adjust_theta, cGameObj::SetTgtTurn
- 0x253de8 1636: in the table 0x3bf774; uses irand, cGameObj::SetTgtTurn, GetSeqSEBase, cSnd::SeCall

**S29**
- 0x254450 5028: in the table 0x3bf77c; uses irand, GetSeqSEBase, cSnd::SeCall, cGameObj::SetTgtTurn
- 0x2557f8 1720: in the table 0x3bf784; uses irand, GetSeqSEBase, cSnd::SeCall, fRand1_1
- 0x255eb0 2532: in the table 0x3bf78c; uses irand, GetSeqSEBase, cSnd::SeCall, cGameObj::SetTgtTurn
- 0x256898 3272: in the table 0x3bf794; uses irand, GetSeqSEBase, cSnd::SeCall, moveMotion

**S30**
- 0x257560 1000: in the table 0x3bf79c; uses irand, GetSeqSEBase, cSnd::SeCall, cDamageUnit::SetDamageCollActive
- 0x257948 1352: in the table 0x3bf7a4; uses irand, GetSeqSEBase, cSnd::SeCall, moveMotion
- 0x257e90 552: in the table 0x3bf7ac; uses irand, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x2580b8 2948: in the table 0x3bf7b4; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed, KillEffect
- 0x258c40 320: in the table 0x3bf7bc; uses moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x258d80 1144: in the table 0x3bf7c4; uses irand, GetSeqSEBase, cSnd::SeCall, cGameObj::SetTgtTurn
- 0x2591f8 848: in the table 0x3bf7cc; uses GetSeqSEBase, cSnd::SeCall, cGameObj::SetTgtTurn, moveMotion
- 0x259548 1340: in the table 0x3bf7d4; uses irand, GetSeqSEBase, cSnd::SeCall, cCollisionSolidManage::SetActive
- 0x259a88 2400: in the table 0x3bf7dc; uses fRand0_1, cCoreSave::getGameLevel, irand, GetSeqSEBase

**S31**
- 0x25a3e8 1332: in the table 0x3bf7e4; uses irand, GetSeqSEBase, cSnd::SeCall, moveMotion
- 0x25a920 592: in the table 0x3bf7ec; uses cCollisionSolidManage::SetActive, GetSeqSEBase, cSnd::SeCall, moveMotion
- 0x25ab70 592: in the table 0x3bf7f4; uses cCollisionSolidManage::SetPriority, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x25adc0 916: in the table 0x3bf7fc; uses cCollisionSolidManage::SetPriority, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x25b158 1100: in the table 0x3bf804; uses fRand1_1, moveMotion, cObjBase::addNullSpeed_Rotation, cObjBase::addNullSpeed
- 0x25b5a8 316: in the table 0x3bf80c; uses irand, moveMotion
- 0x25b6e8 772: in the table 0x3bf814; uses Turn_dest_dir, moveMotion
- 0x25b9f0 720: in the table 0x3bf81c; uses Getplayer, moveMotion
- 0x25bcc0 848: in the table 0x3bf824; uses Getplayer, cCollisionSolidManage::SetActive, cHeatSys::AddHeatGage, moveMotion
- 0x25c010 444: in the table 0x3bf82c; uses Getplayer, cCollisionSolidManage::SetActive, cHeatSys::AddHeatGage, moveMotion
- 0x25c1d0 1028: in the table 0x3bf834; uses Getplayer, SetMotionStep, cCollisionSolidManage::SetActive, moveMotion
- 0x25c5d8 596: in the table 0x3bf83c; uses Getplayer, cCollisionSolidManage::SetActive, cHeatSys::AddHeatGage, moveMotion
- 0x25c830 1164: in the table 0x3bf844; uses Getplayer, SetMotionStep, cCollisionSolidManage::SetActive, moveMotion
- 0x25ccc0 1016: in the table 0x3bf84c; uses Getplayer, SetMotionStep, cCollisionSolidManage::SetActive, moveMotion

**S32**
- 0x25d0b8 1472: in the table 0x3bf854; uses irand, GetSeqSEBase, cSnd::SeCall, moveMotion
- 0x25d678 1272: in the table 0x3bf85c; uses Getplayer, SetMotionStep, cCollisionSolidManage::SetActive, moveMotion
- 0x25db70 744: in the table 0x3bf864; uses Getplayer, SetMotionStep, cCollisionSolidManage::SetActive, moveMotion
- 0x25de58 1008: in the table 0x3bf86c; uses Getplayer, SetMotionStep, cCollisionSolidManage::SetActive, moveMotion
- 0x25e248 952: in the table 0x3bf874; uses Getplayer, SetMotionStep, cCollisionSolidManage::SetActive, moveMotion
- 0x25e600 396: in the table 0x3bf1b4; uses KillEffect
- 0x25e790 1392: in the table 0x3bf87c; uses irand, GetSeqSEBase, cSnd::SeCall, KillEffect
- 0x25ed00 1260: in the table 0x3bf884; uses irand, GetSeqSEBase, cSnd::SeCall, SetEffect
- 0x25f1f0 2088: in the table 0x3bf88c; uses cCollisionSolidManage::SetActive, KillEffect, cSnd::SeCall, SetEffect
- 0x25fa18 732: in the table 0x3bf894; uses Getplayer, cDamageUnit::SetDamageCollActive, moveMotion, cObjBase::addNullSpeed_Rotation
- 0x25fcf8 312: in the table 0x3bf89c; uses cDamageUnit::SetDamageCollActive, GetSeqSEBase, cSnd::SeCall, moveMotion
- 0x25fe30 1092: called by 14 here; uses cCoreSave::getGameLevel, irand, cEmManage::EntryEm, cDamageUnit::SetDamageCollActive

**S33**
- 0x260278 448: called by 1 here; uses irand, cEmManage::EntryEm
- 0x260438 536: called by 1 here; uses MtxInitRotY, fRand1_1, Adjust_theta, cEmManage::EntryEm
- 0x260650 152: called by 3 here
- 0x2606e8 424: called by 1 here; uses cCoreSave::getGameLevel, irand, cEmManage::EntryEm
- 0x260890 268: called by 1 here; uses cEmManage::EntryEm
- 0x2609a8 52: called by 49 here
- 0x2609e0 24: called by 7 here
- 0x2609f8 24: called by 7 here
- 0x260a10 288: called by 1 here; uses MtxInitRotY, MtxInverse
- 0x260b30 7200: called by 51 here; uses cDamageUnit::SetDamageCollOffset, cDamageUnit::SetDamageCollActive, cDamageGive::SetDmgGiveHitVecDir, cDamageGive::SetDmgGiveHitVec
- 0x262750 560: called by 20 here; uses cDamageUnit::SetDamageCollActive, cDamageUnit::SetDamageCollOffset, cDamageGive::SetDmgGiveHitVec
- 0x262980 144: called by 2 here; uses cDamageUnit::SetDamageCollRadius, cDamageUnit::SetDamageCollActive, cDamageGive::SetDmgGiveHitVec
- 0x262a10 148: called by 27 here

**S34**
- 0x262aa8 21948: called by 40 here; uses Getplayer, cEmManage::CkPlCatched, cCoreSave::getGameLevel, Turn_dest

**S35**
- 0x268068 924: called by 4 here; uses cCoreSave::getGameLevel, irand
- 0x268408 152: called by 1 here
- 0x2684a0 92: in the table 0x4479fc; uses cGameObj::isClip
- 0x268500 8: in the table 0x447a6c
- 0x268508 196: called by 1 here; uses SetEffectParts, KillEffect
- 0x2685d0 436: called by 1 here; uses cEmManage::DarkWorldCk, SetEffect, KillEffect
- 0x268788 1600: called by 1 here; uses SetEffect, KillEffect, cModel::getMeshPtr
- 0x268dc8 3320: called by 1 here; uses cModel::setTextureExchange, KillEffect, SetEffect, cModel::getMeshPtr
- 0x269ac0 140: called by 1 here; uses cModel::getMeshPtr
- 0x269b50 1220: called by 1 here; uses Getplayer, Turn_dest, Turn_dest_dir, Adjust_theta
- 0x26a018 488: called by 1 here; uses Getplayer, Adjust_theta, Turn_dest_dir
- 0x26a200 312: called by 1 here
- 0x26a338 156: called by 3 here
- 0x26a3d8 380: called by 1 here
- 0x26a558 220: called by 1 here; uses cModel::setTextureExchange
- 0x26a638 508: called by 5 here; uses CreateObj, GetSeqSEBase
- 0x26a838 256: called by 2 here; uses fRand1_1, cOm60::setThrow
- 0x26a938 244: called by 6 here; uses fRand1_1, cOm60::setThrow
- 0x26aa30 236: called by 8 here; uses CreateObj
- 0x26ab20 724: called by 3 here; uses cOmWeapon::setParent
- 0x26adf8 292: called by 1 here; uses cOmWeapon::setParent
- 0x26af20 708: called by 6 here; uses cOmWeapon::setParent
- 0x26b1e8 84: called by 33 here; uses cOmWeapon::SetBreak, cOmWeapon::setFall

**S36**
- 0x26b240 676: called by 4 here; uses Getplayer, fRand1_1, cCoreSave::getGameLevel, cSnd::SeCall
- 0x26b4e8 280: called by 1 here; uses Getplayer, Turn_dest, Adjust_theta, MtxInitRotY
- 0x26b600 996: called by 2 here; uses cSnd::SeCall, irand, CreateObj, fRand1_1
- 0x26b9e8 240: called by 2 here; uses CreateObj
- 0x26bad8 152: called by 2 here
- 0x26bb70 96: called by 2 here; uses cOmWeapon::SetBreak
- 0x26bbd0 508: called by 1 here; uses MtxInitRotY
- 0x26bdd0 284: called by 1 here; uses MtxInitRotY
- 0x26bef0 7184: called by 11 here; uses Getplayer, CreateObj, cCoreSave::getGameLevel, MtxInitRotY
- 0x26db00 1880: called by 7 here; uses Getplayer, CreateObj, cSnd::SeCall, Adjust_theta

**S37**
- 0x26e258 508: called by 1 here; uses cEm00::setGoto
- 0x26e458 300: called by 1 here; uses cEm00::setGoto
- 0x26e588 296: called by 1 here; uses Getplayer, cEm00::setGoto
- 0x26e6b0 240: called by 1 here; uses cEm00::setGoto
- 0x26e7a0 8: -
- 0x26e7a8 44: called by 3 here
- 0x26e7d8 432: called by 2 here; uses Getplayer, fRand1_1, cEm00::setGoto
- 0x26e988 156 `cEm00::setGoto`: in the table 0x4145ac; called by 7 here; uses cEm00::setAlphaMode
- 0x26ea28 40: -
- 0x26ea50 172: called by 2 here; uses cCollisionSolidManage::SetActive
- 0x26eb00 32: called by 1 here
- 0x26eb20 320: called by 1 here
- 0x26ec60 92: called by 1 here
- 0x26ecc0 16: -
- 0x26ecd0 364: called by 5 here; uses cSnd::SeCall, GetSeqSEBase, cCoreSave::getGameLevel
- 0x26ee40 288: called by 13 here; uses cCoreSave::getGameLevel
- 0x26ef60 380: called by 1 here; uses Turn_dest
- 0x26f0e0 60 `cEm00::ckDown`: in the table 0x4156e0
- 0x26f120 180: called by 14 here; uses cSnd::SeCall, irand
- 0x26f1d8 40: called by 35 here
- 0x26f200 184: in the table 0x447a8c
- 0x26f2b8 52: in the table 0x447a94
- 0x26f2f0 20: in the table 0x447a9c
- 0x26f308 16: -
- 0x26f318 16: in the table 0x447aac
- 0x26f328 332: called by 4 here; uses Getplayer, ChkLine
- 0x26f478 3300: called by 1 here
- 0x270160 468: called by 1 here
- 0x270338 668: called by 1 here; uses MtxInverse
- 0x2705d8 1692: called by 141 here; uses Getplayer, cCoreSave::getGameLevel, irand, getItemNumInRoom
- 0x270c78 136: called by 16 here
- 0x270d00 176: called by 3 here; uses Getplayer
- 0x270db0 916: called by 5 here; uses Getplayer, MtxInitRotY, MtxInverse, ChkLine
- 0x271148 332: called by 2 here; uses Getplayer, Turn_dest
- 0x271298 376: called by 1 here; uses Getplayer, Turn_dest

**S38**
- 0x271410 160: called by 1 here; uses EmClothInit
- 0x2714b0 56: called by 1 here
- 0x2714e8 44: called by 1 here; uses EmClothMove
- 0x271518 696: called by 2 here; uses Getplayer, MtxInitRotY, fRand1_1
- 0x2717d0 64: called by 3 here; uses SetEffectPos
- 0x271810 1692: called by 1 here; uses Getplayer, cSnd::SeCall, SetEffect, irand
- 0x271eb0 1724: called by 3 here; uses MtxInitRotY, Turn_dest_dir, ChkLine, Adjust_theta
- 0x272570 20: in the table 0x447aa4
- 0x272588 256: called by 1 here; uses Getplayer, cEm00::setGoto
- 0x272688 112: called by 1 here
- 0x2726f8 1756: called by 1 here; uses MtxInitRotY, cModel::getMeshPtr
- 0x272dd8 1112: called by 1 here; uses ChkLine, Adjust_theta_vec, MtxInitTransVec, MtxMulRotVec
- 0x273230 1020: uses cCoreSave::getGameLevel
- 0x273630 12: called by 3 here
- 0x273640 56 `cEm00::CkDevilEvent`: in the table 0x4146e4
- 0x273678 128 `cEm00::setSitChair`: in the table 0x4144e0
- 0x2736f8 76: called by 1 here; uses cEmSetParam::updateSetDataFlag
- 0x273748 532: called by 1 here
- 0x273960 724: called by 4 here; uses Getplayer, MtxInitRotY, ChkLine, cEm00::setGoto
- 0x273c38 236: called by 4 here; uses ChkLine
- 0x273d28 8 `cEm00::setAlphaMode`: in the table 0x4148c4; called by 2 here
- 0x273d30 392: called by 4 here; uses irand, cEmManage::CreateItem
- 0x273eb8 40: -
- 0x273ee0 40: -
- 0x273f08 144: called by 1 here; uses cModel::setTextureExchange, cModel::getMeshPtr
- 0x273f98 124: called by 1 here; uses cModel::setTextureExchange
- 0x274018 188: called by 2 here
- 0x2740d8 104: called by 10 here
- 0x274140 16 `cEm00::setNoLost`: in the table 0x4151f4; called by 1 here
- 0x274150 228: called by 5 here
- 0x274238 636: called by 9 here; uses cCoreSave::getGameLevel, fRand0_1, cSnd::SeCall
- 0x2744b8 40: -

**S39**
- 0x2744e0 2100: called by 5 here; uses irand, GetSeqSEBase, cSnd::SeCall
- 0x274d18 380: called by 1 here; uses Getplayer, Turn_dest_dir, Adjust_theta
- 0x274e98 180: called by 7 here
- 0x274f50 152: called by 2 here
- 0x274fe8 480: called by 18 here; uses irand
- 0x2751c8 40 `cEm00::setR302Switch`: in the table 0x413d30
- 0x2751f0 280: called by 1 here; uses ChkLine, SetEffectPos, cSnd::SeCall
- 0x275308 728: in the table 0x447a2c
- 0x2755e0 84 `cEm00::setDevilFlag`: in the table 0x414a14
- 0x275638 20 `cEm00::setDevilEventFlag`: in the table 0x414354
- 0x275650 20 `cEm00::ckBananaDance`: in the table 0x413aa8
- 0x275668 544: called by 1 here
- 0x275888 240: called by 5 here; uses MtxInitRotY, ChkLine
- 0x275978 1004: in the table 0x447a34; uses Getplayer
- 0x275d68 60: -
- 0x275da8 744: called by 2 here; uses cCollisionSolidManage::ReleaseUnit, cCollisionSolidManage::CreateUnit, cCollisionSolidManage::CreateSphere, cDamageManage::CreateDamageTake
- 0x276090 48: -
- 0x2760c0 236 `cEm00::offSunglass`: in the table 0x413cc4; uses cModel::getMeshPtr, cCoreSave::getGameLevel
- 0x2761b0 28 `cEm00::setR608EventEnd`: in the table 0x413454
- 0x2761d0 36 `cEm00::setEm65Separate`: in the table 0x414780
- 0x2761f8 20 `cEm00::setNeckMoveOff`: in the table 0x413940
- 0x276210 24 `cEm00::setNeckMoveOn`: in the table 0x413c04
- 0x276228 572: in the table 0x447a3c; uses cModel::calcParts, IK::InverseKinematics, cModel::calcWorldParts
- 0x276468 16: called by 169 here
- 0x276478 412: called by 2 here
- 0x276618 364: called by 1 here
- 0x276790 80: in the table 0x4479cc
- 0x2767e0 8: in the table 0x447a7c
- 0x2767e8 32: in the table 0x3fc8ec
- **Last third**: all states from 0x257560 to 0x25fcf8 are written but 0x2580b8 (2,400 bytes), 0x25e600 (the call through the table), 0x25f1f0 (he dies). Then 0x24f050 to 0x256898, the small functions from 0x26e258 on.
  `em_draft.py` (pass `hurt`) alone gives these states nearly complete, `em_post.py` leaves more by hand here. What was left: a `goto` into another arm (write the arm out); `SetMotion` numbers in the order motion, seq;
  `case OBJ_ID_EM00:` in front of `default:` when the jump table begins at 0x200; equal arms that stand apart in the table stay apart (`case 5:` with the value of `case 4:`); `setHp(0)` for a compare of 0 with `m_HpMax`;
  `if ((wall = f()) == 0 || wall >= 3)` where the local first folds the two tests; `f32 z = v.z;` in front of `capVu0Atan2(v.x, z)`; a pointer in an `if` of its own (`if (m_pDamageTake) { cGameObj *pHit = ..; if (pHit)`).
- Fast tries: a file in `scratch/` with the head of `cEm00.cpp` and only the functions at work, `try.py scratch/x.cpp --image main -f ..`: 8 seconds, the whole file takes more than two minutes.
- 0x25fe30 (makes another enemy; the pattern is `createEm20`, `createEm0F`) and 0x268068 are read, not written.
- **Small functions from 0x26e258**: written but `setGotoAwayDanger`, `ckSeePlayer` (`process/parked/cEm00/`, 98 and 90%), 0x2705d8, 0x2744e0 (the drafts of `em_draft.py` / `em_post.py` for both are near: plain lists of cases), 0x26db00.
  What decided: `y = absF(y); if (y > x)` for `mov.s b,a; neg.s b,a`; `if (m_Flag & 2) return true; return false;` for `andi; sltu` of a low bit; two early `return 0;` and `return 1;` last for `ckDown`;
  a number by level is stored in the member in each arm (`m_AngerTime = 150; break;`) when equal arms stay apart; `ang *= 0.5f;`, `rate -= 0.5f;` as statements of their own.
- Three functions 0x2dc260, 0x2dc390, 0x2dc5e0 show buttons of the player for an enemy behind him, in front of him; 0x2db6d0 gives the height of the ground below a place. They still need names in their file.
- The states 0x24f050 to 0x256898 are not begun by hand; of their drafts 0x2557f8, 0x255eb0 and 0x253de8 have the fewest open lines.
- **Second third, 30 states from 0x22af90 to 0x245a18 matched in one session** (drafts, one round by cause, a second by `--diff --short`). What was left by hand, in this order of frequency:
  jumps back into another arm (write the arm out); the end behind the `switch` that the draft copies into the cases; `*m_pPos += X * m_MotionSpeed` (`em_vec.py` says which X); equal arms of `switch (getGameLevel())` that need a body each when the game has a table;
  `case 0:` in front of `default:` when a table begins at 0; the order of two stores is the reverse of the source; `v / m_WorkTime[0]` behind `m_WorkTime[0] = 22.0f` (the constant comes late); `x = absF(x)` as a statement of its own;
  a flag that is set by several tests: `isEnd = 0; if (flag) { isEnd = 1; }`; a clamp `hp -= damage; if (hp <= 0) { hp = 0; } setHp(hp);` with `int hp`; the arms of a small `switch` in the order `case 4: .. case 5: .. default:` (0x2367c0).
- Names of the states: `R1_catchNN` of `cEm00` holds the player while the player is in `R1_catchedNN` of `pl00` (0x234d30, state 75, chooses the pair by kind); `m_Rno1` is the place in the table 0x3bf1c8.
- `process/tools/em_vec.py 0xADDR` prints the vector operations in words; `em_post.py` now writes counters of time, `normalize()`, matrices and pairs of motion and sequence.
- `field_0x568` of `cEmManage` is the partner that `OBJ_ID_EM1C` waits for, `m_StateWork` that of `OBJ_ID_EM08` (0x241500: both wait until the other is dead, then state 117); 0x241908 is the third, it waits for both or for a time by level.
- What was left by hand in 11 of them (0x22d938 to 0x24b660), beside the list above: `c1 0x504` behind a distance is `dist = fpuSqrt(..); dist -= 3.0f;` (two statements); a matrix and a vector next to each other in one arm: `sceVu0ApplyMatrix(pos, mtx, pos)`;
  a row of `getKindEmNum`: `num = ..; num += ..;`; `motion = ..; seq = ..;` stand in front of a change of `m_Rot.y`; `lui 0xBF06` with `add.s` is `m_Rot.y += -PI / 6.0f`; a store that both arms end with stands in both when the game loads its number twice;
  vectors that only one arm uses are declared in it (else their `sqc2 $vf0` moves the first statements); `func_00248738` and `func_00248058` (now `R1_step`, `R1_waitAndStep`) repeat each other.
- `R1_rest` (0x23aad0): a value counted up in its own register is two statements, `hp = m_Hp; hp += 1;`, not `hp = m_Hp + 1;`.
- 0x249960: the game has `&g_HeatSys` whole in a register in front of the load (`lui; addiu; lbu 0x10`); in all other places this comes from a second use of `g_HeatSys` near it. 0x249ab0, its neighbour, reads `g_HeatSys.m_HeatMode` plainly and matches.
- **States 0x24f050 to 0x256898**: 0x24f050, 0x253de8, 0x256898 are written; parked with one small thing left 0x252070, 0x253048, 0x2557f8; open 0x24f638, 0x2508d8, 0x254450, 0x255eb0. Parked with its reason: 0x25e600.
  What the drafts get wrong here, each proven: a `switch (irand() % 5)` with `default:` first has a table, so `case 0: default:`; with `% 3` the order is `default: case 0:`, 1, 2; the table of the kinds goes to 0x27E: `case OBJ_ID_EM7E:` in front of `default:`;
  `0x226, 0x20F..0x211, 0x270..0x274` is the `switch` with SE 0x1E, the default is 0x2B and 0x2E; `unk34` of `m_pDamageTake` is `m_pHitObj`; a value set by `m_Rno3` with the zeros around it (`y, z, w, x`) stood whole in both arms;
  `int no = m_Rno3; if (m_IsMirror) no ^= 1;` (an `int`, not `u8`) gives the `movn`; `m_WorkVec` has a third element at 0x5E0.
  The first moves by kind at the top (0x2580b8): the bodies stand in the order of the code, not of the numbers. `SET_EM_DATA` is filled x, z, y; flag, 0x30, 0x28, 0x31, 0x2c in `createEm0F`.
- **Last third, done in this round**: `R1_dieVanish`, `createDevil`, `createGroundBlow`, `callVoice`, `setNextAfterAttack`, 0x268068. Four of them matched after reading the jump table first: the order of the bodies in the game is the order of the `case`s.
  A `(flag & 0x8000)` of the save that is `lbu 0x15; dsrl 7`: an inline function that returns `(m_Flag & flag) != 0` as `int`. `sltiu` against a small number behind a getter: the getter returns `u32` (`getItemNumInRoom`).
- **States 3, 4, 8, 10 of the last third are done** (`R1_damageBlowBack`, `R1_damageBlowFar`, `R1_damageLaunch`, `R1_damageSlam`; 18 KB in one session), also `R0_damage` and `R0_die`: they run the states of `R1_damage_func` (0x3bf738) and `R1_die_func` (0x3bf878). What decided:
  the bodies of `switch (irand() % 3)` stand `default: case 0:`, 1, 2, and each of them is there although two are equal; `jr` with `lw a1,0x304` in its delay slot before a pair of motions: the case in front of it has no `break`, its numbers are lost (`case OBJ_ID_EM0F..` of `R1_damageLaunch`);
  `if ((wall = ckHitWall()) == 0 || wall >= 3)` with `u32 wall`; a level `slti 5; slti 2`: `case 1: break;` stands there; a table up to 0x27E: `case OBJ_ID_EM56: case OBJ_ID_EM7E: default:`; a call, then the same test again: two `if` in a row, not one;
  a branch that ours has twice at the end of a `switch` over kinds: `default:` first (`em_short.py --variants` with all orders of the arms shows it in one call).
- Still open in the last third: 0x253048, 0x2557f8 (parked, 98.8 to 99.9%), 0x268dc8 (parked, 98.6%), `createBomb`, `setGotoAwayDanger` (98%), `ckSeePlayer` (90%), 0x271810, 0x271eb0 and the parked small ones behind it.
- **`moveAttack` and `shoot` are done** (14 KB, from the drafts of `em_post.py` in 6 and 7 rounds). What decided: vectors that are made behind the first test are declared in the block of the `if`;
  a `switch (part)` with a table from 0 has `case 0: default:`; `beq 1; beqz; beq 2` (no `slti 2`) is a `switch` on a `u32`; each `cParts *pParts = getParts(n);` in the block of its `case` (one variable for all moves it to `$a1`);
  a constant part that stands in a register (`li a0,4; slt v1,a0,v0`) is `parts = 4; getParts(parts)`; two rates by level: `if (level == 5) { speed *= 0.8f; } else { speed *= 0.5f; }`.
  In a `switch` over kinds look where each arm goes: an arm whose end is merged with the end of the function is `return;`, not `break;` (0x268dc8).
- **`setNextAttack` is done** (22 KB in one session). `process/tools/em_tail.py 0x262aa8` (new: copies the joined ends before m2c sees them) gives the whole function as a flat list in 1,700 short lines; written out from it 73% at the first compile, then 10 rounds.
  What decided: each exit is `setRno(..); field_0x16e0 = 300; return 1;` in this order; two arms with one `return 1;` behind them (`if (..) { setRno(..); } else { setRno(..); } return 1;`) are seen by a jump to the four stores without `li v0,1`,
  a `return` in each arm by the jump to those with it; one variable `range` and one `angRange` for the function; `x = 450.0f; break;` in every `case` though all are equal (a table with one target).
- Still open in the last third: 0x252070, 0x253048, 0x2557f8 (parked, 98.8 to 99.9%), `moveAttack`, 0x268dc8, `createBomb`, `shoot`, `setGotoAwayDanger` (98%), `ckSeePlayer` (90%), 0x271810, 0x271eb0 and the parked small ones behind it.
- `MtxInitRotY(mtx, Adjust_theta(..))` makes the address of the matrix before the inner call and keeps it in a saved register (it is then used again far below): where the game has `addiu a0,sp,X` anew, the angle is a local of its own,
  `dir = Adjust_theta(..); MtxInitRotY(mtx, dir);` (0x22cbc8, 0x22e6a0, 0x22f698).
- A tree with `slti 0x363; bnez default` in front of `beq 0x363` and a shared `beq; b default`: the default's body stands twice in the source, `default: case 0x361: body` first and `case 0x368: body` last (`R1_swingWeapon`).
- `m_Rot.y += ang; m_WorkTime[0] -= ang;` in this order, `ang` declared in the block of each `case`.
- `switch (irand() % n)`: `case 0: default:` with one body, first, then 1, 2, 3 (a draft shows the default behind them, or without `case 0`); `process/tools/em_norm.py` puts it right. Both states with 40 motions
  (`R1_taunt`, `R1_tauntFar`) matched by that alone. A table over the kinds that begins at 0x202: `case OBJ_ID_EM02: case OBJ_ID_EM03:` in front of the outer `default:`.
- `m_StateVec = a - b` and a step: `pos = m_StateVec * 0.1f * m_MotionSpeed; *m_pPos += pos; m_StateVec -= pos;` with one `pos` for the function; `start`, `end`, `hit` of a `ChkLine` in the block of the `if`.
  Two vectors turned by one matrix: `start *= mtx; end *= mtx;` when the game makes their addresses anew, `sceVu0ApplyMatrix(pos, mtx, pos)` when it keeps them.
- 0x5368d4a1 is `999999.9f * 999999.9f`; the factor 0.007352941 of a jump is `1.0f / 136.0f`.
- An angle to one side and the other: `m_WorkTime[0] = m_Rot.y + PI / 4.0f;` and `m_Rot.y + -PI / 4.0f` (not `- PI / 4.0f`), then `Adjust_theta` in both arms (`R1_turnBlow`).
- A blow with a level: `m_WorkTime[2] = 16.0f; if (level == 5) { m_WorkTime[2] = 13.0f; }` here, both arms written out in `R1_pairSwing`: `bnel` with the first store in its delay slot is the second form.
- **The second third is done** but for 0x249960 and `ckJumpUp` (both parked): `R1_strikeBack`, `R1_guardHit`, `R1_pairRush`, `R1_reachForPlayer`, states 23 (0x22fae0) and 69 (0x232500), 22 KB, each in one to four compiles from the draft in the short form. What decided:
  a flag of the motion with a branch in place of `movn`: `if (m_IsMirror) { flag &= ~2; } else { flag |= 2; }` (`idioms/flow.md`); two values with a wrong saved register each: the order of their two first statements (`effectType` in front of `effectId`),
  or the last statements of an `if` / `else` stand in both arms (`blend = 10`); a level `slti 5; slti 2`: `case 1: break;` in front; `blez; slti 3; slti 6`: `case 1: case 2: default:` first, then `case 3: case 4: case 5:`;
  `li 1; movz; ..; movz` over `m_Rno0`: `isEnd = 0; if (m_Rno0 != 0) isEnd = 1; if (m_Rno0 == 0 && m_Rno1 == 64 && m_Rno2 >= 8) isEnd = 1;`; one number for motion and sequence: `motion = seq = ..`.
- States 0 and 1 of `R1_damage_func` are done (`R1_damageLight`, `R1_damageHeavy`). From the end of the file only the parked small ones are open, downwards from `setPos`: `offSunglass`, `getLockOnPos`, `ckFrontWall`, `setSuspend`, `setNextAfterDamage`, `ckR403Pair`, `checkFall`,
  `setGotoPlayerSide`, `CkDevilEvent`, 0x271eb0, 0x271810; not begun from this side.
- **Nothing of 0x24c3c8 to the end is untouched any more**. The best of the parked ones by size, each with one small thing left: 0x252070 (4 KB, 5 registers), 0x253048 (3.5 KB, one store), 0x268dc8 (3.3 KB, one instruction), 0x2557f8 (1.7 KB, 5 registers).
  `permute.py` has not finished on any of them: begin with it, file = head of `cEm00.cpp` up to the first `/* ----` + the parked function, `--image main --minutes 5`.
- `R1_damageLight`, `R1_damageHeavy`: each arm of the `switch` over the kinds holds the whole end (`if (irand() & 3) { blend = 10.0f; .. }`), the compiler joins them. An arm that lacks its `break;` in front of an equal one loses its own copy.
- 0x22fae0 (state 23) and 0x232500 (state 69) still have no name. Both are attacks by kind; state 23 is taken by `OBJ_ID_EM56`, `OBJ_ID_EM7E` at 2 to 5 m from the player (nearer: 22), state 69 by 0x268068.
- `cEm00`, not begun and still open for the owner of `cEm00.h`: the leftover behind `getDamageTake__5cEm00`
  (two extra words from the source: an unused function of ours), a name for 0x20da18, the kind 0x65 in the first turn `switch` that `em_post.py` misses.
- **15 of the parked ones are done** (27 December 2026), most in one or two compiles. What decided, in this order: each failed test has its own `return 0;` and the good case stands last (`ckR403Pair`, `ckJumpUp`, `CkDevilEvent`); a whole block written in every arm, never shared
  (`setGotoPlayerSide`, the effect in `setDamageEffect`); the four `m_Rno` stores written out in place of `setRno(..)` when `li v0,1` of the return stands between them, `m_MutekiTime` behind them; a number chosen by a `switch` goes into a local (`f32 z;`) and the vector is filled behind it (0x253048);
  vectors filled by single members, not by `set()`, before `*= mtx` (`ckFrontWall`); `SetEffectParts` returns `int` (0x2557f8: two registers changed places behind the call).
- A fast loop for one function of `cEm00`: `try.py scratch/h.cpp --image main -f FUNC --variants V.cpp`, where `h.cpp` is the head of `cEm00.cpp` up to the first `/* ----`: 2 s per version in place of 15.
- Open in `cEm00` now: `setup`, `ckDamage`, 0x252070, 0x268dc8, `offSunglass`.
- What decided the large ones (27 December 2026): `Move` a constant condition around ChkHit and all behind it; 0x214de0 `flag |= 0x40;` as a statement; 0x21fd50 the default body first and `case OBJ_ID_OM68:` with the same body again; `ckHitWall` (0x271eb0)
  the full `setRno(this, 1, 3, 2, 1)` in the `if` in place of `m_Rno2 = 2` alone; `createBomb` a test that takes the hand by reference.
- `dispHands` (0x268dc8) without a FAKE: one `int isDisp` for the whole function, set to 1 in front of the tests of each hand, `if (isDisp)`; in `cEma6::dispHands` `isMirror()`, an inline function that gives 1 or 0. The cause of both is the 1 that is still in a register.
- **`cEm00.cpp` is whole (31 December 2026)**, code and data. Its `.data`: the four tables of the states, then a 30 and a 0 that nothing uses (`UnusedTime`, `UnusedNo`; the compiler writes unused `static` variables of the file). One leftover without a source: `27bd0050` behind `createEm1F`.

## cEm00: names, what is done and what is not (1 January 2027)
- Done: all flags (`FLAG_`, `FLAG2_`, `SEQ_`, `SET_FLAG_`), `m_Set.m_AppPattern` (`APP_`), the numbers of the blows (`eDamageNo`, `cDamageUnit.h`), the variants that other states ask for (`R3_`), every member that is used.
- `field_0x754` is only cleared and released, `SET_FLAG` 0x40000 is set (`createEm1f`) and never read, `m_DamageNo` 1 to 6, 10 to 18, 25, 45, 49, 52, 53 have no use of their own: they keep their numbers.
- `m_Rno2` keeps its numbers on purpose: it counts the steps of one state (`m_Rno2++` and the next `case`), it means something else in each of 219 switches. The other values of `m_Rno3` are chosen and read inside one function.
- Done too: the joints (`manParts.h`, `PARTS_EMxx_...`), the places of the weapons, the levels, the second parameter of `setAttack` (`BLOW_...`; what is left of it are boxes that differ only in size), the files of objects and textures in `m_pData` (`DATA_...`).
- Done: the first parameter of `shoot` (`SHOT_...`), the places of blows used twice or more (`BLOW_...`), the numbers by which an effect is ended (`EFFECT_NO_...`). The `eEffId_..` stay: the same number means another effect in each file.
- Done: the motions that are used in five places or more, `DATA_MOT_...` and their marks `DATA_SEQ_...`, and the files of effects `DATA_EFF_...`. Each motion was also looked at as a picture (the `mtb3` data of `em00.dat` on the joints of its first model).
  The others (about 3350 numbers, in one to four places each, chosen in a state by kind) keep their number: their neighbours in the `switch` say what they are.
