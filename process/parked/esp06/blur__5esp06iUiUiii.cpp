/* 92.37%, 472 of 472, with PUT_QUAD of src/esp06.cpp in the order tex0, prim, tag, regs (in the order of the file: 90.25%). No calcTexel is needed any more.
 * Found: x0, x1, u0, u1 of the second loop (and y0, y1, v0, v1 of the first one) are variables, not numbers: `or` has its operands the right way round then.
 * Left: only which constants of PUT_QUAD the second run of the loop pass takes out (they find no register and are made again: `loops.py`, the last two loops it prints).
 *   T is 158 and falls by 3 for each one that goes out, in the order 112 / 127, VIF code, then as in the text of PUT_QUAD. The game: VIF code out ($a0), tag and regs stay ($v0, $v1), prim ($a0) out or the last one that stays.
 *   Either prim comes first in the text and both loops have 150 to 152 instructions there, or (more natural: tag, regs, prim as in the file) nothing or only the VIF code goes out: 153 to 155, or 156 and more.
 *   Ours: second loop 151, first loop 148. `s_Weight[i] * scale` given as f32 in place of int: one more in both. Numbers in place of v0, v1 in the first loop: 150, but `or` is wrong there again.
 *   So a few instructions are missing in the loop that are gone at the end. No difference: u8 / s16 / u16 locals for the coordinates, u32 i, GLOW_W written in another way, the colour in a local in the macro (that one adds one, but tex0 loses its place on the stack: 45%);
 *   an inline function that returns p: 153 and 150, but 463 instructions (51%); RGBAQ written out four times: 536.
 * Next: the same as an inline function with p by reference or the VIF code outside of it; ZBUF or DISPLAY read in another way inside of SCREEN_XYZ.
 * Proved: `scale` in front of Gp_alloc ($f20), pTop behind the test, one `i` for both loops (the second one counts up), x1 before the `if`. */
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
            int y0 = 0;
            int y1 = GLOW_H;
            int v0 = 0;
            int v1 = GLOW_H;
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
            PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(src, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), x0, y0, x1, y1, u0, v0, u1, v1,
                    s_Weight[i] * scale, s_Weight[i] * scale, s_Weight[i] * scale);
        }
    } else if (isY) {
        for (i = 0; i < 25; i++) {
            int x0 = 0;
            int x1 = GLOW_W - 1;
            int u0 = 0;
            int u1 = GLOW_W - 1;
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
            PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(src, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), x0, y0, x1, y1, u0, v0, u1, v1,
                    s_Weight[i] * scale, s_Weight[i] * scale, s_Weight[i] * scale);
        }
    }
    PUT_RESTORE(p);
    *(u16 *)pTop = (((int)p - (int)pTop) >> 4) - 1;
    OtManager.add(OT_TYPE_4, no, pTop, 0);
}
