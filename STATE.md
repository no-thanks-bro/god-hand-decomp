# State

**Where we are: 0.013% (25 December 2026): foundation; 9 functions in C++.** 6,356 distinct game functions, 2,540,648 bytes
(main program 5,273 / 2,128,324; modules 1,083 / 412,324). All 82 files of the game are rebuilt byte for byte from assembly.

**Next steps**
1. Phase 0 of `process/queue.md` (foundation): parts F1 to F8, five lanes side by side. F3 has landed (first C++ in main: `cRelSys`); F1, F2, F3b, F4, F5 run in lanes 1 to 5, F8 in lane 6. Next: F7 after F3b, F6 after F2. No research first: it is done and built into these files.
2. Then the pilots (phase 1), then mass work.

## What is known (measured during the set-up)

- Main program `SLUS_215.03` (3,607,008 bytes) and 81 modules from `_DATA.AFS`: `Event`, `McPort`, 79 rooms `r000` to `r806`; hashes in `config/checksums.sha1`.
- Main: game 0x100280-0x30a2b0, Sony's vector library 0x30a2b0-0x30ac40, game 0x30ac40-0x31da48, runtime and CRI 0x31da48-0x372c80, the
  game's own sound code (`Sde...`, counted as game) 0x372c80-0x3875a8, libstdc++, Sony SDK and newlib to the end. Libraries stay assembly and do not count.
- **Main was dead-stripped by the linker**: unused functions are gone, in units of 8 bytes, so odd ones leave their last word (1,295 such leftovers);
  inline and template functions stand in `.text` with the first file that has them; literals of removed functions stay. The modules are not stripped.
- **Names**: 16% of main's game functions, 64% of the modules'. Type information names 282 classes with virtual tables; their tables hold 1,224 functions,
  507 of them with a method name guessed from a relative (`process/notes/virtuals.csv`). 599 nameless functions of main have a named copy in a module.
- **File borders**: `.rodata` has 346 blocks that begin with "bad_alloc" (a header's string, one for nearly every C++ file); 1,661 functions use exactly one block and
  97% of them are in rising order (`process/notes/literal_blocks.csv`). 67 initialisers of the game (table at 0x3fc880) each close a file. No source paths in main.
- 978 nameless library functions have a proven or very likely name (`process/notes/library_names.csv`).
- 39 functions have more than 1,000 instructions (292 KB together), the largest 5,891.
- Relocation order of the modules: solved (`tools/mkrel.py`, `nearest_lo`); all 81 are identical.
- Compiler: GCC 2.95 family by SN Systems, C++. Exact build and flags are **not proven yet** (part F2); `config/compiler.json` uses the unchanged build 1.36 until then.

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
| Small assembly helpers that the original programmers wrote themselves | allowed, only when certain: the four conditions of `CLAUDE.md` §4; none so far |

## Progress log (one line per checkpoint)

- 2026-12-25: set up; 82 of 82 files identical from assembly.
