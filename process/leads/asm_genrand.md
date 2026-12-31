# `genrand_real` (0x30f518, `dbObj`): `mtc1; cvt.s.w` without the `nop`

One place, one function (52 bytes). A proposal, nothing is landed; the function stays an `INCLUDE_ASM`.

- **The game**: `mtc1 $v0,$f4; cvt.s.w $f1,$f4`. No `nop` between, and two registers. Scan of main and 81 modules (`mtc1` directly followed by its reader): in the game's own code this is the only one;
  all others are in the libraries (0x3a2ed8 on, other compilers). The usual pair of the compiler has the `nop` and one register, over 1,200 places in finished functions.
- **C++ tried**: `int`, `u32`, `s64`, `u16`, union, `double`, locals, division for multiplication: 64.3% at best, always the `nop`. Options one by one (`-O0`, `-O1`, `-O3`, no scheduling, `-ffast-math`, `-ffloat-store`, `-mips4`, `-mlong64`,
  no gcse, no regmove): the `nop` in all of them; 78.6 with `-fno-schedule-insns`, one more at `-O1`. The `nop` is added by the assembler in its `reorder` mode; the compiler never leaves that mode around a conversion.
- `itof()`: 78.6. Two registers chosen by the compiler: 78.6. `$f4` by name: 92.9, only the `nop` left.
- **MATCH** only with: `.set noreorder; mtc1 %1, $f4; cvt.s.w %0, $f4; .set reorder`, `volatile`, clobber `"$f4"`. Not volatile, or without the fixed `$f4`: 69.2.

Against it: one place only, so nothing independent confirms the text, and it is another text than `itof()`. For it: the missing `nop` is a sign the compiler and its assembler cannot give. The second review is below.

## Second review (31 December 2026), made to refute it

**No natural origin found; what stays open is the exact text.** Nothing was added; the main session decides.

| condition of `CLAUDE.md` §4 | verdict |
| --- | --- |
| 1. the game's code shows it | **holds, by its first half only**: the compiler cannot make these instructions. The second half (the same block in several places) fails: one place |
| 2. natural C++ tried | **holds**: 10 more forms, 78.6 at best, and the reasons below exclude every form, not only those tried |
| 3. a fresh agent tried to refute it | **could not** |
| 4. it holds these instructions and nothing more | **can be kept**, but other texts match as well, so the text is a GUESS |

- **Own scan** (main up to 0x31f000 and 81 modules, every reader behind `mtc1`: `cvt.s.w`, arithmetic, compares, `mfc1`, `swc1`): 15,427 `mtc1`, 3,299 with a `nop`, and this is the only one whose result is read at once. All 96 others are in the libraries (0x329490 on), all but
  `powf`/`sqrtf` through one register. `cvt.s.w` with two registers: 5 more in the game's code, all behind `cvt.w.s`, none behind `mtc1`.
- **The compiler**: all eight builds have the same text for the conversion, `mtc1 %1,%0%#` and `cvt.s.w %0,%0`: one register always, and `%#` is a `nop` just where the assembler would not add one. So neither half of the pair can come from it, whatever the C++ is.
  A whole number is never in an FPU register, so `register int` in `$f4` is refused; `register f32` in `$f4` or `$f1` gives the usual pair; a union gives `mtc1 $v0,$f4` but then needs assembly for the conversion, and the `nop` comes back (71.4).
- **The assembler of 1.36**, 12 surroundings and all options it takes (`-O0` to `-O3`, `-g`, `-sn`, `-no-align`, `-Wdivbug-on`): the `nop` always, also with a label, a change of section, `#APP` or `.set nobopt`, `nomove`, `volatile`, `noat` between or before,
  and also when only the `cvt.s.w` stands in `noreorder`. No `nop` only when the `mtc1` itself is in `noreorder`, or with the slip `mtc1 $v0, $4` (it takes `$4` for `$f4` but does not see that the next one reads it).
- **Public code**: the public Mersenne Twister has at this place plain C (`genrand_int32() * (1.0 / 4294967295.0)`, `genrand_int32() >> 1`), no assembly. No header of the console's kit with such a conversion is known to me (from memory, nothing was looked up). So the piece is the game's own.
- **Vector form**: none; no instruction of the vector unit is in the function.
- **Place**: directly behind `genrand_int32`, called only by `fRand0_1` and `fRand1_1`. It takes the place of `genrand_real1`; the frame, the call, the constant and the product are the compiler's. This speaks for a helper or a piece written in the function, not for a function in assembly.

Against the text: these match equally: `noreorder` with or without the clobber `"$f4"` or `"memory"`; the shift by 1 inside the block; written directly in the function; `mtc1 %1, $4; cvt.s.w %0, $f4` without `noreorder`. Not: with the product inside (80.0), a temporary chosen by the compiler (84.6: `$f0`),
two statements (84.6), not `volatile` (69.2). The game's other hand-written `mtc1; cvt.s.w` (`Adjust_theta`) stands in `reorder` and has its `nop`.
If it is accepted: only the pair, `volatile`, clobber `"$f4"`, marked `GUESS` for its text, used here and nowhere else; `itof()` stays as it is.

**Decided by the main session, 31 December 2026: allowed**, as the four conditions hold and two agents could not refute it; one place, and nothing else may use it. The name and the text are a GUESS.
