# bg_mode (0x30e5c0 to 0x30ecf8)

- `Set_bg_mode` matches. It changes the length of the two packets in `Sys.m_DBuff` (`sceGsDBuffDc`, 0x220): 16 registers, or 22 with the clearing.
- 0x30e660 (1,688 bytes, no caller found) is the game's own version of `sceGsExecStoreImage(sceGsStoreImage *, u128 *)`: its messages have that name, the library's own copy is at 0x3958d8 (1,680).
  Arguments: the packet (BITBLTBUF at 0x20, TRXREG at 0x40), the destination. The `switch` over the pixel format has 59 cases (PSMCT32 0, CT24 1, CT16 2 and 10, T8 0x13 and 0x1b,
  T4 0x14 and 0x24; the rest of the table was not read) and gives whole blocks of 8 quadwords (s4), quadwords (s3), bytes (s2) and quadwords to throw away (s5).
  One time-out counter (s0, limit 0x1000000) for all loops; the end of three loops is shared: every loop prints and leaves with -1.
  0x3964a0 and 0x396008 read and set the mask of the interrupts (`sceGsGetIMR`, `sceGsPutIMR` by their use). The quadword at 0x3c3ce0 (0x06000000, 0, 0, 0) goes to the FIFO of VIF1.
