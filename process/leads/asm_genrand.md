# `genrand_real` (0x30f518, `dbObj`): `mtc1; cvt.s.w` without the `nop`

One place, one function (52 bytes). A proposal, nothing is landed; the function stays an `INCLUDE_ASM`.

- **The game**: `mtc1 $v0,$f4; cvt.s.w $f1,$f4`. No `nop` between, and two registers. Scan of main and 81 modules (`mtc1` directly followed by its reader): in the game's own code this is the only one;
  all others are in the libraries (0x3a2ed8 on, other compilers). The usual pair of the compiler has the `nop` and one register, over 1,200 places in finished functions.
- **C++ tried**: `int`, `u32`, `s64`, `u16`, union, `double`, locals, division for multiplication: 64.3% at best, always the `nop`. Options one by one (`-O0`, `-O1`, `-O3`, no scheduling, `-ffast-math`, `-ffloat-store`, `-mips4`, `-mlong64`,
  no gcse, no regmove): the `nop` in all of them; 78.6 with `-fno-schedule-insns`, one more at `-O1`. The `nop` is added by the assembler in its `reorder` mode; the compiler never leaves that mode around a conversion.
- `itof()`: 78.6. Two registers chosen by the compiler: 78.6. `$f4` by name: 92.9, only the `nop` left.
- **MATCH** only with: `.set noreorder; mtc1 %1, $f4; cvt.s.w %0, $f4; .set reorder`, `volatile`, clobber `"$f4"`. Not volatile, or without the fixed `$f4`: 69.2.

Against it: one place only, so nothing independent confirms the text, and it is another text than `itof()`. For it: the missing `nop` is a sign the compiler and its assembler cannot give. No second agent has looked at it yet.
