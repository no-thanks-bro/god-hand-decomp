# `setScrollFlagScrollLayer` (0x2da038, 74 functions, 18,576 bytes)

All 74 functions stand in `src/`. `hitCkCylinder` and `hitCkBox` matched with the vector (0, 0, z) in a local instead of a temporary.
- An angle held to a limit: `ang = MIN(max, ABS(ang)); ang *= sign;` with macros, the result in the angle itself (macro `LIMIT_ANG`); as an inline function, or into another variable, it differs.
- `Turn_dest_Y`: one variable `ang` for both angles, written out; the second is `atanf(y / -length)` with the test on `length`.
- `slti; xori; beqz` for a number in a range: an inline `id >= min` with `const int &` parameters and a `bool` result inside of the inline function (`isIdIn`), not `isIdInRange`.
- A test for the player (`IS_ACT_ENABLE`) is a macro: an inline function keeps its result in a register.
- `return 0` behind the good case (`if (dist < range) { ..; return 1; } return 0;`) gives the `bc1fl` with `$v0 = 0`.
- `getFloorHeight` never looks at `pos` for the line: `from` and `to` stay {0, 0, 0, 1}. That is the game's own mistake.
- Names with a number (`actCatched28`, `SetActionCatchWeak`): the state of the player or of `pl00::setCatched`; better ones when these states are understood.
- Whether it is one file is open: angles, layers of the scenery, buttons and enemies follow each other.

# What `objScroll` showed

- `bitCkTop(&x, no)` gives `lbu; dsrl 7` for the top bit of a byte, `dsrl n; andi 1` for low bits and `and` with `lui` for high ones: the bits of `MESH_INFO::m_Flag` are asked for by their number from the top.
- `if (isNotZero(u, v))` with `const f32 &` parameters and a `bool` result: `andi 0xff` on both ways.
- Statements before `sqrtf` in an inline function of their own line give the `nop; nop` (`cVec::magnitudeXZ`).
- Functions defined `inline` at the end of the file stand behind the type function and are not inlined before it.
- `Sys.m_FrameNo` stays `int` (`cModel` needs the sign); the scenery uses it as `u32`.
