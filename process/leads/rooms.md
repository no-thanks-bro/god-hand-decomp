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
- r003 (draft of the whole file in `process/parked/r003/`, lacks `R003Init`, `MoveFlag`): `taskEvent` is that of r002 and matches. `MoveFlag` is like r203: six flags `om030` to `om035` (`cOl1c`, its `Cloth` at 0xD80), the names in a `.data` table; their number is a constant that stands in `.rodata`.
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
- A class of a room can have a constructor of its own (r003 `new cR003`: the three values are stored after the pointer).
- A float loop whose start is copied to its end (r205 `taskOpenDoor`): the step is one local (`f32 speed = 0.1f; f32 way = speed;`), and the wait stands in a `do { } while (0)`, which stops the compiler from turning the loop round.
- Address of a local that the game makes anew at every call instead of keeping it in a register: the call goes through a small inline function with a `const cVec &` (r003 `addWind`).
- Next: r206, r305, r505, r105, then the battle of r103 (0x670): not begun.
