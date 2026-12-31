# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.
Numbers: open bytes (open functions), 27 December 2026.

## Now in the lanes

Nothing: all agents were stopped on 31 December 2026, 13:00 UTC, at the user's wish. All lanes are empty but where `STATE.md` says otherwise. `tools/lane.sh sync N` first; every launch says "use the full path of your lane in every command"
and "at most about 10 to 12 calls on one function before the others had their turn". "Excluded" in an old note is not reliable.

## First: what matches since `-mvu0-use-vf0-vf15` is in the build

The option is on main since 3a52d21b, for all C++ files but the ten `sde_*` (`process/leads/vu0_option.md`; the tools have it by default, `--add` is not needed any more). About 22 KB match with it, by the reports of the lanes, and are only to be put in (one or two agents):

| where | what |
| --- | --- |
| `espStrip` | `Trans` and `TransSmooth` (14 KB; their three inline functions go once into `include/mtx.h`) |
| `espWork` | `calcCorner`, `TransEsp` |
| r501 | `EmControlTask` (2,000 bytes) |
| `cSubScrShopMain`, `cIDBase` | `move`; `restartWorkAnim` (lane 2 has both as MATCH, lane 6 measured 99.2% before that landing) |
| `cSubScr` | `Draw_Line_sc`; two functions move to `Quaternion_2.cpp` first, the steps stand in its head |
| `cMcSave`, `cSceAtManager`, `cMovie` | `fileLoad`; `getJumpUpPoint`; `Move` |
| r301CannonGame | `ChkCannonBallReflect`: comes back with `IsFlag` returning `bool` in `include/r301CannonBall.h` (`rooms.md`, last section) |

Then `tools/retry_parked.py` over all parked drafts once, and the 16 functions that went back to `INCLUDE_ASM` because they had been fitted to the old limit (list in `vu0_option.md`): take their odd forms back first.
`loadSet` and `loadTim2` probably have one cause.

## Next

1. **r501**: `game` (36.4%), then `BossControlTask` (97.4%, waits for its literals), `EnemyShipTask` (57.7%, causes noted), `Move` and `MoveScroll` with C++ around `fpuFraction`, the FAKE in `EnemyShip::leave`, a place for the inline jump tables in `tools/deadstrip.py`.
2. **Filters** (`classCFILTER_TAG`, 15 KB): `drawDepthBlur` 99.2% and `drawDepthBlur2` 97.1% (both need `#include "fpu.h"` to compile), `makeClut`, `loadClutAlpha` (`filter.md`).
3. **Effects**: `esp03::Trans` 99.70% (order of the first instructions of the FRAME lines), `esp03::setup` 99.02%, `espBase::init` 99.75%, `stepColor` 96.5%, `esp31`, `esp36`, `esp21`, `espSys` (8 small), `esp07::Trans` 84.7%, `esp06::blur`. Try on all of them the test of a corner
   as two tests, `if (x..) {..} else if (y..) {..}` (`effects.md`).
4. **Menus**: `cSubScrWaza::move` 97.23% and `moveSkill` 98.53% (try `if (A) { n++; } else if (B) { n++; }` in place of `||`, `cSubScrBase.md`), `cSubScrMenu::move` 97.18%, `HideModelMgr::move` 99.47%, `moveColiseum` 95.65%, `cIDBase::transBoard`, 0x2acbe8, 0x2acc50, `cActionButton::move` 99.32%, `JukeBox::DispBgm`.
5. **Objects**: `cGameObj` (13 functions, both drafts need repair to compile), `cEmManage` 0x291010, `roomInit` and the rest of `cGame`, `cOl40::Initialize`, `KageDraw`, `cOmBase::checkDamage` 93.4%, `cOmTrump::Initialize`, `cOmSub::setVibration`, `ColiseumEmSelect::SetStatus` 99.17%, `cEventFilter` 96.45%, `cEventScrLayer`.
6. **Saving**: `makeSaveData` 99.2%, `cMcBoot::fileLoad` 91.3%, `endKurohukuBattle` 95.5%, `continueGame` 81.6%, `waitPad`, `moveWaitKey`.
7. **Pictures and motion**: `Gp_draw_fan` 97.83%, `setTransImage` and `setTransClut` 99.2%, `makePacketScr` (back to the plain form first), `readMotionCurveKeys`, `getMotionCurve`, `selectLight`, `searchNearLine`, `MESH::setTexture`, `drawText`, `PathFinding::search` 97.14%, r505 `ElectricTask`.
8. **`texture`, `tim2`, `setScrollFlagScrollLayer`, `cCollisionScroll`, `main`, `scroll_set`** (many drafts do not compile as they stand).
9. **Sound**: `MoveBgmHit` 95.21%, `InitRoom` 96.38%, `InitAdx` 98.89% (`cSnd.md`; where it says "from $LC35 on (never tried above ... $LC39)" read `$LC40`), `searchNearPoint`, the open ones of `sde_ssq` with its six `goto`, `sde_adxt`, `sde_acx`, `sde_adx`, `sde_system`, `sde_testmenu`.
10. **Rooms**: r601 `taskBattle` 97.37%, r700 `taskLight` 98.4%, r300 `taskMachines` 46.6%, r000 `taskTicketDoor`; `cEm00` 0x268dc8 98.55%, `kickBomb` 97.37%, `offSunglass`.
11. **Not begun**: `bg_mode`, `classFADE`, `getInitSeqPtr`, `getSize`, `dbEffErr`, `tty`, `hitCheckQuad`, `moveCreateObj` of `dbObj`.
12. **Study**: finish the review of `itof` (`asm_conv_review.md`: what is not checked stands there). It is refused until then. Waiting for it: `createSaveItem`, `translateSaveItem`, `cEmSetParam` (3).

## Reserve

1. In one step, when no lane has open work on it: the names of the motion members of `cObjBase` (list in `Quaternion.md`, 56 users).
2. A line in `docs/compiler.md`: the original compiler probably lacked one rule about loads (`late_loads.md`).

## Tools

**T3** (its use is small now, few files are untouched)**:** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in.
**Small:** `draft.py --unit main` fails without `-f`; `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
