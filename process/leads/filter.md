# `classCFILTER_TAG` (0x299320 to 0x2a4970): the filters of the screen

- Packet: `beginGif(eop, regs)`, `addReg(register, value)` for each register, `endGif()`; `flush()` hangs it into the list. All values are the macros of `libgraph.h`, written out with
  `DISPLAY_W / 64` and so on, no shifts by hand; the model is `copySmall`, `blendSmall`. All registers are those of the second context (`_2`).
- A picture is drawn in strips: `for (int i = 0; i < DISPLAY_W / 64; i++)` with SCISSOR `i * 64, i * 64 + 63`, UV, XYZ3, UV, XYZ2. Names of the sizes and places in `display.h`.
- m2c's constants are fields of one macro: TEX0 with `0x27A01F00`: tw 9, psm 0x3A, tbp 0x1F00; `0x25B00000 | 0x800E8C00 << 24`: tw 9, psm 0x1B, cbp 0x1C04, tcc 1, tfx 1, cld 1 (`0x8800`: tcc 0); `0x24200000`: psm 2;
  FRAME with `((0xFFFC << 20) | 0x8000) << 10`: psm 2, mask 0x3FFF;
  `0x0A0000F8` ZBUF (0xF8, 0xA), `-1 << 56` the mask 0xFF000000 of FRAME, `0x80008` a UV of half a point.
- `loadClut`: loops with two counters, `int num = 256; for (int i = 0; num; i++, num--)`.
- **Solved, the start of every filter:** `cSys *pSys = &Sys; u32 frame; u32 disp; if (pSys->m_FrameNo & 1) { frame = 0xE00; disp = 0; } else { the same }`. Both arms hold the same numbers, so the
  compiler joins them last and never knows the number (0xE00 in a saved register or on the stack; the load of `Sys` + 0x210 is still there in five filters). `frame`: the picture that is drawn; `disp`: the one that is shown (TEX0 with
  `DISPLAY_TEX_W / 64`). Order: `frame`, then `disp`, and through `pSys` (0x29da70 needs it). Only `frame` where `disp` has no use. The `if` can stand behind other statements (0x2a1bf8: behind the points, Filter_main: behind the return).
- A global read again behind a store to a member: `DisplayW()`, `DisplayTexTw()`, `FilterAddr()` of `display.h` (0x2a1bf8). RGBAQ with 1.0f: `f32 q = 1.0f;` directly in front of it, `*(u32 *)&q`.
- All `DISPLAY_...` and `FILTER_...`, `DISPLAY_TOP`, `DISPLAY_TOPF`, `DISPLAY_SCALE_Y`, `EventConfig` and `cFilter_tag` are defined in this file: 0x2a48a8 is what their initialisers and the constructor of `cFilter_tag` give.
- 0x2a38e8 and 0x2a3930: a matrix by a vector with `vclipw` and `cfc2`, no C++.
- `m_Work.field_0x000`, the filters that are on: 0x2 0x29ac10, 0x8 0x29e8e0, 0x10 0x29e2c0, 0x20 0x29bab8, 0x40 0x29ce70 (red, green and blue by a palette, one after the other), 0x80 0x29da70, 0x100 after-image,
  0x400 0x2a1bf8, 0x4000 0x2a39a8; with 0x1000 most of them are off. `m_Flag`: 1 0x2a0c60, 2 0x2a10e8, 4 0x2a1640.
- `makeClut` 0x2a2ed0 (`CLUT_COLOR_SET_WORK *`, `u32 *pClut`, mode, colour) makes a palette from the points, `sortPoint` first; the places are raised to a power when mode is 1.
- The pattern for the others: 0x29e2c0, 0x29ce70 in the source.
- **`-mvu0-use-vf0-vf15`** is set for all C++ files now (`vu0_option.md`): `clearSmall`, `drawCrossBlur` and a new `Fil_clut_set` match.
- All functions of the file match. `makeClut`: `int r, g, b` hold the differences first, then the colours (the same variables), and are shifted and masked in statements of their own; the count goes into a float before the divisions.
- **`drawDepthBlur`, `drawDepthBlur2` (solved):** `sw $zero, 0x400($sp)` that nobody reads was `if (pSys->m_Field) { half = 0; } else { half = 0; }`, added to the XYOFFSET of the fourth pass: two equal sets of a constant,
  the uses vanish (the compiler knows the bits of the value), the set stays.
- The palette by the distance (`Fil_clut_set`, 100%): the game calculates a number from the unsigned `alpha` in floats and does not use it. The conversion leaves the branch on `alpha`, the dead rest lengthens the loop: 74 to 76
  instructions in the second pass, without `128.0f` in it (it would be loaded there). `drawDepthBlur` has the same formula.
- 0x1ee9a0 was not looked at.
- Constants of calls stand in registers only when they are written as arguments (`powf(0.95f, 4.0f)`), not behind the parameter of an inline function: then a macro.
- `f32 q = 1.0f;` can stand at the top of the function (0x29ac10, 0x29bab8).
- TEX0 fields in the drafts: `(0x800E << 22 | 0x8C00) << 24`: tcc 1, tfx 1, cbp 0x1C04, cld 1; `(0x8100 << 27 | 0xC000) << 20`: tcc 1, tfx 1, csm 1, cld 2; with 0x8000 at the end: tcc 0. ALPHA 0x44: (0, 1, 0, 1), 0x89: (1, 2, 0, 2),
  0x2A: (2, 2, 2, 0), 0x68: (0, 2, 2, 1). FRAME mask `-1 << 40`: 0xFFFFFF00, `0x807F8000 << 17`: 0xFFFF00FF, `0xFF00FFFF << 32`: blue.
- The palettes of the filters: 0x3c1200 (`m_Flag` 4), 0x3c1b00 (`m_Flag` 1), 0x5a0780 (what 0x2a2ed0 makes for 0x29ce70 and 0x2a1bf8), 0x4a6100, 0x4a6500 (0x299de0).
- 0x2a1bf8 first sets `m_Work.field_0x208` (four points; other colours with 0x1000), as `roomInit` does.
- `cEventConfig` is a file of its own (0x299320, `.data` 0x3c0550, `.bss` 0x586b30): the `.data` of the filters is aligned to 128 and begins with `DISPLAY_W` (0x3c1180). `Font` and its object (0x3c2380, 0x5a0c00) are in `cFont`.
