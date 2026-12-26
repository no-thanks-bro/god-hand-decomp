# `cCollisionScroll` (0x12cf70): 37 of 44 functions are in the build

- The open functions stand in `process/parked/cCollisionScroll/`, each with its score and the next idea.
- 0x133948 `sortMinMax(cVec &, cVec &)` (`lqc2; lqc2; vmini.xyzw; vmax.xyzw; sqc2; sqc2`, `asm_minmax.md`) is an inline member that the compiler wrote out: `INCLUDE_INLINE(name, 32)` of `include_asm.h` takes it from the game's file; it counts as not done.
- Then missing for `.rodata`: a removed function behind `setData` with "%d", the names of the materials (`AK_HIT_INFO::eMaterial`), "%s:%d" and two tables of the corners behind `s_BoxFace` (12 triangles; 6 squares {0,3,2,1}, {4,5,6,7}, ...).
- `AK_HIT_INFO` is the kind of one face, in the file of the room and in a shape. Flag words of a face are cleared with `~(u32)FLAG`: `lui; ori` for the mask.
- What brought the last seven: separate bodies for equal cases of a `switch` (the drawing of the shapes), `from = to = x` as one statement, `getName` with an index, the distance as the second statement of `checkLine`. Try these in the open ones too.
- Open: `checkLineFace` (make it match first, it is the pattern of `checkSphereFace`), `checkLineSolid`, `checkSphereSolid`, `ChkLine`, `checkSphere`, `draw` (0x1325a0, not drafted), `cCollisionSolidBox::update` (parked beside its file, not tried again).
