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
- `cSubScr.cpp`: 26 functions written; not begun: 0x15ec60, 0x15eee0, `Draw_Line2`; parked: `Draw_Line_sc`, `drawCircleLine`, `moveMovie` (`process/parked/cSubScr/`). Bits of `Sys` are asked for with `bitCkTop()`, bits 3 and 6 of a word with `flagTest()`.
- `cSubScrMenu`: 8 of 10 functions; parked: `move`, `transParts` (registers only). What was read before writing:
  then moveParts 0x1661a0 (move of 0x100, 0x180, 0x230), transParts 0x1661d8 (ring of the level at 0x230, 33 points, `Gp_draw_fan`, `getCommonTexAddr(0x21)`), loadPhoto(char *) 0x166540, type function.
  Members: works `m_pWork[31]` at 0x80, 10 at 0x158 (group 0x100), 19 at 0x1D0 (group 0x180), 6 at 0x280 (group 0x230); 0x220 f32 rate of the level; 0x298 the picture, 0x29C its eDvdId;
  s8 0x2A0 photo that is chosen, 0x2A1 photo that is shown, u8 0x2A2 flags (1: changes, 2: loads), 0x2A3 frames until it is loaded, 0x2A4 number of photos. `m_Cursor`: the line, `m_Cursor2`: step of the change (0 to 5).
  Groups: `ID_DATA` 4 with the numbers 0, 1, 2 and texts 3 ("idsubscrmenu"); group 0x180 is 12 of `ID_DATA_COMMON`. Lines lead to WAZA, GOD_REEL, MAP, OPTION, NONE.
  Data: `s16[5]` 0x3bd9d8 = {46, 96, 153, 201, 254} (y of the line); table 0x41f718: 24 times { char path[0x20]; u16 stage; u16 minute; }, "id/photo/orivia_tex001.tm2" on, stage 1 to 6 with 0, 15, 30, 45 each.
  0x5fec58 (`func_002C8EF8` sets it up, +0x10 = number of the blows) is the list of the blows that `cSubScrWaza` uses, too.
- For cIDManager.h: `ID_DATA_MENU = 4`, `ID_DATA_SLOT = 17`; the classes cast their own `ID_DATA_NO` until these are there.
- `v *= mtx` (`mtx.h`) instead of `sceVu0ApplyMatrix(v, mtx, v)`: the address of `v` is made anew in a loop, not kept in a saved register.
