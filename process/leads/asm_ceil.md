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

## Second review (a fresh agent, 31 December 2026): could not be refuted

Own scan, all kinds of "likely" branch, main and all modules still in `asm/`: 13,292 of them (`beql` 5,828, `bnel` 5,745, `bc1tl` 650, `bc1fl` 471, the others 598). **One has a `nop` in its slot: this one.**
The compiler takes the likely form only together with an instruction for the slot, so an empty one never comes from it.

| CLAUDE.md §4 | verdict |
| --- | --- |
| 1. instructions the compiler never makes | **holds.** `cvt.w.s; cvt.s.w` from one register, `mfc1` from it behind that, and `bc1tl` with an empty slot. One place only: the case rests on the instructions |
| 2. natural C++ tried | **holds.** 20 more forms, none gives a `bc1tl` or the conversion: `ceilf`, `ceil` (calls; the compiler has no `__builtin_ceil`/`ceilf`: error), a macro `(int)x == x ? (int)x : (int)x + 1`, inline functions with `x > (f32)n ? n + 1 : n`, `!=`, `n + (t != x)`, `(f32)(int)x` first, `switch`, `(u32)x`, loops that count up, `x + 0.99999f`; best 96.13 |
| ... with the helpers of `fpu.h` | `fpuTruncate()`, `ftoi()`, `itof()`, together and alone: best 96.13. The three conversions as one block with the test in C++ (`if`, `while`/`break`, `switch`, with an empty or a `nop` statement in the arm): 93.85 to 96.69, always `bc1t`, `bc1f` or a filled `bc1fl` |
| 3. second agent | this review |
| 4. nothing more than these instructions | **holds, and it can be smaller than the note above says.** Block from `cvt.w.s` to `addiu`; the test for below zero in front of it is compiled code and stays outside |

**Where the empty slot comes from**: the text needs no `nop` and no `.set noreorder`. The plain form is a full MATCH (179 of 179); the assembler adds the `nop` behind `c.eq.s` and the one in the slot itself, since it never moves an
instruction into the slot of a likely branch. With `bc1t` the assembler writes `bc1t` (99.44), so the programmer wrote `bc1tl`:
`"cvt.w.s $f0, %1; cvt.s.w $f1, $f0; mfc1 %0, $f0; c.eq.s $f1, %1; bc1tl 1f; addiu %0, %0, 1; 1:" : "=r"(n) : "f"(x) : "$f0", "$f1"`.
$f0 for the whole number and one block for one conversion are the way of `fpuTruncate()` and `ftoi()`: the same family. For an x below zero it would be wrong (-1.5 gives 0), which is why the test stands in front of it.
Advice: allow it as `fpuCeil()` in `include/fpu.h` (GUESS for the name), used here only.

**Decided by the main session, 31 December 2026: allowed**, as the four conditions hold and two agents could not refute it; one place, and nothing else may use it. The name and the text are a GUESS.
