# Review of the conversions of numbers: may they become inline helpers?

Made to refute them. The main session decides. The proposed text is `asm_conv/fpu.h` (the live `fpu.h` and four functions); the samples beside it were compiled with exactly that text.

| candidate | places | functions | verdict | compiled with the proposed header |
| --- | --- | --- | --- | --- |
| 1 `itof` | words the same as the compiler's, so not countable | - | **not refuted, but weaker**: one function decides it | `getSetDataPos`; 0x2fa350 and 0x2fa3e0 match too, also without it |
| 2 `ftoi` | 40 | 17 | **not refuted** | 5 match in 4 files |
| 3a cut number, `fpuTruncate` | 5, with 0x159b10 | 4 | **not refuted**, with a `memory` clobber | `RoundFloat`, `MESH::scrollTexture`: 2 files |
| 3b its fraction, `fpuFraction` (new) | 13 | 7 | block **not refuted**, operands rest on one function | `RoundFloat`; the 12 places in the modules not tried |

Advice: 2 and 3a can go in, 3b with them (`RoundFloat` needs both). 1: `getSetDataPos` needs it and nothing speaks against it, but it has one deciding function; `translateSaveItem` or `setEmAll` would be the second.

## The places
Own scan of main and the 81 modules: 553 `cvt.w.s` (our disassembler prints it as `trunc.w.s`), 1,516 `cvt.s.w`, no real `trunc.w.s`.

| `cvt.w.s` followed by | places | the compiler |
| --- | --- | --- |
| `mfc1`, another register | 441 | its normal form |
| `swc1`, another register | 53 | its normal form for a result in memory |
| `mfc1`, **the same register** | 40, all in main | never |
| `cvt.s.w` at once, always through `$f0` | 18: main 6, r501 11, r505 1 | never |
| something else | 1, `Adjust_theta` | a function written as a whole in assembly (0x1f7d48), no evidence for a helper |

- **2 has two uses.** 24 places are plain: positions (`cEmSetParam`, `cRoomSave`, `cCoreSave`), but also an angle (`cCoreSave` 0x1fb0fc, 0x1fb28c) and numbers of effects (0x2fa350, 0x2fa3e0).
  16 stand behind a test: below zero gives 0, else the conversion: `Trans__6cModel`, 0x29e8e0, 0x2a39a8, 0x2bc0f8, 0x2bc950, 0x2c5ea8 (4), 0x2d8070 (3), 0x2d81a0 (3), `cOtManager::getNo`. That is a conversion to `u32`.
  Its reason: for `(u32)x` the compiler calls `fptoui`, slow code without the FPU. The game has 53 such calls in main, some in the same file (`cScrSpriteDraw`). So the lead's sentence "the helper belongs to the positions" is wrong.
- **3**: all 13 places with the result in `$f0` are followed by `sub.s y, x, $f0`; the 5 others have the result elsewhere and another use. That gives two helpers.
  0x159b10 has `mfc1 $s1, $f0` behind the pair: a relative of 3a, not one of the two; it rounds up. One place, not proposed.
- Vector code stands near some places only by the type of the position; there is no link to the vector unit. `sceVu0FTOI0Vector` is not in them.

## Without assembly
- **2 and 3 are impossible**: the compiler keeps no whole number in an FPU register. `register int r __asm__("$f0")` is refused ("isn't suitable for data type"), an `int` as `"f"` operand too ("impossible register constraint").
  Its text for `int` to `f32` has a load in front in every case (`mtc1` or `l.s`, `%#`, `cvt.s.w`), so the bare pair cannot come from it. Its `cvt.w.s` to a general register goes through a scratch that is never the source: 0 of 494 places.
- 31 C++ forms of `updateSetDataPos`: casts to `int`, `s16`, `u16`, `u32`, `s64`; inline functions by value, by reference, with the result as reference; `volatile` number and member; unions; constructor and operator of a struct of
  three `s16`; three `int`; bit fields; template; class of a fixed-point number; macro; loop; `double`; `sceVu0FTOI0Vector`. Best 81.25%, always the registers. `getNo` had 300 forms before, best 92%.
- 60 forms of `getSetDataPos` without a helper. The words are the compiler's; only the order is not. **The strongest attack**: a loop that runs once (`do { } while (0)`, `while (1) { break; }`) inside an inline function or macro keeps
  the scheduler from moving anything across it. 97.92%, every instruction equal, one `nop` too many: the label behind such a loop is aligned to 8 bytes, the game's label 0x2955ac is not. 6 kinds of such a loop, each with this `nop`.
- Options for the file: 20 tried (`-O1`, `-O3`, `-Os`, no scheduling 1, 2, both, no gcse, `-ffloat-store`, `-mno-split-addresses`, `-ffast-math`...): none gives a match. Without the first scheduling 7 of the 15 finished functions of the file still match, with `-O1` 2.
- The assembler adds the `nop` behind `mtc1`, nothing else.

## Which operands
Score in percent, 100 = match. Every form is one `__asm__`.

| `ftoi` | `updateSetDataPos` | `getNo` | `initEm` | 0x1fb1c0 |
| --- | --- | --- | --- | --- |
| **`"=f"(x), "=r"(r) : "0"(x)`** | 100 | 100 | 100 | 98.6 |
| `"=r"(r), "=f"(x) : "1"(x)` (the lead) | 100 | 100 | 88.9 | 87.0 |
| the same, not `volatile` | 100 | 100 | 69.4 | 72.5 |
| `"=r"(r) : "f"(x)`, x changed behind the compiler's back | 100 | 73.1 | 100 | 98.6 |
| the same with `"memory"` | 100 | 100 | 100 | 98.6 |
| two `__asm__`, `volatile` | 100 | 76.9 | 100 | 85.5 |
| through a fixed `$f0` | 68.8 | 85.2 | 80.6 | 75.4 |
| a second register as output | 81.2 | 100 | 80.6 | 75.4 |
| none | 81.2 | 92.3 | 84.7 | 69.6 |

- 0x1fb1c0 is `updateSaveItem`: 68 of 69 are equal, left is the order of the operands of one `addu`. It is no evidence for more than that.
- **`"memory"`**: 0x2fa350 and 0x2fa3e0 load `*p` again; one of `ftoi` and `itof` has the clobber, which one is open there (without it in both: 91.4 at best). `translateSaveItem` loads `m_pSave` again between the three numbers it reads: `itof` with it 83.7, without 80.5 (a draft at 89% at best).
  For `ftoi` it is not decided: with and without match the same functions as long as `itof` has it. The header has it in all four, because `fpuTruncate` proves it.
- `itof`: `volatile` is needed in `getSetDataPos` (without 61.7; with `"memory"` alone 91.5); the clobber is free there. A fixed `$f0` 70.2. If the text has the `nop` cannot be seen. `translateSaveItem` prefers the clobber without `volatile` (88.6 to 83.7): the one point against this form.

| `fpuTruncate` | `scrollTexture` | `RoundFloat`, with `fpuFraction` |
| --- | --- | --- |
| **`"=f"(r) : "f"(x) : "$f0", "memory"`** | 100 | 100 |
| only `"$f0"` | 70.0 | 100 |
| only `"memory"` | 70.0 | not tried |
| no clobber | 67.5 | 66.7 |
| the temporary as a second output, 3 forms | 65 or less | 57 (without `fpuFraction`) |
| none | 63.4 | 59.1 |

`fpuFraction`: `volatile` and `"memory"` are free; without `"$f0"` 90.5; x as input and output 52.4. With `x - fpuTruncate(x)` in its place `RoundFloat` stays at 90.5: the reason for the second helper.

## Samples in `asm_conv/`
All match with the header beside them: `cEmSetParam.cpp` (`updateSetDataPos` 32 instructions, `getSetDataPos` 47), `cOtManager.cpp` (`getNo` 26), `cRoomSave.cpp` (`initEm` 72), `effEvent.cpp` (0x2fa350 and 0x2fa3e0, 35 each; the names of their
two globals are open), `motion_math.cpp` (`RoundFloat` 21), `mesh.cpp` (`scrollTexture` 40).
`initEm` needed `setEm(&m_pSave->m_Em[i], &pSet[i])` with this `ftoi`: the address of the element was no cause of its own.

Not done: 0x2951b0 with the new form; `setEmAll` (95.6 with `itof`, 92.8 at best without `volatile`, 89.4 without `itof`; left are stack places); `keepEm` (92.6); the places in r501 and r505; the finished files against the new header.
