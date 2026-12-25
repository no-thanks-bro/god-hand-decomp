# `cManager.h`, `cCollisionUnit.h`, `cDamageUnit.h`

- Read from the code, no source file yet: units `cCollisionUnit` (0x2b8990) and `cDamageUnit` (0x1fc7c8). Members, slots and arguments are read; return types: `int` where the callers test it.
- `check_headers.py` still shows for `cCollisionUnit.h`:
  - `getSize()` of `cCollisionShape` and `cCollisionShapeRectbox`: the game copies the whole vector in place (`lqc2`, `sqc2`), so the copy constructor `cVec(const cVec &)` in `vec.h` has to be inline.
  - order of destructor and type function of `cCollisionShapeLine`, `Box`, `Rectbox`: their `updateBoundRadius` (0x2ba878, 0x2ba998, 0x2bab30) and `updateCenter` (0x2babd0) are inline in the
    class too and have no body yet. They need `capVu0LengthSq`, `sqrtf` as an inline length (not `capVu0Length`) and matrix times vector, which returns a `cVec`.
  - the three constructors of these classes: a unit of this shape is made nowhere (`Line`, `Box`), or they were taken into `createRectbox`; `Capsule` and `Point` are the same kind of guess.
  - the type function of `cCollisionManager`: only the name of the first base in the literal.
- `cCollisionUserData::Entry`, `cDamageColl`: names of ours, the game has no type information for them.
- The functions 0x2bb040 to 0x2bb3f0 (`cCollisionUserData`, `cCollisionShape`) stand in the unit `cPadVib` in `config/units.csv`: its start looks too early, not checked.
- `cDamageUnit::m_Flag`, `cDamageTake::m_TakeFlag`, `cCollisionShape::m_Flag` are read like bit fields (`lwu` or `lbu`, `dsra`, `andi`), but cleared as a whole: probably a union with bit fields. Try it with the first function that reads a bit.
- 0x1fcf20 `checkHit`: `m_Flag` bit 0 of either side lets the blow through walls (`ChkLine` is left out); `D_003BF190`, `D_003BF194` are the frames of `setHitStop` for the player's blow and for one at him.
