# `cManager.h`, `cCollisionUnit.h`, `cDamageUnit.h`

- `cCollisionUnit` is complete, no wrong leftover. The game has small removed functions with the frame 0x10: one between `createSphere` and `createCylinder`, one behind `createCylinder`, three behind `createRectbox`; perhaps forms with fewer arguments, not written.
- `cDamageUnit` is written but for `checkHit` (`process/parked/cDamageUnit`). Its `.data` holds two numbers of frames, both 0, that only `checkHit` uses: they come into the source with it.
- `check_headers.py` compares all inline functions of the shapes, the units and the managers now.
- The destructors of the derived shapes, of `cCollisionUnit`, `cDamageGive` and `cDamageTake` are not written in the source: the game has them in front of the type function, a written one stands behind it.
- The table of `cUnit` (0x44bf30) is that of the unit `cCollisionUnit`. At 0x44bf80 a second table and the type name of `cCollisionShape` follow: the next file, whose code starts at 0x2bb040 with its constructor.
- `updateBoundRadius()` of `Box` and `Rectbox`: everything but `nop; nop` in front of `sqrt.s` (`compiler.md`, padding).
- `updateCenter()` matches with `operator*(const cMatrix &, const cVec &)` of `mtx.h`: it copies the vector, applies the matrix, returns the copy.
- The constructors of `Capsule`, `Line`, `Point`, `Box` and their `m_Type`: made nowhere, a guess.
- `cManager`: the destructor is inline and empty (`~cCollisionManager` has only its table); the constructor of `cCollisionManager` passes `sizeof(cCollisionUnit)` and `RELEASE_LATER`: matches, as do its destructor and `construct`.
- `cCollisionUserData::Entry`, `cDamageColl`: names of ours, the game has no type information for them.
- That next file (0x2bb040 to 0x2bb3f0: `cCollisionUserData`, `cCollisionShape`) still stands in the unit `cPadVib`. A file of its own is likely: the block of literals of `cPadVib` begins with "bad_alloc" at 0x44bff8, not checked where its code begins.
- `cDamageUnit::m_Flag` and `cDamageTake::m_TakeFlag` are plain words, read and changed with `bitTest`, `bitOn`, `bitOff` of `bit.h`; `cCollisionShape::m_Flag` probably too.
- 0x1fcf20 `checkHit`: `m_Flag` bit 0 of either side lets the blow through walls (`ChkLine` is left out); `D_003BF190`, `D_003BF194` are the frames of `setHitStop` for the player's blow and for one at him.
- `ZeroVec`, `ZeroMat` are declared in `objId.h`; `cEvent.h` does not include `cCollisionUnit.h` any more.
- `cManager::release` has two instances: 0x2bae98 and, inline, 0x1fcba0 in `cDamageUnit` (called for `g_CollisionManager`); so it stands in the class body.
- **`-fno-static-dtors`** (an option of the compiler build itself, "Generate static destructors"): static objects of main are never destroyed. The initializers of `cCollisionUnit`, `cHeatSys`,
  `cTaskManager`, `cCollisionScroll` only construct, though the classes have a virtual destructor; without the option the destructor is called there (62.50%, with it a match).
  The 9 finished files of main with a static object match with and without it. The module `McPort` has a `_GLOBAL_$D$` function, so the modules were compiled without it.
  Live for all of main since 25 December 2026 (`config/compiler.json`).
- `tools/ps2as.py` stops with "a branch that misses its label" at a short loop behind `.p2align 3` (`unlink` of `cManager` as a function of its own, `scratch` only); no file of the game needs it so far.
