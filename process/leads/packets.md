# Drawing packets: which instructions belong to which call

Header `include/packet.h` (with the `SCE_...` names of `libgraph.h`). Models: `cFont::setColor` (`src/cGame.cpp`), `Gp_init_kage` (`src/cSubScr.cpp`), both match. No assembly was needed for them.
Not tried yet: a head like that of `espStrip` below.

| instructions | source |
| --- | --- |
| `lui 0x1000; ori n; sd 0x0` + `lui 0x1100; sw 0x8` + `lui 0x5000; ori n; sw 0xC` | `head.setDma(n)`: n quadwords behind the first one |
| `ori 0x8000 (or 0x8172, 0x8106, ...); dsll32 13 or 14; ori 0x8000 + nloop; sd 0x10` + `li 0xE; sd 0x18` | `head.setGif(SCE_GIF_SET_TAG(nloop, 1, pre, prim, SCE_GIF_PACKED, nreg), SCE_GIF_PACKED_AD)` |
| the same, second half `0xEEE` | nreg 3, nloop 1: three registers behind it |
| `li no; sd 0x8(reg)` with `sd 0x0(reg)` | `reg.set(SCE_GS_SET_...(...), SCE_GS_...)` |
| `lui 0x3F80; mtc1; mfc1; dsll32 0; or` | `f32 q = 1.0f;` and `*(u32 *)&q` as the last value of `SCE_GS_SET_RGBAQ` |
| `andi 0xFF; dsll 8 / 16 / 24; or` | the four colours of `SCE_GS_SET_RGBAQ` |
| `sw / swc1 0x0; sw / swc1 0x4; li 2; sd 0x8` | `st.s = ..; reg.st.t = ..; reg.st.addr = SCE_GS_ST;`: written out. In an inline function of the register the loop gets another base address (81% for 100%) |

- The packet of a strip is `ESP_STRIP_PACKET` (`espStrip.h`), its points `point[i].side[0 or 1].st / .xyz`; `esp32::setup` matches with it. `esp09::setup` (0x2ebf98) has the same loop without the second row: copy it.
- `sd data; load of the pointer again; sd addr`: `m_pPacket[0]->rgbaq.data = ..; m_pPacket[0]->rgbaq.addr = ..`, written out; `set()` gives the number first and one load. A constant q is `PACKET_Q_ONE`.
- Tag `0x8172 << 45`: strip of triangles, IIP, TME, ABE, PRE, nreg 1. `0x8000 << 45`: no PRE, nreg 1.
- A loop over the points: `QUAD &quad = p->quad[i];`. A pointer that is counted up gives other registers.
- ZBUF with `0x3A` in bits 24 on = `SCE_GS_PSMZ16S`; the effects have `0x0A` there.
- Next small ones, not begun: 0x1509a0 (`texture`, 260 bytes, a loop of 0x280 passes), 0x15e510, 0x15e708, 0x15e8b8 (`Quaternion_2`), 0x154da0 (`IK`). `Gp_draw_line` (0x15b138) returns its packet, also NULL; `gp.h` has `void` for this family where it is declared: check the others.

## The strip of `espStrip` (0x2edf70, 0x2ec398; filled in by the `setup` of `esp31`, `esp32`): read, not written

- Head, offsets from the start: 0x00 tag and `VIF1_DIRECT` with qwc made from the byte size (`srl 4; addiu -1`), `vif[0]` is 0 here, not `VIF1_FLUSH`; 0x10 GIF tag, nloop 7, its registers written as two words (0xE, 0);
  0x20 TEST_1 (0x5000D, with `m_Flag` 0x1000 0x3000D), 0x30 ALPHA_1 by 0x3002b0 (`m_BlendId`), 0x40 CLAMP_1 0, 0x50 TEX0_1 from `cVram_work` (0x151398 the number, 0x151368 the value), 0x60 RGBAQ,
  0x70 ZBUF_1 (0xA0000F8, zmsk = `m_Flag` 0x80000 not set), 0x80 FRAME_1 (0x70, width of `DISPLAY_W` / 64, mask 0xFF000000 without flag 0x1000 of the data), 0x90 second GIF tag.
- From 0xA0 0x40 bytes for each point: ST, XYZ, ST, XYZ (with flag 8 of `field_0x2e0` 0x60 for each). Behind the points ZBUF_1 and FRAME_1 again. Size: `num * 0x40 + 0xF0` (0x60 with flag 8), two of them, 0x2ebd10.
- 0x2ff748 puts it into the list, by `m_Flag` and 0x101.
- `esp31`, `esp32` `setup` set in both packets of `m_pPacket`: RGBAQ (0x80, 0x80, 0x80, 0x80, 1.0f) at 0x60, then s and t of each point (`m_Flag` 0x10000000 turns s, 0x08000000 t), member by member through `m_pPacket[0]` and `[1]`.
- `esp19` has no packet: 0x2f1758 reads the depth buffer back (`sceGsSetDefStoreImage`) and compares a few places around the light; its `Trans` (0x2f1750) is empty.
