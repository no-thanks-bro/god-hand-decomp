# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.

## Now in the lanes

Nothing: all lanes were stopped on 31 December 2026 with their work landed. Every launch says "use the full path of your lane in every command" and "at most about 15 tries on one function before the others had their turn". "Excluded" in an old note is not reliable.

## Open parts

| part | kind | what |
| --- | --- | --- |
| A | wall | `setTransImage` (and the FAKE form of its twin `setTransClut`): the head of the parked file names the next step |
| B | wall | r501 `Move`, `MoveScroll`: `asm_conv_review.md` |
| C | wall | marks: `esp07::Trans`, `isValid`, `kickBomb`, `isHit`, `taskOpenDoor`, `checkNotMotion`, `getTrackKey...`, `actionButton::move`, `cMcSys::setEnd`, `sendImage` (`odd_forms.md`); `process/tools/callee_types.py` was not run on `cSubScr::moveMovie`, `cR301CannonGame::CreateCannonBall`, `esp07::Trans`. Decided: `goto restart` in `main` keeps its mark, a loop that calls itself is no more natural |
| D | worker | audit, the rest: one function for `isFrom`, `isIdFrom`, `isObjId`, `isSameKind`; `goto next` in `cMcLoad`, `cMcSave`, `cMcBoot` without a mark; plainer forms in `cScrSpriteDraw`, `cOmb3`, `sde_ssq`; local copies, `== true`, equal neighbours in a `switch`, unused parameters (scripts: `process/tools/audit/`) |
| E | worker | flags of `cEm00`: `process/tools/cem00_flags.py` has names with reasons and replaced 709 places in a dry run, never compiled; write `m_Flag2 &= 0xFFFFFFF7` by hand as `~FLAG2_MOHAWK_OFF`. Then the steps `m_Rno2`, `m_Rno3` (474 lines), numbers of damages and motions, 112 uses of `field_0x...` |
| F | worker | names: unnamed members in r021, r022, r040, r100, r501, r607; the room bits 30 and 31 in r040, r301, r501, r701; the other headers with `field_`, `unk`, `m_Unknown` (644 places in `include/`; a member that is only set or copied keeps its name); bare numbers in `cIDBase`, `cFont`, `cMcSys`, `cIDParam`, `cCollisionScroll`, `cCoreSave`, `cOmWeapon`, `cEma2`, `cEma6`, `Poker`, `BlackJack`, `Slot1`, `Slot2`, `cSubScr...`, `cOl40`, `pad.cpp`; the numbers of the vector programs (`m_PrgNo`, `VuPrgTbl` in `IK.cpp`). How the texts of the menus are read: `names.md` |
| G | worker | `leftovers.patch` on a whole build (the last two wrong leftovers); what `finish.md` calls not done |

## Reserve

1. In one step, when no lane has open work on it: the names of the motion members of `cObjBase` (list in `Quaternion.md`, 56 users).
2. A line in `docs/compiler.md`: the original compiler probably lacked one rule about loads (`late_loads.md`).

## Tools

**T3** (its use is small now, few files are untouched)**:** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in.
**Small:** `draft.py --unit main` fails without `-f`; `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
