# cRoomSave and cSaveLoad (0x2be968 to 0x2bf874)

- Two files, both whole: `cRoomSave` and `cSaveLoad` (from 0x2bf130). Signs: two "bad_alloc" (0x44c188 was counted as a file without functions), and `.bss`: 0x5e8658 lies on 8, 0x5f38f0 on 16 with 8 bytes between.
  The constant of the mode is loaded first where a mode is started: `startMode(const int &mode)` around `setMode`.
- `.data` of `cSaveLoad` is the pointer `SaveLoad` (0x3c2648), `.bss` its object (0x5f38f0); `.bss` of `cRoomSave`: `g_RoomSave`, seven `ROOM_SAVE` (0x5e9cb8).
- `Sys.h`: `m_Flag594` is now `m_Flag58c[2]`, `m_StopFlag` an array of two words (`memset` and `memcpy` of 8 bytes at `Sys` + 0x5d8), `m_NextPos`, `m_NextAngY`, `m_NextRoomNo`.
- Arrays of flags: `bitCk`, `bitOn`, `bitOff` with a `u32 *` in `bit.h`; the test and the change both go over the address of the first word (`lui`, `addiu`, `lw 4(..)`).
- A copy of `Sys.m_StopFlag2` into a member is `memcpy(&a, &b, 4)`: with a plain assignment the address of `Sys` is loaded into a register first.
- `EM_SET` = the rows of the file with the enemies of a room ("EMS"), 0x40 bytes; 0x294b98 gives them to `cRoomSave::initEm`.
