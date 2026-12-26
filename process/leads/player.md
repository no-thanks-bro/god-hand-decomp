# The player files: `cPlBase`, `pl01`, `pl03`, `pl00`

- `pl01` (id 0x101): the hair, `emCloth` with four data sets by the costume (0/1, 2/3, 4/5, 6/7). `Sys.m_pHair`, `pl00` +0x68C. Done.
- `pl03` (id 0x103): the figure he changes into for 300 frames, `g_EmManage.m_pPl03`; hidden it follows him, active he follows it.
- `pl00::changePl03` (0x12c540), `setVib` (0x12c348), `addDamage` (0x12c0f8): declared, not written. 0x11a660 is the state in which he changes.
- The state in all of them: `m_Rno0` to `m_Rno3`, set by the inline `setRno(this, a, b, c, d)` of `cPlBase.h`; in `pl03::change` by plain stores, 0, 2 and 3 first, then the members, m_Rno1 among them.
  Tables of member pointers: `static void (pl03::*R0Table[])() = { ... &pl03::R0_scenario }`, called `(this->*R0Table[m_Rno0])()`; index 4 is the virtual `R0_scenario`. In `pl00` the table is 0x3bd0b8.
- Flag words that the game loads with `lw`, not `lwu`, and tests twice: an `int` member with `flagTest(m, NO)`, set by `|= 1 << NO`, `&= ~(1 << NO)` (`li -2`). `pl00::m_PlFlag` (0x15F4) shows the same `lw`: try `int` there.
- Motions: `m_pData[no] + (u32)m_pData`, two after each other (motion, sequence), `SetMotion(this, DATA(3), DATA(4), blend, 0.0f, 0, 0)`.
- States that end: `if (moveMotion(this)) setRno(this, 0, 0, 0, 0); addNullSpeed_Rotation(1.0f); addNullSpeed(1.0f);`.
- A variable that the game sets in front of `switch (m_Rno2)` is declared with its value at the top of the function.

## `pl00`, read from `Move` (0x108ab0) and its neighbours, not written yet

- Input (names in `pl00.h`): 0x604 to 0x620 the two sticks (`Sys.m_Key`, direction by `capVu0Atan2(-x, y)`, power is the square, pushed over 100), 0x621 to 0x626 the buttons (a press counts for 3 frames),
  0x627, 0x628: the left stick pushed forward twice within 10 frames.
- 0x5D8: a number, 4 = another speed (0x15F0 is 0.7f, else 0.88f). 0x5F4 is set to 0 when 0x5F8 has run down. 0x5FC: frames, at the end the effects with 5 are removed (`KillEffect`). 0x600: 1.0f to 2.4f by the stage.
- 0x678: his `cDamageTake`, 0x67C, 0x680, 0x684 its shapes; they are off while 0x1603 is not 0. 0x5B0 to 0x5D4: five pairs of a damage unit and a number (GUESS: `cDamageGive` and its shape).
- 0x690: the nearest enemy (0x291010 of `g_EmManage`, first in front of him, then all around). 0x694: a `cEm00`.
- 0x6A8 `m_pPaper` (named hair before): `cSaveManager` keeps it as `isPaper`. The hair is 0x68C.
- 0x648, 0x1600 to 0x1603, 0x1616, 0x1618, 0x15D0: counters that run down by one in a frame. 0x15F8, 0x15FC: the game's own words are `CamDir` and `JoyDir`.
- 0x15F4 bits: 0x1000 the other figure is there (no walls), 0x2000 no walls, 0x80 no ground (a jump), 0x40000 one more bit in 0x258; every frame only 0xFE000076 stays.
- 0x1604 is taken from the speed of the fall 0x1608 while that is not 0. 0x630: the place before the last one.
- The constructor and `Initialize` are written: five `cDamageGive` with one shape each (`m_DmgGive`), the meshes of the hands (`m_pMeshGodHand`, `m_pMeshGodArm`, `m_pMeshHandR`, `m_pMeshHandL`).
- Groups of near-copies, not begun: 0x118b68 (0x119750, 0x118690, 0x119bf0, 0x118158, 0x1179c8, 0x1191a0), 0x111750 (0x112318, 0x111210, 0x1114b0, 0x1125a0, 0x1127f8, 0x113228, 0x1134c8).
