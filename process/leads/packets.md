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

## The strip of `espStrip`

- Read completely and written: `process/parked/espStrip/Trans__8espStrip.cpp` (66%, what is open stands at its head); `TransSmooth` is the same with `getSmoothPoint`. Types in `espStrip.h`.
- `m_StripFlag`: 1 more than one picture, 2 thin ends, 4 a second row of points, 8 a colour for each corner (`m_pColorPacket`). `m_DivNum` other than 1: `TransSmooth`.
- Helpers that all effects with a packet use, all found here: `setAlphaReg`, `addOt` (`espWork.h`), `cVram::load` / `getTex0` (`texture.h`), `getTex0Size` (0x2d5080), `ESP_COLOR::operator*` and `clamp` (`espSys.h`), `cModel::getAlpha`.
- The words of the first quadword are written VIF1_NOP first; the second half of the GIF tag as two words. `if (flag) data = A; else data = B;` then `addr`: both arms written out. `if (x < 3) type = 1; else type = 2;` gives `slti; movn`.
- A test on a flag that goes into a register or stays in a variable (`sltu`, `sltiu`) is a `bool` variable.
- Depth in the list: `z = (int)w` of the first point on the screen (at least 1) + 50.
- `esp19` has no packet: 0x2f1758 reads the depth buffer back (`sceGsSetDefStoreImage`) and compares a few places around the light; its `Trans` (0x2f1750) is empty.
