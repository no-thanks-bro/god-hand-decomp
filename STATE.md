# State

**Where we are: 99.28% (31 December 2026, 14:35 UTC), 12 lanes at work.** 6,301 of 6,329 functions in C++, 2,520,504 of 2,538,808 bytes; 28 functions are open (`grep -rn "INCLUDE_ASM(\|INCLUDE_INLINE(" src`).
18 functions that are as a whole assembly are counted apart (1,380 bytes, in neither side of the number).

**Next steps**
1. "continue": `tools/lane.sh status`, wake or relaunch the lanes, supply them from `process/queue.md` (what each lane has stands there).
2. **To decide by the main session, together**: `genrand_real` (`dbObj`, 52 bytes; `process/leads/asm_genrand.md`: reviewed twice, not refuted, but one place only) and the round-up block of `getMotionCurve` (`asm_ceil.md`; lane 2 tries to refute it).
   Until then both stay `INCLUDE_ASM`.
3. The operators of `cVec` (`process/leads/cVec_add.md`): lane 7 tries to refute that they hold their instructions themselves, as the copy constructor does since today; if it cannot, its patch (`scratch/cVec_ops.patch` in lane 7) is landed by the main session with `ALLOW_PROTECTED=1`.
4. About 41 FAKE places (`tools/check_rules.py --list`). A form that is only as odd as the marked one does not take a mark away (`process/leads/odd_forms.md`).
5. About 8 wrong leftovers (`process/leads/leftovers.md`, lane 5); they do not touch the hashes.
6. Before the end: names that are only an address, `unk`/`field_` members, the last `INCLUDE_DATA`, the last review of every FAKE, `tools/verify.sh --clean`.

**Speed**: 93.09 to 99.28% in the first 90 minutes of this session (much had only waited for the option `-mvu0-use-vf0-vf15`). What is left are single hard functions.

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
| Small assembly helpers that the original programmers wrote themselves | allowed, only when certain: the four conditions of `CLAUDE.md` §4. In use: the operations of `include/vu0.h` (`vu0MulMatrix` since 31 December 2026; `vu0Atan`, `vu0Inverse`, `vu0ClampMatrix` the same day), the constructor (27 December 2026, by the user), the copy constructor (31 December 2026, two agents tried to refute it) and `operator-` of `include/vec.h`, `fpuSqrt`, `ftoi`, `fpuTruncate`, `fpuFraction` and `fpuAbs` of `include/fpu.h`, `ExitHandler()` of `include/eekernel.h`; each reviewed twice (`process/leads/asm_*.md`, `mtx.md`). 18 whole functions apart: `README.md`. `itof` since 31 December 2026 (six full matches in three files with one text, second review could not refute it). Not allowed: `fpuRemainder` (two places in one file, partly ordinary instructions): r501 `Move` and `MoveScroll` stay open |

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
