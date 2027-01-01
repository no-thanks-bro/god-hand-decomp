# Names: what is known and what is open

- `process/notes/class_tree.csv`: the 326 classes of the type information with base, virtual table, number of slots, constructor and what its code takes. Every
  class has one base at most. `process/notes/virtuals.csv`: every virtual function with the class that defines it, its slot, the class that brings the slot in (`slot_from`), its name.
  A method has the name of its slot: the defining class was right for all 31 the game names, and no slot has two names.
- Slots with a name of ours (`from` = `ours`), all `void f()`:

  | class, slot: name | virtual table at | called by, and why this word |
  |---|---|---|
  | `cObj` 9 `Move` | 0x214 | `MoveObj()`, once a frame for each object; the game has `Initialize`, `Release` beside it |
  | `cCockBase` 1 `systemInit`, 3 `move`, 4 `trans` | 0x80 | loops at 0x140c88 (from the start of the system, 0x2a5bb8), 0x140e58, 0x1410a8; slot 2 is the game's `roomInit`; `move`, `trans` call those of `cIDBase` |
  | `cSubScrBase` 0 `init`, 1 `open`, 2 `close`, 3 `move`, 4 `control`, 5 `trans` | 0x70 | 0x15fd98, 0x1601d8, 0x160b90. 3 was `update` and 4 `move` before: 3 calls `cIDBase::move`, 4 reads the pad, plays the sounds, sets the next screen |
  | `espWork` 3 `Move`, 4 `Trans` | 0xF0 | `MoveEsp()`, `TransEsp()`. In the headers they are still `vfunc_04` and `vfunc_05`: for the owner of `include/espWork.h`, `espStrip.h` |

- Open: 283 virtual functions, the slots without a name in the game. Name a slot once for all its classes (`rename_func.py --slot CLASS ENTRY NAME`, entry = slot + 1). What was read so far:
  - `cNode` 1 (32): `espBase::Move` calls it unless `m_Flag` has 0x10000; the frame of the single effect (a `switch` over its state). `espWork` 2 (30): takes the values out of
    `m_pEst`, returns 0 when they are bad; caller and second argument (`esp29` reads it as a pointer) not read.
  - `espEmitter` 3 is called by `MoveEmitter()`, so nearly sure `Move`; its functions are not read yet.
  - `cOmThrow` 20 (15): `SetParent` calls it, so when the object is picked up: switches damage and its collision off. `cOmBase` 19 (21): unless bit 1 of 0x5B0 is set, sets bit 0 and
    routine 2 (0x2F4), some keep position minus 0x490 in 0x5C0; its caller is not read.
  - `cEmBase` 18: `EntryEm` calls it with `SET_EM_DATA *` and its fourth argument, 0 means failed. 19 and 22 are empty or nearly. 21 returns 0x698 of `cEm00`. 23 (`bool`): asked by `SetEmAnger`, so whether it can get angry.
    24: `GetTargetNear` passes over the enemy when it is not 0. 25: flag 0x100000 of 0x16D0, no caller found. 26 is `StartAction` (`cEmWrap::StartAction` does nothing else). 27: flag 4 of 0x3AC, asked for an enemy without life left.
  - `cOmBase` 18: `cOmSetParam::setOmData` calls it with the data, it keeps them in 0x5E0, calls `Initialize` and returns 1. 19: 0x1c8dd8 calls it, unless the object is to die at once.
  - Not begun: `cOmGlass` 20 (two break sounds; caller not read), `cCollision...`, `cCamera` 1, `espBase` 7 to 15, `cTaskManager` 1. `streambuf` 1 to 16 are
    the virtual functions of the public libio header, in its order.
- Constructors that take more than `this` have no name yet, their types are not known: `cCollisionScrollBoard` 0x12cf70, `cCollisionScrollBox` 0x12d970, `cCollisionSolidSphere` 0x1339f0,
  `cNode` 0x2b5c20, `cManager<cCollisionUnit>` 0x2ba178, `cCollisionShape` 0x2bb160.
- `cUnit` (0x42c320, 0x44bf30) and `cCollisionShape` (0x44bed0, 0x44bf80) have two equal virtual tables, each of another file. They get their name as `static` in the tables of
  their files when the borders are known.
- Same code is no proof of a name: of the nameless functions of main with a named copy in a module nearly all are 8 to 36 bytes long and have several names. Only the runtime library was
  taken over from there (order, texts and calls agree). `process/notes/library_names.csv` holds the 123 library names that are only likely.
- `tools/typeinfo.py` reads bases, tables and constructors from the disc itself (tools do not read `process/`). Compared with `class_tree.csv`: the same for all classes of
  the game. Different only in libstdc++, 7 bases (`istream` : `ios`, ... virtual bases) and the constructors of `filebuf` and `stdiobuf`: the tree leaves them empty.
  Its entry number is the slot here + 1 (entry 0 is the type function): `vfunc_10` of `cObj` is slot 9. `vfunc_NN` is only shown by the tools, it is no name in `config/`.
- **`process/notes/signatures.csv`**: declarations of the most called functions of main (from about 30 calls on), with the proof. `sure` = `yes`; `return?` or `args?`: that part is likely only. How the compiler shows a return type:
  - `bool` has 4 bytes. Compiled to test it: `!f()` kept as a value is `xori 1` for a `bool` and `sltiu 1` for an `int`; `sltiu 1` also comes from a `bool` in a condition. `xori 1` with `movz`, `movn` or `sltu` behind it is a
    comparison with 1 and says nothing. Storing an `int` in a `bool` needs `sltu`, a `bool` does not.
  - `s8`, `u8`, `s16`, `u16`: the function itself cuts the value (`sll` and `sra`, or `andi`), the caller never does. Unsigned shows in `divu` and `sltiu` of the callers.
  - A function that returns 0 or 1 and is only tested says nothing between `bool` and `int`.
- Open in the table: the 6 constructors with arguments, the named slots, the pointers whose class is not proven (`Getplayer`, `cEmManage::GetEm`, `cObjBaseArray::SearchOM`, `CreateObj`, `cModel::getMeshPtr`, `cRoomSave::getFree`), the plain
  setters of attack values of `pl00` (0x10a408, 0x10a420: 0x1660 to 0x1682) and `cEm00` (0x2609a8 both, 0x2609e0, 0x2609f8: 0x1870 to 0x1894; power, kind and three more).
- Members of all objects (`cGameObj`, `cObj`, `cModel`, `cEmBase`, `cDamageUnit`): `process/notes/obj_names.txt`, for `tools/members.py --rename -f ... --done` on an older text.
- **Smaller files, read on 31 December:** every used `field_0x..` of the headers outside of `cEm00`, `esp*`, `sde_*`, `cSnd`, `worldLight`, `classCFILTER_TAG`, `cSceAtManager` was looked at. What is left there is only
  written or never used (`CLOTH_INFO` 0x50, `cFont` 0x2a074 on, `cSaveLoad` 0x04 on, `cMcSys` 0xbc on, `cGame` 2 and 3, `MessScript` 0x31, 0x38, 0x3c, 0x88, `cEmBase` 0x610, 0x624, `cEmManage` 0x53a, `CORE_SAVE` 0x88): no name.
- Bare numbers, not begun:
  the bits of `cSys::m_Flag58c` that are still numbers;
  `0xF0`, `0xF00000`, `0xD0` .. of `m_Pad[0].m_Push` in `cEm00.cpp` are `PAD_ACTION`, `PAD_LSTICK` and `PAD_ACTION` without one button.
- Filler that only the alignment leaves (`u8 field_0x..[0x4]` in front of a vector) is out of all headers (1 January 2027: 70 places, sizes and places of all members compared before and after; `tagEFF_PARAM` 0x75 and 0x76 and `cEventConfig` 0x02 are real: the game copies or sets them; `cCamera` 0x350 keeps the virtual table in its place), but not
  of `cEm00`, `cIDBase`, `cFont`, `cMcSys`, `cIDParam`, `cCollisionScroll`, `cCoreSave`, `cSubScr...`, `Poker`, `BlackJack`, `Slot1`, `Slot2` and `pad`, which others had open. What still stands there, `field_`, `unk`, `m_Unknown`, is needed for the place of the next member, and no code of the game reads it: no name. Checked with
  `members.py --top`, then each class: the only ones that are read at all are copied or count down for nobody (`cEmManage::field_0x53a`, `LIGHT_DATA` 0x7440, `cWorldLight` 0x16134, `Disp::field_0x7c`).
- `Sys.m_RoomWorkFlag` bit 31 in r040 and r301: only cleared; the data of an area (`execFlag`) or a skipped scene could set it. No name.

## Names out of the texts of the game
- The texts of the menus are in `core_usa.bin` of the archive on the disc (`tools/extract.py` reads the archive: `Iso`, `afs`): the second part "MSD" holds the messages 0x3000 to 0x3101 (table of 8 bytes from +4: offset of the text).
  Letters (u16): 0x35 space, 0x36 to 0x3F the digits, 0x40 to 0x59 A to Z, 0x5A to 0x73 a to z; from 0x8000 on a command (length in words = the lowest 4 bits), 0x8001 the end.
- 0x304E + `SKILL_DATA::m_NameNo`: the blows (the table is the part "SLD" of `core.bin`), 0x30D1 + number: those of the god reel. Both are enumerators in `cCoreSave.h`.
- Not named, because the game only sets or only asks for them: `m_StopFlag` 12, `m_StopFlag2` 24, `m_Flag5e4` 5, 7, 17, 28, `m_Flag584` 62, `m_Flag58c` 121; `cSubScrBase::m_Unknown5D`, `cCamera::field_0x1c0`,
  `FILTER_WORK::field_0x26c` and `field_0x274` (kept and blended, but no filter reads them), the arrays from 0x16134 on in `cWorldLight`, `cSceAtManager::field_0x6c`.
- Texts 0x1000 on belong to the room: in `r000.dat` and the others the second part "MSD" is the English one (`r000`: the names of the 25 dogs, 0x1001 to 0x1019; `r005`, `r006`: the prize tickets).
- The other groups of texts: `idsavecore` 0x2000 to 0x20A7, `idsubscrmap`, `idsubscrmenu`, `idsubscroptio` (two: `cSubScrOption`, `cSubScrOptionT`), `idsubscrgodre`, `idskillshop`, `idjukebox`.
  The archive cuts the names: the file behind it with four letters (`idsa`, `idsu`, `idsk`, `idju`) is the English one. `cIDBase::setPackedMessData` takes the part with "MSD" in it.
- Done on 1 January 2027: `cMcSys`, `cIDBase`, `cFont`, `cIDParam`, `cCollisionScroll`, the programs of the vector unit (`cModel::PRG_...`, read from their code), texts, modes and steps of `cSubScr...`, sounds of `cOl40`.
  The second half, the same day: `GAME_LEVEL_1` to `GAME_LEVEL_MAX` and `COMBO_...` (`cCoreSave.h`), steps, sounds and motions of
  `cOmWeapon` and `cEma2`, `cEma6`, the steps and the table of `pad.cpp`, the steps of `cOl40`.
  Done after that: `Slot1`, `Slot2` (`SlotMachine` in `slot_reel.h` holds what both share), the layers of `cOl40`, `DogRace`, steps and sounds of `ColiseumBattle`.
  Not begun: `Poker`, `BlackJack`;
  Not begun: `Slot1`, `Slot2`; the layers of `cOl40` (each part has a row of layers, one for each `LOOK_...`: back 21 to 24, its glass 30 and 31, left 11 to 14, glass 36 and 37, right 16 to 19, glass 40 and 41, top 46, 47, 50, 51);
  the sign of a thing on the map (`m_RaderMark` 0, 2, 3 and `cCockRader::MARK_...`). `cOmWeapon::setActA2` and the like could be called after the steps (`ACT_A_...`); their callers are in `cEm00.cpp`.
- `MESS_KIND` (0x30C6) + 0 to 9 in `cSubScrShopMain`, `cSubScrWaza` and `FLAG_KIND_1` to `10`, `LIST_KIND_1` to `10` of `cSkillListManager` are in the game's own words: Launch Enemy, Dizzy Enemy, Break Guard,
  Juggle Enemy, Incendiary Power, Resist Evasion, Charge Attack, Unblockable, Heat Up, Evade High Atk. Which flag goes with which text shows `setSkillKind`.
- `Poker`, `BlackJack`: done (1 January 2027), what both share stands in `CardGame.h`. The parts of a screen are best named from its file in the archive: two tables, the second holds the pictures (`ID_FILE` in the first: place, size
  and texture coordinates of each part); a picture of 512 x 512 has 0xE0 bytes of packets, its pixels as 32 pages of 128 x 64 in the order of the GS, 0x100 bytes of packets, the palette. So the parts 2 of poker (the pack) and 25 of black jack (the title) got their names.
- **Joints**: `manParts.h` (`MAN_...`), the same 29 in the models of the player, the people and the enemies; what a kind has more or other is `cEm00::PARTS_EMxx_...`. Read from the models (`MD` of `emXX.dat`: `MODEL_DATA::getJoint`) and proven by the weights
  of the meshes: `RH_00` hangs on joint 10, `LH_00` on 16, so 10 is the right hand (the picture is mirrored by `m_ProjMtx`, minus x is right). The joints of `cEm63` (half a man), `cEm66` (a tail), `cEm6b` (a head), `cEm6c` (a hand) are `PARTS_...` in their headers, those that are used. Still numbers: the joints of the objects. `cEma6` takes `PLACE_...` and `SEQ_HAND_...` of `cEm00`.
  `EM_SAVE::KIND_FLAG_OTHER` says the same again: `cDataManager` could take the one of `SET_EM_DATA`.
- `cEma6`: done; the places of `attachWeapon` (`cEma6::PLACE_...`, 0 to 10) and the joints (chest 2, neck 3, head 4, hands 10 and 16, waist 17, read from the joints of the models) are the same in `cEm00.cpp`, where the numbers still stand,
  as is `m_Set.m_KindFlag & 1`, `2`, `4` (`SET_EM_DATA::KIND_FLAG_OTHER...`). `EM_SAVE::KIND_FLAG_OTHER` says the same again: `cDataManager` could take the one of `SET_EM_DATA`.

## Variables and loose declarations (1 January 2027)
- Every variable of main and of the modules that the source uses is defined in a source file (the shadow tables: `shadowList.cpp`), but the two buffers of `Quaternion_2` (`Quaternion.md`). Every file border of the tables in `config/` has its source too
  (`literals_...`, `debugOption`, `McPortLast`, `cEventDebug`); left are only libraries, the lists of the linker and the places of inline functions. To find such ones: names undefined in every object of `build/src` that our tables or the game know as data.
- `KageDir` and `LightCameraMtx` were no variables but members of `World_light_work` (`m_ShadowDir`, `m_LightCameraMtx`): an address just below the end of a large object belongs to it.
- No object with a constructor lies in the order of its neighbours: the first matrices of a file that stand behind plain arrays in `.bss` are `f32 x[4][4]`, not `cMatrix` (`CamClipMtx`, `ScreenMtx`).
- Declarations of other files that are left in a `.cpp`: two lines at the top of `cEm00.cpp` (`GetEm00CharIndex` is in `setScrollFlagScrollLayer.h`, `KillMotionEffectSub` in `cGameObj.h`). The `extern const` in front of a table with its values
  (`cSnd`, `cSubScrGodReel`, `motion_math`, `tex0`) belongs there: without it the table is local.
- Bare masks: `m_ModelFlag` is done but for `cEm00.cpp` (`cObj::MODEL_RELEASE_ANY` = 0xE0000000, `MODEL_SUSPEND`, `cModel::MODEL_CLIP_OFF` ...: the numbers there are the same) and bit 0x2000000, which `dbObj` only sets.
  Done on 1 January 2027 (second round): `pl00`, `cSnd`, `cSeData`, `cBgm::FLAG_OFF_...`, `espBase::FLAG_NO_DEPTH_TEST`, `FLAG_OT_2`, `FLAG_OT_5`, `cCockRoulette`, bits of `cSys`, `cParts::PARTS_CAMERA_...`, `GAMEOBJ_HIDE`.
  Open, with what was found (all small):
  `cParts.cpp` 0x40004 = `MODEL_40000` and `MODEL_BLEND` (the scale of the parent is taken out again: a name for `MODEL_40000`); `IK.cpp` mesh flag 0x800 (the texture is the picture at 0x1400 in the memory of the GS) and 0x1000, 0x1080 in `cModel`, `scroll_set`
  (0x80 is `MESH::SORT_ALPHA`, 0x1000 is not asked); `objScroll` 0x4000 (the other half of `MESH::SORT`), 0x800 of `m_ObjFlag` and 0x80 in `pl01` (only set); `scroll_set` 0x400000 (number 9 from the top, beside `SCR_EXTRA_MESH`; calls `addScrollMesh`) and
  0x20000000 (`objScroll::FLAG_GLOW` with `bitCkTop`); `objScroll` 0x5100D, 0x5000D: `SCE_GS_SET_TEST(1, 6, alpha, 1, 0, 0, 1, 2)`; `cSescr` 0x80 of `m_SeqEffState`; `m_OmFlag` 7, 9, 10, 12 as numbers (`cEmManage`, `cOl0e`, `cOm1f`, 0x1588 in `cOl40`);
  0x8000 of `CORE_SAVE::m_Flag` (r409, while its battle lasts, only set); r022 0x08000000 = `cIDWork::HIDE`; r020 `KEY_TITLE_DECIDE` can use `KEY_MENU_DECIDE2`; `espWork.h` 0x80000000 = `cObj::MODEL_RELEASED`; `cEventScrLayer` ~0x80000000 = layer 0, `bitOffTop`;
  the addresses 0x20000000 and 0x30000000 (not through the cache: one macro in `eeregs.h` for `bg_mode`, `cOt`, `classCFILTER_TAG`, `cMoviePlayer`); bits of `D_PCR`, `T0_MODE`, IMR (0x200 end of a picture, 0x400 line); the tag of `cSceAtManager::addOt`;
  `CHANGE_...` of `SDE_ISS_TBL` is the same in `sde_ssq`, `sde_str` and where `sde_*` has 1, 2, 4, 8. Only set, no name: `m_PartsFlag` 0x20, 0x40 (`movePlayPendulum`), `cSnd::m_SuspendFlag` 0x80000.
  The list: `grep -rnE '(&|\|=|&=|\|) ?~?\(?0x[0-9A-Fa-f]+' src include` without the masks that only cut a number.
- **Rooms** (1 January 2027). Done for all rooms: the texts (`MESS_...`, read from the second part "MSD" of `rXXX.dat`), those of the system (`cMessage::TEXT_...`), the sounds (`SE_ROOM_...` in `cSnd.h`; `SE_BLK_2` is `SE_BLK_ROOM`,
  the file with the number of the room, `SE_BLK_0` is `SE_BLK_CORE`, the file "core"), fades, flags of doors and sub screens. Areas `AT_...`, ways `JUMP_...`, layers `LAYER_...`, `COLL_LAYER_...`: all rooms.
  The data of a room says what they are (`rXXX.dat`): "SCA" the areas (16 bytes, then `cSceAtUnit`, 0x9C each), "JMP" the ways with room and door (`SCE_JUMP_FILE`), "SCP" / "SCR" the pieces of the scenery with name and layer
  (`MESH_INFO`), "AKT" / "AKG" the same for what one runs into (`AKG_FACE`, `AK_HIT_INFO`). Left as numbers, no piece has them: layers 10 and 11 of r000, 1 of r100; COLL 1 to 3 of r04f (pieces `_001_0` ..); 2 of `om095` in r102; the area 2 of r006 (only the Japanese version has it).
  Steps and kinds are done for r305, r301CannonGame, r601, r700, r701, r702, r020 to r022, the memory card (what its screens share: `cMcSys.h`) and the scenes (`cEvent`, module `Event`). Left there: bit 0x8000000000 of `m_Push` in `cMcSave::complete`
  and `cMcLoad::complete`, `cEventEnv::FLAG_0x10000000` (only cleared), `cEventSeqSe::FLAG_2` (0x40000 for `SeCall`), the joints 6 and 12 of 0x60A, the object 0x2A1, the areas 1 and 2 of r702 (only switched off).
  The clothes of the player and the woman (`eCostume`, `eOliviaCostume` in `cCoreSave.h`) have the names of the texts 0x102E and 0x102F of r000.
  Open: `setRno(.., 3, ..)` of `cOmbd` in r200 and `cOmbb` in r204;
  `SetRaderType(3)`, `(4)` (`cCockRader::MARK_...`; does its header add functions to a room?); `OnScroll(0x18)` in r801; the objects 0x905, 0x911, 0x919, 0x9C2, 0xA5x of `setDropItem`. The sounds 50 to 60 are those of the scenes, in each room others: no names.
- **Objects and small enemies** (1 January 2027): the states and steps (`m_Rno0`, `m_Rno1`; `R0_`, `R1_`, `DAMAGE_`, `OPEN_`, `STEP_` ...) are by name in all `cOm`, `cOl` and the small `cEm`; `cObj::R0_SCENARIO` is the state 4 of all figures.
  Sounds that several places call stand in `cSnd.h` (`SE_NO_...`, `SE_ROOM_...`). Left as numbers on purpose: `m_Rno0 = 1` for any object (`cEventActor::startReleaseObj`), `m_Rno1 == 2` in `ckNearEm`, state 3 of `cOmbd`, `cOmbb` (they have only two),
  the sounds of `getItemSe` (0xD2 to 0xDF, voices for small and great finds), the kinds of `m_ParentType`, the sounds 45, 50, 218, 246, 263, 274, 299 of the core.
  `ChkLine`: done. `AK_HIT_INFO::KIND_ANY`, `FLAG_...`, `PASS_...` (what a search lets out); read from the faces "AKG" of all rooms (pieces `box_`, `bench` have 0x10, `JMP_` 0x20 and 0x40, `FLY_` 4, `pthru_ak` 0x200, fences 8).
  Still numbers: 0x80 (most walls around a room), 0x100 (only asked with 0x20), 1 (never asked), 2 (`cEm00.cpp` `& 2`: one is thrown back with the sound 263; no room has it).
  Open: the joints of `cObjSimple::moveParent` (those of `manParts.h`) and of `cOm53`, `cOm59`, the motions of `cOmWeapon`.
- **Damage and sizes of arrays** (1 January 2027). `DMG_KIND_PLAYER`, `_ENEMY`, `_OBJECT`, `_ALL`: whose side a blow or its taker is on; `cCollisionManager` lets each kind hit the takers of the others, `ALL` (explosions, the fence of the arena) everybody.
  `cDamageUnit::FLAG_THROUGH_WALL`, `cDamageTake::TAKE_HIT` are numbers of bits (`bitOn`, `flagTest`). Left: bits 2, 3, 6 of `m_TakeFlag` in `cOm15` (read there, nobody sets them).
  `ARRAY_NUM(array)` (`types.h`) is for arrays that the function or file has itself; it is an `int`: without the conversion 20 functions differ, and only `Slot2::moveRot` needs the plain `sizeof`. Members have a constant in their class.
  Numbers on purpose: counts that are no array (`ColiseumBattle`: so many objects; the stars and boxes of r204, r503; frames of r800; the three rounds of `pl00` that mix the skills), the 8 characters of a name as `u64`, three axes, four corners that come as a pointer,
  loops over only a part of an array (r600 `taskBattle2`, r601 `ems`), `field_0x5c` of `sdeTestMenu`.
  The joints of `cObjSimple::moveParent` (`PARENT_...`: hands, head, a right hand, shoulders), `cOm53`, `cOm59` and the motions of `cOmWeapon`, `cOm59` (`DATA_...`): done.
- **Effects** (1 January 2027): flags, `ESP_CONTROL`, `m_BlendId` (`espBase::BLEND_...`, `MODEL_BLEND_...` for `esp20`, `esp25`), `m_Layer` (`LAYER_COCKPIT`), `m_PartsNo` (`EST_DATA::PARTS_...`), `tagEFF_PARAM::FLAG_MIRROR`,
  the tests of the GS (`SCE_GS_ALPHA_GREATER`, `SCE_GS_ZGEQUAL` ...) are by name in `esp01` to `esp38`, `espEmitter`, `espStrip`, `espSys`, `espWork`.
  Done on 1 January 2027, second round: the places in the memory of the GS (`DISP_TEX_ADDR`, `DISP_DEPTH_ADDR`, `DISP_HALF_ADDR`, `..._PAGE` in `display.h`), kinds of pixels and `SCE_GS_SET_TEST` in all files;
  `ROT_TYPE_...`, `TRANS_TYPE_...`, `SPEED_TYPE_...`, `FLAG_SCENARIO`, the borders in `getEffTypeString`, `esp24::TIME_ENDLESS`, `eEspEraseMode_Emitter`, `_Esp`, `_Both`.
  Read in full: `espEmitter`, `espSys`, `espWork`, `esp01`, `02`, `04` to `07`, `15`, `16`, `18` to `21`, `24` to `26`, `29` to `33`, `35`, `espFF`, and (second session of 1 January 2027) `esp03`, `esp08`, `esp22`, `esp36` to `esp38`, `espStrip`:
  `ESP_CLIP_MARGIN`, `ESP_OUT_...`, `espStrip::OUT_...` (`outFlag`), `PACKET_..._SIZE`, `QUAD_..._NUM`, `STRIP_Z_FRONT`.
  No meaning in the code: `esp03::field_0x328` and `esp37::field_0x318` (a parameter that nobody reads), `espStrip::field_0x2b0` to `field_0x2b8` (only set to 0).
  Open: the owner -1 of `SetEffect` (explained in `espSys.h`, no constant); the places in the drawing lists in `addOt`; `espBase::vfunc_08`.
