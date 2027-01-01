# State

**Where we are: 99.884% (1 January 2027), lanes running (`process/queue.md`).** 6,320 of 6,329 functions in C++, 2,535,856 of 2,538,808 bytes; 9 functions are open.
18 functions that are as a whole assembly are counted apart (1,380 bytes, in neither side of the number).

**The open functions**

| function | why it is open | read |
| --- | --- | --- |
| seven functions of `sort()` (`cGameObj.cpp`, 1,728 bytes) | cannot be written for build 1.36; a copy of the compiler with two bytes changed gives all seven. The assembler of the game differs from that of 1.36 in one number (short loops filled to 6, not 7): a later package is likely, but for the compiler itself nothing is proven by it. No other public build was found (searched 1 January 2027) | `stl_sort.md`, `compiler_differences.md` |
| r501 `Move`, `MoveScroll` (1,224 bytes) | a remainder in five instructions; two of them never come from the compiler, so something was written by hand, but not that it was all five. With a helper of five both match. Refuted twice on conditions 1 and 4, about 50,000 versions tried, causes read in the compiler: no more search by spelling | last section of `asm_conv_review.md` |

**The user, 1 January 2027:** "The only acceptable outcome is 100% matching decomp", as many agents and as much time as needed; the technical decisions are the main session's. They also asked whether assembly only to reach 100% would break the rule: yes, and it is not done. `CLAUDE.md` §4 holds as it is.
The compiler stays the original one as long as its terms are not met (many functions of different files). Six marked places in six files now point to rules 1 and 2 (`odd_forms.md`), none outside of `cGameObj.cpp` to the one of `sort()`. **The honest ways are used up for all nine (1 January 2027). Asked, no answer yet:** (1) may the changed copy of the compiler (E) be used for all C++ files although its proof comes from one file only, (2) may the helper of five instructions go into r501 although it is not certain that the block was all hand-written. 100% needs both, each bends a rule of `CLAUDE.md` §4. Until the user says yes nothing of it is done.
`setTransImage` is in `src/` with its mark (`u64` result, a `void` declaration inside its caller): C++ without assembly, decided by the main session.

**Next steps**
1. "continue": `tools/lane.sh status`, then the parts of `process/queue.md`.
2. The nine functions wait for the user's answer. If it is yes: `no_extzv.py` and `stl_sort.md` for the compiler, the parked files of r501 for the helper, `README.md` names both openly, then a check from scratch.
3. Names and review go on beside it (`names.md`, `review.md`, `odd_forms.md`: about 40 marked places).
4. The finish: `process/leads/finish.md` (tried again on 1 January in a fresh clone; not tried: the download of the compiler, `dk.sh --build`, Linux), `process/playbook.md` §7.

**Speed**: 93.09 to 99.86% from 13:00 to 15:50 UTC on 31 December 2026, with 12 lanes.

## What is known (measured during the set-up)

- Main program `SLUS_215.03` (3,607,008 bytes) and 81 modules from `_DATA.AFS`: `Event`, `McPort`, 79 rooms `r000` to `r806`; hashes in `config/checksums.sha1`.
- Main: game 0x100280-0x30a2b0, Sony's vector library 0x30a2b0-0x30ac40, game 0x30ac40-0x31da48, runtime and CRI 0x31da48-0x372c80, the
  game's own sound code (`Sde...`, counted as game) 0x372c80-0x3874c0, libstdc++, Sony SDK and newlib to the end. Libraries stay assembly and do not count.
- **Main was dead-stripped by the linker**: unused functions are gone, in units of 8 bytes, so odd ones leave their last word (1,295 such leftovers);
  inline and template functions stand in `.text` with the first file that has them; literals of removed functions stay. The modules are not stripped.
- **Names**: 2,643 proven names in `config/symbols.csv` (about 1,050 game functions; column `from`: the game's or ours). Classes: `process/notes/class_tree.csv` (326, with base, table, constructor), virtual functions:
  `process/notes/virtuals.csv` (327 of the 617 without a name in the game have one of ours). That code is the same as a named function of a module proves no name.
- **File borders**: `config/units.csv`, 375 files (350 with code), 63 starts are guesses with their range in the column `between`; starts in `.data` and `.bss` are guesses. How they were found: `process/leads/units.md`. No source paths in main.
- Without any vector code: 94 files of main (267,844 bytes) and 407 of the 532 KB of the modules; the parts S and R of the queue take these first.
- 855 library functions are named; 123 names are only likely (`process/notes/library_names.csv`).
- 39 functions have more than 1,000 instructions (292 KB together), the largest 5,891.
- Relocation order of the modules: solved (`tools/mkrel.py`, `nearest_lo`); all 81 are identical.
- Compiler: **proven**: SN GCC 2.95.3 build 1.36, unchanged, `-O2 -G0 -fno-exceptions -fbyte-bool` for main, sound and modules, main and modules (not the sound code) with `-mvu0-use-vf0-vf15` (found 31 December 2026: 15 registers more, constants leave longer loops), main also with `-g -fno-static-dtors`, its sound code with neither (that explains the `nop` in front of its divisions); `classFADE` is `-O0` (`docs/compiler.md`).
  Globals that the game reads again after a store to a member (**decided** 25 December 2026, `docs/compiler.md`): the compiler stays unchanged, since every place has a natural form that gives the game's code. Pointers: `inline T *&X() { return g_X; }`, used as `X()->`.
  Numbers: members of one object where neighbours are used together, else an inline function that returns a reference. The changed copy would explain the same with plain variables; nothing in the game separates the two.

- The game uses the C++ library of GCC 2.95 (`std::string`, `std::vector`: sound test menu, 41 rooms); no compiler package has its headers. They are in the public GCC 2.95.3 release (ftp.gnu.org). The user was asked for the download and has not said yes:
  do not download it and do not ask again unless they bring it up.

## Decisions

- The app task that writes "continue" every 30 minutes (`process/playbook.md` §6): the user was asked once and has not answered; do not ask again, do not create it.

- Every distinct game function counts once, main and modules together. Every lane lands its own work.
- Since 26 December 2026: parts of 20 to 30 KB, near-copies of finished functions first, headers before the parts that need them (`process/playbook.md` §4). Agents stop at 240,000 to 300,000 tokens of context; `.claude/hooks/agent_guard.py` enforces it and refuses waiting loops.

## Approvals by the user

| what | state |
| --- | --- |
| Publishing on GitHub, every landing at once | allowed |
| Compiler builds in `tools/compilers/` | there already, nothing to download |
| Other builds of the same compiler from the public collection `decompme/compilers` (`tools/get_compilers.sh --candidates`) | allowed; all seven are there |
| A changed copy of the compiler (`tools/late_loads.py`) | allowed by the user on the strict terms of `CLAUDE.md` §4; **not in use, decided again 31 December 2026** after a study (`process/leads/late_loads.md`): the original compiler probably lacked one rule (159 functions match with plain variables only without it), but the unchanged build gives the game's code too, through references, and only two of 225 stuck drafts would match at once |
| Small assembly helpers that the original programmers wrote themselves | allowed, only when certain: the four conditions of `CLAUDE.md` §4. In use: the operations of `include/vu0.h` (`vu0MulMatrix` since 31 December 2026; `vu0Atan`, `vu0Inverse`, `vu0ClampMatrix` the same day), the constructor (27 December 2026, by the user), the copy constructor and `operator+=` with a vector (31 December 2026, each with a second agent that tried to refute it) and `operator-` of `include/vec.h`, `fpuSqrt`, `ftoi`, `fpuTruncate`, `fpuFraction` and `fpuAbs` of `include/fpu.h`, `ExitHandler()` of `include/eekernel.h`; each reviewed twice (`process/leads/asm_*.md`, `mtx.md`). 18 whole functions apart: `README.md`. `itof` since 31 December 2026 (six full matches in three files with one text, second review could not refute it). `fpuCeil` (`getMotionCurve`) and `randToFloat` (`genrand_real`) since 31 December 2026: one place each, but instructions that the compiler never makes, two reviews each (`asm_ceil.md`, `asm_genrand.md`). Not allowed: `fpuRemainder` (two places in one file, partly ordinary instructions): r501 `Move` and `MoveScroll` stay open |

## Progress log (one line per checkpoint)

- 2026-12-25: set up; 82 of 82 files identical from assembly.
- 2026-12-25: 0.327%, 72 functions; vector operations decided (six small helpers, reviewed); first headers of the class chain; near-copies land by themselves.
- 2026-12-25: 4.0%, 573 functions; `-g` found (main without its sound code), square root decided, compiler stays unchanged; families of objects done by script.
- 2026-12-25: 7.6%, 961 functions; `bool` has one byte (`-fbyte-bool`, unchanged compiler, 576 places explained); `a - b` of `cVec` in its real form; near-copies tool only at checkpoints.
- 2026-12-25: 9.45%, 1,192 functions; number added to a vector, product of two vectors and copy of a matrix decided after a review; enemy manager half done.
- 2026-12-25: 12.28%, 1,488 functions; `-fno-static-dtors` found (main without its sound code); header for drawing packets; `cObj`, `cEvent`, `cEmWrap` complete; the frame of `cEm00` begun.
- 2026-12-26: 16.77%, 2,053 functions; `ftoi` and `fpuTruncate` decided after a review; `cDamageUnit`, `cSceAtManager`, `cSaveManager`, `cEm00` begun or nearly whole; pace measured: agents were stopped too early and the parts were too small, both changed.
- 2026-12-26: 36.43%, 3,374 functions; most of the day's gain from `pl00`, `cEm00`, the objects, the cockpit and the `Event` module; drafts of the states nearly final by script; commands work on a fast copy, landings are joined; `sortMinMax` stays not done (`INCLUDE_INLINE`), it is no assembly helper.
- 2026-12-27: 63.41%, 4,700 functions; `fpuAbs` and the constructor of `cVec` decided; `dbObj`, `ColiseumBattle`, the cameras, `cSubScrMap`, `cMcLoad`, 14 rooms and the largest functions of `cEm00` and `pl00` (22.5, 21.9 and 10.8 KB); the constant that held up the filters is explained.
- 2026-12-27: 84.40%, 5,842 functions; poker and black jack, 14 more rooms, `cEm00` but for three functions, the cloth, the menus, texture memory, music scenes; `vu0.h` names what it reads; `retry_parked.py` knows `static` functions.
- 2026-12-31: 89.20%, 6,029 functions; product of two matrices, fraction and the end of an interrupt handler decided after two reviews, 18 whole functions apart; headers of the C++ string; the sound code has a `bool` of four bytes (`-fno-byte-bool`); cloth, dog race, `IK`, `cScenario`, `obb`, r020 complete; compiler stays unchanged.
- 2026-12-31: 93.09%, 6,177 functions; the option `-mvu0-use-vf0-vf15` found and set (16 functions gained, 16 fitted ones taken back); inline functions of the sound files compared in sections of their own; slot machines, cockpit roulette, `esp01`, `esp08`, `esp18`, `sde_aix`, more rooms complete.
- 2026-12-31: 99.28%, 6,301 functions; `itof` and the copy constructor of `cVec` decided after reviews, compiler stays unchanged; the test menu of the sound is four files; `cEm00` and `pl00` written but for one function each, effects, cloth, menus, rooms r020, r300, r505, r700 complete.
- 2026-12-31: 99.86%, 6,319 functions; `operator+=`, `fpuCeil`, `randToFloat` decided after two reviews each; `cEm00`, `pl00`, `main`, `texture`, `cSnd`, `cOmBase`, `McPort` whole; states and flags of player and enemies as enumerators; an audit marked 19 odd places that had no mark; a build from a fresh copy without the working files was tried.
- 2027-01-01: 99.86%, 6,319 functions; `dbObj` is two files (`mt19937`), no wrong leftover is left; flags, steps, texts, sounds and joints by name in the enemies, menus, games and about 30 rooms; the source read as a stranger (7,400 address sums, 800 numbers); `fpuRemainder` refused for good.
- 2027-01-01: 99.88%, 6,320 functions; `setTransImage`, `Quaternion_2` whole with its buffers; the game's assembler proven to differ from that of build 1.36 (nothing proven for the compiler); second reading as a stranger done.
