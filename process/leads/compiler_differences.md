# Differences between build 1.36 and the compiler of the game: what is proven, what only fits (31 December 2026, second reader)

Copies: **E** = the pattern `extzv` never used (`stl_sort.md`), **1** = late loads, **2** = one constant of two widths (`late_loads.md`), **12** both, **12E** all three. Made by `process/tools/no_extzv.py`, used through `CC_CONFIG` only.

**In short.** E could not be refuted: seven functions of one file, and no source or option was found that gives them with build 1.36. It is one cause in one file, so the terms of `CLAUDE.md` 4 ("many functions of different files") are not met.
With the marked forms (FAKE) everything but the seven matches with build 1.36; three functions for rule 1 and three for rule 2 have no unmarked one. Most complete: the third reader, below; the assembler: the fourth.

## The assembler, 1 January 2027 (fourth reader)

**Verdict.** The old conclusion holds for the assembler and could not be refuted: the filling is the assembler's work, and no input or option makes one at hand fill to 6. It differs from that of 1.36 in **one number**, as far as the game shows.
SN's own libraries in the game have it too, so it belongs to the package and not to the studio. "Later than 1.36" is the simplest order, not proven. About `cc1plus` it says nothing by itself (last point).

Measured:
- **Who fills.** `cc1plus` 1.36 writes not one `nop` in the 526 files of `src/` (the only one stands in inline assembly) and leaves 400 loops of 2 to 5 instructions. `bc0f` to itself in `cMoviePlayer::WaitDma`, inline assembly that the compiler cannot measure, is filled to 6 in the game too.
- **What the assemblers make of it** (loops of 2 to 8 instructions): `ps2eeas` 1.8.19.316 (program of March 2001) fills nothing; 1.9.6.516 (February 2002) and 1.9.25.758 (November 2002) fill to 7; the GNU `as` of 2.73a, 1.36, 2.96 and 991111-01 to 7, of 990721 and 991111 nothing.
  Tried with 1.9.25, 1.9.6 and the GNU `as` of 1.36 and 2.96: 21 `.set` states, 50 options (the hidden `--no-nops` changes nothing), `.align` 0 to 4 in front, inside and at the end, 27 kinds of branch with the slot filled or not, 8 forms of label. Where a loop is filled, never to less than 7.
- **The number.** 1.9.25 computes the count at 0x404de9 (`lea esi,[eax+6]`, `eax` = the branch's distance), without an option in the way. A copy with 5 there gives in **all 526 files** the same sections and relocations as `tools/ps2as.py`; the unchanged program in 366.
- **The rule in the game.** Main, its sound code and 81 modules: 571 loops of 6 instructions (394 filled, 306 functions, 135 files; 177 with 6 of their own, which 1.36 would fill too), **none shorter, none filled to 7**; 415 functions of 156 files, all of them matched, so `ps2as.py` agrees with every place of a `nop`:
  always directly in front of the branch. The 395 of before count one `nop` between `c.cond.s` and `bc1` (0x2c0b60), which is no filling.
- **The libraries differ.** The C library (0x3a4fc8 to 0x3af2e0: 45 loops of 6, 31 of them filled) and SN's module loader (`snDll...`, 0x393fd8 to 0x3950f8: 2 filled) follow the game's rule without exception; they save `$ra` with `sd` and `$s0` with `sq`, as only 1.36 does of the builds at hand.
  The libraries of Sony and the middleware (programs of 2005 among them) and the runtime library fill to 7 or leave 4 or 5 instructions: other tools. They do not contradict.
- **The other corrections of `ps2as.py` are no marks of another assembler:** the filling is the only one that changes code (577 places in 160 files). Names: 91 in 85 files and 3 files with a namespace, random letters of the compiler. Global pointer: 526 of 526 objects have 0x4000 in `.reginfo`, no gp-relative relocation exists.
  Inline functions: does nothing today, since `cc1plus` 1.36 with `-g` writes them into `.text` itself. `li`, `la`, `div`, hazards of `bc1` and `mtc1`, alignment of sections: the same in 1.9.6 and 1.9.25, no correction needed in any matched function.
- **A lower limit for the version.** 1.9.6 and 1.9.25 differ in the code of `src/` in one thing only: `nop` in front of `div.s` / `sqrt.s` near a label, 705 places. The game has them as 1.9.25 does. So the game's is newer than 1.9.6 in this; between the two it would have gone from 7 to 6 and back.

Assumed or not tested: that the makers numbered upwards without a branch. No linker of SN is at hand, so padding between files, removed functions and the sections of the finished program could not be compared. The empty section `.mdebug.eabi64` is written by none of the assemblers at hand; its origin was not looked for.

**The compiler.** The filling comes behind it and cannot show a difference in it; the compiler in the package may be the one of 1.36. One link is left: the C library, which certainly comes from a package with the other assembler, holds `atexit` and `printf`, which match only without rule 1.
That fits a compiler (`cc1`) changed in the same package, but rests on two functions whose text is from memory. For E and rule 2 there is nothing.

## Third reader, 1 January 2027: which original build, and the evidence by file

**Verdict on the terms of `CLAUDE.md` 4 ("no original build gives the game's code, shown on many functions of different files"), each difference for itself: E no, rule 1 no, rule 2 no.** What speaks for and against stands below; nothing new to write in C++ came out of it.

1. **No original build at hand is the game's.** New: 2.95.2 build 2.74 and 2.95.3 build 1.07 (`ps2_compilers.tar.xz` of the same collection, 4,669,488 bytes, sha256 `f337a65a4fbab5cf0e335efe266dcbc7cf69b19c665c6b3a8924736df151a02a`; `cc1plus.exe` sha1 `03fcee9f..`, `a8fbffac..`;
   its other three SN builds have the same compiler programs as ours). The collection lists no other build of 2.95.

   | build | the seven of `sort()` | `atexit` | `printf` | `$ra` saved with | the eight files of point 6, plain forms |
   | --- | --- | --- | --- | --- | --- |
   | 2.73a, 2.74, 1.07 | 47 to 88%, `ld` | 66.7% | 68.0% | `sq` | 89 of 224 |
   | 1.14 | 47 to 88%, `ld` | 66.7% | 68.0% | `sq` | 93 of 222 (with `-fbyte-bool`; without 89 of 224) |
   | 1.36 | 83 to 95%, `ld` | 82.1% | 72.0% | `sd`, as the game | 208 of 224 |
   | 1.36 with E / rule 1 / rule 2 off / all three | MATCH / - / - / MATCH | rule 1 off: MATCH | rule 1 off: MATCH | `sd` | 215 / 211 / 214 / 224 |

2. **The makers changed none of the three places in any build we have.** The compiled functions were compared instruction for instruction over the five SN builds (2.73a to 1.36): `fixed_scalar_and_varying_struct_p`, `combine_movables` and `gen_extzv` are identical in all five,
   `extract_bit_field` but for the line numbers that it gives `abort`. These show that `expmed.c` itself was edited: 22 lines more from 2.95.2 to 2.95.3, 6 more from 1.14 to 1.36, all in front of line 266 of the file; its functions down to `extract_bit_field` are the same in 1.14 and 1.36 all the same.
   So none of this says that a later build lacks the three, and nothing ties them together: three files of the compiler, no common cause found.
3. **The game's assembler is not the one of build 1.36**: it fills short loops to 6 instructions, all others at hand to 7 or not at all. Proven for the assembler only; the details, and what follows for the compiler, are in the next section.
4. **E in other files: neither for nor against.** 192 samples (24 structures of 3 to 16 bytes and packed or bit-field members; passed by value from a pointer, a local, a result; returned, received, copied, read, written) with 1.36 and with E: 45 differ. What the pattern gives: `ld` of a place on the stack written in
   smaller pieces (8 bytes), `lw` and a mask with 0xffffffff (4 bytes), `lwl; lwr` / `ldl; ldr` into a register for use (packed members). What E gives: pieces, each `dsll` and `or`. Structures of 3, 5, 6, 7 bytes, returning, receiving, copying and the store side (`insv`) are the same with both: they can decide nothing.
   Search of main and all 81 modules:

   | picture | places | what they are |
   | --- | --- | --- |
   | `ld` of a place on the stack written in smaller pieces, no copy | 0 | |
   | word with the mask 0xffffffff | 0 | |
   | `lwl; lwr`, `ldl; ldr` for use | 2 | 0x322138 and the same function in `McPort`: the runtime library, another compiler (`$s0` saved with `sd`) |
   | `swl; swr`, `sdl; sdr` of a value (`insv`) | 0 | |
   | pieces of 4 + 4 bytes from the stack | 8 | the seven, and `Gp_draw_fan` (0x15c410): x and y put into a packet by the source, matches with both |
   | pieces of 1 or 2 bytes, 4 in all, in game code | 3 | `codeEffect`, `isSeqData`, `classFADE::move`: `sll`, so written out in the source (E gives `dsll`); match with both |
   | pieces of 2 or 3 bytes in game code | 5 | `cModel` (2), `IK`, `cSeData`, `GetNewFile` of `McPort`: sizes for which both are the same |
   | the same in libraries | 27 | all `sll`, other compilers (but 2 bytes in the runtime library, twice) |

   The game never passes another structure of 8 or 4 bytes with a smaller alignment by value and never reads a packed member. The C library has no such place either, so it says something about rule 1 only.
5. **Places that exclude something** (507 files, 8,706 matched functions, each rule alone): E none, rule 2 none (every function keeps its match). Rule 1: one, `R021Init` (79.52% without the rule): three stores through the plain `pRoom` with one load; with an inline member function for the three it matches with both.
6. **The marked places were measured again, independently of `odd_forms.md`; all its numbers are right.** Plain forms, one rule off:

   | difference | functions without an unmarked form for 1.36 | other functions that are plain only without the rule |
   | --- | --- | --- |
   | E | 7 in 1 file (`cGameObj.cpp`), one type, one header of the library; no form at all | none |
   | rule 1 | 3 in 3 files: `moveMovie` (`cSubScr.cpp`), `cActionButton::move` (`cOtTag.cpp`), `_S_chunk_alloc` (`debugParam.cpp`, from `stl_alloc.h`) | 176 in 89 files with plain variables for the getters (8,680 compared; 7 with neither, 1 only with the rule); `atexit` and `printf` of the C library |
   | rule 2 | 3 in 3 files: `fileLoad` (`cMcBoot.cpp`), `checkLineSolid` (`cCollisionScroll.cpp`), `ElectricTask` (`r505.cpp`) | 3 in 1 file (`CustomIDWork.cpp`) |

   With all three off every function of the eight files matches in plain form (224 of 224); no function needs two of them.
7. **Why three times no.** E: many functions, but one file and one cause. Rule 2: six functions of four files, all of them with a form for 1.36, natural or not. Rule 1: the only one with many functions in many files, but 1.36 gives the game's code for all of them, through references; only the two C functions, which cannot use
   references, have no form, and their text is from memory. That the variables were plain is the likelier source, not a proven one. New evidence would be a later build with its own assembler; then compare `cGameObj.cpp`, `atexit` and the loops of 6 first.

## Proven (measured, or read in the program)

- The seven functions of `sort()` match with E, 2E and 12E from the text as it stands, not with 0, 2 or 12 (33 of 33 functions of `cGameObj.cpp` against 26).
- The way to the halves is closed in build 1.36: `extract_bit_field` and `gen_extzv` read again, the conditions in `stl_sort.md` are right.
- Tried again, independently: 80 types in 44 ways of passing with 12 sets of options (pairs, members of its own type, partly behind the registers, templates, `iterator_traits`, packed, aligned, `mode`, bit fields, unions with 64 bits, complex numbers,
  pointers to members, `register`, inline functions). No structure is passed in halves by build 1.36. The same files with E give halves in 23,984 places, so the test sees them.
- 7,285 combinations of options (386 options with `-O0` to `-O3` and `-Os`, pairs of all `-m`): none gives halves; 787 stop the compiler (`-mgp32`, `-mips1`, `-mips2`, `-mips16`, `-mabi=32` among them), 2,306 are not accepted.
- 505 files, 8,660 finished functions: E 8,660 MATCH, 12 and 12E 8,659 (the one is `R021Init`, which has a form for both, `late_loads.md`).
- `atexit` and `printf` of the C library, in the published text: 82.1% and 72.0%, MATCH without rule 1.

## Only fits

- E beyond the seven: a structure of 4 or 8 bytes with a smaller alignment, passed by value, would show it. A scan of main and 81 modules finds the halves of 4 + 4 bytes seven times, in these seven functions, and no finished function uses the pattern. So E is neither supported nor contradicted anywhere else.
- Rule 1: plain variables in place of the getters: 175 functions of 89 files match only without the rule, 8,477 with both, 7 with neither. All 175 match with build 1.36 through the getters, so this shows one simple cause, no need.
- Rule 2: five functions of three files match in natural form only without it, `fileLoad` in no known form with it.
- 1 January 2027, with the present flags: two more functions match in plain form only without a rule and have no natural form with build 1.36, `cSubScr::moveMovie` (rule 1; a number that only this function knows) and r505 `ElectricTask` (rule 2).
  With `cActionButton::move`, `_S_chunk_alloc`, `checkLineSolid` and `fileLoad` that makes six of the places marked FAKE, in six files (`odd_forms.md`, table).
- The three do not depend on each other: no function was found that needs two of them.

## Against

- Nothing in the finished code needs `extzv`, rule 1 or rule 2; `R021Init` is the only text that has to change, with rule 1.
- No original build at hand behaves like E. All evidence for it stands in one source file and comes from one library header.
- "No form" is proven for E by the program of the compiler. For `fileLoad` it only means that none was found (nearest 99.66%).
- Libraries: three `lwl; lwr` that load a value (0x3220bc on, the same in `McPort`) come from the runtime library, which another build compiled (`late_loads.md`). They say nothing about the C++ files.
- None of the copies helps with the other open functions or with most FAKE places: these are questions of the source.

## Table

Per cent = not matching. "plain" (variables for the getters) gave the same as the column, unless named.

| function | unchanged | E | 12 | 12E | form |
| --- | --- | --- | --- | --- | --- |
| `__adjust_heap` | 91.38 | MATCH | 91.38 | MATCH | the library's |
| `__make_heap` | 88.89 | MATCH | 88.89 | MATCH | the library's |
| `sort_heap` | 91.23 | MATCH | 91.23 | MATCH | the library's |
| `__partial_sort` | 92.86 | MATCH | 92.86 | MATCH | the library's |
| `__introsort_loop` | 95.24 | MATCH | 95.24 | MATCH | the library's |
| `__insertion_sort` | 92.54 | MATCH | 92.54 | MATCH | the library's |
| `__unguarded_insertion_sort_aux` | 83.33 | MATCH | 83.33 | MATCH | the library's |
| `cMcBoot::fileLoad` | 91.28 | 91.28 | MATCH (2) | MATCH | draft |
| `checkLineSolid` | 97.79 | 97.79 | MATCH (2) | MATCH | FAKE: without `isHit` |
| `ElectricTask` of r505 | 87.94 | 87.94 | MATCH (2) | MATCH | FAKE: `m_IsEnd == true` |
| `Light_curent_set` | 93.02 | 93.02 | MATCH (2) | MATCH | `m_Type = ..` for `setType()` |
| `Light_curent_set2` | 87.40 | 87.40 | MATCH (2) | MATCH | the same |
| `setCurrentColor` | 87.76 | 87.76 | MATCH (2) | MATCH | the same |
| `cActionButton::move` | 99.32 | 99.32 | MATCH (1) | MATCH | FAKE: `g_Sce->` |
| `_S_chunk_alloc` | 95.33 | 95.33 | MATCH (1) | MATCH | FAKE: the library's member |

(1), (2): the rule that does it; for (2) measured with copy 2 alone, for (1) copy 2 alone changes nothing.

**The same with every copy**, open functions (drafts): `getMotionCurve` 94.41, `setTransClut` 99.24, `setTransImage` 99.21, `Initialize` of cOl40 92.75, `checkDamage` 93.39, `InitAdx` 98.89, `genrand_real` 64.29, `joinFree` 87.50, `clearVram` 95.31,
`setDispEnv` 95.55, `BossControlTask` 97.40, `SdeChannelGetPrio` 97.73, `SdePanVolGet` 96.97, `SdeRnd` 86.36, `sendImage` 79.23. The drafts of `Move` and `MoveScroll` of r501, `func_00208260` and `R0_toMove` match with all, they wait for other reasons. `debugMove` has no draft.

**The same with every copy**, FAKE places in natural form: `moveBet` 97.24, `getTrackKey8` 42.71, `getTrackKey16` and `getTrackKeyFloat` 26.67 (`break`), `UpdateLevel` 62.50 (`int`) and 97.50 (no loop), `ChkLine` 95.85, `cEm00::Move` 99.71, `R1_arenaStand` 94.05,
`dispHands` of cEm00 98.55 and of cEma6 97.22, `execUpCut` 90.00, `cSndTransferList::Move` 80.00, `cTaskWork::move` 85.19, `ClothMove` 98.44, `newObjData` 86.88, `esp07::Trans` 93.93 and 99.70, `main` 83.33, `checkPlCamera` 33.33, `kickBomb` 62.00,
the four `..EditVol` 93.83 to 98.10, the two `SdeCurve..Get` 65.71, `taskOpenDoor` 74.71, `CannonTask` 91.87, `isValid` 11.11 (`return ==`; the nearer form of `odd_forms.md` was not repeated). Not compared: `getInitSeqPtr`, `checkNotMotion`.
