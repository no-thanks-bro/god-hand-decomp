# cOtTag (0x1f6ed8, 3,644 bytes): the action button (not begun; what the assembly shows)

- Classes: `cUnit` (0xC: flags 0x0, next 0x4, vtable 0x8) <- `cOtTag` (0x10, +0xC) and `cActionButtonUnit` (0x44, base `cOtTag`). `cActionButton g_ActBtn` (0x568288): `cOtTag m_Ot[16]` at 0x4, `cActionButtonUnit m_Unit[8]` at 0x104.
  Behind it three arrays of the file: `u32` 0x5685b0, `u16` 0x568650, `u8` 0x5686a0 (a command list: button, time, flag of each entry).
- `cActionButtonUnit`: 0xC 1 = ready, 0x10 function, 0x14 its argument, 0x18 priority, 0x1C `eActType` (0x31 none, 0x32 command list), 0x20 `eActBtnType`, 0x24 `eActFunc` (0 call, 1 as a task of the room, 2 `cSceAtUnit`, 3 command list), 0x28 matrix,
  0x2C result (0x1F none), `u16` 0x30, `s16` 0x32 timer, `u8` 0x34 number of entries, 0x35 step, 0x36 done, 0x38/0x3C/0x40 the three arrays.
- Functions: 0x1f6fa8 is the button pressed (`Sys` + 0x1a0, 64 bits), 0x1f7050 is the action allowed (`switch` on the type), 0x1f70c8 runs a command list, 0x1f7228 / 0x1f7ae8 / 0x1f72c0 reset one (the same inline body) or all,
  0x1f7360 move of the manager, 0x1f7680 shows the button (`Cockpit` + 0x1380), 0x1f7798 a free unit (`(flag & 0x201) == 1` is in use), 0x1f77d0 clears the list from the last entry to the first, 0x1f7800 adds to it, 0x1f7820 takes out.
- It needs the parts of `cCockpit` at 0xEA0 and 0x1380, `pl00::CkSubScreen`, `pl00::ckAtkActBtnEnable`, `cSceAtManager::SetDisable(u16)`.
