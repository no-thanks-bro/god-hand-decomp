/* 42%, 647 of 659 instructions; written once, only the start was compared. Includes: cObj, display, gp, packet. s_CenterQ (0x61b640) stands in front of s_IsReady (0x61b644) in .bss.
   Open: the numbers 0.0f and 1.0f of pos[] stay in $f24 and $f25 for the whole function (ours writes `sw $zero`), and m_Zoom and -m_Zoom are taken before the loop over the corners:
   0.0f must be a value that is used again. pos[] lies at 0x40, center takes its first 16 bytes, s[] 0x50, color 0x70, t[] 0x80. Next: pos[] as f32 values through an inline
   setter or a macro with parameters, zoom in a local. The same packet is in esp18. */
static f32 s_CenterQ; /* 1 / w of the center */
/* the corners in the order of a fan */
static int s_FanOrder[5] = {0, 1, 3, 2, 0};

void esp07::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (!s_IsReady) {
        return;
    }
    for (int i = m_Num - 1; i >= 0; i--) {
        PACKET_HEAD *pPacket = (PACKET_HEAD *)Gp_alloc(0x1D0);
        if (!pPacket) {
            return;
        }
        sceVu0IVECTOR corner[4];
        {
            sceVu0FVECTOR pos[4];
            pos[0][0] = 0.0f;
            pos[1][0] = DISPLAY_WF;
            pos[2][0] = 0.0f;
            pos[3][0] = DISPLAY_WF;
            pos[0][1] = 0.0f;
            pos[1][1] = 0.0f;
            pos[2][1] = DISPLAY_HF;
            pos[3][1] = DISPLAY_HF;
            pos[0][2] = pos[1][2] = pos[2][2] = pos[3][2] = 0.0f;
            pos[0][3] = pos[1][3] = pos[2][3] = pos[3][3] = 1.0f;
            for (int j = 0; j < 4; j++) {
                corner[j][0] = (int)(pos[j][0] * 16.0f) + ((0x800 - DISPLAY_W / 2) << 4);
                corner[j][1] = (int)(pos[j][1] * 16.0f) + (DISPLAY_TOP << 4);
                corner[j][2] = 0xFFF00;
                corner[j][3] = 1;
            }
        }
        g_EspCornerQ[0] = g_EspCornerQ[1] = g_EspCornerQ[2] = g_EspCornerQ[3] = 1.0f;
        sceVu0IVECTOR center;
        center[0] = (int)(m_CenterX * 16.0f) + ((0x800 - DISPLAY_W / 2) << 4);
        center[1] = (int)(m_CenterY * 16.0f) + (DISPLAY_TOP << 4);
        center[2] = 0xFFF00;
        center[3] = 1;
        s_CenterQ = 1.0f;
        f32 s[5];
        f32 t[5];
        f32 rateY = DISPLAY_HF / (f32)DISPLAY_TEX_H;
        s[0] = m_Zoom + (f32)((corner[0][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[0] = m_Zoom + (f32)((corner[0][1] >> 4) - 0x800 + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        s[1] = -m_Zoom + (f32)((corner[1][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[1] = m_Zoom + (f32)((corner[1][1] >> 4) - 0x800 + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        s[2] = m_Zoom + (f32)((corner[2][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[2] = -m_Zoom + (f32)((corner[2][1] >> 4) - 0x800 + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        s[3] = -m_Zoom + (f32)((corner[3][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[3] = -m_Zoom + (f32)((corner[3][1] >> 4) - 0x800 + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        s[4] = (f32)((center[0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[4] = (f32)((center[1] >> 4) - 0x800 + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        if (Sys.m_Unknown578 == 1 && i == 0) {
            f32 rateX = (f32)DISPLAY_TEX_W / 512.0f;
            s[0] = m_Zoom + (f32)((corner[0][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[0] = m_Zoom + (f32)((corner[0][1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[1] = -m_Zoom + (f32)((corner[1][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[1] = m_Zoom + (f32)((corner[1][1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[2] = m_Zoom + (f32)((corner[2][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[2] = -m_Zoom + (f32)((corner[2][1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[3] = -m_Zoom + (f32)((corner[3][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[3] = -m_Zoom + (f32)((corner[3][1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[4] = (f32)((center[0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[4] = (f32)((center[1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        }
        f32 rate = 1.0f;
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        color.a *= rate;
        color.a *= getNearRate();
        int r = (u8)(int)color.r;
        int g = (u8)(int)color.g;
        int b = (u8)(int)color.b;
        int a = (u8)(int)color.a;
        pPacket->dma = DMA_TAG_CNT | 0x1C;
        pPacket->vif[1] = VIF1_DIRECT | 0x1C;
        pPacket->vif[0] = VIF1_NOP;
        g_pEspGifTag = 0;
        u64 *pReg = &pPacket->gif;
        putGifTag(pReg, SCE_GIF_SET_TAG(27, 1, 1, SCE_GS_PRIM_TRIFAN | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
        putPacketReg(pReg, 0, SCE_GS_CLAMP_1);
        putPacketReg(pReg, SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
        bool isMasked = isFlagClear(m_Flag, 0x80000);
        putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, isMasked), SCE_GS_ZBUF_1);
        putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000), SCE_GS_FRAME_1);
        putPacketReg(pReg, SCE_GS_SET_TEXA(0x80, 0, 0), SCE_GS_TEXA);
        setAlphaReg((PACKET_REG *)pReg);
        pReg += 2;
        if (i == 0) {
            putPacketReg(pReg, SCE_GS_SET_TEX0(0, DISPLAY_TEX_W / 64, SCE_GS_PSMCT24, 9, 9, 1, 0, 0, 0, 0, 0, 1), SCE_GS_TEX0_1);
        } else {
            putPacketReg(pReg, SCE_GS_SET_TEX0(0x3C00, 4, SCE_GS_PSMCT24, 8, 8, 1, 0, 0, 0, 0, 0, 1), SCE_GS_TEX0_1);
        }
        putPacketSt(pReg, s[4] * s_CenterQ, t[4] * s_CenterQ);
        putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&s_CenterQ), SCE_GS_RGBAQ);
        putPacketReg(pReg, SCE_GS_SET_XYZ(center[0], center[1], center[2] >> 4), SCE_GS_XYZ2);
        for (u32 j = 0; j < 5; j++) {
            int no = s_FanOrder[j];
            putPacketSt(pReg, s[no] * g_EspCornerQ[no], t[no] * g_EspCornerQ[no]);
            putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[no]), SCE_GS_RGBAQ);
            putPacketReg(pReg, SCE_GS_SET_XYZ(corner[no][0], corner[no][1], corner[no][2] >> 4), SCE_GS_XYZ2);
        }
        putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, 0), SCE_GS_ZBUF_1);
        putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
        addOt(1, pPacket, 0, 1, 1);
    }
}
