# bg_mode (0x30e5c0 to 0x30ecf8)

Complete. `Set_bg_mode` changes the length of the two packets in `Sys.m_DBuff` (`sceGsDBuffDc`, 0x220): 16 registers, or 22 with the clearing.
`execStoreImage` (no caller found) is the game's own form of `sceGsExecStoreImage`. What it needed: `scePrintf` gives nothing (`void`; with `int` the registers of the blocks behind a call differ);
a constant 0xFFFFFFF8, not `~7` (`lui; ori` in place of `addiu -8`); one variable of the function for a number that each `case` computes anew.
