# Review of the rare vector operations: may they become inline helpers?

**Decided on 25 December 2026:** 1, 2, 3 and 4 are live in `include/vu0.h` and `include/vec.h` (`v += s`, `v -= s`, `v *= w`, copy and `=` of `cMatrix`). For 2 and 3 one matching function is enough, because the compiler has no such
instruction at all. **5 waits**: an inline product of two matrices stays `INCLUDE_ASM`.

Made to refute them. The main session decides. The proposed text is `asm_rare/vu0.h` and `asm_rare/vec.h`; the samples beside it were compiled with exactly that text.

| candidate | places | functions | verdict | compiled |
| --- | --- | --- | --- | --- |
| 1 number added to x, y, z | 6 | 6 | **not refuted** | 2 of 6 match, different files |
| 2 number subtracted | 1 | 1 | block **not refuted**; a single place | the one function matches, but does not decide the operands |
| 3 `vmul.xyz` of two vectors | 5 | 2 | **not refuted**, on one function | 0x15c928 matches; 0x24a0b0 not tried |
| 4 copy of a matrix | 5 | 4 | **not refuted**, only without a clobber | 3 of 4 match, three files; 0x2f8570 not tried |
| 5 product of two matrices | 9 | 3 | block **not refuted**, operands of the helper **not decidable** | 1 of 3 matches; 0x14d0e8 stays at 95%; 0x14c7e8 not tried |

Advice: 1 and 4 can go in. 2 and 3 rest on one function each: 0x24a0b0 would be the second for 3, there is none for 2, whose operands are taken over from 1. 5 should wait until 0x14d0e8 or 0x14c7e8 matches.

## The places
Own scan of every function of main and the 81 modules: each run of vector instructions was sorted, and what is left after the blocks that are allowed already was looked through. **All places are in main, none in a module.**
Inside a candidate all places are the same but for base register and offset. No block is split by another instruction.

| block | words (base and offset as in the first place) |
| --- | --- |
| 1 | `dba40030 44080000 48a82800 4bc52100 fba40030`: `lqc2 $vf4, d; mfc1 $t0, $f0; qmtc2.ni $t0, $vf5; vaddx.xyz $vf4, $vf4, $vf5x; sqc2 $vf4, d` |
| 2 | `da040330 44081000 48a82800 4bc52104 fa040330`: the same with `vsubx.xyz`, number in `$f2` |
| 3 | `dba40000 da250000 4bc5212a fba40000`: `lqc2 $vf4, d; lqc2 $vf5, 0(s); vmul.xyz $vf4, $vf4, $vf5; sqc2 $vf4, d` |
| 4 | `d8440000 d8450010 d8460020 d8470030 fa840000 fa850010 fa860020 fa870030`: `lqc2 $vf4..$vf7` from 0, 16, 32, 48(s), `sqc2` to the same of d |
| 5 | `d8440000 d8450010 d8460020 d8470030 dba80000 dba90010 dbaa0020 dbab0030`, `4be821bc 4be828bd 4be830be 4be83b0b`, `4be921bc 4be928bd 4be930be 4be93b4b`, `4bea21bc 4bea28bd 4bea30be 4bea3b8b`, `4beb21bc 4beb28bd 4beb30be 4beb3bcb`, `fbac0000 fbad0010 fbae0020 fbaf0030`: a in `$vf4..7`, b in `$vf8..11`, result in `$vf12..15` |

1. 0x171f04 (in 0x171de8), 0x180b40 (0x180a10), 0x183e20 (0x183980), 0x1ac178 (0x1abe80), 0x1bd278 (`cOmDoor::setObjCollision`), 0x1bda50 (`cOmDoor2::setObjCollision`). Always 0.1f to a vector on the stack.
2. 0x1bbd58 (0x1bbc08), a member at 0x330.
3. 0x15cb84, 0x15cb94, 0x15cba4, 0x15cbb4 (all in 0x15c928, `Gp_draw_rect`), 0x24a1f0 (0x24a0b0).
4. 0x133cdc (0x133bc8), 0x157510 (0x1574f0), 0x2f8bcc and 0x2f8ca4 (0x2f8570), 0x3079f4 (0x3079c8).
5. 0x133c24 (0x133bc8), 0x14cb88, 0x14cd84, 0x14cdf8, 0x14cfb8 (0x14c7e8), 0x14d188, 0x14d204, 0x14d468, 0x14d62c (0x14d0e8).

The functions `sceVu0...` from 0x30a2b0 on are other code: sums and products there are `.xyzw` with the result in `$vf6`, the matrix product is a loop over the rows.

## Without assembly
- **1, 2, 3, 5: impossible.** `cc1plus` has the texts `lqc2`, `sqc2`, `qmtc2`, `qmfc2`, `vmove` and no `vadd`, `vsub`, `vmul`, `vmadd`. No library function is one of these blocks. 0x14d0e8 calls `sceVu0MulMatrix`, `MtxMultiply` and
  `sceVu0CopyMatrix` besides its four inline products. Plain numbers (three `add.s`, `sub.s`, `mul.s`) give 28% and 26% (the doors), 88% (0x1bbc08), 82% (0x15c928).
- **4: the instructions are possible** (four `u128` register variables), but no C++ form gives a function. Scores in percent:

| source of the copy | 0x1574f0 | 0x3079c8 | 0x133bc8 |
| --- | --- | --- | --- |
| proposed helper | **match** | **match** | **match** |
| `u128` in `$vf4..7`, through `volatile` memory | 89 | 37 | 97 |
| `u128` in `$vf4..7` | 78 | 37 | - |
| struct of four `u128` (`lq` / `sq`) | 44 | 33 | 88 |
| rows as aligned structs in a loop | 44 | 50 | - |
| 16 numbers in two loops | 31 | 39 | - |
| `__builtin_memcpy` | 19 | 30 | - |
| `sceVu0CopyMatrix` | 11 | 47 | - |

  `-`: compiled only in a draft whose end did not match yet, so no fair number. 0x3079c8 is the clearest: in C++ the stores of `ZeroVec` are mixed into the copy, in the game they stand behind it.

## Which operands
The number is the score in percent where a form gives no match.

| | forms that match | excluded |
| --- | --- | --- |
| 1 (both doors) | `"=m"(d) : "f"(s) : "$8"`, also without `"$8"` | clobber `"memory"` 67, 83; address in a register 65, 81; not `volatile` 47, 52; `vadd.xyz` with {s, s, s} 63, 79 |
| 2 (0x1bbc08) | the form of 1; also not `volatile`, without `"$8"`, with `"memory"` | address in a register 98; `vsub.xyz` with {s, s, s} 86 |
| 3 (0x15c928) | `"=m"(d) : "r"(s)` | not `volatile` 98.8; operands exchanged 98.0; source as `"m"` 96.5; address in a register 89 |
| 4 (the three) | `: "r"(d), "r"(s)`, in a helper or in the member | output `"=m"` for the matrix 44, 93, 98; clobber `"memory"` 98.3 in 0x133bc8, though it matches in the other two |
| 5 (0x133bc8) | nothing, `"memory"` or `"=m"` for the matrix | - |
| 5 (0x14d0e8, no match) | - | `"memory"` 95; `"=m"` 89; nothing 46 |

- 3: the numbers were measured with 0.9333333f for the constant 448 / 480, which costs 0.4 in every form; with it right the proposed form matches. A `"memory"` clobber had the same score as the proposed form.
- **The copy does not tell the compiler that it writes memory.** Only 0x133bc8 excludes the clobber (`addiu $a1, $sp, 0x40` behind the block; with it the address stays in a saved register).
  A caller that reads the copied matrix by its members right behind the copy could get an old value. That is a danger for new code, not seen in the compiled functions.
- The product seems to want the clobber, the copy refuses it, and `vu0UnitMatrix` has a third form. That is odd for helpers of one hand, and one more reason to wait with the product.
- `mfc1` belongs to blocks 1 and 2 as in `vu0ScaleVectorXYZ`: always `$t0`, always between the same two instructions.

## Which member
- 1, 2, 3: `+=` and `-=` with a number, `*=` with a vector: the result is always the first operand. That they are operators is ours. In 0x15c928 it is `pos[i] *= scale;` four times.
- 4: 0x1574f0 and 0x3079c8 are the constructors of global objects from a table in `.data`: a copy constructor or one that takes an array, the same code. In 0x133bc8 `operator=` stands in the sample; the copy constructor gave the same score.
  So the class needs both, and with them an empty `cMatrix()`. Which of them the programmers wrote is not decided.
- 5: d is a in two places (0x14cdf8, 0x14d468), b in two (0x133c24, 0x14cd84), another matrix in five: a function of three matrices, no `*=`. `mulMatrix` is a name of ours.

## The proposed headers against the finished code
12 finished files that use `cMatrix` or stand near it (`mtx`, `mtx_scale`, `cParts`, `cDamageUnit`, `cOl12`, `cOl13`, `cOm55`, `esp16`, `cEm12`, `cEm7a`, `cCamera`, `cOmDoor`) were compiled with the live and with the
proposed `vec.h` (`cNode` could not be read by the script): 124 functions match with both, the same ones. The other files and the whole build were not tried: that has to happen when the headers land.

## Samples in `asm_rare/`
- `samples.cpp`: `cOmDoor::setObjCollision` (113 instructions), `cOmDoor2::setObjCollision` (110), 0x1bbc08 (143), 0x15c928 (253), 0x133bc8 (118): all match.
- `init_1574f0.cpp` (18), `init_3079c8.cpp` (30): match. `UnitTable` is a name of ours, for two different addresses.
- `draft_14d0e8.cpp`: 95%, no match. Open: `pCamWork` keeps its address in a saved register, the game computes it anew.
