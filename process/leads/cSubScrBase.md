# cSubScrBase: first complete file of main

- Pattern for a file: `#include <new>` first (its "bad_alloc" is the first literal of 346 files), then the header of the class. The virtual table stands in `.rodata` between the literals,
  the type function and then the inline functions of the class behind the ordinary functions; `__ti...` has no file.
- The last plain store of a function comes first in the game's code: `m_a = 0; m_b = 0; m_c = 0;` gives c, a, b. So the first store in the code is the last statement.
- Slots 0 to 5 of all sub screens: `init`, `open`, `close`, `move`, `control`, `trans` (`move` calls `cIDBase::move`, `trans` calls `cIDBase::trans`; `control` reads the pad). The nine derived classes have the same names.
- Open leftovers behind `__tf11cSubScrBase`: `sb $a3, 0x5C($a0)` (an odd number of instructions, writes the third cursor) and an empty one. Not written.
- `check_headers.py` calls the inline functions that the linker removed (`isLocked`, `isHidden`) contradictions: in main they are none.
- `include/cSubScr.h` has the whole class `cSubScr` with its nine screens as members (sizes proven by its constructor 0x1612c8); numbers of the screens: `eSubScrId`. Global: `SubScr` is a pointer, behind a store use `getSubScr()->`.
  Steps of `func_001601D8` (`m_Step`), of `SubScrOn`, and the calls from 0x15fc10 on were read: 0x160e78 waits for `SaveLoad->openSave`, 0x160f38 for `openLoad`, 0x160ff0 plays film `m_Bonus.m_MovieNo + 2`, 0x160c48 and 0x160d50 fade `m_FadeColor`,
  0x15fee0 clears `m_History`, 0x15ff10 closes all, 0x161288 gives the open screen, 0x15fd98 initialises, 0x15fcb8 / 0x15fd18 / 0x15fd68 enter, find and look for a free place in `m_Screen`; 0x161480 and 0x1614b0 are static construction.
- The way of a menu over its ends is the macro `LOOP_NO` of `range.h` (an inline function gives `slt` with a loaded constant). `KEY_MENU_...` in `pad.h`, `SE_NO_...` in `cSnd.h`.
- `else if (a && b) {X} else if (c && d) {X}` with X written twice, not `||`: `m_Push` is loaded again in front of each test.
- `cSubScrGodReel.cpp` begins with the table `SubScrItemScale` (`extern const`), which `cSubScrShopMain` and `cSubScrWaza` read; once with the indexes the wrong way round (0x16bf50: row 5, column language).
- cIDBase.h, cIDParam.h, cIDManager.h got members and names from here (`cIDWork::HIDE`, `releaseIDData`, `initialize`, `release`, `resetAnim`, `setPackedMessData`).
