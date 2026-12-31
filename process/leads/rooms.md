# Rooms: how the modules are put together

- Files, proven by the blocks of literals ("bad_alloc" once per file) and by the names in `_GLOBAL_$I$...` (`GodHand/prog/st7/r701.cpp`; `prog/st0` to `prog/st8`):
  every module has `operator_new` (the four operators, 144 bytes, one source for all 81, written), and the room's file. Besides: `r6xx` (the same file in r600 to r608: `isDeadEm`, `waitEmDead`,
  `waitEmAllDead`, `waitDevil`, `checkDevil`, `getEmNum`, `r6xx_setLever`..., `setHmMess`; copied by the linker, no inline functions), `PetitDevilId` (r040), `r301CannonBall`, `r301CannonGame`,
  `r301CannonGameId` (r301), `cSkillList` (r000; the same file is in main at 0x2c8e60, there with removed functions). Files are linked in the order of their names; `cSkillList` does not include the C++ library.
- `Event` (19 files) and `McPort` (6) are split, one file per class, in the order of their names; each class `cEventXxx` has one global object `EventXxx`, and the objects stand in the same order. Proven by a path or a type name: `cEventAdditionalLight`,
  `cMcBoot`, `cMcLoad`, `cMcPort`, `cMcSave`; the others by their class. Not proven: `cEventActorWork` is in the file `cEventActor`, `EventInterpolateFloat` at the end of `cEventEnv`; `cEventDebug` has only its object, no code;
  `McPortLast` (after `cMcSys`) has only "bad_alloc", name unknown. In `Event` two blocks "bad_alloc" have several candidates: 0xcdd8 is given to `cEventEffect` (or `cEventCamera`, `cEventDebug`), 0xcdf0 to `cEventEnv` (or `cEventFade`).
  0xce10 is `cEventObjLight` very likely: all three files that use `World_light_work` begin with a block. Their `.bss` begins at 0xcf00 and 0x11480: there is no `.sbss`.
- The four operators stand in main too (0x30f550 to 0x30f5f0, now inside the unit `dbObj`): the same source, so a file border is there (not tested).
- `include/new` and `include/exception` give the text "bad_alloc"; a room's file includes `<new>`, directly or through a header. The inline functions of `<string>`
  (`lexicographical_compare...`) are in 41 rooms, those of `cEvent` (`getReserve...`, `isSetReserve...`) in others: they tell which headers a room includes. Which one brings which: open.
- `_Alloc_traits<cObj *, ...>::_S_instanceless` (45 modules) is a static member of a template and stands behind all `.rodata`: row `inline`, column `.rodata`. In r501 jump tables of inline functions stand behind it
  too; there the column is empty, and the last file keeps them. Settle this before r501 is complete.

## The skeleton (model: `src/modules/r703.cpp`; r207 and r502 are the smallest rooms, all three complete)

- `RxxxInit()` makes the room's object with `new` (1 byte in the small rooms, so a class without members; other rooms name it `cRxxx`) and keeps it in a static pointer, the first word of the room's `.bss`; `RxxxMove()` is often empty. r207 and r502 are only that.
- Then the room's tasks, static functions without a name: `g_Sce->taskExec(func, -1)` starts one, `g_Sce` + 0x20 is the running `cTaskWork` (`cTaskManager` at 0x1c, its member 4): `sleep(n)` and `exit()` are called on it, surely
  through small inline functions of `cScenario`. Waiting: `while (!g_Sce->isEventStartOk()) sleep(1)`.
- `g_RoomSave` holds a pointer; the word at 4 of what it points to are the room's flags (0x80000000 the opening scene was shown, 0x40000000 the room is done, in r703). `getFree(n)` gives the address of one of 16 free words.
- r703: `func_00000210` = opening scene (event 0x7a), check point, then `func_000003C8`; that one waits until the enemy 0 (`cEmWrap`, first byte = number) is dead, then `func_00000300` = jump to room 0x701.
- **Global pointers, the pattern for all rooms**: `Sce()->taskExec(...)`, `SaveManager()->setCheckPoint(...)`: inline functions in `cScenario.h` and `cSaveManager.h` that return a reference to the pointer
  (`docs/compiler.md`). A room's own pointer in the same way: `static cR100 *pRoom; inline cR100 *&Room() { return pRoom; }`. All 5 functions of r703 match with it; with a plain pointer `taskClear` is 95.9%.
  `g_RoomSave` is an object whose first member is a pointer: `g_RoomSave.m_pSave->m_Flag`. `Cockpit` is a plain pointer so far: no function of r703 needs a second load.
- `Cockpit`, `g_Sce` and `g_SaveManager` have their value in `.data`: they point to static objects (0x464080, 0x5feb00, 0x5f3970).
- `getFree` as `u32 &getFree(u32)` matches, a pointer as return value was not tried. The object made in `R703Init` is a class without members, `new cR703`.

## r6xx (`src/modules/r6xx.cpp`, `include/r6xx.h`: complete, with r043 and r04f)

- The rooms r600 to r608 include `r6xx.h` (levers `cOm4f`, waiting for enemies, a message at an enemy). `cOm4f::isOpen`, `isActive` return `bool`. `cEmBase` + 0x614 is 1 for a devil that lives (`checkDevil`); its name is open.

## The headers of the rooms: what is proven, what is open

- `cRoomSave.h`: layout read from 0x2bebc8 to 0x2bf108; seven saves of 0x1650 bytes at 0x5e9cb8. `cScenario`: `taskExec` returns the number of the task; in 251 of 253 calls its last argument is -1.
- `cCockMiddleBoss` has no base class yet and `roomInit` is not `virtual` there: change both as soon as `cCockBase.h` is there (0x84 bytes). It is 0x390 bytes: the constructor puts `cCockLastBossBar` there. Then the 17 parts of `cCockpit` with their classes (places: `cCockpit.h`, from the constructor 0x141678).
- The way to a scene in another room (r021, r022, r100, r105, r205): `Event.setReserveEvent(no, room, pos, angY); Event.setReserveEventSaveEnable();` (r205: `...Enable2()`), `Event.beginReserveEventJump(room, a); Sce()->exit();`.
  0xa38 of r100 and 0x440 of r205 match with it as whole functions. `-fno-default-inline` is not needed for the getters that are called: the order in the class explains them.
- `cSnd.h` has all methods; the values of `eBgmReqNo` have no names: `BgmEventStart` gets 0, 0x23 to 0x25, 0x28, 0x29, 0x31 to 0x33 (scenes), `BgmFadeOutAll` -1. The inline bodies `GetSeData` (`m_0x3C + no`, 0x40 bytes each) and `GetBgmData` (`m_0x40 + no`, 0x44 bytes each) wait for the
  classes `cSeData` and `cBgmData`. `SeCall`: `SE_BLK_EM` looks for the block of the enemy (0x2cba48). `cEm00.h` holds only `EM00_GOTO_TYPE`; its values have no meaning yet.
- `cEmManage.h`, `cEmSetParam.h`, `cSceAtManager.h` (with `cSceAtUnit`), `cOmItem.h`, `dbObj.h` (`CreateObj`), `setScrollFlagScrollLayer.h` (scroll layers) are there; `setPosAng` is in `cGameObj.h`. `cSce` is in no name of the game: no such class. r104 and r806 are done with them. `cEm00` (`cEm00.h`) has only the methods that rooms use. Open: `KeyStop()` (file `classPAD_WORK`), `cCollisionScroll::SetLayerCollEnable(u8, bool)`.
- Not begun of the headers of the rooms: the 17 parts of `cCockpit`, the border of the four operators in main.
- `eObjId`, `ZeroVec`, `ZeroMat`: `objId.h`. The numbers come from the `switch` 0x30fe68 that makes an object (number = the two digits in the name of the class); the items from the `switch` in 0x1c0678 (`cOmItem`): 0x3d1 to 0x3d8 are gold too (3000 to 200), 0x3de to 0x3e1 god items.
- The four operators at 0x30f550 in main: border not tested.
- **A small inline function that is called in the game though it stands in a class** (`getReserve...`, `isSetReserve...` in r002, r004, r008, r110, r021): the call stands in another inline function of the same class that is defined
  before it (`cEvent::beginReserveJump` in front of `getReserveJumpAngY`); at that time the compiler has no code for the later one. Called directly from the room's file the same function is inlined (`R002Init`). The order in the class counts.
  r021 0x1d10 will need another such function in front of `clearReserveEventWork`, `isSetReserveEventSaveEnable`; these two stand before `isSetReserveEventPosition`.
- Flags of `Sys` are set and cleared through `bitOn(Sys.m_Flag584, 17)` (a reference); written directly the address is loaded otherwise.

## State of the headers (the parked rooms include them already; what is left between their marks is what is really missing)

- There: `bit.h` (`bitCk`), `cCockpit.h` with `cCockScroll`, `cCockBossBar`, `cCockMiddleBoss`, `cCockLastBossBar` and `getCockpit()` (the form with a reference, used in all rooms), `cCoreSave.h` (`CORE_SAVE`, 0x14A0 bytes, layout read from
  all small functions of the class), `ColiseumBattle.h`, `CasinoWork.h`, `cObjBaseArray.h` (`SearchOM`), `cMovie.h`, `cHeatSys.h`, `cPlBase.h` (`Getplayer`, `setHp`), `cGameObj::setPosAng`.
- Done in `src/modules`: r023, r04e, r202, r400, r401, r403, r704, r801 complete. `ZeroVec` comes from `objId.h`, not from `cCollisionUnit.h`.
- `include/stl_algobase.h` gives the two functions `lexicographical_compare...` with the game's names (45 modules): `#include <stl_algobase.h>` behind `<new>` in every room whose symbols have them; r400 is complete with it. They are library code (`lib`),
  not counted, but compared like all others. In r001, r400, r406, r507 the tools had taken them for data: corrected.
- `KeyStop` is in `pad.h`.
- `cOmBase::m_OmFlag` bit 6: r400 clears it on the two drums for a scene and sets it again; with `bitOn`, `bitOff` it matches, meaning open (`eOmFlag`).

## Headers that r104, r110, r403, r806 wait for (each matches complete with stand-ins: `process/parked/r104/` and so on)

- `bit.h` still needs for several words `bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }`: `bitCk(Sys.m_Flag58c, 0x35)` gives
  the base 0x58C with offset 4 in r806 0x718 and the plain address 0x590 in r104 0x1a0.
- Place of an object: `setPosAng(cGameObj *obj, const cVec &pos, f32 angY) { obj->setPos(pos); obj->setRot(cVec(0.0f, angY, 0.0f)); }`, an inline function (the angle is loaded before the first call, two places on the stack);
  very likely a method `setPos(const cVec &, f32)` as in `cEmWrap`. `Getplayer()` gives an object with the virtual functions of `cGameObj`; the word at `Sys` + 0x5f4.
- `cSceAtManager`: `SetEnable`, `SetDisable(cSceAtUnit *)`, `isHit(u32, eScehitType)` (compared with 1), `getJumpPointAt(u32)`; the object `g_SceAt`. `cEmSetParam`: `setEm(u8)`, `stopEmSet1Time()`; `g_EmSet`.
- Scroll layers, free functions: `displayScrollLayer(u32, bool)`, `setAlphaScrollLayer(u32, f32)`. Fading a layer: `do { alpha += 0.04f; ...; sleep(1); } while (alpha < 1.0f)`, a new variable for each loop.
- `cCoreSave`: its first member points to the save, with a `u32` of flags at 0x14 (0x10000: the first scene of r806 was shown); `getCostumeNo`, `setCostumeNo(u8)`, `GetOliviaCostumeNo`. `cEmManage::GetEm(u8)` returns `cEm00 *`; `cEm00::offSunglass(bool)`.
- `cCockpit`: `cCockBossBar` at 0x1DC0 with `roomInit()` and an `int` at 0xB8 (r806 sets 8); `cCockMiddleBoss`: `u32` of flags at 0x90, 0x80000000 is set when the battle begins (r403).
- `classFADE::start` with six `u32`, the object `Fade`; `cE3::setEnding(bool)`, `g_E3`; `ZeroVec`; `CreateObj(eObjId, eObjId)` returns the object, 0xffff as second = none. `eObjId`: 0x3da, 0x3c2, 0x3c3, 0x3c4. `EM00_GOTO_TYPE`: 3. `eEspEraseMode`: 2.

## Headers that r04e, r043, r400, r023, r04f, r202, r401, r801, r704 wait for (drafts in `process/parked/<room>/`)

r04e, r400, r023, r202, r401, r704 match complete with stand-ins; r801 lacks one register, r043 and r04f only the count of the living enemies (`getEmNum`, same cause as in r6xx).

- The rooms of the arena: the room's class is derived from `ColiseumBattle` (0xCE0 bytes) and has no constructor of its own (`class cR04e : public ColiseumBattle {}`): `R04eInit` stores the pointer of `new`, not what the constructor returns.
  `ColiseumBattle`: `Initialize()`, `Main()`, `PlCtrlOff(bool)`. `cCoreSave::m_pSave` + 0x14, 0x4000000: the battle of the arena is on.
- `Sys`: a flag is set by an inline function that takes the word by reference: `bitOn(Sys.m_StopFlag, 31)` of `bit.h`, one call for each bit (r023 sets 18). With a plain `|=` the base is `Sys`, the game has `Sys + 0x5d8`.
  `bitCk(Sys.m_Flag58c, 0x35)` is in r202, r400, r023, r801 too, always around the way to the next room or `stopEmSet1Time()`. Free functions: `KeyStop()`, `Set_bg_mode(u32, u8, u8, u8)`, `displayScrollLayer(u32, bool)`.
- `Cockpit`: r801 loads it only after the store to the room's flags, so it needs the form with a reference, like `Sce()`; the other rooms match with both. Parts: `cCockScroll` 0x1CB0 `OnScroll(u16, u16)`, `cCockBossBar` 0x1DC0 and
  `cCockLastBossBar` 0x2220 `roomInit()`, `cCockMiddleBoss` + 0x90 flags.
- `cEmBase::checkDeadFlag()` returns `bool` (`xori`, not `sltiu`); the test stands in an inline function of its own. `cEmManage`: list at 0x500, `u8` at 0x5b5 (r04f sets 1), `GetEm(u8)`; `cEm00::setEm65Separate()`.
- `cPlBase`: an inline function that sets the vitality (`s16` 0x54a) and keeps it at the maximum (0x548) at most: `if (hp >= max) { hp = max } else { ... }` with a store in both arms.
- `cOmBase` + 0x5b8 is an `int` with flags (0x40 is cleared for a scene in r400); `objbaseArray.SearchOM("FxDrm0")` with the inline loop of r6xx.
- `cMovie`: `int Start(int, bool)`, `GetStatus(u32)`, `Stop(u32)`, object `Movie`. `g_HeatSys`: first member `f32`, `SetHeatGage(f32)`. `g_DataManager.loadWait(eObjId, cHeap &, bool)` with `RoomHeap`; `g_CollScr.SetLayerCollEnable(u8, bool)`;
  `g_CasinoWork`: flags at 0; `CoreSave.addGodItem(u8)`, `addKillEmNum()`, `translateSaveItem(u16, u16, const cMatrix &)`; `ZeroMat`.
- `R043Init` is one function to 0x1e4 in `config/functions.csv` now (also the `Init` of r402, r405, r407, r409, r503): the draft of it can be compared.

## The small rooms (r402, r406, r407, r803, r804, r805)

- r803 to r805 and r402: all functions but the count of the living enemies (`getEmNum`, `chekcEmNum`). r406 and r407: all functions, `INCLUDE_DATA` because of `lexicographical_compare`.
- r803, r804, r805 have the same battle: the class holds one `cSceAtUnit` (0x9C), a message (0x1000) put where the leader died; the layer 3 fades out; the door `getJumpPointAt(1)` opens.
- `cOmSub.h` (doors, shutters, sinking floors; 0x160 bytes, inline constructor), `cScrArray.h` (`scrArray.SearchScroll("name")`), `cGame.h` (`Game`) are there. `classflow.py` gives `cOmSub` 0x170: r105 has a member behind it.
- `cScenario::setCam` returns `int`: the register of the next `sleep` shows it (r805). `cRoomSave::getFree` returns `int &` (r402 compares with a sign).
- A block of flags of `Sys` in one place (r406): the base register is the word that the source touches first, here `m_Flag5e4` before `m_StopFlag`.
- r303, r203, r800, r406, r407 are whole; r500 lacks `QuoitsEventHuman`, `QuoitsEventEnemy` (`process/parked/r500/`). r506, r302, r503, r408, r007 are whole too.
- `cOmSub` is 0x160 bytes: in r800 it is the last local, the saved registers follow at once. `cOmSub::addChild` (inline, our name): the loop over `m_pChild`. No room so far says more about the size of `cScrArray`.
- New, only with what the rooms use: `pl00.h` (`(pl00 *)Getplayer()`; whether `Getplayer` itself returns `pl00 *` is open), `cOl0c.h`, `Cloth.h` (0x1030 bytes, at 0x1AE0 of `cOl0c`). Their files own them: replace them there.
- r203: the task that waits is in no class; `MoveFlag` stands in a namespace without a name. A lower limit of a float that goes on as an argument: `f32 power = wind < 0.0f ? 0.0f : wind;`, not an `if` (a `mov.s` is missing with it).
- A room's pointer that gets the result of a call: `cOmDoor2 *door = ...SearchOM(...); Room()->m_pDoor0 = door;`; without the local the address of the pointer is loaded before the call (r302).
- A wait whose test is not copied in front of the loop: `do { if (done) break; Sce()->sleep(1); } while (1);` (r302). Two `cEmWrap` that share a place on the stack stand in blocks of their own.
- r007 is whole: a task sets its bits of `m_StopFlag2` first, `m_StopFlag[0]` last, and takes the pointer to its game after that; at the end `m_FrameRate` comes before the bits. `Poker.h` and `BlackJack.h` hold only what the room uses; their files own them.
- r408 is whole: a block-local `cEmWrap` for each enemy; `cEma2.h` and `cCockGetPoint.h` hold only what is known.
- r005, r504, r509, r602, r603, r605 are whole; r508 lacks `checkBridge` (`process/parked/r508/`). r005: the room's class is derived from `Slot2` without a constructor of its own, its pointer is `Slot2 *`; the rows of the reels are locals with initial values.
  New, only with what the rooms use: `cOl1b.h`, `cOm5a.h`, `Slot2.h`, `cCockItem.h` (`cCockpit` + 0x1910).
- Sizes of the rooms that are left (bytes of code): r003 1020, r205 4148, r405 4260, r006 4416, r305 4620, r505 4664, r206 4700, r105 4764, r200 5500, r701 5524, r604 5552, r304 5628, r404 5764, r101 5884,
  r802 6252, r300 6264, r607 6432, r001 6452, r204 6668, r022 7052, r601 7284, r600 8748, r000 9760, r021 10004, r201 10192, r102 10536, r409 10640, r700 11404, r100 11876, r040 12292, r020 14020, r301 17040, r501 22068. r604 and r607 are left of stage 6; like r606 and r608 (whole) they are rooms of their own, no near-copies of r603.
- r003 (lacks `MoveFlag`, `process/parked/r003/`): `taskEvent` is that of r002 and matches. `MoveFlag` is like r203: six flags `om030` to `om035` (`cOl1c`, its `Cloth` at 0xD80), the names in a `.data` table; their number is a constant that stands in `.rodata`.
  The object holds time, width (0.5) and speed (0.01) of the gust.
- r606 and r608 are whole. A room's enemy that is used for several numbers: `cEmWrap em(0); for (...) { em.m_No = i; ... }` (a store of 0 in front of the loop); a new `cEmWrap em(i + 16)` in the loop has no such store.
  r608: a table of a task is a `static` array of a local `struct` with a `cVec`: its copy function stands in front of the task. `(eObjId)0xA52` (r606, dropped by the enemy 13) and `(eObjId)0x3AF` (r608, loaded for the room) have no name yet.
  New, only with what the rooms use: `cOl21.h`, `cEm30.h`; `cSceAtUnit::m_Area` is a `cArea` now. r604 calls `cEm00::setNoLost` too.
- r702 and r507 are whole. r702: `u32 i` once at the top of the function when the counters of several `case`s share a register; the wait is `while (!(x >= 85.0f))` (`c.le.s`), not `x < 85.0f`.
  r507: `room->m_A || room->m_B || room->m_C` written out in the loop, an inline test of the three gives other branches; the place for `AddWind` is a local. Two static objects of one file: the last one declared is constructed first.
- r103 lacks 0x258 (`taskGuard`, `process/parked/r103/`) and 0x670 (2,908 bytes, the battle; not drafted). 0x670: enemies 2 and 3, then 6 and 7, 4 and 5, at last 0 and 1, by the bits 31, 30, 29, 28 of `Sys.m_Flag5ec`;
  bit 26: `taskVoice` was started (two are dead). It counts the frames of the battle; under 0xB23 with `getGameLevel()` 3 or more it does something else (not read). Its end is that of r803 `checkBattle` with two messages (0x1000, 0x1001) and the layer 1.
- r405 is whole. r205 lacks 0xea8 (`taskOpenDoor`, the loop that moves the door; `process/parked/r205/`). A loop over `cEmWrap *ems[]` whose array address is set before the
  global's: `cEmWrap *em = ems[i];` as a local; one `u32 i` at the top when the counters share a register (r205 `taskLever`). A `cVec` whose place on the stack is not used again by later
  blocks is a named local, not an argument written in the call (r405 `moveGondola`). `cOmSub::removeChild` is new; `cOmb5.h` holds only what r205 uses.
  `Sys` + 0x550 (`m_pRoomHead`, GUESS): the data of the room; word 8 = where the enemies stand. `(eObjId)0x919` (r205) has no name yet.
- r006, r802 and r205 are whole. `Slot1.h` is new, only with what r006 uses (its file owns it); r006 has a `Slot1` and a `Slot2`, `Sys.m_Language` decides which one is played.
  r802: the place of the player is `*Getplayer()->m_pPos` there, not `getPos()` (no virtual call). Doors with two wings: two `cVec` angles as named locals, then the `cOmSub`s; `scrArray.SearchScroll` finds the wings.
  r802 0xcc8: the table of enemy numbers is a local of the function, in a block of its own the frame is 0x20 smaller.
- A class of a room can have a constructor of its own (not r003: its three values are set in `R003Init`, after the pointer).
- A float loop whose start is copied to its end (r205 `taskOpenDoor`): the step is one local (`f32 speed = 0.1f; f32 way = speed;`), and the wait stands in a `do { } while (0)`, which stops the compiler from turning the loop round.
- Address of a local that the game makes anew at every call instead of keeping it in a register: the call goes through a small inline function with a `const cVec &` (r003 `addWind`).
- Next: r001, r604, then the battle of r103 (0x670): not begun (files with `INCLUDE_ASM` lines are there).

## Near-copies among the rooms that are left (26 December 2026)

Function (bytes) = likeness and the other function; `*`: that one is finished, begin with `tools/sisters.py` on it. Below 0.84 nothing is listed.

- **r000**: 0xc28 (284) = 1.00 r000 0xe68, .92 r000 0x14b8; 0xe68 (284) = 1.00 r000 0xc28, .92 r000 0x14b8; 0xf88 (328) = 1.00 r000 0x1220, .93 r000 0x10d0, .93 r000 0x1368; 0x10d0 (332) = 1.00 r000 0x1368, .93 r000 0xf88, .93 r000 0x1220; 0x1220 (328) = 1.00 r000 0xf88, .93 r000 0x10d0, .93 r000 0x1368; 0x1368 (332) = 1.00 r000 0x10d0, .93 r000 0xf88, .93 r000 0x1220; 0x14b8 (284) = .92 r000 0xc28, .92 r000 0xe68; 0x2468 (72) = 1.00 r301 0x1fa8, 1.00 r402 0x2a0*, 1.00 r608 0x1408*; 0x3548 (204) = 1.00 r105 0x3b8.
- **r003**: 0x1a0 (132) = .86 r002 0x1a0*; 0x3d8 (888) = 1.00 r105 0x10f8.
- **r020**: 0x220 (36) = .95 r500 0x1d8*; 0x3540 (412) = .85 r020 0x36e0; 0x36e0 (440) = .85 r020 0x3540.
- **r021**: 0x3e8 (472) = .89 r022 0x3c0; 0x1c40 (208) = .98 r022 0x1668; 0x1d10 (672) = 1.00 r022 0x1730; 0x1fb0 (628) = .94 r022 0x19d0; 0x2300 (204) = .97 r022 0x1cd8; 0x2a68 (20) = 1.00 r002 0x518*, 1.00 r002 0x530*.
- **r022**: 0x3c0 (536) = .89 r021 0x3e8; 0x900 (48) = 1.00 r301 0x4378; 0x12f8 (436) = 1.00 r022 0x14b0; 0x14b0 (436) = 1.00 r022 0x12f8; 0x1668 (200) = .98 r021 0x1c40; 0x1730 (668) = 1.00 r021 0x1d10; 0x19d0 (560) = .94 r021 0x1fb0; 0x1cd8 (208) = .97 r021 0x2300.
- **r040**: 0x2f0 (408) = .87 r301 0x4238; 0x568 (200) = 1.00 r040 0x630; 0x630 (200) = 1.00 r040 0x568; 0xea8 (324) = .87 r040 0x1030; 0x1030 (344) = .87 r040 0xea8; 0x1df8 (416) = 1.00 r040 0x2168, .84 r040 0x1fc8; 0x1fc8 (416) = .84 r040 0x1df8, .84 r040 0x2168; 0x2168 (416) = 1.00 r040 0x1df8, .84 r040 0x1fc8; 0x2b28 (180) = .97 r043 0x288*, .94 r501 0x2750, .93 r102 0x2a50.
- **r100**: 0x9b0 (136) = .87 r200 0xc90; 0xa38 (392) = .90 r205 0x440*; 0x1028 (204) = .89 r300 0x18c8, .88 r100 0x2cb0, .87 r600 0x1ff0*; 0x10f8 (184) = .91 r101 0x18b0, .91 r300 0x1988, .91 r301 0x720; 0x2cb0 (180) = .97 r409 0x3c8, .88 r100 0x1028, .84 r600 0x1ff0*.
- **r101**: 0x6e8 (1664) = .89 r701 0xe28; 0x18b0 (176) = 1.00 r300 0x1988, 1.00 r301 0x720, 1.00 r304 0x430.
- **r102**: 0x2a50 (172) = .96 r043 0x288*, .94 r501 0x2750, .93 r040 0x2b28.
- **r105**: 0x3b8 (204) = 1.00 r000 0x3548; 0x488 (128) = .86 r104 0x4b8*; 0x1010 (232) = .85 r507 0xc20*; 0x10f8 (888) = 1.00 r003 0x3d8.
- **r200**: 0xc90 (104) = .87 r100 0x9b0; 0x1208 (312) = 1.00 r200 0x1340, .89 r205 0x300*; 0x1340 (312) = 1.00 r200 0x1208, .89 r205 0x300*; 0x1478 (124) = 1.00 r200 0x14f8; 0x14f8 (124) = 1.00 r200 0x1478.
- **r201**: 0x2430 (248) = 1.00 r201 0x2528, .86 r303 0x2a8*, .86 r204 0x17a8; 0x2528 (248) = 1.00 r201 0x2430, .86 r303 0x2a8*, .86 r204 0x17a8.
- **r204**: 0x17a8 (304) = .93 r606 0xbd8*, .86 r201 0x2430, .86 r201 0x2528.
- **r300**: 0xc90 (248) = .95 r303 0x2a8*, .93 r304 0x1788, .85 r201 0x2430; 0x1558 (136) = 1.00 r300 0x15e0; 0x15e0 (136) = 1.00 r300 0x1558; 0x18c8 (192) = .94 r600 0x1ff0*, .89 r100 0x1028, .87 r043 0x288*; 0x1988 (176) = 1.00 r101 0x18b0, 1.00 r301 0x720, 1.00 r304 0x430.
- **r301**: 0x720 (176) = 1.00 r101 0x18b0, 1.00 r300 0x1988, 1.00 r304 0x430; 0x1fa8 (72) = 1.00 r000 0x2468, 1.00 r402 0x2a0*, 1.00 r608 0x1408*; 0x2618 (144) = .88 r301 0x41b8; 0x41b8 (128) = .88 r301 0x2618; 0x4238 (320) = .87 r040 0x2f0; 0x4378 (48) = 1.00 r022 0x900.
- **r304**: 0x430 (176) = 1.00 r101 0x18b0, 1.00 r300 0x1988, 1.00 r301 0x720; 0x698 (272) = .85 r304 0x7a8; 0x7a8 (252) = .85 r304 0x698; 0x11a0 (480) = 1.00 r304 0x1380, .86 r404 0xe08; 0x1380 (480) = 1.00 r304 0x11a0, .86 r404 0xe08; 0x1788 (232) = .98 r303 0x2a8*, .93 r300 0xc90, .85 r201 0x2430.
- **r305**: 0x7d8 (172) = .85 r305 0xf28; 0xf28 (156) = .85 r305 0x7d8.
- **r404**: 0xe08 (408) = .86 r600 0x1888, .86 r304 0x11a0, .86 r304 0x1380; 0x11e0 (372) = 1.00 r404 0x1358, 1.00 r404 0x14d0; 0x1358 (372) = 1.00 r404 0x11e0, 1.00 r404 0x14d0; 0x14d0 (372) = 1.00 r404 0x11e0, 1.00 r404 0x1358.
- **r409**: 0x3c8 (184) = .97 r100 0x2cb0, .85 r100 0x1028.
- **r501**: 0x1a0 (68) = 1.00 r504 0x1a0*, 1.00 r506 0x1a0*; 0x2750 (168) = .98 r043 0x288*, .94 r040 0x2b28, .94 r102 0x2a50.
- **r505**: 0x1a0 (52) = 1.00 r500 0x1a0*, 1.00 r507 0x1a0*, .93 r508 0x1a0*.
- **r600**: 0x1a0 (72) = .86 r043 0x1a0*; 0xc40 (212) = .93 r600 0x1310; 0x1310 (184) = .93 r600 0xc40; 0x1888 (456) = .86 r404 0xe08, .84 r607 0x1040; 0x1a50 (132) = .97 r604 0x1668, .88 r600 0x2240*.
- **r604**: 0x1668 (132) = .97 r600 0x1a50, .91 r600 0x2240*.
- **r607**: 0x1040 (608) = .84 r600 0x1888.
- **r700**: 0xa10 (600) = .96 r701 0x540; 0x1b50 (448) = .90 r700 0x1d10; 0x1d10 (456) = .90 r700 0x1b50; 0x23e0 (144) = .85 r701 0xad8; 0x2470 (80) = .84 r000 0x2468, .84 r301 0x1fa8, .84 r402 0x2a0*.
- **r701**: 0x540 (636) = .96 r700 0xa10; 0xad8 (168) = .85 r701 0xb80, .85 r700 0x23e0; 0xb80 (172) = .85 r701 0xad8; 0xe28 (1512) = .89 r101 0x6e8.

## r206 (whole) and r305 (lacks `R305Init`, `process/parked/r305/`)

- **`process/tools/draft.py --unit modules/r206` works for rooms** (after `tools/newunit.py modules/r206`): 5 seconds, few drafts compile, but `scratch/draft/r206.cpp` is a readable text of the whole room with the right calls and constants. Write the file from it in one go: 9 of 19 functions of r206 and 5 of 17 of r305 matched at the first compile, the rest within 5 rounds.
  It shows a wrong member of `Sys`: `m_StopFlag[1] & 0x80000000` is `bitCk(&Sys.m_Flag5ec, 31)` with `bitOn`, `bitOff`.
- A flag of the room that ends a loop (`if (...) break;` at the top or the end of the body): `bitCk(&g_RoomSave.m_pSave->m_Flag, 31)`; with a plain `&` the test goes to the end of the loop or has other registers (r206 `taskAddEm`, `taskGate`).
- A result of `SearchOM` that goes into a member of the room: always a local first (r206 `R206Init`, four times). One pointer for the same object in both arms of an `if` (`gate`).
- `x <= radius + 1.0f` with the sum in front of the differences: a local `limit` (r206 `isStatueAt`). Two constants in saved registers in front of a loop: `speed` and `limit` as locals (r206 `taskOpenGate`).
- A gate or door made of parts: `getParts(0)`, `getParts(1)` with `PARTS_NO_CALC_WORLD`, each part is moved by `m_pPos->x` (r206 `taskOpenGate`).
- A timer that is tested before it counts: `if (timer-- < 0)` (r206). An even number of a free word: `(u32)getFree(n) % 2 == 0`.
- r305: `cVec`s in blocks of their own give the places on the stack (`SetParam`); the speed of a turn is a local in front of `SetTgtTurn`; `a = b = pos` for `m_PosOld` and `*m_pPos`; a `switch` with an empty last case. `(int)(Rnd() % 20) * 0.01f`: without the cast the compiler converts from `u32`.
- New: `cOm5e.h` (a statue that slides, only what r206 uses), `cOm71::isMotionEnd`. r105, r505, r200, r101 and r001 have their source files with `INCLUDE_ASM` lines; not begun. r505: declare the class first (`this`), then the drafts compile; there is the one place for the question of `fpuFraction` (`ElectricTask` or `Move`), not looked at yet.

## r505, r105, r200 (each lacks one function)

- Parked: r505 `ElectricTask` (90%), r105 `MoveFlag` (the same as in r003: solve both at once), r200 `R200Move` (two registers).
- In the drafts of the rooms the members of `Sys` between 0x55C and 0x600 are named 0x10 too early: `m_SpeedRate` is `m_Flag584`, `m_NextPos.z` is `m_StopFlag[0]`, `m_StopFlag[1]` is `m_Flag5ec`, `m_Unknown564` is `m_SpeedRate`. The address in `card.py` is right.
- A loop over `scrArray.m_pList`, or a wait with several tests, whose first test the compiler doubles in front: `if (...) continue;` in the body (r505 constructor), or `while (1) { ...; if (a && b && c) break; sleep(1); }` with the count written in the body (r105 `taskGate`).
  With `while (a || b || c)` and an inline function for the count the addresses of the `cEmWrap`s get other registers.
- The class of a room that has a `cOmSub` as a member needs a constructor of its own (`cR105() {}`): without it the compiler writes a function and calls it.
- `flag` words of a room counted from the top: `bitOnTop(&Sys.m_Flag5ec, no)` (r200); the numbers stand in the units of `cSceAtManager` (`FLAG_KIND_ROOM`) too.
- A step function that is a task (r200 `taskOutRow`): `Sce()->sleep(5); step++;`, not the other way round.
- New: `cOmb0.h` (the ball of r505, only what the room uses). `(eObjId)0xA2E` (r200, dropped by the enemy 12) has no name yet.

## r701 (whole), r101, r304 (each lacks one function)

- Parked: r101 `taskEmAdd` (0x1698, registers), r304 `taskDoors` (0xC20, one load; needs the form in which a check point gets position and angle). `bitCk(&flag, no)` for single bits:
  `a && b && c` of plain `&` on one word becomes one test, of `bitCk` it stays three (r101 `taskCardDoor`).
- A wait whose test is not doubled in front of the loop: `bitCk` in the test (r304 `taskLift`), or `continue` for each failed test. A row of `if (isHit(..)) { ...; break; }` with `bitOn(&Sys.m_Flag5ec, no)`, not the form with a reference (r304 `taskCheckStart`).
- `em0.m_No = 24;`: a `cEmWrap` that is used again keeps its place on the stack, a new one gets another (r101 `taskBattle`). `switch ((u32)getFree(n))` gives `beqz` for the case 0 in place of `slti`.
- Next: r404, r300, r604: files with `INCLUDE_ASM` lines are there (r404, r300 new), nothing written. r404: 0xE08 is `setDoorB` of r304 with `kind`, 0x11E0, 0x1358, 0x14D0 are one text (lamps 0 to 2), 0xAF8 is a check point at another place (r206 `setCheckPointAt`);
  its class: a counter, then five `cOm1f *`. r300 0x1988 = `taskCountDead` of r101, 0x18C8 = the count of the living enemies, 0xC90 = `taskLockedDoor` of r304.

## r404, r300, r001, r607

- r404 and r001 are whole; r300 lacks `taskMachines` (0xB68), r607 `taskFire` (0x610) and `getEmNum` (0x19A8): `process/parked/`.
- `process/tools/draft_tidy.py scratch/draft/r601.cpp` prints a draft at half its length: read that, write the room in one go. 40 of 57 functions matched at the first compile.
  Next: r204, r022, r601 (`tools/newunit.py modules/r601`, `draft.py`, then tidy), not begun; r604 is untouched.
- Members of `Sys` in the drafts stand 0x10 too early (`m_Unknown578` & 0x04000000 is `bitCk(&Sys.m_Flag584, 0x3A)`).
- A chain of `||` whose arms do the same: when the game keeps the stored constant in a register and stores it by itself, they are separate `else if` with the same body (r001 `taskHelp`).
- `switch` over three values, the last one empty, on a `u32`: `beq 1; bnez` (r404 `setNextEm`). `return num > 1` with `slt` and a register for 1: `if (num > 1) return 1; return 0;` (r607).
- A fade whose loop has a copy of the layer's address: `while (alpha < 1.0f) { alpha += ...; }`, not `do` (r607 `setFlame`). A `bool isFix` parameter that goes on to `setOpen` has no `sltu`, an `int` has.
- Room 7: the place of the player tells `R007Init` the game and the table (x 5 to 35: poker, x -10 and z 5 to 35: black jack); r001 sends him there.
- The same fires as in r607 may stand in other rooms of stage 6: flags of the room counted from the top with a test `no < 32` (`ckRoomFlag`, inline in `r607.cpp`).

## r604, r204 (written in one go, one round of repairs each)

- r604 lacks `taskLever`; r204 lacks `taskPartBox`, `taskBattle`, `taskWonEvent`, `taskLostEvent` (`process/parked/r604/`, `r204/`): 26 functions matched, the
  parked ones had one or two tries only and say what comes next. Begin with them.
- Not begun: r022, r601, r600, r000. `tools/newunit.py modules/r601`, `draft.py --unit modules/r601`, then `draft_tidy.py`. In r601 7 of 13 drafts match untouched.
  For r022, r600 and r000 the draft stops with a syntax error in the line `extern "C" cR022 *D_00003D0C;` (`_R600_MESS_HIT`, `DogRace`): the class is not declared there; write it (or its include) at the top of the source file first.
- A task that gets `(void *)0` or `(void *)1` takes `void *arg` and copies it to an `int` first (r204 `taskPartBomb`).

## r102 (whole), r201 (lacks `taskMachine`, `process/parked/r201/`)
## r601 (complete), r600 (read, not written)

- **`cEmWrap::getNo()`** (new, inline): `g_EmSet.setEm(ems[i].getNo())` in a loop over an array decides two functions of r601. The sign: the loop has a second pointer to the array of its own (`addiu s1,sp,0x10` beside
  `daddu s0,s5`), or the array's address is not taken out in front of an earlier loop. With it r607 `taskFire` went from 64 to 90% (saved, nearly done); no change for r604 `taskLastEm`; not tried in r101 `taskEmAdd`, r204 `taskBattle`.
- An address that the game makes anew at the call (`addiu a1,sp,0x40`), ours keeps in a register: here the second argument went through a variable first (`angY = Adjust_theta(..); em.setPos(pos, angY);`, r601 `taskWheel`).
- `level >= 2 ? 3 : 2` gives `slti; movz` with a free register, `int n = 2; if (level >= 2) n = 3;` a saved one.
- Drafts of r600 and r022: `newunit.py`, then the class or type must come through an `#include` at the top of the source file (r600: `r6xx.h` and `typedef _R600_MESS_HIT R600_MESS_HIT;`; r022: a scratch `include/r022.h` with
  `class cR022` and its methods `Init, move, tranc, Fin, move_Gold...` and enough bytes). r600: 7 of 18 drafts match untouched, the text of the others is readable; its class: `_R600_MESS_HIT[2]`, 0x148 the gate `door01` (`cOmDoor2 *`), 0x14C the lift (`cOm53 *`).
  0x1888 is `setDoor` with a third, empty case (like r601 `setDoor`: `slti v0,mode,2` shows it). r600 0xD18: one `for` over four enemies with an inner loop that counts who fights, and a `switch` over the level 1 to 5 whose cases do nothing. r022: 3 of 20.
## r102 (whole), r201 (lacks `taskMachine`, `process/parked/r201/`), r021 (not begun)

- A loop that is not turned round though its test stands at the top or in the middle: the rest of the body in `if (...) { ...; sleep(1); } else { break; }` (r102 `taskPoison`, `moveThief`), the flag with `bitCk`.
- What follows a wait may stand inside it: `while (1) { if (ready) { ...; break; } }`; sign: a constant is copied into a second saved register in front of the loop (r201 `taskAddPair`).
- `xori v0,1; beqz` in the count of the enemies: `isDevil` with a `bool` local for the lower limit (r102 `getEmNum`). `slti v0,0; movn` or `addu` for a flag in bit 31: `if (p) { if (bitCk(&p->flag, 31)) num++; } else { num++; }` (r201 `R201Move`).
- `daddu v0,s5; addiu s5,1; slti` : `if (timer++ > N)`. Two loops over the same enemies in one function: one `u32 i` at the top (r201 `taskFirst`).
- Two members of an object set through one pointer: an inline function that takes the object (r201 `setArmEffect`). r201 has `setCheckPointAt` of r206.
- `Sys.m_Unknown610` is the number of the last item that was taken (r102 waits until it is `OBJ_ID_OMBC`): name it `m_LastItem` or the like. `(eObjId)0x905` (r102, given by the woman) has no name yet.
- r021: the draft stops at the class; write `cR021` at the top first (methods: `Init`, `move`, `tranc`, `Fin`, `move_Gold`, `CuntGold(int *, int)`...).

## r301 (the ship with the cannon game)

- `r301CannonBall` is whole. `r301CannonGame` lacks `ChkMastCannonBallHit` and `ChkPlCannonBallHit`, `r301CannonGameId` lacks `ExecCountDownAnim` (`process/parked/`).
- `r301.cpp` lacks `R301Init` (`process/parked/r301/`). A shuffle written out in the function (`items[i]`, not an inline with a pointer) decides `setDropItems`.
- A result of `a - b` whose place on the stack is used again by the next local: it is the argument, by value, of an inline function (`getLengthXZ(pos - *pl->m_pPos)` in `r301CannonGame.cpp`).
- A getter of a flag that returns `s64` (`cR301CannonBall::IsFlag`): four instructions fewer in the loop pass than `bool`, no `andi 0xff` and no `dsll32`.
- `ev_hand1` to `6`, `ev_handcart`, `ev61`, `ev_tu06` are whole: what the program does beside the player in single events. The table at 0x3c0550 (`cEventConfig`, 12 bytes per event: kind, flags, Init function) gives the
  number of the event; the functions are named after it (`event61Init`). `SetEv61HumanAlive` is a name of the game, so the file of 0x61 goes to 0x298f88.

## r409 (whole), r021 (whole), r501 (file there, not begun)

- `cEvent::setReserveEvent` takes the place by value (`cVec pos`): r021 `setEventJump`, `setInnEventJump`; r205 and r105 match with it as well. r022 `setEventJump` (0x1730) and 0x19d0 are the same text as in r021, also 0x1668, 0x1cd8: copy them.
- r021 has the result of a stage with a table of gold per stage (`StageGold`); r022 0x3c0 (`Init`) is like its `Init`.
- A room's own pointer is plain (`pRoom->`) where the game stores several members after one load (r021), with `Room()` where it loads again (r409).
- Methods of a room that are tasks are `static` (r409: `this` is never loaded).
- `if (diff.magnitudeSq() <= square(radius + 0.1f))`: the sum once, after the call, through an inline; `diff` a named local, else its test becomes a `bool` (r409 `setBomb`).
- Two members with an inline constructor (`cOmSub m_CageMove0, m_CageMove1`): written twice in the constructor; an array gives a loop.

## r020 (the logos and the title), r040: both whole

- `&member` in two registers, or made anew at the second and third call of a loop, though ours has one: an inline function with a `bool` that is turned round on its way (`setHideFamily(!isDisp)` of `cIDWork`) stood in between.
  The test of a constant that only the compiler's first pass resolves ends what it remembers. With `setDispId(no, bool)` six functions of r020 came right at once; a plain `hideFamily()` or a constant without `!` does not do it.
- A load that nothing uses at the top of a loop: both arms of an `if` do the same (r020 `titleGameSel`, `titleLevelSel`).
- Constants for a member that stand in registers in front of a loop: a setter with an `f32` parameter (`setIdScale`).
- `if (a) { if (b) {X} else {Y} } else {Y}` keeps two copies of Y where `a && b` gives one (r020 `titleLoop`).
- The draft tool finds the class of a room only through an `#include` in the source: put it into a header of your own for the draft, back into the room's file afterwards. In r040 the number of the stage is read through a reference (`Stage()`), like the room's pointer.
## r501 (begun: 5 small functions are in; the whole room as a draft in `process/parked/r501/r501.cpp`, 18 of 35 match there)

- The classes `UFO`, `EnemyShip` (with `Ship`), `Site`, `CannonGame` (with `Cannon`, a shell) are inline in the room's file; the draft has all their members and states. Continue from the draft, not from `draft.py`: next `StateWait`, `Move`, `CannonTask`, then `game`.
  `MakeBoss2` matches, but its string stands before that of `MakeBoss1` as long as the constructor is not written.
- A method that is called although it stands in the class (`WorldPosition` in `UFOTask`, `SetView`, `flagCk`): the caller is an inline function that is defined before it.
- `result` is a `switch` over 20 steps, a fade of a number with `(a * rate + b * (max - rate)) / max` (inline, `max` as a parameter: the division has its test for 0). `StateNeutral`: the stick turns the cannon, a button makes a shell (0x30 bytes).
- In since then: the constructor (it needs `getIDManager()`, the form with a reference), `MakeBoss2`, the small states of the ship; the draft has all the rest. Next: `EmControlTask` (94.6%), `CannonTask`, `StateWait`, then `result`, `game`. No function with the fraction is complete yet.
- In since 31 December 2026: `CannonTask`, `result`, `setgamecamera`, `SetView`, `UFOTask`, `UFO::move`, `WorldPosition`, `VillagerTask`, `EventTask`. `EmControlTask` matches in the draft with `-mvu0-use-vf0-vf15` and waits for the static vectors (func_00002C50). What is left and why stands at the top of the draft. Not looked at yet: whether C++ around `fpuFraction` gives `Move` and `MoveScroll` after all.
- Two addresses of the same weight in exchanged saved registers, one of them of a string (r501 `BossControlTask`): the order comes from a hash of the number of the string, so from the number of literals in front of it in the file. Put 1 to 40 more strings in front: when one number matches, the text is right and literals are missing.
- A constant 1 that ours keeps in a saved register from the constructor on, the game loads it anew (r501 `CannonTask`): the end of a loop stands between the two uses. `const f32 &` for a constant of the class keeps its load behind a store (`getScaleVector(Size)`).
- The jump table of an inline function of a module has a section of its own (`.gnu.linkonce.r.`): open files work since 31 December 2026, a complete one still needs a place for it (`tools/deadstrip.py`; r501 0x7810 and 0x7860, behind `_S_instanceless` at 0x7800).
- `min(max(0, x), 15)` of `range.h` (references) keeps the upper limit in the register of the result; `minInt`, `limitInt` or a written-out test give other code (r501 `result`).
- A loop `for (..; T[no + i] != 0xFF; ..)` whose first test is `xori; beqz` and whose last one is `bne` with a saved register: an inline comparison with the constant as `const int &` (`isNotSame(T[no + i], 0xFF)`); by value it is `xori` in both places. 1,300 other forms do not give it.
- A constant of a call that is loaded only behind the branches of the statements before it: these statements stand in another function (`setStartPos(); goToPlayer(20.0f, 0.09f, 1.0f);`), not in one with the constants as parameters.
- In since 31 December 2026, evening: func_00002C50, `StateMove`, `StateWait`, `StateNeutral`. Left: `EmControlTask` (matches in the draft, waits for the option in config/compiler.json), `BossControlTask`, `EnemyShipTask`, `game`, `Move`, `MoveScroll`; what is known stands at the top of the draft.
- `EmControlTask` is in. `game` 94.5%, `EnemyShipTask` 99.4% in the draft; what is left and what was tried stands at its top.
- `EnemyShipTask` is in. `game` has all 1181 instructions now; what is left stands at the top of the draft. The way there: `tools/loops.py`, `tools/gcse.py` and `tools/lreg.py` see functions inside of classes since 31 December 2026.
- An address of a global object that is loaded anew at each use (`lui; addiu` twice, with the offset of the member added): a reference or pointer declared at the top of the function (r501 `game`, `cCamera &cam`).
- An inline function in a class that the compiler calls although the game has it in place: it stands behind its caller in the class; put it in front (r501 `checkHit`: 36 to 71%).
- An inline function gets its stack as one block when it is put in. Slots that are used again right behind each other in a big function: the text stands in the function itself, not in helpers (r501 `game`).
- The first round of a search loop stands in front of the loop, with the store at index 0: `p[num] = x; if (++num == MAX) break;`, not `p[num++]` (r501 `EnemyShip`: 90.6 to 97.9%).
- A global number is loaded only behind a store to a member (r501 `game`, `DISPLAY_H`): the member is written through a reference.
- A member that is loaded again right behind its own store (r501 `StateNeutral`): both arms of the `if` in front of it hold all statements in full, and the compiler joined their ends. Written out there, not in an inline function with parameters (that changes the registers).
- A test in front of an inline call whose pointer the game loads before the branch (`bnez` with the load behind it, ours `bnel`): the test stands inside the inline function (r501 `UFO::start`).
- Slots of the stack: a slot that is not used again belongs to a variable that lives to the end; a temporary in the argument list frees its slot at the `;` (r501 `StateMove`).
- Not begun: r700.
## r600, r000 (each lacks one function), r100 (whole)

- Parked: r600 0x7F8 (98.5%, two places on the stack are swapped), r000 0x2358 (a copy of the address of `g_Sce`).
- What follows a wait stands inside the loop when the game jumps back from `sleep` to the test and the constants of the next piece are loaded in front of the loop:
  `while (1) { if (isHit(..)) { ...; break; } sleep(1); }` (r600 `taskStartEm`, both waits; `taskStartLeader`).
- A `switch` whose jump table leads to one place only: every `case` and the `default` have the same statement (r600 `taskBattle2`). An array of `cEmWrap` used behind a wait is declared behind it.
- `SeCall(.., *EmManage().GetEm(no), ..)`: the enemy goes into a local first. A counter of frames that goes down: `int timer = time;` behind the message, `while (timer) { ...; timer--; sleep(1); }` (r000 `waitTalk`).
- A test of bit 0 with `lwu`: `flagTest(word, 0)`.
- r021 and r022 are whole. `cCoreSave::getAllKillEmNum`, `getAllKillNpcNum`, `getAllContinueNum`, `getClearNum` return `u16`, `getKillEmNum`, `getKillNpcNum` `s16` (sign: `u16 sum = f(1) + f(2) + f(3)` has the later operand first, `addu s1,s1,s2; addu v0,v0,s1`).
  `f() * 100 * m_GoldRate` without brackets gives `f() * (rate * 100)` in a sum. `step++` through an inline with `s16 &` stays behind the stores in front of it and joins the same end of another `case` (r021 `move_EM_LV`).
  A room whose variables begin where the table of sections has `.sbss`: the column was wrong, they are `.bss` (r021, r022, r000): `NOT LANDED ... .bss of the file has 0x18 bytes, 0x0 in the game`.
- r100 is whole: 13 of 21 functions at the first compile from the tidied draft. A wait that ends by a flag or by a longer test: one `if (flag || (a && b && c)) break;`, two `if`s are turned round (`taskGate`).
  Three `cEmWrap`s whose places on the stack are used again behind them stand in a block of their own (`taskEscape`). `!CoreSave.isHard()` gives `xori; beqz` (`R100Init`).

## r700 (lacks `R700Init`, `taskLight`, `process/parked/r700/`), r604 (lacks `taskLever`)

- `sll v0,i,2` with `i + 1` in a second register, against a pointer that counts (loop over a table of names): the scope of the counter decides. `for (int i ..)` and an array in a block of its own give the first form,
  one `int i` at the top of the function with the array beside it the other (r700 `R700Init`, `setBossScene`).
- `lqc2; sqc2` in place of three floats at a second use of the same place on the stack: not an assignment but a new `cVec pos(em.getPos())`, the first `cVec` stands in a block of its own (r604 `taskLastEm`, 80% to a match).
- A wait whose `sleep` stands behind the test and jumps back to it: `if (!a || b != c) { sleep(1); } else { break; }` (r604 `taskOpen`). The first value of a fade is a `0.0f` of its own in front of `f32 alpha = 0.0f;`.
- Two arms that the game puts behind the whole outer loop: each ends with its own `break` out of the inner loop, the rarer case last (r700 `taskPillar`). A draw that is repeated until it fits: `while (1) { draw; if (free) break; if (count++ > 512) return 0; }` (r700 `addEm`).
- `tools/retry_parked.py` knows a `static` function that is `func_...` in the room by the name of the text (`taskX.cpp`) and the address in its head comment (`func_000010E0` or `0x10E0`): write both.
- Not looked at again: the open functions of r204, r103, r601, r201, r607, r600, r000, r304, r305, r105, r500.
- **The flags of a room**: `g_RoomSave.ckFlag(n)`, `onFlag(n)`, `offFlag(n)` of `cRoomSave.h` (`bool`, the number counted from the highest bit). They gave r600 `taskBattle1`, r604 `taskLever` and r201 `taskMachine`, where
  `m_pSave->m_Flag & X` had other registers or stack places; try them first in every parked room (r607 `initFire`, `taskIgnite` need the free functions of that file). No change in r204 `taskPartBox`, r304, r508, r607 `taskFire`; worse in r500.
- r201: a task started through a small inline function with the task as parameter (`startTask(taskAddPair)`): its address then lives long enough for `loop.c` to take it out.

## r003, r105, r200, r204, r301: whole (31 December 2026)

- Not looked at again: r103 (`taskGuard` 92.7%; 0x670 not drafted), r601 `taskBattle`, r700 `taskLight`, r607 `taskFire`, r500, r305, r101, r300, r000, r508, `r301CannonGame`, `r301CannonGameId`. r304 `taskDoors`: calculated, see its head.
  First to try in all of them: a `bool` inline that calls `bitCk` (see `idioms/code.md`), comparisons with `const int &`, `state++` for the next state, one `cR... *room = Room();` in front of a loop.
- A place on the stack that is used again by a later local: the `cEmWrap`s before it stand together in one block (r204 `taskPartBox`).
- When a room becomes whole the check also wants: `<stl_algobase.h>` if its symbols have `lexicographical_compare`; `.bss` in `config/module_sections.csv` where `.sbss` stood (r200); a table that the module does not name is `static` (r003, r105 `FlagName`).

## r101, r103, r500, r508: whole; what is ready for `-mvu0-use-vf0-vf15` (31 December 2026)

- **Lands together with the option, not before**: r607 `taskFire` (`process/parked/r607/`, matches as it stands) and r103 `taskGuard` (`process/parked/r103/`): the form in `src/modules/r103.cpp` was fitted to 64 and is lost with the option.
- Compared again with the option, open: r300 `taskMachines` 46.6%, r301 `ExecCountDownAnim` 78.4%, r304 `taskDoors` 99.2%, r000 `taskTicketDoor` 82.1%, r700 `taskLight` 98.4% (all unchanged), r601 `taskBattle` 91.7% (its stand-in `e6()`
  only made the loop longer for T = 64: take it out first, `ckEventFlag(n)` alone, then count again). r101 is whole: `ems[i]->getNo()` in `taskEmAdd` (92 to 100%).

## r304 and r301CannonGameId: whole; r305, r301CannonGame: ready for `-mvu0-use-vf0-vf15` (31 December 2026)

- **Lands together with the option, not before** (compared, whole files, data equal): r305 `R305Init` as parked (17 of 17); r301CannonGame `ChkMastCannonBallHit`, `ChkPlCannonBallHit` as parked, **with** this line in `include/r301CannonBall.h`:
  `bool IsFlag(int no) const { return ((s64)m_Flag >> no) & 1; }` in place of `s64 IsFlag`. Then `ChkCannonBallReflect`, which is lost with the option alone, matches again: 19 of 19. `return bitTest(m_Flag, no)` loses `ExecGame`, `int` / `u32` lose five.
- r304 `taskDoors`: the enemy in a local first, `cEmBase *pEm = g_EmManage.GetEm(no); Snd.SeCall(.., *pEm, ..)`, with the usual `SaveManager()->`. The address of `g_EmManage` lives through the whole function otherwise and takes a saved register: look for it in every room that is left.
- `ExecCountDownAnim`: the draft had the two alpha values the wrong way round (`from.a = 0`, `to.a = 0x80` in the first three steps). "Only registers and order" can be a wrong constant between two equal blocks. The same countdown stands in `DogRaceId`, `BlackJackId`.
- The table of member functions in `Main` of a class of a room is not `const`: it lies in `.data`.
- r601 `taskBattle` matches: `gcse` had to count 13 instructions more (its table orders the stack slots), brought by `bool` as the result of `bitCkTop()`.
- Compared again with the option, unchanged: `cOmTrump::Initialize` 87.2%, `cOmBase::checkDamage` 93.4%, `cOmSub::setVibration` 73.3%, `ColiseumEmSelect::SetStatus` 99.17%, `ClutColorSetWorkInterpolate` 96.45%, `calcObjSync` 52.4%, `cEventMessage::initPlay` 92.7%.
  The three drafts of `cEmSetParam` do not compile any more: they call `itof`, which is gone.
- `mkrel.py: ... no such symbol: __DTOR_LIST__` when a room becomes complete: the columns of `config/module_sections.csv` are one step off. The empty lists of the linker stand in `.sbss`, `pRoom` 0x80 behind them in `.bss` (r304: 0x1C00, 0x1C80; model: r003, r305).

## r000, r700, r020: whole (31 December 2026)

- r000 `taskTicketDoor`: the answer of a question is a `switch` with `case 0:` and an empty `case 1:`, not an `if`: the empty case leaves a copy of the address of `g_Sce` for the block behind it.
- r700 `taskLight`: the count of the loop is a local, `int num = sizeof(name) / sizeof(name[0]);` (`idioms/loops.md`, "address of a local array").
- r020 `titleLevelSel`: `m_LevelId` is one flat array (`[i * LINE_NUM + n]` everywhere). One arm writes the alpha itself, the other through `setAlpha()`: a constant that lives for one instruction only stays in the loop.
- r300 `taskMachines`: tried in vain: the four tests as an inline function (with `cObj *` or `cOmb3 *`, for all four, for the first three, for each one with `bool` as result), `*p` in place of a local, `continue`, `onFlag(n)`, a cast at each test, `&&`.
  Next: something that makes the last comparison (or the first three) start behind a label that is gone at the end, as the two causes above did (an empty `case`, a count in a local).
- r505 `ElectricTask`: 90.3 to 98.84% with the option and the plain form; one test of `m_IsLive` is left, see the head of its text.
