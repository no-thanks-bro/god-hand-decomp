# tim2 (0x3090f8 to 0x30a298) and cIDParam (0x308f18)

- `cIDWork` has 0xAC bytes: 640 of them stand in `cIDManager` at this distance, and `allocWork`, `getIDWork` and `setWorkFromData` of the ID classes count with it. Its `initialize` clears
  `sizeof(cIDParam)` (0x2E0): the size of the wrong class, a mistake of the game. `include/cIDParam.h` has the members of both, read from `cIDBase` (0x2aa2d0 copies one into the other).
- `cIDParam` and `tim2` were one unit in the table; the subject changes at 0x3090f8, and only the second part uses `.rodata` (0x4501d0) and `.bss` (0x747ba0, `TexWork`, 250 of 0xB0 bytes). A guess, not proven.
- One function is open, in `process/parked/tim2/`: `TexPackLoad` (76%, only order and registers).
- `Tim2LoadClut`: the palette is a `u128 *`, `pClut += size / 16`: that division leaves the copy `daddu $s5,$v0` in front of the loop.
- `Tim2LoadTexture`: `line = 0;` in the default case, which nobody reads, gives the image its saved register; a 32-bit `y`; `p += 2` behind every register, the last too; the changes for the next part stand behind `sceDmaSend`.
- `texture` (0x150c10) calls `Tim2Load` and `TexPackLoad` and uses `TexWork`.
