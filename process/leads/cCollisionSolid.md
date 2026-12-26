# `cCollisionSolid`, `cCollisionSolidManage` (written; open: `cCollisionSolidBox::update`)

- `cCollisionSolid`, 0x40 bytes: next 0x0, kind 0x4 (sphere 1), flags 0x8 (1 active, 2 touched in this frame, cleared by the update), `cVec` smallest corner 0x10, largest corner 0x20, virtual table 0x30.
  Table: destructor, `vfunc_02(int)` draws it in a color (0x133b28: `Circle_line2(pos, radius, color, true, 1)`), `vfunc_03()` calculates the place in the world and the two corners.
- `cCollisionSolidSphere`, 0x80: `const cMatrix *` 0x40, offset 0x50, position in the world 0x60, radius 0x70. Constructor 0x1339f0 `(const cMatrix &, const cVec &, f32)`.
- `cCollisionSolidBox`, 0x1e0: matrix 0x40, offset 0x50, size 0x60, eight corners 0x70, eight corners in the world 0xF0, radius 0x170, then what the test of two boxes gets: center 0x180, a matrix 0x190, size 0x1D0.
  0x133da0 draws its 12 edges: `cVec line[2]`, both ends set by `=`, `Draw_Line2(line, 2, color, true)`. 0x133bc8 has the copy of a matrix and the product of two: the copy is there now, the product is not allowed yet, parked.
- `cCollisionSolidManageUnit`, 0x40: owner 0x0, list of solids 0x4, `ePRIORITY` 0x8, a float 0xC (the part of a push that it does not take when both have the same priority), next 0x10, smallest corner 0x20, largest 0x30.
  0x134430 constructor, 0x134458 destructor, 0x1344a0 removes all solids, 0x134520 adds a sphere at the end of the list, 0x134608 sets active, 0x134648 sets the priority. 0x460d18 counts all solids.
- `cCollisionSolidManage`, 0x8C: list of units 0x0, their number 0x4, an object 0x8 with 32 pointers and their number at 0x88 (cleared by an inline loop in the constructor 0x134650, in 0x134690 and in `ChkHit`).
  0x1346c8 finds the unit of an object. 0x134cb0 sphere and sphere, 0x134e18 sphere and box (last argument: which of the two is pushed), 0x135040 box and box, 0x135250 do two boxes with corners overlap.
- A push goes into the vector that the object points to at 0xF0, x and z only. Priority 0 is never pushed; the higher number stands still.
- `ChkHit` reads the object at 0x5A0 as bit fields (`lwu`, `dsra`, `andi`): bits 2 and 3 switch the test off.
- `cCollisionSolidManage` is complete, `cCollisionSolid` but for `cCollisionSolidBox::update` (0x133bc8, 472 bytes, parked). `vfunc_02` is `draw`, `vfunc_03` is `update` now; the box that `ObbCheckObb` (0x136a88) and
  `ObbGetNearestPos` (0x137670) of `cCamera` get is `cObb` in `obb.h`.
- What made the last ones match: `releaseAll` with a getter that returns a reference (`getTop()`); in `ChkHit` one `if` for each `return 0`; `m_Flag` with the numbers of bits and `bit.h`.
- The counter 0x460d18 is a static member of the unit: only these (and the `__ti` of the types) go into the small common variables at 0x460d00, a `static` or a plain global goes into `.bss`.
