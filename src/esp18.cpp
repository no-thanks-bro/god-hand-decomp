#include "esp18.h"
#include "cCamera.h"
#include "cObj.h"
#include "capVu0.h"
#include "dbEffErr.h"
#include "display.h"
#include "fpu.h"
#include "gp.h"
#include "mtx.h"

int esp18::setup(tagEFF_PARAM *pParam) {
    m_ShiftMaxS = m_pEst->m_ParamF[0] * 0.01f;
    m_ShiftMaxT = m_pEst->m_ParamF[1] * 0.01f;
    m_ZoomMax = m_pEst->m_ParamF[2] * 0.01f;
    m_SpeedS = m_pEst->m_ParamF[3] * 0.1f;
    m_SpeedT = m_pEst->m_ParamF[4] * 0.1f;
    m_ZoomSpeed = m_pEst->m_ParamF[5] * 0.1f;
    m_AlphaType = m_pEst->m_ParamB[0];
    m_Alpha = m_pEst->m_ParamB[1];
    m_DrawType = m_pEst->m_ParamB[2];
    if (m_AlphaType >= ALPHA_TYPE_NUM) {
        printEffErr(this, "ESP_ID[%d] : c0[%d] invalid.", m_AlphaType);
    }
    m_ShiftS = m_ShiftMaxS;
    m_ShiftT = m_ShiftMaxT;
    m_Zoom = m_ZoomMax;
    return 1;
}

void esp18::update() {
    espBase::update();
    if (m_SpeedS != 0.0f) {
        m_ShiftS = m_ShiftMaxS * capVu0Sin(m_AngS);
        m_AngS += m_SpeedS;
        m_AngS = Adjust_theta(m_AngS);
    }
    if (m_SpeedT != 0.0f) {
        m_ShiftT = m_ShiftMaxT * capVu0Cos(m_AngT);
        m_AngT += m_SpeedT;
        m_AngT = Adjust_theta(m_AngT);
    }
    if (m_ZoomSpeed != 0.0f) {
        m_Zoom = m_ZoomMax * capVu0Cos(m_ZoomAng);
        m_ZoomAng += m_ZoomSpeed;
        m_ZoomAng = Adjust_theta(m_ZoomAng);
    }
}

static f32 s_CenterQ; /* 1 / w of the center */
/* the corners in the order of a fan */
static int s_FanOrder[5] = {0, 1, 3, 2, 0};

void esp18::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT && !isFlag(BIT_OWN_ALPHA)) {
        return;
    }
    u64 *pReg = (u64 *)Gp_alloc(0x1D0);
    if (!pReg) {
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
    if (isControlled() == true && (m_pControl->m_Flag >> 1) & 1) {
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
    s[0] = m_Zoom + (f32)(gsToPixel(corner[0][0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
    t[0] = m_Zoom + (f32)(gsToPixel(corner[0][1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
    s[1] = -m_Zoom + (f32)(gsToPixel(corner[1][0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
    t[1] = m_Zoom + (f32)(gsToPixel(corner[1][1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
    s[2] = m_Zoom + (f32)(gsToPixel(corner[2][0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
    t[2] = -m_Zoom + (f32)(gsToPixel(corner[2][1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
    s[3] = -m_Zoom + (f32)(gsToPixel(corner[3][0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
    t[3] = -m_Zoom + (f32)(gsToPixel(corner[3][1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
    s[4] = m_ShiftS + (f32)(gsToPixel(center[0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
    t[4] = m_ShiftT + (f32)(gsToPixel(center[1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
    if (Sys.isPal() && m_DrawType != COPY_BEFORE) {
        f32 rateX = (f32)DISPLAY_TEX_W / 512.0f;
        s[0] = m_Zoom + (f32)(gsToPixel(corner[0][0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[0] = m_Zoom + (f32)(gsToPixel(corner[0][1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        s[1] = -m_Zoom + (f32)(gsToPixel(corner[1][0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[1] = m_Zoom + (f32)(gsToPixel(corner[1][1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        s[2] = m_Zoom + (f32)(gsToPixel(corner[2][0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[2] = -m_Zoom + (f32)(gsToPixel(corner[2][1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        s[3] = -m_Zoom + (f32)(gsToPixel(corner[3][0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[3] = -m_Zoom + (f32)(gsToPixel(corner[3][1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        s[4] = m_ShiftS + (f32)(gsToPixel(center[0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
        t[4] = m_ShiftT + (f32)(gsToPixel(center[1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
    }
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(BIT_OWN_ALPHA)) {
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    u8 r = (int)color.r;
    u8 g = (int)color.g;
    u8 b = (int)color.b;
    u8 a = (int)color.a;
    u8 edge = (int)(color.a * m_Alpha * (1.0f / 255.0f));
    PACKET_HEAD *pPacket = (PACKET_HEAD *)pReg;
    pPacket->dma = DMA_TAG_CNT | 0x1C;
    pPacket->vif[1] = VIF1_DIRECT | 0x1C;
    pPacket->vif[0] = VIF1_NOP;
    int cld = 1; /* FAKE: this 1 as a variable; the game has it in a register already here, which of its numbers was one is not known */
    int th;
    g_pEspGifTag = 0;
    pReg = &pPacket->gif;
    putGifTag(pReg, SCE_GIF_SET_TAG(27, 1, 1, SCE_GS_PRIM_TRIFAN | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    putGsReg(pReg, SCE_GS_CLAMP_1, 0);
    putGsReg(pReg, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
    bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
    putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, isMasked));
    putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    putGsReg(pReg, SCE_GS_TEXA, SCE_GS_SET_TEXA(0x80, 0, 0));
    setAlphaReg((PACKET_REG *)pReg);
    pReg += 2;
    if (m_DrawType != COPY_BEFORE) {
        th = 9;
        putGsReg(pReg, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(0, DISPLAY_TEX_W / 64, SCE_GS_PSMCT24, 9, th, 1, 0, 0, 0, 0, 0, cld));
    } else {
        th = 8;
        putGsReg(pReg, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(DISP_HALF_ADDR, 4, SCE_GS_PSMCT24, 8, th, 1, 0, 0, 0, 0, 0, cld));
    }
    putPacketSt(pReg, s[4] * s_CenterQ, t[4] * s_CenterQ);
    if (m_AlphaType != ALPHA_TYPE_CENTER) {
        putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&s_CenterQ));
    } else {
        putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, m_Alpha, *(u32 *)&s_CenterQ));
    }
    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(center[0], center[1], center[2] >> 4));
    for (u32 i = 0; i < ARRAY_NUM(s_FanOrder); i++) {
        int no = s_FanOrder[i];
        putPacketSt(pReg, s[no] * g_EspCornerQ[no], t[no] * g_EspCornerQ[no]);
        if (m_AlphaType == ALPHA_TYPE_EDGE) {
            putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, edge, *(u32 *)&g_EspCornerQ[no]));
        } else {
            putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[no]));
        }
        putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(corner[no][0], corner[no][1], corner[no][2] >> 4));
    }
    putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 0));
    putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    switch (m_DrawType) {
    case COPY_BEFORE:
        addOt(z, pPacket, 0, COPY_BEFORE, 0);
        break;
    case COPY_AFTER:
        addOt(z, pPacket, 0, COPY_AFTER, 0);
        break;
    default:
        addOt(z, pPacket, 0);
        break;
    }
}
