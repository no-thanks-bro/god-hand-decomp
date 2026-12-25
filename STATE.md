# State

**Where we are: 12.41% (25 December 2026): mass work; 1,501 functions in C++.** 6,348 distinct game functions, 2,540,208 bytes
(main program 5,273 / 2,128,324; modules 1,083 / 412,324). All 82 files of the game are rebuilt byte for byte from assembly.

**Next steps**
1. The usage limit was reached with all 12 lanes at work. After a break: `tools/lane.sh status`, look at the changed files of each lane (work that is not landed stays there), then a fresh agent for each lane with its part:
   1 A6 (tries to refute the helpers for number conversions, `process/leads/asm_itof.md`; **the main session decides after it**), 2 free (its last part landed; next: `cArea` from 0x1f8ad8 with the scaled `hitCheckQuad`, the 4 parked of `mesh`), 3 B6c (`cCollisionUnit`: 87 functions ready, waits for `tools/deadstrip.py`; then `cDamageUnit`),
   4 R9 (rooms), 5 B4c (open functions of `cEmManage`), 6 **`cEm00`: the whole class in `cEm00.h`, then slice S38**, 7 O5 (objects), 8 `rename_func.py --list`, then `cSnd` with the two FAKE places of `cBgm::UpdateLevel`, 9 effects with `packet.h` (`esp32`, 31, 19),
   10 B5 (saves), 11 free (`cEvent` is complete; next: `cSceAtManager`, not begun, then the 6 parked of `cScenario`), 12 O6d (seven objects).
   As soon as `cEm00.h` holds the whole class: slices S35, S39, S19 to other lanes (`process/leads/enemies.md`). Then O7, O8, B7 to B10, minigames, Quaternion / cSpline / IK, S1c to S14, T2.
   At each checkpoint: `python tools/propagate.py --start` once, read its commits.
2. Then the pilots (phase 1), then mass work.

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

- The game uses the C++ library of GCC 2.95 (`std::string`, `std::vector`: sound test menu, 41 rooms); no compiler package has its headers. They are in the public GCC 2.95.3 release (ftp.gnu.org); the download waits for the user's yes.
  If allowed: out of git like the compilers, fetched by `tools/get_compilers.sh`.

## Decisions

- Every distinct game function counts once, main and modules together. Every lane lands its own work.
- Parts of 8 to 12 KB. Agents stop at 150,000 to 200,000 tokens of context; `.claude/hooks/agent_guard.py` enforces it and refuses waiting loops.

## Approvals by the user

| what | state |
| --- | --- |
| Publishing on GitHub, every landing at once | allowed |
| Compiler builds in `tools/compilers/` | there already, nothing to download |
| Other builds of the same compiler from the public collection `decompme/compilers` (`tools/get_compilers.sh --candidates`) | allowed; all seven are there |
| A changed copy of the compiler (`tools/late_loads.py`) | allowed, on the strict terms of `CLAUDE.md` §4; not in use |
| Small assembly helpers that the original programmers wrote themselves | allowed, only when certain: the four conditions of `CLAUDE.md` §4. In use: the operations of `include/vu0.h`, `operator-` of `include/vec.h`, `fpuSqrt` of `include/fpu.h` (reviews: `process/leads/asm_vec_review.md`, `asm_rare_review.md`, `asm_sqrt_review.md`). Not allowed: the inline product of two matrices, the cut number (`asm_trunc.md`) |

## Progress log (one line per checkpoint)

- 2026-12-25: set up; 82 of 82 files identical from assembly.
- 2026-12-25: 0.327%, 72 functions; vector operations decided (six small helpers, reviewed); first headers of the class chain; near-copies land by themselves.
- 2026-12-25: 4.0%, 573 functions; `-g` found (main without its sound code), square root decided, compiler stays unchanged; families of objects done by script.
- 2026-12-25: 7.6%, 961 functions; `bool` has one byte (`-fbyte-bool`, unchanged compiler, 576 places explained); `a - b` of `cVec` in its real form; near-copies tool only at checkpoints.
- 2026-12-25: 9.45%, 1,192 functions; number added to a vector, product of two vectors and copy of a matrix decided after a review; enemy manager half done.
- 2026-12-25: 12.28%, 1,488 functions; `-fno-static-dtors` found (main without its sound code); header for drawing packets; `cObj`, `cEvent`, `cEmWrap` complete; the frame of `cEm00` begun.
