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

## r6xx (`process/parked/r6xx/r6xx.cpp`, 9 of 12 functions match, one more with the inline copy of `cVec`)

What the headers must give, proven by its functions:
- `g_Sce->sleep(1)` and `->exit()` as inline functions of `cScenario` on the task at 0x20; `cScenario::taskExec(void *func, void *arg, int no)` is the second overload (r703 uses the one with a function reference).
  A plain `cScenario *g_Sce` is enough here: these functions do not tell the two forms apart.
- `cEmWrap(u8)` stores only the byte at 0; `cEmWrap` is 8 bytes; `isDead()` and `GetVital()` return `int`.
- `g_EmManage` + 0x500 is the list of the enemies: node with the next node at 4 and the object at 8 (`cManager<...>` or `cUnit`?). Enemy numbers are 0x200 to 0x2ff (`cObj` + 0x2fe, `u16`), those of the devils 0x2a0 to 0x2ff; `checkDevil` counts an enemy only when `cEmBase` + 0x614 is 1.
- `cEmManage::DarkWorldCk()`, `cEmBase::checkDeadFlag()`, `cOm4f::isOpen()`, `isActive()` return `int`; `objbaseArray.SearchOM(unsigned long)` takes the name of an object as 8 characters in one number, made by an inline function (loop over at most 8 characters, `char` signed); three copies here.
- `cSceAtUnit`: `u16` message at 0x5e. `_R600_MESS_HIT`: `u8` enemy number at 0, `u16` message number at 4, `cSceAtUnit` at 8.
## The headers of the rooms: what is proven, what is open

- `cRoomSave.h`: layout read from 0x2bebc8 to 0x2bf108; seven saves of 0x1650 bytes at 0x5e9cb8. `cScenario`: `taskExec` returns the number of the task; in 251 of 253 calls its last argument is -1.
- `cCockMiddleBoss` has no base class yet and `roomInit` is not `virtual` there: change both as soon as `cCockBase.h` is there (0x84 bytes). It ends at 0x390, where the constructor puts `cCockLastBossBar`; the 0x73C of the class index is too much. Then the 17 parts of `cCockpit` with their classes (places: `cCockpit.h`, from the constructor 0x141678).
- `cEvent`: the inline functions that rooms hold are not in the header yet: `getReserveJumpAngY`, `getReserveJumpPosition` (gives a `cVec`, copied by the vector unit), `getReserveJmpPointNo`, `getReserveRoomNo`, `isSetReserveEventSaveEnable2` (bit 4 of
  `EVENT_RESERVE::m_Flag`), `isSetReserveEventPosition` (bit 1), `clearReserveEventWork` (`memset` of 0x30 bytes), `isSetReserveEventSaveEnable` (bit 3): r002 0x4c8 on, r021 0x2a40 on.
- `cSnd.h` has only what is called most; the methods with `eBgmPt` and `eBgmReqNo` are missing. `SeCall`: `SE_BLK_EM` looks for the block of the enemy (0x2cba48). `cEm00.h` holds only `EM00_GOTO_TYPE`; its values have no meaning yet.
- `eObjId` stands in `cObj.h` with one value: rooms need more (`setDropItem`: 0x3d9, 0x3e3, 0x3c2, ...). 0x1NN `pl`, 0x2NN `em`, 0x3NN `om`, 0x4NN `ol`, 0x5NN `ef`, 0x6NN `el` (`cScenario::getObjIdFromStr`).
- The four operators at 0x30f550 in main: border not tested.
- **A small inline function that is called in the game though it stands in a class** (`getReserve...`, `isSetReserve...` in r002, r004, r008, r110, r021): the call stands in another inline function of the same class that is defined
  before it (`cEvent::beginReserveJump` in front of `getReserveJumpAngY`); at that time the compiler has no code for the later one. Called directly from the room's file the same function is inlined (`R002Init`). The order in the class counts.
  r021 0x1d10 will need another such function in front of `clearReserveEventWork`, `isSetReserveEventSaveEnable`; these two stand before `isSetReserveEventPosition`.
- `getReserveJumpPosition` is only declared: it copies a `cVec`; the four rooms are open with `INCLUDE_DATA` for that alone.
- Flags of `Sys` are set and cleared through `bitOn(Sys.m_Flag584, 17)` (a reference); written directly the address is loaded otherwise.

## Headers that r104, r110, r403, r806 wait for (each matches complete with stand-ins: `process/parked/r104/` and so on)

- `bit.h`: `bitOn(u32 &, int)`, `bitOff(u32 &, int)` (r110), and for several words `bool bitCk(const u32 *flag, int no) { return (flag[no >> 5] & (1 << (no & 31))) != 0; }`: `bitCk(Sys.m_Flag58c, 0x35)` gives
  the base 0x58C with offset 4 in r806 0x718 and the plain address 0x590 in r104 0x1a0.
- Place of an object: `setPosAng(cGameObj *obj, const cVec &pos, f32 angY) { obj->setPos(pos); obj->setRot(cVec(0.0f, angY, 0.0f)); }`, an inline function (the angle is loaded before the first call, two places on the stack);
  very likely a method `setPos(const cVec &, f32)` as in `cEmWrap`. `Getplayer()` gives an object with the virtual functions of `cGameObj`; the word at `Sys` + 0x5f4.
- `cSceAtManager`: `SetEnable`, `SetDisable(cSceAtUnit *)`, `isHit(u32, eScehitType)` (compared with 1), `getJumpPointAt(u32)`; the object `g_SceAt`. `cEmSetParam`: `setEm(u8)`, `stopEmSet1Time()`; `g_EmSet`.
- Scroll layers, free functions: `displayScrollLayer(u32, bool)`, `setAlphaScrollLayer(u32, f32)`. Fading a layer: `do { alpha += 0.04f; ...; sleep(1); } while (alpha < 1.0f)`, a new variable for each loop.
- `cCoreSave`: its first member points to the save, with a `u32` of flags at 0x14 (0x10000: the first scene of r806 was shown); `getCostumeNo`, `setCostumeNo(u8)`, `GetOliviaCostumeNo`. `cEmManage::GetEm(u8)` returns `cEm00 *`; `cEm00::offSunglass(bool)`.
- `cCockpit`: `cCockBossBar` at 0x1DC0 with `roomInit()` and an `int` at 0xB8 (r806 sets 8); `cCockMiddleBoss`: `u32` of flags at 0x90, 0x80000000 is set when the battle begins (r403).
- `classFADE::start` with six `u32`, the object `Fade`; `cE3::setEnding(bool)`, `g_E3`; `ZeroVec`; `CreateObj(eObjId, eObjId)` returns the object, 0xffff as second = none. `eObjId`: 0x3da, 0x3c2, 0x3c3, 0x3c4. `EM00_GOTO_TYPE`: 3. `eEspEraseMode`: 2.
