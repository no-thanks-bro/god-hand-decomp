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

## The skeleton (r703 is written: `process/parked/r703/r703.cpp`, all 5 functions match; it waits for the headers of other owners. r207 and r502 only read)

- `RxxxInit()` makes the room's object with `new` (1 byte in the small rooms, so a class without members; other rooms name it `cRxxx`) and keeps it in a static pointer, the first word of the room's `.bss`; `RxxxMove()` is often empty. r207 and r502 are only that.
- Then the room's tasks, static functions without a name: `g_Sce->taskExec(func, -1)` starts one, `g_Sce` + 0x20 is the running `cTaskWork` (`cTaskManager` at 0x1c, its member 4): `sleep(n)` and `exit()` are called on it, surely
  through small inline functions of `cScenario`. Waiting: `while (!g_Sce->isEventStartOk()) sleep(1)`.
- `g_RoomSave` holds a pointer; the word at 4 of what it points to are the room's flags (0x80000000 the opening scene was shown, 0x40000000 the room is done, in r703). `getFree(n)` gives the address of one of 16 free words.
- r703: `func_00000210` = opening scene (event 0x7a), check point, then `func_000003C8`; that one waits until the enemy 0 (`cEmWrap`, first byte = number) is dead, then `func_00000300` = jump to room 0x701.
- Global pointers in r703: `taskClear` (0x300) shows the form. After the store into the flags of `g_RoomSave` the game loads `g_Sce` late: with `cScenario *g_Sce` 95.9% (`order`), with an object that holds the pointer
  and has `operator->` it matches. `R703Init`, `taskOpening` (0x210) and `taskBattle` (0x3c8) match with both forms, so they prove nothing. `g_SaveManager`, `Cockpit` and the pointer in `g_RoomSave` were tried only as plain pointers and match.
- `getFree` as `u32 &getFree(u32)` matches, a pointer as return value was not tried. The object made in `R703Init` is a class without members, `new cR703`.
