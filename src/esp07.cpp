#include "esp07.h"
#include "cCamera.h"
#include "display.h"
#include "gp.h"

static f32 s_CenterQ;    /* 1 / w of the center */
static bool s_IsReady;   /* the place on the screen is known */

esp07::esp07() {}

int esp07::setup(tagEFF_PARAM *pParam) {
    m_Flag &= ~FLAG_DEPTH;
    m_ZoomMax = m_pEst->m_ParamF[2] * 0.01f;
    m_ZoomSpeed = m_pEst->m_ParamF[5] * 0.1f;
    m_Zoom = m_ZoomMax;
    m_Distance = m_pEst->m_ParamF[0] * 1000.0f;
    field_0x2d0 = m_pEst->m_ParamF[1];
    field_0x2cc = m_pEst->m_ParamI[0];
    m_Num = (u8)m_pEst->m_ParamI[1] + 1;
    s_IsReady = false;
    return 1;
}

void esp07::update() {
    espBase::update();
    cVec pos = getWorldTranslation();
    cVec screen = CamWork()->getScreenPos(pos);
    s_IsReady = true;
    if (screen.x <= 0.0f) {
        screen.x = 1.0f;
    }
    if (screen.x >= DISPLAY_W) {
        screen.x = DISPLAY_W - 1;
    }
    if (screen.y <= 0.0f) {
        screen.y = 1.0f;
    }
    if (screen.y >= DISPLAY_H) {
        screen.y = DISPLAY_H - 1;
    }
    m_CenterX = screen.x;
    m_CenterY = screen.y;
}

/* the corners in the order of a fan */
static int s_FanOrder[5] = {0, 1, 3, 2, 0};

void esp07::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (!s_IsReady) {
        return;
    }
    f32 zoom = m_Zoom;
    f32 rate;
    int r;
    int g;
    int b;
    int a;
    for (int i = m_Num - 1; i >= 0; i--) {
        u64 *pReg = (u64 *)Gp_alloc(0x1D0);
        if (!pReg) {
            return;
        }
        sceVu0IVECTOR corner[4];
        {
            sceVu0FVECTOR pos[4];
            f32 x0 = 0.0f;
            f32 x1 = DISPLAY_WF;
            f32 y1 = DISPLAY_HF;
            pos[2][0] = x0;
            pos[0][0] = x0;
            pos[3][0] = x1;
            pos[1][1] = 0.0f;
            pos[0][1] = 0.0f;
            pos[1][0] = x1;
            pos[3][1] = y1;
            pos[2][1] = y1;
            pos[0][2] = pos[1][2] = pos[2][2] = pos[3][2] = 0.0f;
            pos[0][3] = pos[1][3] = pos[2][3] = pos[3][3] = 1.0f;
            for (int j = 3; j >= 0; j--) {
                corner[j][0] = (int)(pos[j][0] * 16.0f) + ((0x800 - DISPLAY_W / 2) << 4);
                corner[j][1] = (int)(pos[j][1] * 16.0f) + (DISPLAY_TOP << 4);
                corner[j][2] = 0xFFF00;
                corner[j][3] = 1;
            }
        }
        rate = 1.0f;
        g_EspCornerQ[0] = 1.0f;
        g_EspCornerQ[1] = 1.0f;
        g_EspCornerQ[2] = 1.0f;
        g_EspCornerQ[3] = 1.0f;
        /* FAKE: a limit for a number that is always 1; only the second register for 1.0f shows that a test with an `else` stood here */
        if (rate > 1.0f) {
            rate = 1.0f;
        } else if (rate < 0.0f) {
            rate = 0.0f;
        }
        sceVu0IVECTOR center;
        center[0] = (int)(m_CenterX * 16.0f) + ((0x800 - DisplayW() / 2) << 4);
        center[1] = (int)(m_CenterY * 16.0f) + (DISPLAY_TOP << 4);
        int z = 1; /* in the order table */
        center[2] = 0xFFF00;
        center[3] = 1;
        s_CenterQ = 1.0f;
        f32 s[5];
        f32 t[5];
        s[0] = zoom + (f32)(gsToPixel(corner[0][0]) + DisplayW() / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[0] = zoom + (f32)(gsToPixel(corner[0][1]) + DisplayH() / 2) * (DISPLAY_HF / (f32)DISPLAY_TEX_H / DISPLAY_HF) + 1.0f / 512.0f;
        s[1] = -zoom + (f32)(gsToPixel(corner[1][0]) + DisplayW() / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[1] = zoom + (f32)(gsToPixel(corner[1][1]) + DisplayH() / 2) * (DISPLAY_HF / (f32)DISPLAY_TEX_H / DISPLAY_HF) + 1.0f / 512.0f;
        s[2] = zoom + (f32)(gsToPixel(corner[2][0]) + DisplayW() / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[2] = -zoom + (f32)(gsToPixel(corner[2][1]) + DisplayH() / 2) * (DISPLAY_HF / (f32)DISPLAY_TEX_H / DISPLAY_HF) + 1.0f / 512.0f;
        s[3] = -zoom + (f32)(gsToPixel(corner[3][0]) + DisplayW() / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[3] = -zoom + (f32)(gsToPixel(corner[3][1]) + DisplayH() / 2) * (DISPLAY_HF / (f32)DISPLAY_TEX_H / DISPLAY_HF) + 1.0f / 512.0f;
        s[4] = (f32)(gsToPixel(center[0]) + DisplayW() / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[4] = (f32)(gsToPixel(center[1]) + DisplayH() / 2) * (DISPLAY_HF / (f32)DISPLAY_TEX_H / DISPLAY_HF) + 1.0f / 512.0f;
        if (Sys.isPal() && i == 0) {
            f32 rateX = (f32)DISPLAY_TEX_W / 512.0f;
            s[0] = zoom + (f32)(gsToPixel(corner[0][0]) + DisplayW() / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[0] = zoom + (f32)(gsToPixel(corner[0][1]) + DisplayH() / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[1] = -zoom + (f32)(gsToPixel(corner[1][0]) + DisplayW() / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[1] = zoom + (f32)(gsToPixel(corner[1][1]) + DisplayH() / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[2] = zoom + (f32)(gsToPixel(corner[2][0]) + DisplayW() / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[2] = -zoom + (f32)(gsToPixel(corner[2][1]) + DisplayH() / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[3] = -zoom + (f32)(gsToPixel(corner[3][0]) + DisplayW() / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[3] = -zoom + (f32)(gsToPixel(corner[3][1]) + DisplayH() / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[4] = (f32)(gsToPixel(center[0]) + DisplayW() / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[4] = (f32)(gsToPixel(center[1]) + DisplayH() / 2) / DISPLAY_HF + 1.0f / 512.0f;
        }
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        color.a *= rate;
        color.a *= getNearRate();
        r = (u8)(int)color.r;
        g = (u8)(int)color.g;
        b = (u8)(int)color.b;
        a = (u8)(int)color.a;
        PACKET_HEAD *pPacket = (PACKET_HEAD *)pReg;
        pPacket->dma = DMA_TAG_CNT | 0x1C;
        pPacket->vif[1] = VIF1_DIRECT | 0x1C;
        pPacket->vif[0] = VIF1_NOP;
        g_pEspGifTag = 0;
        pReg = &pPacket->gif;
        putGifTag(pReg, SCE_GIF_SET_TAG(27, 1, 1, SCE_GS_PRIM_TRIFAN | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
        putGsReg(pReg, SCE_GS_CLAMP_1, 0);
        putGsReg(pReg, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
        bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
        putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, isMasked));
        putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DisplayW() / 64, SCE_GS_PSMCT32, 0xFF000000));
        putGsReg(pReg, SCE_GS_TEXA, SCE_GS_SET_TEXA(0x80, 0, 0));
        setAlphaReg((PACKET_REG *)pReg);
        pReg += 2;
        if (i == 0) {
            putGsReg(pReg, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(0, DISPLAY_TEX_W / 64, SCE_GS_PSMCT24, 9, 9, 1, 0, 0, 0, 0, 0, 1));
        } else {
            putGsReg(pReg, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(DISP_HALF_ADDR, 4, SCE_GS_PSMCT24, 8, 8, 1, 0, 0, 0, 0, 0, 1));
        }
        putPacketSt(pReg, s[4] * s_CenterQ, t[4] * s_CenterQ);
        putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&s_CenterQ));
        putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(center[0], center[1], center[2] >> 4));
        for (u32 j = 0; j < ARRAY_NUM(s_FanOrder); j++) {
            int no = s_FanOrder[j];
            putPacketSt(pReg, s[no] * g_EspCornerQ[no], t[no] * g_EspCornerQ[no]);
            putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[no]));
            putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(corner[no][0], corner[no][1], corner[no][2] >> 4));
        }
        putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 0));
        putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DisplayW() / 64, SCE_GS_PSMCT32, 0));
        addOt(z, pPacket, 0, COPY_BEFORE, 1);
    }
}

f32 esp07::getNearRate() {
    cVec pos = getWorldTranslation();
    cVec camera = CamWork()->m_Pos;
    if (m_Distance != 0.0f) {
        pos.x -= camera.x;
        pos.y -= camera.y;
        pos.z -= camera.z;
        pos *= 1000.0f;
        f32 rate = capVu0Length(pos) / m_Distance;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        return 1.0f - rate;
    }
    return 1.0f;
}
