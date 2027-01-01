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

## The place in r505 (26 December 2026, read only, nothing compiled)
`cR505::ElectricTask` 0xcc4: `mtc1 $v0, $f12; cvt.s.w; div.s $f12, $f12, $f1; cvt.w.s $f0, $f12; cvt.s.w $f0, $f0; sub.s $f12, $f12, $f0`, then the constants 2 pi and pi: a counter (+0x14 of a small object, one more in each frame)
divided by its period (+0x18, only when it is above 0) and the fraction of it as an angle from -pi to pi. That is the picture of `fpuFraction` (3a) with the result in the register of the number. The function is not written yet; it decides the question.

Compiled on 27 December 2026 (`process/parked/r505/ElectricTask.cpp`). **No full match yet, so the question is not decided.** The function is at 90.3% for another reason (constants of a loop, far from this place).
Of the block itself, from `mtc1` to the call of `capVu0Sin`, all 17 instructions with their registers are equal with
`"cvt.w.s $f0, %1; cvt.s.w $f0, $f0; sub.s %0, %1, $f0" : "=f"(r) : "f"(x) : "$f0", "memory"`. In its place `x - fpuTruncate(x)` gives `cvt.s.w $f1, $f0; sub.s $f12, $f12, $f1` (89.6),
`x - (f32)(int)x` and `x -= (int)x` go through a general register (435 instructions for 431; 87.1), `x - (f32)ftoi(x)` too (437; 87.6).

## The places in r501 (27 December 2026, compiled)

The fraction stands in `Move` (2), `MoveScroll` (3), `UFOTask` (1), `UFO::move` (4) and `CannonGame::game` (2), always `cvt.w.s $f0, x; cvt.s.w $f0, $f0; sub.s`. **No full match yet, the question stays open.**
The nearest is `MoveScroll` with the helper of the r505 draft: 95.5%, 199 of 199 instructions, what differs in the part looked at are the registers of 550 and `m_ScrollZ` in front of the third place ($f2, $f1; the game $f3, $f2). A form without the helper was not compiled for r501.
In the same file `UFO::move` has `(f32)(int)frand(..)` as `cvt.w.s; mfc1; mtc1; cvt.s.w`: the plain C++ form goes through a general register there, the fraction does not.

## The fraction is decided by four full matches (31 December 2026); a second helper for the remainder. Waits for a second agent

**`fpuFraction`, `cvt.w.s $f0, x; cvt.s.w $f0, $f0; sub.s y, x, $f0`.** Places, own scan of all words `cvt.w.s` with `cvt.s.w` behind them, main and 81 modules: 13 (0x1574ac; r501 0xfa0, 0x178c, 0x17c4, 0x2968, 0x29b0, 0x2b3c, 0x5c38, 0x5c84, 0x6f94, 0x6fbc, 0x71a0; r505 0xcc4).
11 of them are the fraction; 0x17c4 and 0x2b3c are the middle of another block (below). Only these two have the result in `$f0`, which a helper that names `$f0` as used up can never give: that was the reason why `MoveScroll` stayed at 95.5%.

**`fpuRemainder(x, range)` (new): `div.s $f1, x, range; cvt.w.s $f0, $f1; cvt.s.w $f0, $f0; sub.s $f0, $f1, $f0; mul.s y, $f0, range`**, all with fixed registers. 2 places in 2 functions of one file: `cR501::Move` 0x17c4, `cR501::MoveScroll` 0x2b3c.

With both `cR501::Move` (428), `cR501::MoveScroll` (796), `UFO::move` (1,500 bytes, 3 fractions) and `RoundFloat` (84) match completely: `process/parked/r501/`, `process/parked/motion_math/`. Scores in percent, MATCH = all equal:
| instead of `fpuFraction` | `MoveScroll` | `Move` | `UFO::move` | `RoundFloat` |
| --- | --- | --- | --- | --- |
| **the block, volatile, clobbers `"$f0", "memory"`** (as `fpuTruncate`) | MATCH | MATCH | MATCH | MATCH |
| the same without `"memory"` | MATCH | MATCH | 99.5 | MATCH |
| the same, not volatile | 91.0 | 80.4 | 96.8 | MATCH |
| x as input and output | MATCH | MATCH | 99.5 | 52.4 |
| no clobber | 98.5 | 85.1 | 96.0 | 90.5 |
| `x - fpuTruncate(x)` | 98.0 | 97.2 | 98.1 | 90.5 |
| the pair into a variable in `$f0`, the subtraction in C++ | 98.5 | 87.9 | 97.9 | 90.5 |
| the pair into any register, the subtraction in C++ | 97.0 | 84.1 | 95.2 | 66.7 |
| C++: `x - (f32)(int)x`, also with a local | 85.4 | 78.2 | 89.2 | 62.5 |
| C++: through a `volatile int`; through `long` | 75.6; 82.3 | 69.6; 71.7 | 80.3; 89.2 | 40.7; 28.6 |

| instead of `fpuRemainder` | `MoveScroll` | `Move` |
| --- | --- | --- |
| **the block, volatile, clobbers `"$f0", "$f1"`**, also with `"memory"` | MATCH | MATCH |
| not volatile; no clobber; only `"$f0"` | 92.0; 94.0; 96.0 | 97.2; 86.0; 85.1 |
| `fpuFraction(x / range) * range`, five spellings, also with the quotient in `$f1` | 95.5 | 84.1 (94.4 with two statements) |
| `x - fpuTruncate(x / range) * range` | 98.5 | 87.9 |
| C++ with `(int)`, two forms | 86.9; 87.9 | 80.0; 92.7 |

| condition | `fpuFraction` | `fpuRemainder` |
| --- | --- | --- |
| 1 the game shows it | **holds**: `cvt.w.s` and `cvt.s.w` in one register never come from the compiler; 11 places, 3 files | **holds** by the same pair; as a block of five only 2 places in one file |
| 2 C++ was tried | **holds** | **holds** |
| 3 a second agent | open | open |
| 4 nothing more inside | **holds**: the subtraction outside does not match | **not certain**: `div.s` and `mul.s` are ordinary; inside because no form with them outside matches, and `$f1` is fixed in both places |

Not tried for `fpuRemainder`: `fmodf` (not in `math.h`). `UFOTask`, `CannonGame::game` and `ElectricTask` hold the other places and are open for other reasons.

## Second review of the fraction and the remainder (31 December 2026, a fresh agent that tried to refute them)

Own scan (`cvt.w.s d` with `cvt.s.w` from the same register within three instructions): the same 18 places, and 4 in the libraries that go through a general register, as compiled code does. The four matches repeated. About 230 versions compiled on `Move`, `MoveScroll` and `UFO::move`.

**`fpuFraction`: stands**, with exactly `"cvt.w.s $f0, %1; cvt.s.w $f0, $f0; sub.s %0, %1, $f0" : "=f"(r) : "f"(x) : "$f0", "memory"`, volatile.
- Strongest attack: only the pair is assembly, `$f0` is what the compiler would take anyway, `x - r` is C++. Refuted by `UFO::move`: the game keeps x in `$f1` while `$f0` is free, so the block uses `$f0` up. Compiled 95.2 (pair in any register), 97.9 (pair in `$f0`);
  one register for all three 94.9; the temporary as a second output 96.0; each volatile or not, with and without `"memory"`.
- `"memory"` rests on one place: `m_Pos.y` is loaded again behind the fraction in `UFO::move`. 9 other spellings of these three lines without the clobber: 99.47 at best. `fpuTruncate` needs it as well.
- x as input and output matches in r501 but not in `RoundFloat` (52.4).

**`fpuRemainder`: stands, but on 2 places in one file.** Smallest text: `"div.s $f1, %1, %2; cvt.w.s $f0, $f1; cvt.s.w $f0, $f0; sub.s $f0, $f1, $f0; mul.s %0, $f0, %2" : "=f"(r) : "f"(x), "f"(range) : "$f0", "$f1"`, volatile; no `"memory"`.
| held in assembly | best over all spellings, `Move` | `MoveScroll` |
| --- | --- | --- |
| all five | MATCH | MATCH |
| without `mul.s` | 85.1 | 99.5 |
| without `div.s` | 96.3 (one store too many) | 96.0 |
| `fpuFraction`, division and product in C++ | 95.3 | 97.0 |
| `fpuTruncate`, the rest in C++ | 87.9 | 98.5 |
| the pair alone, quotient and result bound to `$f1` and `$f0` | 85.1 | 95.5 |
| nothing (`(int)`) | 92.7 | 87.9 |
| all five, only one of the two registers named; not volatile; in three blocks | 86.0; 98.1; 91.6 | 96.0; 93.0; 99.0 |

The spellings: value, reference, macro, one variable or a new one per step, five forms of the caller in both functions. No single form comes near in both.
- Why the `mul.s` is inside: in `Move` compiled code moves the argument of the next call in front of the store behind a product, the game does not; in `MoveScroll` it moves the shift for `m_LayerZ[i]`. Why the `div.s` is inside: x is in `$f2` and the quotient in `$f1` in both places, although x is not needed any more.
- `fpuFraction` cannot be part of it: its result can never be `$f0`, which it uses up; here it is. `fmodf` is no explanation: that is a call, and it multiplies before it subtracts.

| condition | `fpuFraction` | `fpuRemainder` |
| --- | --- | --- |
| 1 the game shows it | **holds** (11 places, 3 files) | **holds** by the pair, which the compiler never makes; the block of five: 2 functions, 1 file, so not "several independent places" |
| 2 C++ was tried | **holds** | **holds** |
| 3 a second agent | **not refuted** | **not refuted** |
| 4 nothing more inside | **holds** | **holds by compiling**: each ordinary instruction taken out breaks both matches |

### Decided (31 December 2026)
`fpuFraction` is in `include/fpu.h`. `fpuRemainder` is **not allowed** (2 places in one file): `Move` and `MoveScroll` of r501 stay `INCLUDE_ASM`.
`UFO::move` matches but waits for `UFOTask`: it is an inline function of the class, and the compiler writes it only when a function of the file calls it.

### Third look at the remainder (1 January 2027, a fresh agent): not possible with the allowed helpers, and the reason is simple

23 more forms of each function (one of `Move` did not compile) with `fpuFraction`, `fpuTruncate`, `ftoi` and `itof` around an ordinary division and product (5 of them with the fraction or the pair in another text, as a test): value, reference, macro, locals, one variable, set in place, a step in a loop that runs once.
Best `Move` 94.44 (in place through a reference, one store too many), `MoveScroll` 96.48 (`q - fpuTruncate(q)`, also in the loop that runs once: there only registers differ).
- **Why none can match:** the game has the whole number and the fraction both in `$f0` (`cvt.s.w $f0, $f0; sub.s $f0, $f1, $f0`). `fpuTruncate` and `fpuFraction` name `$f0` as used up, so the compiler never puts their result there. Shown by `f32 f(f32 x) { return fpuFraction(x); }`,
  which has to return in `$f0`: `sub.s $f12, $f12, $f0; mov.s $f0, $f12`. Without that name the 11 other places break. `ftoi` and `itof` go through a general register. So spelling, types of members and callees or flags cannot help; `member_variants.py` and `callee_types.py` were not run for this reason.
- **New, against "the product has to be inside":** with the step in `do { } while (0)` the product keeps its place in front of its neighbours without assembly (`MoveScroll`: all 199 operations in the game's order). What is left there is only the registers ($f0 for the fraction, x and quotient apart).
  So the order proves nothing about the size of the block; the fixed `$f0` and `$f1` do.

## Two more functions decide `itof` (31 December 2026)

With the proposed text (`volatile`, clobber `"memory"`) and nothing else changed:
- `createSaveItem__9cCoreSave` (106 instructions): MATCH, with and without `-mvu0-use-vf0-vf15`. Without `volatile` 82%, without the helper 73% at best: `m_pPos` is then loaded in front of the conversion and the factor of the angle far too early.
- `translateSaveItem__9cCoreSaveUsUsRC7cMatrix` (123): MATCH with the option (96.75% at best without it). `m_pSave` is loaded again between three numbers that are only read, with no store between them; without the helper the compiler reads it once.
- So the point against `volatile` above is gone: `translateSaveItem` needs it too. Ready texts: `process/parked/cCoreSave/`. Not tried again with the option: `getSetDataPos`, `createEm`, `setEmAll`.

### Second review of `itof`, begun and stopped half way (31 December 2026, a fresh agent that tries to refute it)

**So far not refuted, but not finished: condition 3 stays open.** All with `-mvu0-use-vf0-vf15`. Both parked texts compiled again: MATCH.

**(a) Without assembly**: 25 ways to convert (22 of them without `itof`'s instructions), each with 3 ways to reach `m_pSave` (member, reference, `volatile` read) and in `translateSaveItem` 6 ways to fill the vector: 75 and 450 versions, `asm_conv/itof_forms.py`.
75 of the 450 (the vector as `f32 n[4]`) did not compile and say nothing. Best of each, in percent:
| way | `createSaveItem` | `translateSaveItem` |
| --- | --- | --- |
| `itof`, this spelling of the items | 96.2 | 97.6 |
| `itof` with the `lh` inside the block | 95.3 | 91.9 |
| plain conversion, then an empty `__asm__` with `"memory"` that holds the number | 92.5 | 91.1 |
| the same without the number, behind / in front of the conversion | 89.6 / 86.8 | 88.6 / 88.6 |
| getter by reference, `const s16 &`, fixed-point type with `operator f32`, inline with the factor | 85.9 | 85.4 (only with the `volatile` read of `m_pSave`) |
| cast, inline by value, template, `register` | 83.0 | 84.6 (the same) |
| loop that runs once, 3 kinds | 69.8 | 87.8 |
| `/ 10.0f`; `volatile` member; `volatile` int; `volatile` f32; `double` | 77.4; 71.9; 62.2; 58.6; 24.1 | 77.2; 80.3; 61.3; 57.3; 50.4 |

- These forms write `m_pSave->m_Item[i].m_Pos[n]`; the matching texts use accessors of `ITEM_SAVE` (`getPosX(ITEM_SAVE &)`), which cures the last 3 or 4 registers (`addu`). So the scores without assembly are up to 4 points too low, and "73% at best" above is too low as well.
  The best forms were not compiled again with these accessors.
- `volatile` for `m_pSave` itself is no explanation: the game reads the room number and the object number of an item (`createSaveItem`) with one load.
- A number that passes through the stack is no explanation for `createSaveItem`: its frame has no place for locals (`$ra` at `sp+0`).
- A store that the compiler moves down can explain a second load without a visible store (`moveAct` of `classPAD_WORK` is plain C++ and has one). For `translateSaveItem` this was tried as a vector without constructor, filled member by member (`mem`, `memw`): no match.

**(b) Scan** (`asm_conv/itof_scan.py`, main and 81 modules; finished = no `INCLUDE_ASM` line, libraries included): 1,326 places `mtc1; cvt.s.w`, 1,053 of them in 320 finished functions, 273 in 43 open ones.
- The three words together prove nothing: the finished code is full of them.
- Load, conversion, load, conversion in one block: 33 blocks in finished functions, 18 in open ones. `cDoor::getJumpData` has it four times from plain `m_Pos[0] * 0.01f`, because a store stands between. So the order alone is no evidence in `createSaveItem`, where stores stand between too.
- The same load twice in one block with only a conversion between, no store: 2 places in the whole game, both in `translateSaveItem`. No finished function has it.
- Not counted yet: independent files; the three open functions without a store between (`getSetDataPos`, `createEm`, `setEmAll` are all in `cEmSetParam`).

**(c) Not begun**: `getSetDataPos`, `createEm`, `setEmAll` with the option and the forms of (a). `getMotionCurve` was only read: its open place is `cvt.w.s` with `cvt.s.w`, not `itof`.

| condition | so far |
| --- | --- |
| 1 the game shows it | **weak**: the words are the compiler's own; the second load without a store is in one function only |
| 2 C++ was tried | **holds so far**, with the gaps named above |
| 3 a second agent | **open**, this review is not finished |
| 4 nothing more inside | with the `lh` inside it is worse; the conversion outside, with an empty block, 92.5 and 91.1 |

Next: the best forms of (a) with the accessors, the 75 versions that did not compile, (c), the count of files.

### Second review of `itof`, finished (31 December 2026, a fresh agent that tried to refute it): NOT REFUTED

**Five full matches in two files with one and the same text** (`volatile`, clobber `"memory"`, `-mvu0-use-vf0-vf15`), 16 places: `createSaveItem` (4), `translateSaveItem` (3) of `cCoreSave`; `getSetDataPos` (3), `createEm` (3, 0x2951b0), `setEmAll` (3) of `cEmSetParam`.
What was open in the last two (stack places) was no matter of `itof`: the position comes from an inline getter that returns a `cVec` by a local (`EM_SAVE::getPos()`). Ready texts: `process/parked/cEmSetParam/`, `process/parked/cCoreSave/`.

Best without the helper, about 60 ways to convert, in all five functions, now with the same accessors as the matching texts:
| | `getSetDataPos` | `createEm` | `setEmAll` | `createSaveItem` | `translateSaveItem` |
| --- | --- | --- | --- | --- | --- |
| **`itof`** | MATCH | MATCH | MATCH | MATCH | MATCH |
| plain conversion, casts, pointers, `long long`, `switch`, `goto`, unused parts, equal arms of an `if` | 61.7 | 50.7 | 93.9 | 86.8 | 83.7 (85.4 with a `volatile` read of `m_pSave`) |
| a loop that runs once behind the conversion (`do`, `while`, `for`) | 97.9 | 74.7 | 99.5 | 73.6 | 87.8 |
| plain conversion, empty `__asm__` with or without `"memory"` | 83.0 | 70.4 | 98.3 | 95.3 | 90.2 |

Why C++ cannot give it:
- The game's scheduler moves nothing across a conversion. In this compiler only a call, a volatile `__asm__`, the marks of an exception region (`-fno-exceptions`: there are none) or the marks of a loop do that.
- **The marks of a loop are out**: the compiler aligns the next label behind them to 8 bytes; that label is at 0x2955ac in `getSetDataPos` and at 0x1fb61c in `translateSaveItem`, both not aligned. In the two functions of `cCoreSave` such a mark also makes the compiler count `i * 16` up in a register; the game shifts anew.
- `translateSaveItem` loads `m_pSave` anew twice without a store between. A store that is deleted later is no explanation: to force the load it must be able to touch `m_pSave`, and then the load behind it keeps it alive.
  A `volatile` member is out: with it 115 of the 140 finished functions of `cCoreSave` no longer match. So the memory is given up between two conversions, which is the clobber.

| text | `getSetDataPos` | `createEm` | `setEmAll` | `createSaveItem` | `translateSaveItem` |
| --- | --- | --- | --- | --- | --- |
| **volatile, `"memory"`**, with or without the `nop` (the assembler adds it) | MATCH | MATCH | MATCH | MATCH | MATCH |
| without `"memory"` | MATCH | MATCH | MATCH | MATCH | 90.2 |
| not volatile | 91.5 | 78.9 | 97.2 | 96.2 | MATCH |
| only the `mtc1`, or only an empty block around a plain conversion (best of the two) | 85.1 | 90.1 | MATCH | MATCH | 93.5 |

| condition | result |
| --- | --- |
| 1 the game shows it | **holds, with one reserve**: the three words are the compiler's own; what it never makes is the wall around them, 16 places, 5 functions, 2 files. The sister helper `ftoi` (same clobber, words the compiler never makes) stands in the same functions' counterparts (`updateSetDataPos`, `setPosX`) |
| 2 C++ was tried | **holds** |
| 3 a second agent | **not refuted** |
| 4 nothing more inside | **holds by compiling**: less than the two instructions with both marks misses at least three of the five. The `nop` can be left out |

### Decided (31 December 2026): `itof` is in `include/fpu.h`
Six full matches in three independent files (`cCoreSave`, `cEmSetParam`, `esp31`) with one unchanged text; an empty block around the plain conversion misses three of them, so the conversion is inside. The `nop` is left out (the assembler adds it).

## One helper for the fraction and the remainder? (31 December 2026, a third reader; 13 places, `UFOTask`, `CannonGame::game`, `UFO::move`, `Move`, `MoveScroll`)

All 11 places of the fraction match with `fpuFraction` as it is (`game` stood at 99.9 here only because of `cVec::operator+=`, which is in since then). Tried as the one text for all, the division in front and the product behind it as plain C++, percent (a dash: matches):
| the fraction | `Move` | `MoveScroll` | `UFOTask` | `game` | `UFO::move` |
| --- | --- | --- | --- | --- | --- |
| `fpuFraction`, called with `x / range`, by value or by reference | 84.1 | 95.5 | - | 99.9 | - |
| result in a variable of `$f0`, where a function returns an f32, with and without `"memory"` | 84.1 | 86.9 | 97.8 | 98.3 | 94.4 |
| the same with x in a variable of `$f1` | 80.4 | 88.4 | 94.8 | 98.3 | 93.9 |
| the two forms above (result anywhere, result in `$f0`) as macros | 84.1; 84.1 | 95.5; 86.9 | -; 97.8 | 99.9; 98.3 | -; 94.4 |
| the pair with its result in `$f0`, the subtraction in C++; in two blocks | 82.2; 82.2 | 94.0; 94.0 | 96.5; 96.1 | 99.2; 99.2 | 97.9; 96.8 |
| the pair, result in any register that x does not have | 78.5 | 89.5 | 96.5 | 99.2 | 95.2 |

**No single text gives all, and none can that is built like `fpuFraction`:** the 11 places need `$f0` as used up (x stays out of it although it is free), the two others have the difference in `$f0`, which such a block can never return.
So the remainder is a second helper or nothing; the decision of 31 December stands.

## Review of `fpuRemainder`, made to refute it (1 January 2027, a fresh agent): conditions 1 and 4 do not hold, it stays out

About 6,900 versions of `Move` and 3,800 of `MoveScroll`, and 37,000 more of `Move` by the search for a source form, from seven starts. Full block: both match. "All" is the full block, the other lines hold less assembly.

| held in assembly | `MoveScroll` | `Move`, best |
| --- | --- | --- |
| all five | MATCH | MATCH |
| **without `mul.s`** | **MATCH** | 96.26 (the difference in $f2 for $f0, the argument of the next call in front of the store) |
| **without `div.s`**, x in and out of the block | **MATCH** | 99.07 (all registers equal, one store two places late; the quotient bound to `$f1`, else 84.11) |
| without both, x as an operand that the block does not use | MATCH | 96.26 |
| without both, no such operand | 96.5 | 95.4 |

- **So the sentence "each ordinary instruction taken out breaks both matches" above is wrong.** It holds for `Move` only. Both texts are ordinary ones, for `MoveScroll`:
  `do { f32 r; __asm__ __volatile__("div.s $f1, %1, %2; cvt.w.s %0, $f1; cvt.s.w %0, %0; sub.s %0, $f1, %0" : "=&f"(r) : "f"(x), "f"(range) : "$f1"); x = r * range; } while (0)` as a macro on a local, and
  `f32 turns = x / range; __asm__ __volatile__("cvt.w.s $f0, %1; cvt.s.w $f0, $f0; sub.s $f0, %1, $f0; mul.s %0, $f0, %2" : "+f"(x) : "f"(turns), "f"(range) : "$f0")` in an inline function. New are only `"=&f"` with the macro, and `"+f"` (the block does not read that x, so the second text is a little odd); the earlier reviews had neither.
- **No smaller block matches both.** What holds `Move` back: without `mul.s`, the product and x share `$f2` while `$f0` is free. The compiler does this when one variable holds both, and such a variable dies twice, so it gets its register after all others of the block: `$f5` in place of `$f2`.
  With two variables the product goes to `$f0`, where its operand ends. `do { } while (0)` cures the order, not this. Tried: value, reference, macro, the result bound to `$f0` or free, the quotient bound to `$f1` or free, `"=&f"`, `a + b`, `b + a`, `+=`,
  the range as a number, a variable, `const` or macro argument, the step or the store in a loop that runs once at every place, `"memory"`, not `volatile`.
  Without `div.s`, only the store of `m_Pitch` stands behind the constant 550, not in front; 18 other spellings of these lines are no better.
- So the size of the block rests on `Move` alone, by a register and by the place of one store. That is "no form without it matches", which `CLAUDE.md` calls no reason.

**The conversion.** 1,516 `cvt.s.w` in main and 81 modules: the register comes from `mtc1` in 1,327, from `lwc1` in 171, from `cvt.w.s` in 18. The 18 are 16 places of `fpuTruncate`, `fpuFraction` and `fpuCeil` and the two of the remainder; none is compiled from plain C++.
The compiler has four texts for `int` to `f32` (from a register or from memory, 32 or 64 bits) and each begins with its own load, in one piece with the conversion. 15 C++ forms (cast, `long`, `short`, `u32`, union, global, `volatile`, pointer, `register`) with 44 settings and with all eight builds: 0 bare pairs.
4 settings give an error (`-mips2`, `-mgp32`, `-msoft-float`, `-mfix7000`). The claim holds: **no C++ and no option gives it.**

**The same calculation elsewhere.**
- `x / period`, fraction, times a number: `CannonGame::game` 0x5c34 and 0x5c78 (the same file) and `ElectricTask` of r505 0xcc0. There the division and the product are compiled code around `fpuFraction`. None multiplies by its own divisor.
- The remainder itself in plain C++: `PetitDevilId::SetTime` (`rest -= minute * 1800.0f`, `rest -= second * 30.0f`), through `mfc1` and `mtc1`.
- As assembly: only `Adjust_theta`, a whole function, which subtracts the even number of half turns with `mul.s` and `sub.s` of its own. So the programmers did write a remainder by hand once, but not this block.
- Nowhere else does the block or a part with `$f1` and `$f0` fixed stand. This speaks neither for C++ nor for `fpuFraction` in `Move`; it shows that no independent place confirms the text.

**Against the two accepted with one place each:**
| condition | `fpuCeil` | `randToFloat` | `fpuRemainder` |
| --- | --- | --- | --- |
| 1 the game shows it | instructions never made by the compiler at the front (`cvt.w.s; cvt.s.w; mfc1`) and at the end (`bc1tl` with an empty slot) | the whole pair: no `nop` between | only the pair in the middle; the block twice in one file: **worse** |
| 2 C++ tried | holds | holds | holds: equal |
| 3 a second agent | not refuted | not refuted | **refuted in part** (the table above) |
| 4 nothing more inside | its ordinary instructions lie between the others: `c.eq.s` sets the flag that `bc1tl` reads, `addiu` is what that branch jumps over. None can be taken out | nothing ordinary in it | `div.s` and `mul.s` stand at the edges and can be taken out; one function each way matches without them: **worse** |

Both accepted ones are as strong as the rule asks; compiled again, `getMotionCurve` and `mt19937` match. What is weak in `randToFloat` is its exact text, which its notes say and the source marks as a GUESS.

| condition | `fpuRemainder` |
| --- | --- |
| 1 the game shows it | **holds for the pair, fails for the block** |
| 2 C++ was tried | **holds**; no C++ gives the pair |
| 3 a fresh agent | **refuted in part**: less is enough in `MoveScroll` |
| 4 nothing more inside | **not shown**: it rests on `Move` alone |

Advice: it stays out, `Move` and `MoveScroll` stay `INCLUDE_ASM`. What would change this: a text with less in it that matches both. The nearest is the block without `div.s` (`MoveScroll` equal, `Move` one store away).

## The source around the block changed (1 January 2027, a fresh agent): no smaller block for `Move`, and which step of the compiler refuses it

About 5,000 versions of `Move` (some 30 ideas by hand, the rest by script: helper texts, one variable or several, loops that run once, 550 inside or outside of them) and 130 of `MoveScroll`. No new match of `Move`, so **there is no proposal**. The dumps name the causes:

**The late store (99.07%).** Not a question of spelling. In both schedulings 550 is ready together with the store of `m_Pitch`. A constant for a compiled instruction counts 2 cycles plus the rest of the chain (division 6, block, store), the store only 1 up to the next block:
with the division in C++ 550 always wins. If only an assembly block uses 550, both count the same and the store goes first, as in the game.
- One way round it was found: 550 as a variable set inside a loop that runs once (`do { range = 550.0f; ... } while (0)` in an inline function with the difference inside). Then **all 107 operations stand in the game's order with a compiled division**. What is left are registers, so the order does not prove that the division is inside.
  In all versions of this way the registers are worse (x_plus and the like 95.33 and 92.52, without an operand that is not read 94.39): the loop changes the weight of 550 and it gets $f3, $f2 or $f1, not $f5.

**The registers.** The game has x in $f2, the quotient in $f1, the fraction in $f0, the product in $f2 again.
| compiled | why it does not come out | best |
| --- | --- | --- |
| the division | x ends at the division, so the quotient is given the register of x. Apart only if the block takes x without reading it, if the quotient is bound to `$f1`, or if one variable holds quotient, fraction and product; then the product is in $f1 too | 99.07 (bound, x not read), 97.20 (x not read, product outside), 94.39 (nothing of that kind) |
| the product | the fraction ends at the product, so the product is given $f0. If one variable holds x and the product, it still prefers $f0, and 550 has $f2 by then. Order: with the step in a loop that runs once all 107 stand right | 94.39, six lines, only registers (`z -= step; do { z = fraction(z, range) * range; } while (0);`) |
| both, only `fpuFraction` | both causes above | 96.26; 95.33 in a form that anybody would write: `t = x / range; t = fpuFraction(t); t = t * range;` (the late store, the fraction and the product in $f1; x and quotient right) |
| both, the pair alone in assembly | the same | 92.52 |

This is read from the dumps of some ten versions and agrees with every score; it is a reading of this compiler, not a proof for every possible source.

**`MoveScroll`** matches with less in a plain form, without a macro and without an operand that is not read: the block of four (`div.s $f1, %1, %2; cvt.w.s %0, $f1; cvt.s.w %0, %0; sub.s %0, $f1, %0`, `"=f"` or `"=&f"(r) : "f"(x), "f"(range) : "$f1"`) in
`inline f32 rem(f32 x, f32 range) { do { x = fraction(x, range) * range; } while (0); return x; }`. The same source gives `Move` 85.98. The division outside, with no operand that is not read: 98.49.

**One text for all 13 places: none.** The product has to be inside for `Move` (the second line of the table), and the 11 places of the fraction have no product. Besides, they need `$f0` as used up, and a result in `$f0` is then impossible.

**What follows for the conditions.** 1 is unchanged: the pair is shown by the game, the block as a whole only by two functions of one file. 4: in `Move` each of the two ordinary instructions has now a cause in the compiler why it does not come out of C++, not only a score;
in `MoveScroll` less is enough, as before. The decision stands: both functions stay `INCLUDE_ASM`. Not worth another search by spelling; new would be only a source in which x is really used again behind the division.

**1 January 2027: `fpuRemainder` is in after all, as an exception that the user allowed for these two functions** (`CLAUDE.md` §9). Nothing above is changed by it: conditions 1 and 4 do not hold, and `README.md` says so.
