# `cManager.h`, `cCollisionUnit.h`, `cDamageUnit.h`

- Read from the code, no source file yet: units `cCollisionUnit` (0x2b8990) and `cDamageUnit` (0x1fc7c8). Members, slots and arguments are read; return types: `int` where the callers test it.
- All inline functions of the shapes and of `cCollisionManager` have a body, so no unit has to give their virtual tables: `check_headers.py` compiles only a few of them and prints OK. It does not mean that all match.
  Compared with a scratch file that makes one of each shape (`new (p) cCollisionShapeBox(m, a, b)`, ...) and `try.py --all`; what does not match yet:
  - `getSize()` of `cCollisionShape` and `cCollisionShapeRectbox`, `updateCenter()` of the latter: the game copies the vector in place (`lqc2`, `sqc2`); they wait for the copy constructor in `vec.h` (part A1).
    `updateCenter()` then likely is `cVec center(...); m_Center = *m_pWorldMtx * center;` with an operator that returns a `cVec` (one more copy than now).
  - `updateBoundRadius()` of `Line`, `Box`, `Rectbox`: everything but `nop; nop` in front of `sqrt.s` (`compiler.md`, padding). `Line` shows as a match in some files: by chance.
- The constructors of `Capsule`, `Line`, `Point`, `Box` and their `m_Type`: made nowhere, a guess.
- `cManager`: the destructor is inline and empty (`~cCollisionManager` has only its table); the constructor of `cCollisionManager` passes `sizeof(cCollisionUnit)` and `RELEASE_LATER`: matches, as do its destructor and `construct`.
- `cCollisionUserData::Entry`, `cDamageColl`: names of ours, the game has no type information for them.
- The functions 0x2bb040 to 0x2bb3f0 (`cCollisionUserData`, `cCollisionShape`) stand in the unit `cPadVib` in `config/units.csv`: its start looks too early, not checked.
- `cDamageUnit::m_Flag`, `cDamageTake::m_TakeFlag`, `cCollisionShape::m_Flag` are read like bit fields (`lwu` or `lbu`, `dsra`, `andi`), but cleared as a whole: probably a union with bit fields. Try it with the first function that reads a bit.
- 0x1fcf20 `checkHit`: `m_Flag` bit 0 of either side lets the blow through walls (`ChkLine` is left out); `D_003BF190`, `D_003BF194` are the frames of `setHitStop` for the player's blow and for one at him.
- `ZeroVec` belongs to the file `objId` (0x3078e0): its declaration should move to a header `objId.h`. `cEvent.h` includes `cCollisionUnit.h` only for it, and every room gets the warnings of `updateBoundRadius` and `updateCenter` with it.
