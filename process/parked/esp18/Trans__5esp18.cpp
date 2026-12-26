/* 64%, 925 of 941 instructions. Includes: cCamera, cObj, display, fpu, gp, mtx, packet. Needs the helper of process/leads/asm_abs.md in fpuAbs: with the loop one `nop` too many.
   The way to the matrix (three arms) is right, it is the one of esp08::calcPoint. Open: the frame is 0x20 too small: z stays in $s7, in the game on the stack (0x170), and so does `edge` (0x180);
   $s7 holds the -1 of DISPLAY_W / 64, $s6 $s2 $s5 $fp r g b a. The colours are cut to 8 bits again at each use, so they are u8. Not looked at yet: everything behind the matrix.
   Next: more values that live over the call of setAlphaReg, or z used later. */
static f32 s_CenterQ; /* 1 / w of the center */
/* the corners in the order of a fan */
static int s_FanOrder[5] = {0, 1, 3, 2, 0};

void esp18::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT && !isFlag(FLAG_OWN_ALPHA)) {
        return;
    }
    PACKET_HEAD *pPacket = (PACKET_HEAD *)Gp_alloc(0x1D0);
    if (!pPacket) {
        return;
    }
    sceVu0IVECTOR corner[4];
    sceVu0IVECTOR center;
    int z;
    if (!(m_Flag & FLAG_DEPTH)) {
        calcCornerFlat(corner);
        z = 1;
    } else {
        z = calcCorner(corner);
        if (z < 0) {
            return;
        }
    }
    f32 rate = 1.0f;
    int end = (m_NearFade + m_FadeWidth) * 2;
    int start;
    if (m_NearFade) {
        start = m_NearFade * 2;
        if (z < start) {
            return;
        }
        if (z < end) {
            rate = (f32)(z - start) / (f32)(m_FadeWidth * 2);
        }
    }
    start = (m_FarFade - m_FadeWidth) * 2;
    if (m_FarFade) {
        end = m_FarFade * 2;
        if (z > end) {
            return;
        }
        if (z > start) {
            rate = fpuAbs(z - end) / (m_FadeWidth * 2);
        }
    }
    if (m_VanishFrame) {
        rate *= (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
    }
    if (isControlled() == 1 && (m_pControl->m_Flag >> 1) & 1) {
        rate *= m_pControl->m_Alpha;
    }
    if (!(m_Flag & FLAG_DEPTH)) {
        sceVu0FVECTOR pos;
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        cMatrix mtx;
        MtxCopy(mtx, getLocalMatrix());
        sceVu0ApplyMatrix(pos, mtx, pos);
        center[0] = (int)(pos[0] * 16.0f) + ((0x800 - DISPLAY_W / 2) << 4);
        center[1] = (int)(pos[1] * 16.0f) + (DISPLAY_TOP << 4);
        center[2] = 0xFFF00;
        center[3] = 1;
        s_CenterQ = 1.0f;
    } else {
        cMatrix mtx;
        MtxCopy(mtx, CamWork()->m_ProjMtx);
        if (checkFlag(FLAG_CAMERA_ROT) && checkFlag(FLAG_KEEP_ROT) && checkFlag(FLAG_FACE_CAMERA)) {
            cMatrix local;
            cMatrix view;
            MtxCopy(view, CamWork()->m_ViewMtx);
            cVec pos = getWorldTranslation();
            pos *= view;
            MtxCopy(local, getLocalMatrix());
            MtxSetTrans(local, pos);
            MtxMultiply(mtx, mtx, local);
        } else if (m_Flag & FLAG_KEEP_ROT) {
            cMatrix local;
            cMatrix world;
            cMatrix view;
            MtxCopy(view, CamWork()->m_ViewMtx);
            cVec pos = getWorldTranslation();
            pos *= view;
            MtxCopy(world, getLocalMatrix());
            cVec rot = CamWork()->m_Rot;
            rot.y = 0.0f;
            MtxMulRotVec(local, world, rot, 4);
            MtxSetTrans(local, pos);
            MtxMultiply(mtx, mtx, local);
        } else {
            cMatrix world;
            cMatrix screen;
            MtxCopy(world, getWorldMatrix());
            MtxCopy(screen, CamWork()->m_ScreenMtx);
            MtxMultiply(mtx, screen, world);
        }
        sceVu0FVECTOR pos;
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        sceVu0FVECTOR point;
        sceVu0ApplyMatrix(point, mtx, pos);
        s_CenterQ = 1.0f / point[3];
        sceVu0DivVector(point, point, point[3]);
        sceVu0FTOI4Vector(center, point);
    }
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
    s[4] = m_ShiftS + (f32)((center[0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
    t[4] = m_ShiftT + (f32)((center[1] >> 4) - 0x800 + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
    if (Sys.m_Unknown578 == 1 && m_DrawType != 1) {
        f32 rateX = (f32)DISPLAY_TEX_W / 512.0f;
        s[0] = m_Zoom + (f32)((corner[0][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[0] = m_Zoom + (f32)((corner[0][1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        s[1] = -m_Zoom + (f32)((corner[1][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[1] = m_Zoom + (f32)((corner[1][1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        s[2] = m_Zoom + (f32)((corner[2][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[2] = -m_Zoom + (f32)((corner[2][1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        s[3] = -m_Zoom + (f32)((corner[3][0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[3] = -m_Zoom + (f32)((corner[3][1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        s[4] = m_ShiftS + (f32)((center[0] >> 4) - 0x800 + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[4] = m_ShiftT + (f32)((center[1] >> 4) - 0x800 + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
    }
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    u8 r = (int)color.r;
    u8 g = (int)color.g;
    u8 b = (int)color.b;
    u8 a = (int)color.a;
    u8 edge = (int)(color.a * m_Alpha * (1.0f / 255.0f));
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
    if (m_DrawType != 1) {
        putPacketReg(pReg, SCE_GS_SET_TEX0(0, DISPLAY_TEX_W / 64, SCE_GS_PSMCT24, 9, 9, 1, 0, 0, 0, 0, 0, 1), SCE_GS_TEX0_1);
    } else {
        putPacketReg(pReg, SCE_GS_SET_TEX0(0x3C00, 4, SCE_GS_PSMCT24, 8, 8, 1, 0, 0, 0, 0, 0, 1), SCE_GS_TEX0_1);
    }
    putPacketSt(pReg, s[4] * s_CenterQ, t[4] * s_CenterQ);
    if (m_AlphaType != ALPHA_TYPE_CENTER) {
        putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&s_CenterQ), SCE_GS_RGBAQ);
    } else {
        putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, m_Alpha, *(u32 *)&s_CenterQ), SCE_GS_RGBAQ);
    }
    putPacketReg(pReg, SCE_GS_SET_XYZ(center[0], center[1], center[2] >> 4), SCE_GS_XYZ2);
    for (u32 i = 0; i < 5; i++) {
        int no = s_FanOrder[i];
        putPacketSt(pReg, s[no] * g_EspCornerQ[no], t[no] * g_EspCornerQ[no]);
        if (m_AlphaType == ALPHA_TYPE_EDGE) {
            putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, edge, *(u32 *)&g_EspCornerQ[no]), SCE_GS_RGBAQ);
        } else {
            putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[no]), SCE_GS_RGBAQ);
        }
        putPacketReg(pReg, SCE_GS_SET_XYZ(corner[no][0], corner[no][1], corner[no][2] >> 4), SCE_GS_XYZ2);
    }
    putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, 0), SCE_GS_ZBUF_1);
    putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
    switch (m_DrawType) {
    case 1:
        addOt(z, pPacket, 0, 1, 0);
        break;
    case 2:
        addOt(z, pPacket, 0, 2, 0);
        break;
    default:
        addOt(z, pPacket, 0);
        break;
    }
}
