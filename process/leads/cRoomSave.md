# cRoomSave (0x2be968 to 0x2bf874)

- 39 of 41 functions match. Open: `initEm__9cRoomSaveUiPC6EM_SET`, `loadWait__9cSaveLoad` (process/parked/cRoomSave).
- Measured again with `-g` and the one-byte `bool`: `initEm` 80 to 85%, `loadWait` 95.45% (`flagTest` gives the right test, only `$v0` and `$v1` of the two constants are exchanged).
- `.data` of the file is the pointer `SaveLoad` (0x3c2648); `.bss`: `g_RoomSave`, seven `ROOM_SAVE` (0x5e9cb8), the `cSaveLoad` (0x5f38f0).
- `Sys.h`: `m_Flag594` is now `m_Flag58c[2]`, `m_StopFlag` an array of two words (`memset` and `memcpy` of 8 bytes at `Sys` + 0x5d8), `m_NextPos`, `m_NextAngY`, `m_NextRoomNo`.
- Arrays of flags: `bitCk`, `bitOn`, `bitOff` with a `u32 *` in `bit.h`; the test and the change both go over the address of the first word (`lui`, `addiu`, `lw 4(..)`).
- A copy of `Sys.m_StopFlag2` into a member is `memcpy(&a, &b, 4)`: with a plain assignment the address of `Sys` is loaded into a register first.
- `EM_SET` = the rows of the file with the enemies of a room ("EMS"), 0x40 bytes; 0x294b98 gives them to `cRoomSave::initEm`.
