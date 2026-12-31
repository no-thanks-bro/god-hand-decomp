# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.
Numbers: open bytes (open functions), 27 December 2026.

## Now in the lanes (31 December 2026, 14:35 UTC)

Every launch says "use the full path of your lane in every command" and "at most about 15 tries on one function before the others had their turn". "Excluded" in an old note is not reliable.

| lane | part |
| --- | --- |
| 1 | `cMcBoot::fileLoad`, `setTransImage`, `setTransClut`; are `Quaternion_2`, `trans`, `cSubScr` whole |
| 2 | refute `asm_ceil.md` (`getMotionCurve`); data of `cEm00` and `pl00`; `func_00208260`, `R0_toMove` back to C++; marks in `dispHands`, `kickBomb` |
| 3 | `clearVram`, `sendImage`, `setDispEnv`; `main` and `texture` whole |
| 4 | r501: `Move`, `BossControlTask`, `MoveScroll`, the mark in `leave` |
| 5 | leftovers, the last `INCLUDE_DATA`, names of functions |
| 6 | `cOmBase::checkDamage`, names in `esp*.h` |
| 7 | refute the operators of `cVec` that hold their instructions |
| 8 | `joinFree`, `cSaveLoad::debugMove`, marks |
| 9 | `cOl40::Initialize`, `MoveRoomBgm` |
| 10 | the seven functions of `sort()`; names in `cEmManage.h` and others |
| 11 | `InitAdx`, `SdeChannelGetPrio`, `SdePanVolGet`, `SdeRnd`, `goto` marks and names of the sound files |
| 12 | names in the headers |

## Next

1. What the lanes leave open, each to a fresh reader (drafts: `process/parked/`).
2. Free lanes: names of functions and members, file by file, by the count of `unk` in the headers; then the marks; then the wholeness of the files (`tools/check_files.py`).

## Reserve

1. In one step, when no lane has open work on it: the names of the motion members of `cObjBase` (list in `Quaternion.md`, 56 users).
2. A line in `docs/compiler.md`: the original compiler probably lacked one rule about loads (`late_loads.md`).

## Tools

**T3** (its use is small now, few files are untouched)**:** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in.
**Small:** `draft.py --unit main` fails without `-f`; `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
