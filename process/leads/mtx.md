# mtx, mtx_scale, cArea, motion_math

## Decision open: the operands of `vu0UnitMatrix()` (include/vu0.h)
The helper writes four rows through a pointer and does not say so (`: : "r"(d)`, no clobber). `MtxInitRotVec` (0x147728) shows the difference:
| operands | MtxInitRotVec |
| --- | --- |
| as it is | 95.83%, one register copy too many |
| `: : "r"(d) : "memory"` | match |
| `"=m"(matrix) : "r"(d)` | match |
Tested in a copy of the helper inside of this one function. Not tested: `MtxInitRotY`, `MtxInitRotZ`, `MtxInitScaleVec`, `MtxInitScale2D` (they match with the present form) with the changed one.
No instruction changes. Afterwards `process/parked/mtx/MtxInitRotVec__FR7cMatrixRC4cVecUc.cpp` goes in as it is.

## Written by hand as a whole: they stay INCLUDE_ASM
Fixed registers, vector instructions that the compiler does not have, no saved register, no scheduling:
`Adjust_theta` (`add` instead of `addu`), `Adjust_theta_vec`, `capVu0Length`, `capVu0LengthSq`, `capVu0LengthAB`, `capVu0MagnitudeXZ`, `capVu0MagnitudeSqXZ`, `capVu0AddVectorXYZ`, `capVu0ApplyMatrixXYZ`.
Mixed, compiler and vector code in one function, not tried: `MtxInverse` (its test of the determinant, and `setUnit` for 0), `capVu0Atan2` (the tests before and after the block), `capVu0Sin`, `capVu0Cos`, `capVu0SinCos` (a compiled test for the sign, then one block with fixed registers).

## Found
- `mesh` (0x148358 on): the class `MESH` and its pool, 17 of 21 functions; four parked in `process/parked/mesh/`. Its .data has behind the table of blending a table of 256 bytes at 0x3bd758 that `classCFILTER_TAG` uses (order of the colours of a palette).
  The wrappers of its data pointers (`cMeshData`, `cMeshPart`) have a destructor of their own: that keeps the pointers on the stack.
- `VecCopy`, `VecSet`, `VecAdd`, `VecSub`, `VecMul` (0x1506f0 to 0x1507f7) stand in `texture`; they are declared in `vec.h`.
- `cBoundingBox` is a center and half of the size, set from the lower and upper corner.
- A quotient inside of an inline function has `nop; nop` in front of the first `div.s` only if it is put into a local there.
- `motion_math` is written but for: `LengthPositionToGivenLine`, `MtxInterpolate` (parked, near), `RoundFloat` (`asm_trunc.md`), func_001574F0 (copies a constant matrix of 0x3bd8d0 into a global one: waits for the copy of a matrix) and its caller func_00157540 (the static constructor).
  By hand as a whole, they stay INCLUDE_ASM: func_00156508 (`add` instead of `addu`), func_00156550 (four numbers at once, `psllw`, `pand`, `por`); both unpack numbers of 16 bits like `F16toF32`.
- `isInsideQuad` returns `int`: with `bool`, `cArea::hitCheckQuad` falls from a match to 96%.
- `a.magnitude()` on a local is expanded in place and is not the same as `capVu0Length(a)`: `GetDistCalcPointSegment` matches only with the first.

- The line "motion_math: WRONG after func_00157540" is the copy of `cVec::magnitude` that the compiler writes behind the last function while func_001574F0 and func_00157540 are INCLUDE_ASM.
  In the game its leftover (27bd0010) stands at 0x157538, between the two: it will be right by itself as soon as both are compiled (they wait for the copy of a matrix).
  The body of `magnitude` is proven by the rooms, it is not the cause. The other leftover, 27bd0020 at 0x157560, stands behind `_GLOBAL_$I$`, where no function of this file can be:
  probably the first, removed function of `Quaternion`; then that file starts at 0x157560, not at 0x157568. Not tested.
- `cArea::hitCheckQuad` with a scale is parked at 93.01%. `cArea` from 0x1f8ad8 on and the rest of `src/file_2b2438.cpp` are not started; `LengthPositionToGivenLine` and `MtxInterpolate` are as they were.
