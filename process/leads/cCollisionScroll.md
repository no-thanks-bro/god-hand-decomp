# `cCollisionScroll` (0x12cf70): 30 of 44 functions match, the build does not take the file yet

- The whole file is written: `process/parked/cCollisionScroll/cCollisionScroll.cpp` (copy it to `src/`), the 14 open functions stand beside it, each with its score and the next idea; the header is in `include/`.
- **What stops it:** 0x133948, `sortMinMax(cVec &, cVec &)`, 32 bytes, stands behind the static constructor and the type functions, where only inline functions stand, so it is an inline member
  that the compiler wrote out. Its code is `lqc2; lqc2; vmini.xyzw; vmax.xyzw; sqc2; sqc2` (`asm_minmax.md`). An `INCLUDE_ASM` line cannot stand there: it comes in front of the static constructor.
  Either the inline function is allowed, or `tools/deadstrip.py` learns to take one inline function from the game's file.
- Then missing for `.rodata`: a removed function behind `setData` with "%d", the names of the materials (`AK_HIT_INFO::eMaterial`), "%s:%d" and two tables of the corners behind `s_BoxFace` (12 triangles; 6 squares {0,3,2,1}, {4,5,6,7}, ...).
- `AK_HIT_INFO` is the kind of one face, in the file of the room and in a shape. Flag words of a face are cleared with `~(u32)FLAG`: `lui; ori` for the mask.
