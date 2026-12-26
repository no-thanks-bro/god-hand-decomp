# The cockpit (`cCock*.cpp`)

- One file for each class, in the order of the alphabet. `cCockPrintData` (0x143558) and `cCockRoulette` (0x144b50, before `cCockScroll` 0x1467e8) and `cCockSkipIcon` (0x146ef0) are files
  of their own too: divide `cCockPlBar` and `cCockScroll` in `config/units.csv` and `config/sections.csv` (`.rodata`: the virtual table of the class begins it).
- The constructor of the cockpit (0x141678) gives the layout: 0x0000 GameOver, 0x03A0 Loading, 0x0460 PlBar, 0x06E0 Rader, 0x0CC0 EmBar, 0x0EA0 Roulette, 0x1380 ActButton, 0x1470 Alert,
  0x1520 Mess, 0x15C0 GetPoint, 0x1910 Item, 0x1A20 Tutorial, 0x1AE0 PrintData, 0x1CB0 Scroll, 0x1DC0 BossBar, 0x1E90 MiddleBoss, 0x2220 LastBossBar,
  0x22F0 17 entries of {int, cCockBase *, int} (0x140bf0 adds one, 0x140c58 looks for a free one), 0x23BC u8.
- Groups inside the parts: PlBar +0xE0, +0x190, +0x210; Rader +0x4B0, +0x500, +0x550; Roulette 5 from +0x100, a cVec at +0x290, +0x430, +0x480; PrintData +0xB0 (flag u8 at +0x1C0); Scroll +0xA0.
- 0x140c88 `systemInit`, 0x140de0 `roomInit`, 0x140e58 `move`, 0x141628 `roomExit` of the cockpit, 0x1415e8 starts the slides of all parts. `bool isShow()` of the three bars is inline in `move`.
- Forms that repeat: two last independent stores of a function: the one written last comes first in the code. `flagTest(Sys.m_Flag584, 3)`, then `flagTest(Sys.m_Flag58c[0], 31)`.
  `isHide()` of `cIDWork` returns `int`. `m_ID.startAnim()` when `m_IsAnim = 1` follows `restartAnim()`.
- `CoreSave.isBossBar()` true hides the bars: the name should be turned round.
