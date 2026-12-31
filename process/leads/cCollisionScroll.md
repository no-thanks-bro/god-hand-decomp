# `cCollisionScroll` (0x12cf70): complete with its data

- The open functions stand in `process/parked/cCollisionScroll/`, each with its score and the next idea.
- 0x133948 `sortMinMax(cVec &, cVec &)` (`lqc2; lqc2; vmini.xyzw; vmax.xyzw; sqc2; sqc2`, `asm_minmax.md`) is an inline member that the compiler wrote out: since 31 December 2026 it stands in the source as one block, counted apart (as a whole assembly).
- `AK_HIT_INFO` is the kind of one face, in the file of the room and in a shape. Flag words of a face are cleared with `~(u32)FLAG`: `lui; ori` for the mask.
- What brought the last seven: separate bodies for equal cases of a `switch` (the drawing of the shapes), `from = to = x` as one statement, `getName` with an index, the distance as the second statement of `checkLine`. Try these in the open ones too.
- Written: `checkLineFace` (`getDistSq` takes plain `const f32 *`: the address then stays in a register), `checkSphereFace` (differences of vectors are arguments of `sceVu0OuterProduct`, `push` is a plain `f32[4]`, a pointer
  into the corners of the file for each corner).
- `checkLineSolid` matches since 31 December 2026. The 1 of `m_IsHit` must not share the register of the 1 of an `int` in the loop: with the unchanged compiler only through a variable that is set in both cases (`m_IsHit = isHit = true`, marked FAKE);
  with rule 2 of `tools/late_loads.py` off (one constant of two widths) the plain `m_IsHit = true;` matches: one more case for `compiler.md`. About 60 forms were compared: what matches gives the value through a variable that is set twice or a small function with a result (`bool isHit = false;` at the top and `isHit = true; m_IsHit = isHit;`; `m_IsHit = yes();` with `return true;`); setters by value, `const int &` or `const bool &`, `u8` / `s8`, an `enum`, a flag tested behind the block, a helper for the nearest hit: 97.8% or less. The getter for the corners of `s_BoxFace` is not needed.
  34 more forms (31 December 2026): only a local that is set where `m_IsHit` is set matches (`bool isHit = false;` at the top, then `isHit = true; m_IsHit = isHit;`, there it is read at least, or `isHit = true; m_IsHit = true;`). Not: the result of `LineSquare` in a `bool` or `int`
  (97.80, 96.48), `m_IsHit = isHit` at the end or behind an `if` (93.7), `isHit` per solid or per block (91.7 to 94.7), set before the work and copied behind it (92.9), `|=` (94.3), `isNew` as `int`, `u8` or at the top (97.79), `isNew` used for both (98.82).
- Open: `cCollisionSolidBox::update` (parked beside its file, not tried again).
- `draw`: `m_pFace[*pList]` and `m_pVtx[no0].x` written out each time (no pointer to the element), `pList++` as the last statement of the loop.
