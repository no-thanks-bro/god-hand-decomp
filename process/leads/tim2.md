# tim2 (0x3090f8 to 0x30a298) and cIDParam (0x308f18)

- `cIDWork` has 0xAC bytes: 640 of them stand in `cIDManager` at this distance, and `allocWork`, `getIDWork` and `setWorkFromData` of the ID classes count with it. Its `initialize` clears
  `sizeof(cIDParam)` (0x2E0): the size of the wrong class, a mistake of the game. `include/cIDParam.h` has the members of both, read from `cIDBase` (0x2aa2d0 copies one into the other).
- `cIDParam` and `tim2` were one unit in the table; the subject changes at 0x3090f8, and only the second part uses `.rodata` (0x4501d0) and `.bss` (0x747ba0, `TexWork`, 250 of 0xB0 bytes). A guess, not proven.
- The four functions that are open are in `process/parked/tim2/`, with constants that belong to them: `CLUT_ADDR`, `TRANS_MAX = 0x80000`; the tags `DMA_NEXT = 0x20000000`, `DMA_REF_NEXT = 0x10000000`,
  `DMA_END = 0x70000000`, `VIF_FLUSH = 0x11000000`, `VIF_DIRECT = 0x50000000`. They need `eekernel.h`, `Sys.h`.
- `texture` (0x150c10) calls `Tim2Load` and `TexPackLoad` and uses `TexWork`.
