# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.

## Now in the lanes (1 January 2027)

Every launch says "use the full path of your lane in every command" and "at most about 15 tries on one function before the others had their turn". "Excluded" in an old note is not reliable.

| lane | part |
| --- | --- |
| 1 | F: the rooms not reached yet (`names.md`, "Rooms"), `Event`, `McPort` |
| 2 | B: r501 `Move`: one store two places late with a smaller block; only a proposal, then a second agent |
| 3 | C: the marked places that lane 3 left: `isValid`, `moveBet`, `R1_arenaStand`, `checkPlCamera`, `getTrackKey8/16`, `goto next`, `esp18` (`odd_forms.md`, eighth round) |
| 4 | H: `cEm00.cpp` after the second round (22 `setRno`, 4 pointers, 12 angles), `== true` on `int` functions (`review.md`) |
| 5, 6, 9 | free: a second agent for what lanes 2 and 7 find |
| 7 | I: `sort()` from the start: options and types under which 1.36 does not use its `extzv` pattern; where the loops of 6 come from |
| 8 | E: state numbers in rooms, `cOm`, `cOl`, small `cEm` files, then objects and effects |

## Reserve

1. In one step, when no lane has open work on it: the names of the motion members of `cObjBase` (list in `Quaternion.md`, 56 users).
2. A line in `docs/compiler.md`: the original compiler probably lacked one rule about loads (`late_loads.md`).

## Tools

**T3** (its use is small now, few files are untouched)**:** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in.
**Small:** `draft.py --unit main` fails without `-f`; `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
