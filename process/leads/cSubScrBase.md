# cSubScrBase: first complete file of main

- Pattern for a file: `#include <new>` first (its "bad_alloc" is the first literal of 346 files), then the header of the class. The virtual table stands in `.rodata` between the literals,
  the type function and then the inline functions of the class behind the ordinary functions; `__ti...` has no file.
- The last plain store of a function comes first in the game's code: `m_a = 0; m_b = 0; m_c = 0;` gives c, a, b. So the first store in the code is the last statement.
- Slots 0 to 5 of all sub screens: `init`, `open`, `close`, `move`, `control`, `trans` (`move` calls `cIDBase::move`, `trans` calls `cIDBase::trans`; `control` reads the pad). The nine derived classes have the same names.
- Open leftovers behind `__tf11cSubScrBase`: `sb $a3, 0x5C($a0)` (an odd number of instructions, writes the third cursor) and an empty one. Not written.
- `check_headers.py` calls the inline functions that the linker removed (`isLocked`, `isHidden`) contradictions: in main they are none.
- `include/cSubScr.h` has the whole class `cSubScr` with its nine screens as members (sizes proven by its constructor 0x1612c8); numbers of the screens: `eSubScrId`. Global: `SubScr` is a pointer, behind a store use `getSubScr()->`.
  Steps of `cSubScr::move` (`m_Step`), of `SubScrOn`, and the calls from 0x15fc10 on were read: 0x160e78 waits for `SaveLoad->openSave`, 0x160f38 for `openLoad`, 0x160ff0 plays film `m_Bonus.m_MovieNo + 2`, 0x160c48 and 0x160d50 fade `m_FadeColor`,
  0x15fee0 clears `m_History`, 0x15ff10 closes all, 0x161288 gives the open screen, 0x15fd98 initialises, 0x15fcb8 / 0x15fd18 / 0x15fd68 enter, find and look for a free place in `m_Screen`; 0x161480 and 0x1614b0 are static construction.
- The way of a menu over its ends is the macro `LOOP_NO` of `range.h` (an inline function gives `slt` with a loaded constant). `KEY_MENU_...` in `pad.h`, `SE_NO_...` in `cSnd.h`.
- `else if (a && b) {X} else if (c && d) {X}` with X written twice, not `||`: `m_Push` is loaded again in front of each test.
- `cSubScrGodReel.cpp` begins with the table `SubScrItemScale` (`extern const`), which `cSubScrShopMain` and `cSubScrWaza` read; once with the indexes the wrong way round (0x16bf50: row 5, column language).
- cIDBase.h, cIDParam.h, cIDManager.h got members and names from here (`cIDWork::HIDE`, `releaseIDData`, `initialize`, `release`, `resetAnim`, `setPackedMessData`).
- `cSubScr.cpp`: only `Draw_Line_sc` is open (parked). Bits of `Sys` are asked for with `bitCkTop()`, bits 3 and 6 of a word with `flagTest()`.
- `cSubScrMenu`: parked: `move` (registers only). What was read before writing:
  then moveParts 0x1661a0 (move of 0x100, 0x180, 0x230), transParts 0x1661d8 (ring of the level at 0x230, 33 points, `Gp_draw_fan`, `getCommonTexAddr(0x21)`), loadPhoto(char *) 0x166540, type function.
  Members: works `m_pWork[31]` at 0x80, 10 at 0x158 (group 0x100), 19 at 0x1D0 (group 0x180), 6 at 0x280 (group 0x230); 0x220 f32 rate of the level; 0x298 the picture, 0x29C its eDvdId;
  s8 0x2A0 photo that is chosen, 0x2A1 photo that is shown, u8 0x2A2 flags (1: changes, 2: loads), 0x2A3 frames until it is loaded, 0x2A4 number of photos. `m_Cursor`: the line, `m_Cursor2`: step of the change (0 to 5).
  Groups: `ID_DATA` 4 with the numbers 0, 1, 2 and texts 3 ("idsubscrmenu"); group 0x180 is 12 of `ID_DATA_COMMON`. Lines lead to WAZA, GOD_REEL, MAP, OPTION, NONE.
  Data: `s16[5]` 0x3bd9d8 = {46, 96, 153, 201, 254} (y of the line); table 0x41f718: 24 times { char path[0x20]; u16 stage; u16 minute; }, "id/photo/orivia_tex001.tm2" on, stage 1 to 6 with 0, 15, 30, 45 each.
  0x5fec58 (`cSkillListManager::SetData` sets it up, +0x10 = number of the blows) is the list of the blows that `cSubScrWaza` uses, too.
- For cIDManager.h: `ID_DATA_SLOT = 17`; the classes cast their own `ID_DATA_NO` until these are there.
- `v *= mtx` (`mtx.h`) instead of `sceVu0ApplyMatrix(v, mtx, v)`: the address of `v` is made anew in a loop, not kept in a saved register.

## `cSubScrShopMain` and `cSubScrWaza`

- `cSubScrShopMain`: all 16 functions match. The names of places, steps and lines are enums of the header.
  What brought `moveItem` and `moveCommand` from 38 and 74% to a match: each reason to leave out a line has its own `if (..) { i--; continue; }` (not one `||`); `bitOn(flag, HIDE_NO)` in the loop; `s16 count` used again for the slider;
  the text numbers of the tables are `u32` (a `u16` member joins the other addresses); `ShopItemTbl[no + 1].isNeed()` as a member function.
- `cSubScrWaza` is complete. What brought `move` from 97 to 100%: every `case` with its own body in the order of the numbers (1, 2, 0, 1, 2), the equal ones not joined by hand: the compiler joins them after the registers are given (the first copies vanish).
- What brought `cSubScrWaza` from 78 to 96%, for the `move...` of the shop, too: `SkillListManager.getNum()` (inline, u32) for every use of `m_Num`: with the member the compiler narrows `m_Num - 8` to a halfword;
  one `SKILL_DATA *pData` and one `u32 j` for the whole function or block, not one for each loop; `CoreSave.getComboMax(0) <= m_Select` with the call first; `m_Line >= getNum()` right after `m_Line = 7`
  (`sltu 7, num`), not `getNum() < 8`; a loop constant that is not taken out: `bitOn(flag, 27)` instead of `hide()` (`tools/loops.py` shows it).
- The rest was read before writing:

- `cSubScrMap.cpp` is the pattern: works by `enum`, `show()` / `hide()`, `getMessage()->`, a number of the file that is loaded again after a store: an inline function with a reference. `m_Mode` 1: a stage is over, 2 and 3: the casino.
- **The list of the blows is the class `cSkillListManager`** (modules have the same code with names; `card.py` says "probable"). `SKILL_LIST` of `cSkillListManager.h` and `SkillListManager` should be renamed to it with these functions of main:
  0x2c8e60 constructor, 0x2c8eb0 `AllRelease()`, 0x2c8ef8 `SetData()`, 0x2c9008 `GetSaveData(int)`, 0x2c9060 `GetData(int)`, 0x2c90a0 `RenewList(unsigned char)`, 0x2c97c8 `SkipList(PL_SKILL)`,
  0x2c9818 `Renew_List_Flag(PL_SKILL, unsigned int&, unsigned int, unsigned char)`, 0x2c9950 `DataSort_SortNo()`, 0x2c9a90 `ckData(int)`, 0x2c9ad0 `ckNewData(int)`, 0x2c9b10 `dropNewData(int)`,
  0x2c9b78 `AddSkill(PL_SKILL, unsigned char)`, 0x2c9bb0 `AddListSkill(int, unsigned char)`, 0x2c9bf8 `SubListSkill(int)`. All of them in a file of their own between `cSescr` and `cSnd`.
  An entry of its table (0x24 bytes): 0x00 s32 price, 0x0C u32 flag (1: the player has it from the beginning; 8, 0x10 ... 0x1000: kinds with the texts 0x30C6, 0x30C7 ... 0x30CF), 0x10 u16 name (+ 0x304E), 0x12 u16 stage from which it is sold, 0x14 order, 0x18 s16 `PL_SKILL`, 0x1A s16 the blow that is needed first or -1.
  `RenewList`: 0 those the player has, 1 those that the shop sells, 2 those that he can sell.
- Two tables that the shop reads (constants of another file, 0x42ab60 to 0x42afc4):
  0x42ab60, 18 items of 0x1C bytes: 0x00 s32 number (0 to 7 vital, 8 to 11 tension, 12 to 14 reel, 16 and 17 length of the combination, 34: none), 0x04 s32 item that is needed first (33: none), 0x08 name, 0x0C help, 0x10 s32 price, 0x14 s32 highest difficulty, 0x18 u8 how many, 0x19 s8 stage;
  0x42ad58, 31 blows of the god reel of 0x14 bytes: 0x00 `eCommandNo`, 0x04 u16 name, 0x08 help, 0x0C s32 price, 0x10 s8 stage (-1: always), 0x11 s8 kind (+ 0x20A3).
- `cSubScrShopMain`: file "idskillshop", `ID_DATA` 10; groups 1 (this), 2 (`cIDBase` at 0xD0, 0x25 works at 0x120), 4 (`cIDBase` at 0x210), texts 3; 19 works at 0x80. `SubScr->m_ShopNo`: 0 buys, 1 sells.
  0x1B4 s8 line of the menu (0 blows, 1 god reel, 2 items, 3 exit), 0x1B8 s32[6] what stands in the lines, 0x1D0 s16 first line that is seen, 0x1D2 s16 line of the cursor, 0x1D4 s8 yes / no, 0x1D8 `pl00 *`, 0x1DC his jacket, 0x1E0 `&CamManager.m_SubScrCamera`,
  0x1F0 `cVec` the place of the player before, 0x200 s16 the blow that he shows, 0x202 s16 number of the god reel blows, 0x204 of the items, 0x260 u16[5] and 0x26C s32[5] the numbers of the damage that rise (20 frames), 0x280 u16 the last `field_0x3ac` of the player, 0x282 u16 place in `pl_skill_power_tbl`, 0x286 u8 1: a blow was bought, 2: one for the god reel.
  `m_Cursor`: 0 start, 1 menu, 2 the list comes in, 3 blows, 4 god reel, 5 items, 6 the list goes, 7 end. `m_Cursor2` of a list: 0 start, 1 list, 2 yes / no, 3 "equip now?" (leads to the screens WAZA and GOD_REEL), 4 end.
  Functions: 0x169258 cursor, 0x169358 move of the blows, 0x169df8 of the god reel, 0x16a4d8 of the items, 0x16b1f8 control of a list (its length as second argument), 0x16bc78 / 0x16bca0 / 0x16bcc0 its calls for the three lists, 0x16bce0 the kinds of a blow (`SubScrItemScale`).
  Constants: 0x41fe50 {19, 148, 278, 407} (x of the menu), 0x41fe60 {85, 117, 150, 183, 216, 249} (y of the lines), 0x41fe78 {62, 186} (yes / no); 0x3bd9ec s32: a counter that lies in the data.
  In `open` and `close` still without a name: 0x2d9778 and 0x2d98a0, two functions of `World_light_work` (the light of the sub screen on and off).
- The drafts come with `process/tools/draft.py --unit cSubScrShopMain` once the members stand in the header.
- `cSubScrShopMain::move` is ready in `process/parked/cSubScrShopMain/move.cpp`: MATCH with the option of `vu0_option.md` only, with the plain text of the third loop. Places on the stack that are exchanged come from the
  table of gcse: `if (A) { n++; } else if (B) { n++; }` in place of `||` is joined later but counts 4 instructions there. A test through a `bool` inline (`isGameClear()`: `getClearNum() != 0`) counts 4 more at each use and leaves the same code: that solved `moveSkill`. Try both on `cSubScrMenu::move` (unchanged by the option alone).
