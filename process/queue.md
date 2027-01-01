# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.

## Now in the lanes (1 January 2027)

Every launch says "use the full path of your lane in every command" and "at most about 15 tries on one function before the others had their turn". "Excluded" in an old note is not reliable.

| lane | part |
| --- | --- |
| 1 | A: `Quaternion_2.cpp` is split in front of `setTransImage` (result `u64`, its caller sees `void`), if no fact excludes the border |
| 2 | B: review of `fpuRemainder` (r501 `Move`, `MoveScroll`) against the four conditions; the allowed helpers cannot give it (`asm_conv_review.md`) |
| 3 | C: the marked places (`odd_forms.md`) |
| 4 | D: audit of odd forms: one function for `isFrom`, `isIdFrom`, `isObjId`; local copies, `== true`, `switch`, unused parameters |
| 5 | H: the source read as a stranger (`review.md`); the last five `func_...` of `cEm00` |
| 6 | F: `extern` lines to their owners, bit masks by name |
| 7 | G: `leftovers.patch`, a trial of `finish.md` |
| 8 | F: numbers in `cCoreSave`, `cOmWeapon`, `cEma2`, `cEma6`, `Poker`, `BlackJack`, `Slot1`, `Slot2`, `pad`, `cOl40` |

## Open parts

| part | kind | what |
| --- | --- | --- |
| E | worker | `cEm00`: numbers of the motions (`m_pData[N]`) and of the effects (`enemies.md`); only where the use says something |

## Reserve

1. In one step, when no lane has open work on it: the names of the motion members of `cObjBase` (list in `Quaternion.md`, 56 users).
2. A line in `docs/compiler.md`: the original compiler probably lacked one rule about loads (`late_loads.md`).

## Tools

**T3** (its use is small now, few files are untouched)**:** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in.
**Small:** `draft.py --unit main` fails without `-f`; `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
