# The cockpit (`cCock*.cpp`)

- One file for each class, in the order of the alphabet. `cCockPrintData` (0x143558) and `cCockRoulette` (0x144b50, before `cCockScroll` 0x1467e8) and `cCockSkipIcon` (0x146ef0) are files
  of their own too: divided in `config/units.csv` and `config/sections.csv`.
- The constructor of the cockpit (0x141678) gives the layout: 0x0000 GameOver, 0x03A0 Loading, 0x0460 PlBar, 0x06E0 Rader, 0x0CC0 EmBar, 0x0EA0 Roulette, 0x1380 ActButton, 0x1470 Alert,
  0x1520 Mess, 0x15C0 GetPoint, 0x1910 Item, 0x1A20 Tutorial, 0x1AE0 PrintData, 0x1CB0 Scroll, 0x1DC0 BossBar, 0x1E90 MiddleBoss, 0x2220 LastBossBar,
  0x22F0 17 entries of {int, cCockBase *, int} (0x140bf0 adds one, 0x140c58 looks for a free one), 0x23BC u8.
- Groups inside the parts: PlBar +0xE0, +0x190, +0x210; Rader +0x4B0, +0x500, +0x550; Roulette 5 from +0x100, a cVec at +0x290, +0x430, +0x480; PrintData +0xB0 (flag u8 at +0x1C0); Scroll +0xA0.
- 0x140c88 `systemInit`, 0x140de0 `roomInit`, 0x140e58 `move`, 0x141628 `roomExit` of the cockpit, 0x1415e8 starts the slides of all parts. `bool isShow()` of the three bars is inline in `move`.
- Forms that repeat: two last independent stores of a function: the one written last comes first in the code. `flagTest(Sys.m_Flag584, 3)`, then `flagTest(Sys.m_Flag58c[0], 31)`.
  `isHide()` of `cIDWork` returns `int`. `m_ID.startAnim()` when `m_IsAnim = 1` follows `restartAnim()`.
- `CoreSave.isBossBar()` true hides the bars: the name should be turned round.
- `static const` tables at file scope lie behind the virtual table and the type name of the class (`cCockRader`, `cCockRoulette`: 0x41e840 to 0x41e89f), not in front of it.
- `cockpit.cpp` is complete: the constructor is the implicit one, `static cCockpit CockpitWork` in front of `Cockpit`.
- Drafts of all functions of a file, by address or name: `tools/funcasm.py FUNC --draft`; `card.py` and all tools that use `image.find()` know given names too.
- Left: `cCockMiddleBoss` `move` (1049 instructions; the longest part is one `switch` that sets `m_pFaceTex` and `m_BarTex`: u0, u1, v0, v1; `case OBJ_ID_EM14` jumps into `default`), `removeDead` (parked);
  `cCockRoulette` `reset` and `moveSelect` (parked), `trans`; `cCockPlBar` `move` and `trans`; `cCockGameOver::moveColiseum`.
- `cCockPlBar::move`: a `static f32` in the function takes `m_pWork[WORK_VITAL_FRAME]->m_Y` in the first call (0x466440, its mark 0x466444); 0x3bd6ec is the shaking of that part (1.0, then times -0.8 in each frame),
  0x3bd6f0 a `u8` that counts to 15, 0x3bd6f1 a `u8` (1: the level went down). Its parts and flags have names in `cCockPlBar.h`.
- The two `trans` draw a fan of 0x21 points with 0x15c410 (positions, two rows of numbers, 0x80808080, 1, the texture, `STENCIL_COCKPIT_ADDR`, 0x1cf0, ...); not declared yet.
- `cCockRoulette`: the time to choose (0x3bd70c) is read through an inline function that returns a reference, else the load goes in front of the stores.
- A range of ids in an `if`: `getId()` twice; two tests of the member itself become one subtraction.
- A flag that is tested as `if (!x) ... else if (x)`: twice `bitCk(flags, no)`, not a local.
- `COL` in `cCockGameOver::moveColiseum`: each byte is put into a register on its own (`and ~0xff; or 0x80; and 0xffff00ff; ori 0x8000; ...`): a struct of four `u8` with the alignment
  of a word, whose members are set one after the other (not an initialiser); next idea for that function.
