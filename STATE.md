# State

**Where we are: 0.327% (25 December 2026): foundation done, first files and rooms; 72 functions in C++, about 110 more match and wait in `process/parked/` for shared headers.** 6,355 distinct game functions, 2,540,420 bytes
(main program 5,273 / 2,128,324; modules 1,083 / 412,324). All 82 files of the game are rebuilt byte for byte from assembly.

**Next steps**
1. Lanes: 1 P3b, 2 F9d, 3 F7d, 4 F6e, 5 P1b, 6 S2b, 7 S1b, 8 P2d, 9 H2d, 10 S5, 11 S3, 12 S7. Next: R7 (the parked rooms, after lanes 4 and 12), S6, S4, R6, P2d, F4d, S8 to S15, more rooms.
   F9d first in importance: the padding in front of divisions keeps several hundred functions from matching.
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
- Compiler: **proven**: SN GCC 2.95.3 build 1.36, unchanged, `-O2 -G0 -fno-exceptions` for main, sound and modules; `classFADE` is `-O0` (`docs/compiler.md`).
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
| Small assembly helpers that the original programmers wrote themselves | allowed, only when certain: the four conditions of `CLAUDE.md` §4. In use: the six operations of `include/vu0.h` (review: `process/leads/asm_vec_review.md`). Not allowed yet: the copy of a matrix |

## Progress log (one line per checkpoint)

- 2026-12-25: set up; 82 of 82 files identical from assembly.
- 2026-12-25: 0.327%, 72 functions; vector operations decided (six small helpers, reviewed); first headers of the class chain; near-copies land by themselves.
