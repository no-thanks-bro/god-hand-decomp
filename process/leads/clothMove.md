# `clothMove` (0x1038e0 to 0x107e40, called file_1038e0 before)

The movement of hair and cloth that `emCloth.h` declares; `pl01`, the small enemies and `EmClothInit` / `EmClothMove` call it. All match.

- `ClothInit` (0x1038e0), `ClothMove` (0x104010, 8,700 bytes), `ClothReset` (0x107c68). The other five are called by `ClothMove` only.
- 0x106218 `(cObj *body, CLOTH_COLLISION *data, u32 num)`: returns the list D_00461600 or 0. The list: `u32 num; ptr` to the entries at +8 (the code sets `ptr` = list + 8 again), entries of 0xC0:
  +0x00 type (0 = ball, 1 = capsule: when `field_0x00` is 1 and the two places differ), +0x10 matrix (rows: x, y, z axis from two `sceVu0OuterProduct`, each `normalize()`; row 3 the first place),
  +0x50 its inverse (`MtxInverse`), +0x90 the place (ball: between the two by `m_Rate`, 1.0f = the second), +0xA0 the second place, +0xB0 radius (ball: times 0x114 of the model, `m_Scale.y`), +0xB4 the length.
- 0x1067b8 `(cVec *pos, cVec *parent, list)`: 1 when a ball has pushed `pos` out. The distance to `parent` stays (`capVu0Acos` of the triangle, 0x15af30 makes the matrix that turns round an axis),
  only when the angle is between 0.01f and 3.131593f; else straight out to radius + 1.0f.
- `ClothHitLine` (0x106bf8) keeps the whole joint out of the balls; `ClothHitLink` (0x107360) pushes both ends of a line out of all shapes, five calls.
- `for` over the entries with the pointer and `i < num`, `num` read again in each round. `sqrtf` stands with the test for a negative number: `sqrtf(capVu0LengthSq(..))`, not `fpuSqrt`.
- 0x107de0 and 0x107e20 are written by the compiler: one static vector {0, 0, 0, 1} at 0x4615f0, the same as in `pl01` (0x101e98), so it comes from a header.
- `PEN_INFO`: 0x60, 0x70 and the bytes 0x90, 0x91 are set by `ClothInit`; 0x78 is its last argument (`radius`), 0x60 `length` for the last joint of a chain.
- `ClothMove`: one `ang`, one `rate`, one `length` for the whole function; `p` worked out twice in loops 1 to 4, once in the last; the floor in the second loop has a number of its own (`upper`).
- Causes found here: an unused result of `getParts` keeps its range test only when one variable takes several of them; `nop; nop; div.s` inside an argument: numerator and denominator are locals of their own;
  `while (num--)` with `hit++` first for the lists; an empty `if` that compares the two places leaves one `c.eq.s`.
- What decided the others: variables declared once at the top (`i`, `no`, `p`, `ang`) for all loops and arms; sums written `x = a; x += b; x += c;` (`ClothHitLink`); a test of a member that was just set to 0
  (`push.y == 0.0f`) leaves no code but ends the block for `cse`; `setPos(m * v)` in place of `=`; `.v` / `.m` as arguments keep an address of a local out of the loop.
- The doubled `p = &pen[*parts];` was never there: `cParts *pOwn = obj->getParts(*parts); pParts = pOwn;` in the arm (or a small function around `getParts`) and one `p = ..` behind the `if` match in all six places.
  Cause: the copy gives the end of `getParts` a block of its own; `gcse` puts the second load of `*parts` there once, else once into each of its two ends, with one more move in the other arm.
- The one `c.eq.s` in `ClothMakeHitList` is a comparison whose result is not used (`bool isPoint = ..;`).
- The last FAKE (`vu0AddVectorXYZ` in place of `+=`) goes with `cVec_add.md`.
