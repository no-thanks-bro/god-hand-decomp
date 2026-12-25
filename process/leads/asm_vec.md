# Assembly in the vector class: decided on 25 December 2026

**Live in `include/vu0.h` and `include/vec.h`**: `cVec()`, the copy, `+=`, `-=`, `*=`, `+`, `-` and `cMatrix::setUnit()`. Just write C++ with them; never call the `vu0...` helpers outside of `vec.h`, never add one.
- The review (`asm_vec_review.md`) could not refute these blocks; 20 functions of main and modules match with them, `a -= b` in 0x283aa8 (80 instructions).
- **Not in: the copy of a matrix** (`cMatrix::operator=`, 5 places in 4 functions): too few C++ forms tried. Functions with it stay `INCLUDE_ASM`.
- `operator*` is not there: no function with it was compiled yet. If one needs it, write it with a copy and `*=`, say so in the report.
- 0x283aa8 matches only if `sceVu0ApplyMatrix` is called through an inline function with references: `inline void apply(cVec &d, const cMatrix &m, const cVec &s) { sceVu0ApplyMatrix(d.v, m.m, s.v); }`.
  Called directly, the address of the vector stays in a saved register; in the game it is computed anew for each call. Also there: `i < num` through an inline function with `const int &`: the number is stored to the stack without need.

What follows is the evidence as it was put up for the decision; `asm_vec/` holds the first proposal.

Without these helpers no function that makes, copies, adds or scales a `cVec` can match: 850 of the 5,000 functions of the main program, among them most large ones.

1. **The game shows it.** The same blocks, never mixed with other instructions, always in the same fixed registers ($vf4, $vf5, $t0), never in a delay slot (main and all modules, `functions` = distinct):

| block | places | functions | member |
| --- | --- | --- | --- |
| `sqc2 $vf0, d` | 3,296 | 702 | `cVec()` |
| `lqc2 $vf4, s; sqc2 $vf4, d` | 2,459 | 523 | `cVec(const cVec &)`, also for a value that is returned or passed |
| `lqc2 $vf4, d; lqc2 $vf5, s; vadd.xyz; sqc2 $vf4, d` | 569 | 230 | `operator+=` |
| `lqc2 $vf4, d; mfc1 $t0, f; qmtc2.ni $t0, $vf5; vmulx.xyz; sqc2 $vf4, d` | 510 | 187 | `operator*=` |
| `lqc2 $vf4, a; lqc2 $vf5, b; vsub.xyz; sqc2 $vf4, d` | 489 | 202 | `operator-` |
| `vmove.xyzw; vmr32.xyzw x3; sqc2 x4` | 32 | 13 | `cMatrix::setUnit` (a name of ours), called in the body of the constructor of `cParts`: a `cMatrix` has no constructor |
| `lqc2 x4; sqc2 x4` | 5 | 3 | `cMatrix::operator=` |

2. **C++ cannot give it.** The compiler (build 1.36) has `lqc2`, `sqc2`, `qmtc2` for variables of the `j` class, but no arithmetic of the vector unit (no `vadd`, `vmul`, `vsub`, `vmr32` among its texts).
   Plain C++, compiled: a copy of an aligned struct is `lq` / `sq`, of a plain one `ldl` / `sdl`; {0, 0, 0, 1} is four `swc1`; the sum is three `add.s`, the product three `mul.s`.
3. **With the helpers natural C++ matches at once**: `cVec v; v = *pos - m2; v *= s; v += *pos; return v;` is 0x12a578 (37 instructions). Also `cSpline::getPoint` (50) and `setBasePoint` (76), 0x14e818 (42),
   `MtxInitRotZ`, 0x1574f0, the constructor 0x134430, `cVec::magnitude`. They must be `volatile` (without it the order is wrong), with the target as `"=m"` and the source as `"r"`: 48 forms were compared on 0x12a578.
4. Open: a second, fresh agent that tries to refute it (`CLAUDE.md` §4).

Rarer blocks, not in the file yet: add a scalar (`vaddx.xyz`, 6 places: `cOmDoor::setObjCollision`, ...), subtract one (0x1bbc08), `vmul.xyz` (0x15c928, 0x24a0b0), minimum and maximum of two vectors (0x133948, a function of its own),
product of two matrices (9 places: 0x133bc8, ...). The functions `capVu0...` from 0x1f7d48 and `MtxInverse` are whole blocks too.

Adding a scalar, tried out: `lqc2 $vf4, d; mfc1 $8, s; qmtc2.ni $8, $vf5; vaddx.xyz $vf4, $vf4, $vf5x; sqc2 $vf4, d`, the form of `vu0ScaleVectorXYZ` with the other operation. With it `cOmDoor::setObjCollision` (452 bytes)
and `cOmDoor2::setObjCollision` (440 bytes) match at the first try (`process/parked/cOmDoor/`, `process/parked/cOmDoor2/`). It is not in `vu0.h`: open are the refutation and the decision.

## How `cVec` is used
- `v = a - b;` : zeroed temporary, `vsub`, copy to a second temporary, then `if (this != &o)` and three `lwc1` / `swc1`.  `cVec d = a - b;` has no third part.
- There is no place of `a + b` or `a * s` that writes to a new vector: it is a copy, then `+=` or `*=`.
- x, y, z copied with `lwc1` / `swc1` and w = 1.0f: `cVec b(a.x, a.y, a.z)`. Tested on `cOl00` and `cOl01` against a copy constructor of that form: the same code.
- A constructor with `sqc2 $vf0` at offsets of the object: members of type `cVec`.

## The form of `a - b` (decided on 25 December 2026, live in `include/vec.h`)

**The vector instructions stand in the body of `operator-` itself, not in a function that it calls**: `cVec r; asm("lqc2 a; lqc2 b; vsub.xyz; sqc2" : "=m"(r.v) : "r"(v), "r"(o.v)); return r;`. The block, its operands and `volatile` stay as decided.
Why: a called helper gets its own copies of the two addresses, made after the constructor of `r`; in the operator itself they are its parameters, which exist before.

- All 489 places are explained by two forms, `operator-` (459) and `-=` (30, result = first operand):
  422 are {0, 0, 0, 1} directly in front of the block; 19 have only a reload in between (a value from the stack, or a stack address made again, in large functions);
  18 looked like "straight into a member", but are the same temporary under another address (`0x20($s1)` with `$s1 = $sp + 0x20`, set to {0, 0, 0, 1} as `0x40($sp)` just before). So no third function exists.
- Compiled: `setPad` matches (361 of 361, the only one that tells the two forms apart), the ones in `asm_vec/sub/samples.cpp` match with both forms. All 1,040 functions of `src/` that match today still match.
- 21 places have the address of a vector on the stack taken in front of the {0, 0, 0, 1}, as the patch gives it. 8 have it behind (0x12fc20, 0x130700, 0x2f12b8, 0x2f8570), as the present form gives it: all in functions of 294 to 696 instructions
  that also keep other values on the stack, so read as reloads. **That is inferred, none of the 19 places with a reload was compiled.** The first of these functions that is written should be compared with both forms.
- Weak point: a single compiled function, `setPad`, decides between the two forms.
- Member or free function `operator-(const cVec &a, const cVec &b)`: the same code in all of them, not decided; the patch keeps the member.
- Excluded for `operator-` (`setPad` or several others get worse or stay as they are): `return cVec(*this, o)` (a constructor of two vectors), `return cVec().sub(*this, o)`, `cVec r; return r.sub(...)`, `sub(r, a, b)` with a reference or `f32 *`,
  the same as a free function; a helper with `f32 *`, arrays, `const cVec &`, `const void *`, `u32`, `const` or `register` parameters, or with both addresses in locals.
- `operator*`: only `return cVec(*this) *= s` gives `GetDistCalcPointSegment`, 0x2f6bb8 and `R0_break__5cOm01`; a named local, with the helper or with the instructions in the operator, does not.
- `operator+`: `return cVec(*this) += o` and a named local gave the same score everywhere. The patch takes the first because `*` has it: by analogy, not proven.
- The other blocks written directly in their members instead of helpers: also the same code everywhere. So helpers or not is open for them; the patch leaves them.
- Not matched yet, with the same score in both forms: `calcParabolaVector__7cOmBase...` 96%, 0x1c20d8 62%, 0x2bb488 and 0x2bcd58 57%, `AddWind__5Cloth...` 54%.
- The same block gives `cOl2c::Initialize` (0x180a10, 708 bytes) as MATCH: `process/parked/cOl2c/`. Second proof next to `cOmDoor::setObjCollision`.
