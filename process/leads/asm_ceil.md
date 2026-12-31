# getMotionCurve (0x159ac8, 716 bytes): a number rounded up, one block of assembly?

For the main session. No helper was added; the function stays an `INCLUDE_ASM` line.

At 0x159b10, between compiled code: `cvt.w.s $f0, $f20; cvt.s.w $f1, $f0; mfc1 $s1, $f0; c.eq.s $f1, $f20; nop; bc1tl +2; nop; addiu $s1, $s1, 1`: `(int)x`, one more when that is not x. A test for below zero (gives 0) stands in front of it and is compiled code.

**Three things the compiler never does:**
1. `cvt.s.w` directly from the register of `cvt.w.s`: it keeps no whole number in an FPU register (`asm_conv_review.md`, 0 of 494 places).
2. `mfc1` from the same register behind it (the picture of `ftoi`).
3. **`bc1tl` with a `nop` in its slot.** Own scan of the whole main program: 997 `bc1fl` / `bc1tl`, this is the only one with an empty slot. The compiler makes the likely branch only when it has something for the slot;
   else it writes `bc1t; nop`. So the branch is inside the block too, not only the conversion.

**With the block the function matches completely** (179 of 179), with each of `volatile` or not, clobbers `"$f0", "$f1"`, `"$f0"`, none, with and without `"memory"`:
`"cvt.w.s $f0, %1; cvt.s.w $f1, $f0; mfc1 %0, $f0; .set noreorder; c.eq.s $f1, %1; nop; bc1tl 1f; nop; addiu %0, %0, 1; 1: .set reorder" : "=r"(r) : "f"(x)`.

| in its place | best |
| --- | --- |
| `cvt.w.s; cvt.s.w; mfc1` alone, the test and the step in C++ (8 forms) | 98.3 (177 instructions, `bc1fl; addiu`) |
| `fpuTruncate()` and `(int)`, 3 forms | 98.3 |
| `ftoi()` | 96.1 |
| C++ only: `if ((int)no != x) no++`, `no += (..)`, `frame > n`, a jump | 96.1 |
| `ceilf()` | 84.0, a call |

**Against it:** one place in the game. It rests on condition 1 (instructions that the compiler never makes), not on repetition. A second, fresh agent has to try to refute it.
