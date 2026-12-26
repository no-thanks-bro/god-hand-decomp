# cEm63, cEm66, cEm6b, cEm6c (what hangs on `cEm00`); cEm30, cEm32, cEm3f are built alike

- Headers are complete. `cEm00.h` can now use: `field_0x740` = `cEm63 *`, 0x744 `cEm66 *`, 0x748 `cEm6b *`, 0x74C and 0x750 `cEm6c *`; the "follow" functions are `calcParentPos()`,
  0x27dd00 is `cEm63::isShoot()`, 0x27e7f0 `cEm66::setFall(cEm00 *)`, 0x27ea50 `cEm66::setMotion(int)`. `cOm60::setParent`, `setBounceSe` (0x1b15c8, 0x1b1928).
- `m_Rno0`: 0 `R0_move`, 1 `R0_damage` (empty), 2 `R0_die`; `m_Rno1` = number of `R1_move_..`. `setMove_NN` begins it; `setRno(0, n, step, type)` (inline, `cEmBase.h`) with `switch (u32 or u8 step)` matches all of them, four stores by hand do not.
- `R0_die`: a local `EM_FUNC` table (`cEmBase.h`).
- `li reg,0` that nobody reads at the start of a state = `int mode = 0;` given to `SetMotion` as its mode (`u16 mode` leaves nothing). In `cEm6c` it is `u16`-like: `mode = 0; if (m_IsMirror) mode = 2;` (movn), not written yet.
- Order of the stores in `case 0` of a state decides one instruction: `m_WorkI[0] = 1; m_StateTimer = 1; m_Rno2++;`.
- `Initialize`: `SET_EM_DATA set;` is the first line, then the kind; `field_0x1568 = 0` stands before the last member of its own. All of 6b, 6c, 66 match: the pattern for `cEm30`, `cEm32`, `cEm3f`, `cEma5` too.
- A static table named `R0_func` is taken for that of another file by `try.py` (`referent`): here it is `R0_tbl`.
- `case 0: default: A; case 1: A; case 2: A` with the same text three times is real (`cEm63::R1_move_09`): `case 0: case 1:` together gives a `bltz`.
- Not written: `cEm63` `Initialize`, `Move` (it takes the speed of `m_pParent`), `R1_move_00`, `R1_move_08`, `moveSwing`, `shoot` (needs a header for `cOmbe`); the states of `cEm6c` (as those of `cEm6b`, mode 2 if `m_IsMirror`); `cEm6b::shoot`; `cEm66::setMotion` (a `switch` of 50 cases, each `data[a]`, `data[a+1]`).
