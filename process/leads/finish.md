# When everything is done: what has to change before `process/`, `CLAUDE.md`, `STATE.md` and `.claude/` are deleted

Looked at on 31 December 2026: a search of `tools/`, `config/`, `docs/`, `docker/`, `configure.py`, `.gitignore`, `.gitattributes`, `src/`, `include/`.
**The build and the full check need nothing of the four**: `configure.py`, `verify.sh`, `config/`, `docker/`, `docs/`, `src/` and `include/` do not name them. What does is below. `tools/` is protected: the main session lands it.
Prove it at the end: a clone without the four, `tools/verify.sh --clean`, then `tools/selftest.py`.

## Delete with them (they only serve the work here)
- `tools/land.sh` (reads `process/coauthor.txt`, 41 lines about lanes), `lane.sh`, `push.sh`, `propagate.py` (works through `lane.sh` and `land.sh`), `quick.py` (only `land.sh` calls it), `joinlines.py` (the same), `retry_parked.py` (reads `process/parked/`).
  With each its test: `test_propagate.py`, `test_quick.py`, `test_retry_parked.py`, and its groups in `selftest.py`.
- `check_personal.sh`: decide. It keeps names out of commits; its comment in line 135 speaks about agents.
- `late_loads.py` and the profile `ee-gcc2.95.3-136-late-loads` of `config/compiler.json`: nothing is compiled with it. `configure.py` (line 30, 161), `cc.py`, `gcse.py`, `loops.py`, `lreg.py`, `members.py`, `check_rules.py`, `selftest.py` name it.
  Either all of it goes, with the end of the section "loaded again after a store" of `docs/compiler.md`, or it stays as the proof of that section.

## Change
- `.gitattributes`: the last three lines (`process/leads/*.md`, `process/idioms.md`). `.gitignore`: `/.lanes/`, `.claude/...`, `/CLAUDE.local.md`, `/local/` can go; `scratch/` stays, `docs/building.md` uses it.
- `card.py` line 186: prints `process/leads/<unit>.md` when there is one, and saved versions from `process/parked/`; its test data (line 465 to 488) and `test_card.py` name both. Take the part out.
- `members.py` (`PARKED`, line 53), `rename_func.py` (`FOLDERS`, line 285, its description), `test_rename_func.py`: `process` as a folder to rename in. Harmless when it is missing? Not tested; take it out.
- `selftest.py`: 37 lines with lanes, landing or `process/`; go through its groups after the deletions.
- `verify.sh` line 12 (comment about the lane), `look.py` (`.lanes` in `LEAVE`), `dk.sh` (line 48: the container of a worktree is called `lane-N`, line 69: `.lanes/`): work without the folder; only the words change.
- `check_rules.py`: the check of "words of the working process" (`PROCESS`, `TOOLS`) keeps the source clean; its description speaks about agents and lanes. Its rule about functions not in the tables stays.
- `docs/tools.md`: the lines of `joinlines.py`, `retry_parked.py`; "working copy" may stay.
- `README.md`, "Building": the sentence that begins "Until a function is written in C++" when the last one is; "How it is made" as the user wants it.
- When no `INCLUDE_ASM`, `INCLUDE_INLINE`, `INCLUDE_DATA` is left: `include/include_asm.h` and its `#include` lines, the marks in `docs/layout.md`, the words about it in `docs/tools.md`, `docs/building.md` ("The rest is taken from your copy").
- The local git hooks (`check_personal.sh --install-hooks`) are in `.git`, not in the repository: nothing to do.

## Tools without a caller besides a person
- `bakeoff.py` (`docs/compiler.md` explains it), `permute.py`, `variants.py`, `lreg.py`, `gcse.py`, `loops.py`, `sisters.py`, `nearest.py`, `check_headers.py`, `rename_func.py`, `members.py`: for matching functions; all in `docs/tools.md`, may stay for the reader or go. `headers.py`, `headertext.py`, `inlines.py`, `newunit.py`: they made the first versions of the files.
- `docs/tools.md` names no `land.sh`, `lane.sh`, `push.sh`, `propagate.py`, `quick.py`, `check_personal.sh`: right, they go.

## Names that are still only an address (`grep -rhoE "\bfunc_[0-9A-F]{8}" src include | sort | uniq -c`)
- The library: `func_003229D0`, `func_00329298`, `func_00329278`, `func_00329260`, `func_0032DEF8`, `func_0032DF70`, `func_003481D8`, `func_00342870`, `func_00342888`, `func_003261F0`, `func_00326208`, `func_003498E8`, `func_00349960`, `func_003466A8`:
  no text of the library names them. `func_003466A8` calls only `ADXM_WaitVsync`; `func_00329260` and `func_00329278` set one number.
- `pl00`: `func_0010B698` (bit 0x400000 of `m_PlFlag`: the end of a motion where the next blow can follow), `func_0012CED8` (bit 0x1000000: set in the state that throws the weapon, chooses camera 13).
