# Differences between build 1.36 and the compiler of the game: what is proven, what only fits (31 December 2026, second reader)

Copies: **E** = the pattern `extzv` never used (`stl_sort.md`), **1** = late loads, **2** = one constant of two widths (`late_loads.md`), **12** both, **12E** all three. Made by `process/tools/no_extzv.py`, used through `CC_CONFIG` only.

**In short.** E could not be refuted: seven functions of one file, and no source or option was found that gives them with build 1.36. It is one cause in one file, so the terms of `CLAUDE.md` 4 ("many functions of different files") are not met.
Rule 2 has one function without a known form (`fileLoad`), rule 1 has none. Everything else has a form for build 1.36 and would only become more natural.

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
