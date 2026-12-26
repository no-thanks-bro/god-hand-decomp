# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.

## First: twelve parts, ready to hand out (one per lane; 20 to 30 KB each, neighbours together)

| lane | part |
| --- | --- |
| 1 | `abs.s` as a helper (`asm_abs.md`): **a fresh `decomp-wall` tries to refute it**, the main session decides. Accepted: it takes the place of the FAKE loop `fpuAbs` in `include/fpu.h`, and `cSceAtManager::hitCheckUnit`, `cOm5d::R1_hide`, `esp35::setup` land. Then the small tool repairs below, then the draft scripts for every kind of file (see T3) |
| 2 | `pl00`, second half (`player.md`): 0x123160, 0x123460, then `checkCommand` (0x123938) to the end with `setSkill` (0x1269e0) and the roulette 0x125048. `decomp-wall` for the largest |
| 3 | `cEventActor`: 10 parked (7,960 bytes; `ExtraInitialize` 94%, `ExtraRelease` 95%, `getCostumeModelId` 98%), `Event` left-overs, then whole rooms: see "Rooms" |
| 4 | `cOtTag`, the parked of `cGame`, 2 of `ColiseumEmSelect`, `cSaveManager`, `cSnd`: see "System files" |
| 5 | `cEm00`, first third (`enemies.md`): parked 0x20d398 (98%), 0x20d140, 0x20dcf0, 0x20e480, 0x20ef08 (one cause is written down there), then 0x212c08, 0x20f3c0 and the others. Owns `cEm00.h`, `turn.h` |
| 6 | `pl00`, first half: 14 states; the next ones are 0x10c300, 0x10c5a8, 0x10be18, 0x10cd38, then 0x114e28 to 0x115310. Owns `pl00.h`, `cPlBase.h` |
| 7 | Cockpit rest (`cockpit.md`): `cCockMiddleBoss::move`, `removeDead`, `cCockPlBar::move`, `trans`, `cCockRoulette::trans`, `reset`, `moveSelect`, `cCockGameOver::moveColiseum` (95.65%); then the cameras: `cMotCamera`, `cCamManager`, `cCamera` (14,340), `cPlCamera` (8,252) |
| 8 | `Slot2` (10 KB, the same machine as `Slot1`; `slot_reel.md`), `Slot1` `mainTask`, `moveStart`, `moveRot`; near-copies at 0x1e2008 (9 of about 550 bytes); `cSubScrMap` (0x1627a0, 10,024), open functions of `cSubScr`; then `cSubScrShopMain` (0x168528, 15,600) |
| 9 | `cEm00`, second third: 76 open; near: 0x244cf8, 0x247320, 0x248fe0, `ckJumpUp`, 0x249960; not tried again: 0x22af90, 0x2373b0. `process/tools/em_batch.py` compiles many drafts at once |
| 10 | `cEm00`, last third: 0x24f050 to 0x256898, 0x2580b8, 0x25e600, 0x25f1f0, 0x25fe30, 0x260438, 0x2606e8, 0x268068, 0x26db00, 0x2705d8, 0x271eb0 (machine drafts, never compiled: make them again with `em_draft.py`), parked `setGotoAwayDanger` (98%), `ckSeePlayer`, 0x2744e0; names for the 25 states landed in 348f1e5 |
| 11 | Effects (`effects.md`): the drawing of `esp08` (91%), `esp18`, `esp07`; `calcDepth` (95.65%); then `esp02`, `esp04`, `esp06`, `esp19`, `esp37`, `esp21`, `esp05`, `esp25`, `esp29`, `esp36::setup`, `espStrip::Trans` with its copy, `espSys` (7,672) |
| 12 | `cEma5`, the wrong leftovers that the build names (`cEmManage`, `cOm15`, `cEm00`: a member `setRno` leaves a function over, `setRno(this, ...)` of `cPlBase.h` does not), then `cOm59`, `cOl40`, `cOm5a`, `cOmb3`, `cOmSub`; `cEm6b::shoot` (99.6%), `cEm32::R1_move_land` (93%) |

`SetEffectPos` returns `int` (since 9d7628b): parked functions that call it are worth another try.

## Next, not handed out

**`cCollisionScroll`**: 7 of 44 open (`checkLineFace` first, it is the pattern of `checkSphereFace`), the end of its `.rodata`, `cCollisionSolidBox::update`; `cCollisionSolid` 1 open; `cDamageGive::checkHit` (93.5%).
**System files:** `ColiseumEmSelect` (2 open), `cOtTag` (0x1f6ed8, 3,644), the parked of `cGame`, `cSaveManager` with `cRoomSave::initEm` (sample `process/leads/asm_conv/cRoomSave.cpp`) and `loadWait`, `cSnd` (17 open), `cModel` (19), `cSceAtManager` (6, table 0x3c2650), `cScenario` (6), `cGameObj` (`searchNearPoint` brings `sort()` of the C++ library),
`cEmManage` (5), `cMc` (5,660), `cCoreSave` (5), `cDataManager::load`, `move`, `cMovie::Move`, `cDir::init`, `scroll_set`, `PathFinding`, `cOtManager::getNo`, `texture` (7,320), `cFont`, `dbClass`, `tim2` (4), 0x30e660 of `bg_mode`, `classFADE::move`, `JukeBox` `DispBgm`, 0x193550.
**Rooms** (modules, without `-g`; `rooms.md`, `cEvent.md`): `cEventActor` (10 parked), `cEventMessage::initPlay`, `getInitSeqPtr`, `ClutColorSetWorkInterpolate` (96.5%), `cEventEnv::calcObjSync` (52%); whole rooms by size, r206, r305, r105, r505 first; the two parked of r500. In r505 or r501 the open question of `fpuFraction` (`asm_conv_review.md`): one full match there decides it, then `RoundFloat`.
**Objects** (`objects.md`, `cOmWeapon.md`): `cOmItem` (26), `cOmThrow` (15), `cOl21` (12), `cOmScrfix` (15), `cObjBase` (13), `cOmWeapon::R1_boomerang`, `cOmTrump::Initialize`, `cOmSetParam`, b5, 1f, 0e where open; `cOmBase::checkDamage` is parked. `R0_wait` of `cOl0c`, 1c, 30, `cOm57` waits for `Quaternion`; 0x133bc8 for the inline product of two matrices.
**Large:** `setScrollFlagScrollLayer` (18,264), `objScroll` (6,032), `cPadVib` (12,420), `cMessage` (14,264), `main` (0x30ac40, 14,664), 0x30fe68 (10,400, one `switch` that makes objects), `file_1038e0` (17,712), `classCFILTER_TAG` (46,380).
**Mathematics:** `cArea` (19 open, the scaled `hitCheckQuad` 93%), `Quaternion` (11,788), `Quaternion_2` (17,964), `cSpline` (7,600), `IK` (15,916), `mesh` (3), `MtxInterpolate`, 10 parked of `messScript`.
**Player:** `pl01`, `pl03`. **Minigames, one lane each:** `BlackJackId`, `BlackJack`; `PokerId`, `Poker`; `dogRaceDraw`, `DogRace`. **Other:** `ColiseumBattle` (89), `CustomIDWork`, `cIDBase`, `cSeData`, `cSescr`, `emCloth`, `HideModelMgr`, `dbObj`, `McPort`, `cEmdManager`, `cEmSetParam`.
**Groups without a finished member:** 0x3139e0 (56 functions of 112 bytes), 0x1a8b38 (4). **Sound** (low; three agents were at it): 17 of `sde_ssq`, 6 of `sde_testmenu`, 4 of `sde_system`, compiled with `-g0 -fstatic-dtors`.

## Tools

**T3 (lane 1):** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in. This is the largest gain that is left.
**Small:** `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
