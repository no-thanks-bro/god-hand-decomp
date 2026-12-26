# `cManager.h`, `cCollisionUnit.h`, `cDamageUnit.h`

- `cCollisionUnit` is complete. Its one wrong leftover: `createCapsule` (removed, a guess) has an odd length, the game has only a small function with the frame 0x10 there, one behind `createCylinder` and three behind `createRectbox`; not known which.
- Read from the code, no source file yet: `cDamageUnit` (0x1fc7c8). Members, slots and arguments are read; return types: `int` where the callers test it.
- `check_headers.py` compares all inline functions of the shapes, the units and the managers now.
- The destructors of the derived shapes, of `cCollisionUnit`, `cDamageGive` and `cDamageTake` are not written in the source: the game has them in front of the type function, a written one stands behind it.
- The table of `cUnit` (0x44bf30) is that of the unit `cCollisionUnit`. At 0x44bf80 a second table and the type name of `cCollisionShape` follow: the next file, whose code starts at 0x2bb040 with its constructor.
- `updateBoundRadius()` of `Box` and `Rectbox`: everything but `nop; nop` in front of `sqrt.s` (`compiler.md`, padding).
- `updateCenter()` matches with `operator*(const cMatrix &, const cVec &)`: it copies the vector, applies the matrix, returns the copy. It stands in `cCollisionUnit.h` and belongs into `vec.h`: whoever owns that takes it over, with `sceVu0ApplyMatrix`.
- The constructors of `Capsule`, `Line`, `Point`, `Box` and their `m_Type`: made nowhere, a guess.
- `cManager`: the destructor is inline and empty (`~cCollisionManager` has only its table); the constructor of `cCollisionManager` passes `sizeof(cCollisionUnit)` and `RELEASE_LATER`: matches, as do its destructor and `construct`.
- `cCollisionUserData::Entry`, `cDamageColl`: names of ours, the game has no type information for them.
- That next file (0x2bb040 to 0x2bb3f0: `cCollisionUserData`, `cCollisionShape`) still stands in the unit `cPadVib`. A file of its own is likely: the block of literals of `cPadVib` begins with "bad_alloc" at 0x44bff8, not checked where its code begins.
- `cDamageUnit::m_Flag`, `cDamageTake::m_TakeFlag`, `cCollisionShape::m_Flag` are read like bit fields (`lwu` or `lbu`, `dsra`, `andi`), but cleared as a whole: probably a union with bit fields. Try it with the first function that reads a bit.
- 0x1fcf20 `checkHit`: `m_Flag` bit 0 of either side lets the blow through walls (`ChkLine` is left out); `D_003BF190`, `D_003BF194` are the frames of `setHitStop` for the player's blow and for one at him.
- `ZeroVec`, `ZeroMat` are declared in `objId.h`; `cEvent.h` does not include `cCollisionUnit.h` any more.
- `cManager::release` has two instances: 0x2bae98 and, inline, 0x1fcba0 in `cDamageUnit` (called for `g_CollisionManager`); so it stands in the class body.
- **`-fno-static-dtors`** (an option of the compiler build itself, "Generate static destructors"): static objects of main are never destroyed. The initializers of `cCollisionUnit`, `cHeatSys`,
  `cTaskManager`, `cCollisionScroll` only construct, though the classes have a virtual destructor; without the option the destructor is called there (62.50%, with it a match).
  The 9 finished files of main with a static object match with and without it. The module `McPort` has a `_GLOBAL_$D$` function, so the modules were compiled without it.
  Live for all of main since 25 December 2026 (`config/compiler.json`).
- `tools/ps2as.py` stops with "a branch that misses its label" at a short loop behind `.p2align 3` (`unlink` of `cManager` as a function of its own, `scratch` only); no file of the game needs it so far.
