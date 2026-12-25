# `cManager.h`, `cCollisionUnit.h`, `cDamageUnit.h`

- Read from the code, no source file yet: units `cCollisionUnit` (0x2b8990) and `cDamageUnit` (0x1fc7c8). Members, slots and arguments are read; return types: `int` where the callers test it.
- `check_headers.py` compares all inline functions of the shapes, the units and the managers now.
- The destructors of the derived shapes, of `cCollisionUnit`, `cDamageGive` and `cDamageTake` are not written in the source: the game has them in front of the type function, a written one stands behind it.
- `cUnit` and `cCollisionShape` have a second virtual table (0x44bf30, 0x44bf80) that nothing uses, behind those of the unit `cCollisionUnit`: probably left by the next file, whose code starts at 0x2bb040 or before (constructor of `cCollisionShape`).
- `updateBoundRadius()` of `Box` and `Rectbox`: everything but `nop; nop` in front of `sqrt.s` (`compiler.md`, padding).
- `updateCenter()` matches with `operator*(const cMatrix &, const cVec &)`: it copies the vector, applies the matrix, returns the copy. It stands in `cCollisionUnit.h` and belongs into `vec.h`: whoever owns that takes it over, with `sceVu0ApplyMatrix`.
- The constructors of `Capsule`, `Line`, `Point`, `Box` and their `m_Type`: made nowhere, a guess.
- `cManager`: the destructor is inline and empty (`~cCollisionManager` has only its table); the constructor of `cCollisionManager` passes `sizeof(cCollisionUnit)` and `RELEASE_LATER`: matches, as do its destructor and `construct`.
- `cCollisionUserData::Entry`, `cDamageColl`: names of ours, the game has no type information for them.
- The functions 0x2bb040 to 0x2bb3f0 (`cCollisionUserData`, `cCollisionShape`) stand in the unit `cPadVib` in `config/units.csv`: its start looks too early, not checked.
- `cDamageUnit::m_Flag`, `cDamageTake::m_TakeFlag`, `cCollisionShape::m_Flag` are read like bit fields (`lwu` or `lbu`, `dsra`, `andi`), but cleared as a whole: probably a union with bit fields. Try it with the first function that reads a bit.
- 0x1fcf20 `checkHit`: `m_Flag` bit 0 of either side lets the blow through walls (`ChkLine` is left out); `D_003BF190`, `D_003BF194` are the frames of `setHitStop` for the player's blow and for one at him.
- `ZeroVec`, `ZeroMat` are declared in `objId.h`; `cEvent.h` does not include `cCollisionUnit.h` any more.
