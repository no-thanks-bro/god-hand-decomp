# State

**Where we are: 36.43% (26 December 2026, evening): mass work; 3,374 of 6,348 functions in C++.** 925,368 of 2,540,208 bytes
(main program 5,273 functions / 2,128,324 bytes; modules 1,083 / 412,324). All 82 files of the game are rebuilt byte for byte (`tools/verify.sh` passed at the end of the session).
The user ended the session on 26 December 2026; no agent runs, all 12 lanes are clean, nothing is unlanded. In a new chat "continue" is enough.

**Next steps**
1. `tools/lane.sh sync N` for all lanes, then launch the twelve parts of the first table of `process/queue.md`, one per lane, at once. Docker has room for 12 lanes.
2. Decision of the main session: `abs.s` as a helper. Five functions in five files match with it and with nothing else (`process/leads/asm_abs.md`); a fresh agent has to try to refute it first (lane 1 of the queue). Until then `fpuAbs` in `include/fpu.h` is a loop that runs once, marked FAKE, and that loop is refuted as the explanation.
3. Not done at the last checkpoint: `python tools/propagate.py --start` once, and the reading of three landed functions (`process/playbook.md` §5).
4. `leftovers: 5 wrong` in the build (`cCockScroll`, `cEm00`, `cEmBase`, `cEmManage`, `cOm15`): lane 12 of the queue. They do not touch the hashes.
5. The new landing queue has not yet run with many real lanes waiting: look at the first joint landings (`tools/land.sh`).

**Speed** (measured 26 December 2026). Until this day every comparison read hundreds of small files through the slow shared folder. Now the commands work on a copy on the container's own disk that follows each edit (`tools/look.py`, `tools/dk.sh`): `try.py --all` on a small file 1.5 s in place of 30 to 49 s,
`verify.sh` in the main folder 42 s in place of 3.5 minutes (the load was lower for the second number). Landings that wait are checked together and land together. Pace of the day before most of this was in: about 190 KB per hour with 8 to 12 lanes. **Measure again after two hours of the next session and tell the user the real gain**: it was promised to them.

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
- Compiler: **proven**: SN GCC 2.95.3 build 1.36, unchanged, `-O2 -G0 -fno-exceptions -fbyte-bool` for main, sound and modules, main also with `-g -fno-static-dtors`, its sound code with neither (that explains the `nop` in front of its divisions); `classFADE` is `-O0` (`docs/compiler.md`).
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
| A changed copy of the compiler (`tools/late_loads.py`) | allowed, on the strict terms of `CLAUDE.md` §4; not in use |
| Small assembly helpers that the original programmers wrote themselves | allowed, only when certain: the four conditions of `CLAUDE.md` §4. In use: the operations of `include/vu0.h`, `operator-` of `include/vec.h`, `fpuSqrt`, `ftoi` and `fpuTruncate` of `include/fpu.h` (reviews: `process/leads/asm_vec_review.md`, `asm_rare_review.md`, `asm_sqrt_review.md`, `asm_conv_review.md`). Not allowed: the inline product of two matrices, `itof`, `sortMinMax`; open: `fpuFraction`, `abs.s` |

## Progress log (one line per checkpoint)

- 2026-12-25: set up; 82 of 82 files identical from assembly.
- 2026-12-25: 0.327%, 72 functions; vector operations decided (six small helpers, reviewed); first headers of the class chain; near-copies land by themselves.
- 2026-12-25: 4.0%, 573 functions; `-g` found (main without its sound code), square root decided, compiler stays unchanged; families of objects done by script.
- 2026-12-25: 7.6%, 961 functions; `bool` has one byte (`-fbyte-bool`, unchanged compiler, 576 places explained); `a - b` of `cVec` in its real form; near-copies tool only at checkpoints.
- 2026-12-25: 9.45%, 1,192 functions; number added to a vector, product of two vectors and copy of a matrix decided after a review; enemy manager half done.
- 2026-12-25: 12.28%, 1,488 functions; `-fno-static-dtors` found (main without its sound code); header for drawing packets; `cObj`, `cEvent`, `cEmWrap` complete; the frame of `cEm00` begun.
- 2026-12-26: 16.77%, 2,053 functions; `ftoi` and `fpuTruncate` decided after a review; `cDamageUnit`, `cSceAtManager`, `cSaveManager`, `cEm00` begun or nearly whole; pace measured: agents were stopped too early and the parts were too small, both changed.
- 2026-12-26: 36.43%, 3,374 functions; most of the day's gain from `pl00`, `cEm00`, the objects, the cockpit and the `Event` module; drafts of the states nearly final by script; commands work on a fast copy, landings are joined; `sortMinMax` stays not done (`INCLUDE_INLINE`), it is no assembly helper.
