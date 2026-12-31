# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.
Numbers: open bytes (open functions), 27 December 2026.

## Now in the lanes (31 December 2026, 13:50 UTC)

Every launch says "use the full path of your lane in every command" and "at most about 15 tries on one function before the others had their turn". "Excluded" in an old note is not reliable.

| lane | part |
| --- | --- |
| 1 | `Quaternion_2` (`setTransImage`, `setTransClut`, `Gp_draw_fan`), `moveSkill`, `makeSaveData`, `cMcBoot::fileLoad`, `continueGame`, `moveWaitKey` |
| 2 | `cEm00` 0x268DC8, `kickBomb`, `readMotionCurveKeys`, `getMotionCurve`, `joinFree` |
| 3 | review of the copy of `cVec`; `texture`, `TexPackLoad`, `setDispEnv`, `clearVram` |
| 4 | r501 |
| 5 | `DispBgm`, `getInitSeqPtr`, `dbEffErr`, small ones; `INCLUDE_DATA`; names |
| 6 | `esp07::Trans`, `esp03::setup`, `esp06::blur` |
| 7 | `espBase::init`, `checkLineSolid`, `stepColor`, `InitPacket` |
| 8 | `HideModelMgr::move`, the FAKE places |
| 9 | rooms r700, r020, r505, r300, r000; `cOl40::Initialize`, `MoveRoomBgm` |
| 10 | `sort()` and `searchNearPoint`, `cGame::roomInit`, `checkDamage`, `waitPad` |
| 11 | `cSnd`, the split of `sde_testmenu`, leftovers, `sde_ssq`, `sde_adx` |
| 12 | the six functions with `itof`, all parked drafts again, `setVibration`, `genrand_real` |

## Next

1. What the lanes leave open, each to a fresh reader (drafts: `process/parked/`).
2. `clothMove.cpp`: `ClothHitLink` after the decision about `cVec`, then its seven FAKE places (probably one cause).
3. Names of functions and members, file by file: `cEm00`, `pl00`, then by the count of `unk` in the headers.

## Reserve

1. In one step, when no lane has open work on it: the names of the motion members of `cObjBase` (list in `Quaternion.md`, 56 users).
2. A line in `docs/compiler.md`: the original compiler probably lacked one rule about loads (`late_loads.md`).

## Tools

**T3** (its use is small now, few files are untouched)**:** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in.
**Small:** `draft.py --unit main` fails without `-f`; `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
