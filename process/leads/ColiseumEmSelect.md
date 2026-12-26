# ColiseumEmSelect (0x1f3580, 9,364 bytes): the list of the battles of the arena (read, not begun)

- Size 0x37E0: `DogRace` (0x6280, made by `R000Init`) holds it at 0x2A10 and the `JukeBox` at 0x61F0. 0x0 to 0x54 cleared by the constructor; 0x4 number of the function for `Main` (table of pointers to members, 0x3bf0a8), 0x8 its step, 0xC;
  0x54 flags (1: left without a battle, 2: a fade was started). 0x60 the class of its parts (0x3748 bytes): `int` 0x0, `cIDBase` 0x10, `CustomIDWork` [111] 0x60.
- 0x37A8 `COLISEUM_ENTRY` (a copy of the chosen one, 0x28 bytes), 0x37D0 `s16` chosen battle, 0x37D2 line of the cursor (0 to 6), 0x37D4 the battle in the first line, 0x37D6 number of battles (50; 51 with bit 0x800000 of `CORE_SAVE::m_Flag`), 0x37D8 the file "idcolosseum" (`eIdData` 0x15).
- `COLISEUM_ENTRY`: `s16` number, `u16` 0x2 room of the battle (0x40 to 0x4F: `switch` of 0x1f3df0, where the player appears), `u16` 0x4 stage that must be cleared, `u8` 0x6 goes to `g_EmManage` + 0x5B4, `s16` 0x8, `s16` 0xA, `u32` 0xC, `u32` 0x10 (prize, 0 when it was won),
  `s16` 0x14 / 0x16 vital items (-1: vital of the player) / vital, `s16` 0x18 tension items, `f32` 0x1C gauge, `s16` 0x20 reel items, `u8` 0x22. The table is 0x3BE8B0 (part of `ColiseumBattle`).
- Methods: 0x1f38a0 release, 0x1f3930 choose, 0x1f3d38 leave, 0x1f3df0 begin the battle, 0x1f4068 (line, entry, on) shows a line, 0x1f4248 shows what the player has in it, 0x1f4428 (0 in, 1 out) begins a fade, 0x1f44e0 ends it,
  0x1f4530 (number, stage) the battle is open. 0x1f3930 calls it with `lh`, `lhu`.
- Class of the parts: 0x1f45d8 constructor, 0x1f4648 initialize, 0x1f46e0 release, 0x1f4700 move, 0x1f4758 draw, 0x1f4778 (no, on; 0x6F: all) `SetDisp`, 0x1f4840 the first picture, 0x1f4928 (on) shows 0x50 to 0x60, 0x1f4b78 gold,
  0x1f4b98 / 0x1f4c40 / 0x1f4ca8 / 0x1f4ff0 / 0x1f5098 / 0x1f50a0 / 0x1f5210 / 0x1f5278 one column of a line each, 0x1f52a0 cursor, 0x1f53a8 / 0x1f5478 / 0x1f5510 / 0x1f55c0 the bar beside the list, 0x1f5650 the state of the player.
- `cCoreSave`: 0x1fc4d0 (number) gives whether the battle was won (its prize is then 0); 0x1fc518 (number) is called when one is chosen.
- `cIDBase::showFamily(no)` / `hideFamily(no)`: two small inline functions inside each other; without them the scheduler moves instructions in a short loop.
