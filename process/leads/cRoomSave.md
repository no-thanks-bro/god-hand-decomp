# cRoomSave: read, not written yet (0x2be968 to 0x2bf874)

- Three classes in the file: `cRoomJump` (one word, the address of its table; the constructor takes it from `Sys` + 0x5a4, 0x2be980 is the constructor with a `u32 *`), `cRoomSave`, `cSaveLoad` (0x7c bytes at least).
- `cRoomJump` table: number of rooms at 0, offset of the positions at 8, from 0x10 on for each room {`u16` room, `u8` number of positions, `u8` first position}; a position has 0x30 bytes: x, y, z, angle.
  0x2beaa8 finds the room's entry, 0x2beb00 the position. `setNextPos` writes `Sys` + 0x5c0 (position), 0x5d0 (angle), 0x5b4 (room), 0x5ba = 0; an angle outside of -pi to pi is taken as degrees.
- `cRoomSave`: seven `ROOM_SAVE` in a static array at 0x5e9cb8. 0x2bebc8 (`u16` room): looks for the room in `SceRoomTable` (rows of 0x14 bytes, number of the save at 2, 0xffff: `m_Local`, which is cleared) and sets `m_pSave`;
  save 0 is cleared unless `Sys` + 0x584 has 0x4000000. 0x2becb0 (`u64` name) marks an object as broken, 0x2bed08 asks for it, 0x2bed60 asks in another room of the same stage (`m_pSave` is put back behind it).
  0x2bedc8 and 0x2bedd8 set and get `m_EmNum`; 0x2bede8 (number, table with rows of 0x40 bytes) fills `m_Em`; 0x2bef08 (index) gives an `EM_SAVE *` or 0; 0x2bef60 (number of the enemy) the same, 0xff: 0.
- `cSaveLoad`: bytes at 0 to 3 = state and its steps (0 to 5, the switch in 0x2bf2d0: 0x2bf388 load, 0x2bf478 save, 0x2bf540, 0x2bf568 end with the door); 0x2bf170 clears them. 0x70 and 0x74 keep `Sys` + 0x5e0 and 0x5d8 (8 bytes)
  while it runs (0x2bf708, 0x2bf780, 0x2bf790, 0x2bf800). The object `D_005F38F0` has a `cIDBase` at 0x20, constructed at the start of the program (0x2bf820).
- The members of `Sys` that this file needs (0x584 to 0x5ec) are not all declared in `Sys.h`.
