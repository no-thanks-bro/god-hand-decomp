/* This text gives 89.83%, 91.74% with the four first statements of PUT_QUAD in the order tex0, prim, tag, regs; 472 of 472, with the option -mvu0-use-vf0-vf15. The two inline lines below are part of it; before it can stand in src/esp06.cpp, see whether copyScreen and drawGlow match with calcTexel too.
 * Left: only the order of the constants at the top of PUT_QUAD, and what follows from it. The game makes in the first loop: VIF code ($a0), tag ($v0), regs ($v1), prim ($a0), then stores tag, regs, prim, tex0;
 * in the second loop: VIF code ($a0), regs ($v1), tag ($v0), prim ($a0), stores prim, regs, tag, tex0. Everything about u0, u1 is right now.
 * Measured: the order of the four first statements of the quad decides: as written (tag, regs, prim, tex0) 89.83%; tex0, prim, tag, regs 91.74%; prim, tag, regs, tex0 91.31%; tag, prim, regs, tex0 91.10%. `p +=` further down: worse (86 to 40%).
 * rgbaq or the uv lines further up: worse. Next: the VIF code and the 0 in front of it in another form (one macro for both), then the 24 orders again.
 * Excluded: other order of the declarations and assignments of u0, u1; u16 for them.
 * Proved: `scale` in front of Gp_alloc ($f20), pTop behind the test, one `i` for both loops (the second one counts up), x1 before the `if`. */
inline int calcTexel(int x) { return x * 16 + 8; }
#undef TEXEL_UV
#define TEXEL_UV(u, v) SCE_GS_SET_UV(calcTexel(u), calcTexel(v))
void esp06::blur(int no, u32 dst, u32 src, int isX, int isY) {
    int i;
    f32 scale = 256.0f;
    u64 *p = (u64 *)Gp_alloc(0x1050);
    if (p == 0) {
        return;
    }
    u64 *pTop = p;
    GLOW_QUAD *pQuad;
    GLOW_END *pEnd;
    PUT_START(p, 4);
    PUT_REG(p, SCE_GS_SET_FRAME(dst >> 5, GLOW_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
    PUT_REG(p, SCE_GS_SET_ZBUF(GLOW_ZBUF, SCE_GS_PSMZ16S, 1), SCE_GS_ZBUF_1);
    PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    PUT_REG(p, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_1);
    if (isX) {
        for (i = 0; i < 25; i++) {
            int x0 = s_Offset[i];
            int x1 = x0 + (GLOW_W - 1);
            int u0;
            int u1;
            if (x0 < 0) {
                u0 = -x0;
                u1 = GLOW_W - 1;
                x0 = 0;
            } else {
                u0 = 0;
                u1 = GLOW_W - 1 - x0;
                x1 = GLOW_W - 1;
            }
            PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(src, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), x0, 0, x1, GLOW_H, u0, 0, u1, GLOW_H,
                    (int)(s_Weight[i] * scale), (int)(s_Weight[i] * scale), (int)(s_Weight[i] * scale));
        }
    } else if (isY) {
        for (i = 0; i < 25; i++) {
            int y0 = s_Offset[i];
            int y1 = y0 + GLOW_H;
            int v0;
            int v1;
            if (y0 < 0) {
                v0 = -y0;
                v1 = GLOW_H;
                y0 = 0;
            } else {
                v0 = 0;
                v1 = GLOW_H - y0;
                y1 = GLOW_H;
            }
            PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(src, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), 0, y0, GLOW_W - 1, y1, 0, v0, GLOW_W - 1, v1,
                    (int)(s_Weight[i] * scale), (int)(s_Weight[i] * scale), (int)(s_Weight[i] * scale));
        }
    }
    PUT_RESTORE(p);
    *(u16 *)pTop = (((int)p - (int)pTop) >> 4) - 1;
    OtManager.add(OT_TYPE_4, no, pTop, 0);
}
