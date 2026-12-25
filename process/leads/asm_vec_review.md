# Review of `asm_vec.md`: is the assembly in the vector class certain?

A second count and own tests, made to refute the note. The main session decides. Nothing in `include/`, `src/` or the checks was changed.

| block | verdict | why in one line |
| --- | --- | --- |
| 1 `sqc2 $vf0, d` | **not refuted** | the reason in the note is wrong (the compiler can write this instruction), the places in the game exclude it all the same |
| 2 `lqc2 $vf4; sqc2 $vf4` | **not refuted** | as 1; the address of the source is never folded into the load, which the compiler did in all tries |
| 3 `vadd.xyz` | **not refuted** | the compiler has no such instruction |
| 4 `mfc1; qmtc2; vmulx.xyz` | **not refuted** | the same; `mfc1` belongs to the block |
| 5 `vsub.xyz` | block **not refuted**, helper **in doubt** | three uses were counted as one; the proposed helper cannot give 27 of the 489 places |
| 6 unit matrix | **not refuted** | `vmr32` does not exist in the compiler |
| 7 copy of a matrix | **not refuted**, weakest | only 5 places in 4 functions; tested against two C++ forms |

## Count, with an own script from the files of the disc (own block parser, all 12,944 functions, main and 81 modules)

| block | places | distinct functions | images |
| --- | --- | --- | --- |
| zero | 3,299 | 759 | 42 |
| copy | 2,459 | 571 | 47 |
| add | 569 (1 is `capVu0AddVectorXYZ`) | 269 | 11 |
| scale | 511 (1 is the library function 0x30aba0) | 213 | 7 |
| sub | 489 | 235 | 8 |
| unit | 32 | 20 | 1 |
| matrix copy | 5 | 4 | 1 |

- Places as in the note. No block is split by another instruction, none has other registers, none stands in a delay slot. What the parser could not read is only whole functions of the vector libraries,
  products of matrices, 0x133948, 0x2a38e8, 0x2a3930 and 0x2d7fa0 (a clamp with `$vf1` to `$vf5`: another hand, another style).
- The distinct functions are more than in the note (calls and addresses masked, `Image.masked`).

## Can the unchanged compiler give it?

**Blocks 1 and 2: yes, the instructions.** The note says that C++ cannot give them; that is wrong. A register variable is enough:

    register u128 z __asm__("vf0");  *(u128 *)v = z;      // sqc2 $vf0, 0($4)
    register u128 t __asm__("vf4");  t = *s;  *d = t;     // lqc2 $vf4 ... sqc2 $vf4

(Without the fixed register a 128-bit variable, an aligned struct or a builtin gives `lq` / `sq`; four floats give `swc1`.) What excludes these forms is the code around:
- they fold the address: `lqc2 $vf4, 32($4)`. In the game the source has the offset 0 in all 2,459 copies, where needed with an `addiu` in front; the target mostly has one (2,155): an operand `"r"` and an operand `"m"`;
- the store goes into the delay slot of the next call or `jr`. In the game never, though the slot is empty behind 31 of block 1 and 34 of block 2.
  With `volatile` memory it stays out of the slot too, so **"never in a delay slot" alone proves nothing**; the folded address and the order of the neighbours remain.
- 14 functions with blocks 1 and 2 (below): the proposed helpers 14 matches; register variable 0; the same with `volatile` memory 0; four floats 0. Both register forms with 13 more options
  (`-O1`, `-O3`, `-fforce-addr`, no scheduling, no delayed branches, `-fvolatile`...): 0, except one match of the volatile form with `-fno-schedule-insns`.
- the helper without `volatile`: only 0x2b62e0 of the 14. So `volatile` is proven.

**Blocks 3 to 6: no.** `cc1plus` has the texts `lqc2`, `sqc2`, `qmtc2`, `qmfc2`, `vmove`, but no `vadd`, `vsub`, `vmul`, `vmr32`, `vmini`.
**Block 7: yes, the instructions**, with four register variables. For 0x1574f0 (named in the note) the helper matches and the two C++ forms do not (order of the addresses); in 0x2f8570 the address of a member at 128
is computed before the block in both places, where the C++ forms fold it. A third C++ form was not tried.

## Does it hold only what C++ cannot do?

- `mfc1 $8` in block 4 is an ordinary instruction. It stands between `lqc2` and `qmtc2` in all 511 places and always writes `$8`; as code of the compiler it would move and change its register. It belongs to the block, and the library function
  0x30aba0 is the same five instructions. `CLAUDE.md` §4 point 4 is met.
- No address and no `w = 1` is inside. `sqc2 $vf0` sets w = 1 by itself.

## What the helpers do not explain

- **`a -= b`: 30 places** (0x1053ac, 0x1100fc, 0x22d174, r505 0x5e8, ...) where target and first operand are the same. In 27 of them `lqc2 $vf4` has an offset (`1424($16)`), as in block 3. The proposed `vu0SubVectorXYZ` takes `a` as `"r"`: compiled, it gives
  `addiu $2; lqc2 $vf4, 0($2)`. It needs a helper of its own, written like `vu0AddVectorXYZ`, and an `operator-=`, both tested before they land.
- **18 places write `a - b` straight into a member**, whose place is not zeroed before as in `operator-` (0x14f600 in `KageDraw`, 0x1c4224, 0x2bb528, `setEndPos` of `cOmSub`, ...). The helper gives the block, but another function than `operator-` calls it. Unknown which.
- **`a + b` and `a * s` exist**, against the note: 143 of 568 additions and 328 of 510 scalings are "copy, operation, copy", which is `{ cVec r = *this; r += o; return r; }`.
  `UFO::WorldPosition` (r501) matches with `u.c + u.a` and `b + cVec(0, s, 0)`. The class needs `operator+`; `operator*` is the same picture, but no function with it was compiled.
- Not matched, each block in them comes out, the rest differs: 0x1bd1a0 (test of a flag), 0x2f5468 and 0x2f6258 (`addiu $5` stands before the block instead of behind it, not explained), 0x2b5fc8, 0x2fdd10, 0x2498a8, 0x2b4690, 0x2ffad0,
  r503 0x1a0, r702 0x250. None shows a fault of a helper, none excludes one.

## Compiled: 19 functions that match with the helpers and that the note does not name

Compared by an own script: every word, only fields with a relocation masked, so names of callees and data are not checked.
- Blocks 1 and 2, sometimes others (14): 0x1c7d98, 0x1fc7c8, 0x2a9dc0 (`cIDBase`), 0x2b6080, 0x2b60d0, 0x2b62e0, 0x2ba488, 0x2bb3f0 (with block 5), 0x2f3e68 (with block 4), Event 0x400,
  r002 0x4d8 (`getReserveJumpPosition`), r305 0x5f0 (`cR305_Chihuahua`), r501 0x72d8 (with block 3), r608 0xf98. With four floats none of them matches.
- Block 3: 0x2ae1c8. Block 6: 0x147988 (`MtxInitRotY`), 0x147a08 (`MtxInitScaleVec`), 0x1503b8, 0x148250.

## Names: what is proven

- On the disc: `magnitude__C4cVec`, 11 functions `capVu0...` (`Sin`, `Cos`, `Atan2`, `Acos`, `Length`, `LengthSq`, `LengthAB`, `MagnitudeXZ`, `MagnitudeSqXZ`, `AddVectorXYZ`, `ApplyMatrixXYZ`), `Mtx...`. `capVu0AddVectorXYZ(f32 *, const f32 *, const f32 *)` is
  block 3 as a whole function with the same registers: the best proof that the programmers wrote such blocks themselves.
- **No name of an operator or constructor of `cVec` or `cMatrix` is on the disc**, and none of an inline helper. All `vu0...` names and `setUnit` are ours. Zero as the constructor, copy as the copy constructor: proven by use (arrays, members, values that are returned).
  Which operator a block belongs to: deduced from the pictures above. `cMatrix::operator=`: a guess, a named function would look the same.

## The rules

`tools/check_rules.py` accepts both proposed files as they are, under `include/vu0.h` and `include/vec.h`: assembly, comments, double declarations, functions without a user. It refuses nothing. Two gaps:
- `CLAUDE.md` §4 asks that `README.md` names the assembly. The script asks that only for the lists `CONTROL`, `ORDINARY`, `WHOLE` and `config/vector_functions.csv`, not for helpers in `include/vu0*.h`; `README.md` does not name them now.
- It accepts any vector instructions in a new helper in `include/vu0*.h`. That only decided blocks land there is not checked.
