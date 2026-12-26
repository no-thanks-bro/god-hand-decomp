# cEm63, cEm66, cEm6b, cEm6c (what hangs on `cEm00`); cEm30, cEm32, cEm3f are built alike

- Headers are complete. `cEm00.h` can now use: `field_0x740` = `cEm63 *`, 0x744 `cEm66 *`, 0x748 `cEm6b *`, 0x74C and 0x750 `cEm6c *`; the "follow" functions are `calcParentPos()`,
  0x27dd00 is `cEm63::isShoot()`, 0x27e7f0 `cEm66::setFall(cEm00 *)`, 0x27ea50 `cEm66::setMotion(int)`. `cOm60::setParent`, `setBounceSe` (0x1b15c8, 0x1b1928).
- `m_Rno0`: 0 `R0_move`, 1 `R0_damage` (empty), 2 `R0_die`; `m_Rno1` = number of `R1_move_..`. `setMove_NN` begins it; `setRno(0, n, step, type)` (inline, `cEmBase.h`) with `switch (u32 or u8 step)` matches all of them, four stores by hand do not.
- `R0_die`: a local `EM_FUNC` table (`cEmBase.h`).
- `li reg,0` that nobody reads at the start of a state = `int mode = 0;` given to `SetMotion` as its mode (`u16 mode` leaves nothing). `li 0; movn` = `int mode = 0; if (m_IsMirror) { mode |= 2; }` (`mode = 2` gives `movz`).
- Order of the stores in `case 0` of a state decides one instruction: `m_WorkI[0] = 1; m_StateTimer = 1; m_Rno2++;`.
- `Initialize`: `SET_EM_DATA set;` is the first line, then the kind; `field_0x1568 = 0` stands before the last member of its own. All of 6b, 6c, 66 match: the pattern for `cEm30`, `cEm32`, `cEm3f`, `cEma5` too.
- A static table named `R0_func` is taken for that of another file by `try.py` (`referent`): here it is `R0_tbl`.
- `case 0: default: A; case 1: A; case 2: A` with the same text three times is real (`cEm63::R1_move_09`): `case 0: case 1:` together gives a `bltz`.
- `cEm6c`, `cEm3f`, `cEm30` are complete. Open: `cEm6b::shoot` (parked, 99.6%, one instruction), `cEm63::R1_move_00` (parked, one `mov.s`).
- `bnez; b end; v0 = 0` behind `initModel()` / `SearchData`: the good case inside the `if`, `return 0;` last. The other way round gives `beqz` to the end.
- `(m_Flag & BIT) == 0` gives `lw; andi; bnel`, `!flagTest(m_Flag, 0)` gives `lwu`, `!(m_Flag & BIT)` gives `lbu; xori`.
- `cEm32` is complete but for `R1_move_land` (parked, registers). It sits on `g_EmManage.field_0x58c` (`cEm00 *`; a good name: the enemy that carries the bird).
  Drafted from `cEm30.cpp` in one go: 22 of 25 matched at once. `Rnd() % 240` as a frame needs `(int)`; a constant used three times in a function is a local (`int no = SEAT_PARTS;`).
- `cEma5`: header only from the tool, not read.
- Wrong leftovers (`deadstrip.py --notes`), seen but not solved: `cEmBase` after `isDeadHit`: the source gives `a08702f6` = `sb a3, 0x2f6(a0)`, the last instruction of the inline `setRno` when nobody inlined it away; the game has none there, so in the game
  it has an even number of instructions (another order or type of its parameters) or is no member of `cEmBase` that this file writes. `cEmManage` after `func_00294B18` `27bd0010`, `cOm15` after its destructor `27bd0020`, `cEm00` after `func_002767E8` `27bd0010`: each one inline function with a frame and an odd length too many.
