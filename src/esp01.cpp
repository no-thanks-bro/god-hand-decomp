#include "esp01.h"
#include "cObj.h"
#include "capVu0.h"
#include "display.h"
#include "fpu.h"
#include "gp.h"
#include "texture.h"

esp01::~esp01() {
}

int esp01::setup(tagEFF_PARAM *pParam) {
    m_CornerRate[0] = m_pEst->m_ParamF[0];
    m_CornerRate[1] = m_pEst->m_ParamF[1];
    m_CornerRate[2] = m_pEst->m_ParamF[2];
    m_CornerRate[3] = m_pEst->m_ParamF[3];
    m_IsCornerAlpha = m_pEst->m_ParamI[0];
    return 1;
}

void esp01::update() {
    espBase::update();
}

void esp01::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB) {
        if (!(m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_BEHIND)) {
            draw();
        }
        cVec scale = getLocalScale();
        u8 blendId = m_BlendId;
        void *pTim2 = m_pTim2;
        ESP_COLOR color = m_Color;
        cVec subScale = scale;
        f32 rate = m_pEst->m_SubScale;
        if (m_pEst->m_SubFlickSpeed) {
            rate += capVu0Sin(m_SubFlickAng) * m_pEst->m_SubFlick * (20.0f / 255.0f);
        }
        f32 size = rate * 0.05f + 1.0f;
        subScale.x *= size;
        subScale.y *= size;
        setLocalScale(subScale);
        m_BlendId = m_pEst->m_SubBlendId;
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_TIM2) {
            m_pTim2 = m_pTim2Sub;
        }
        f32 r;
        f32 g;
        f32 b;
        f32 a;
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_COLOR) {
            b = r = g = 1.0f;
        } else {
            r = color.r;
            g = color.g;
            b = color.b;
        }
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_ALPHA) {
            a = 1.0f;
        } else {
            a = color.a;
        }
        m_Color.r = m_pEst->m_SubColor[0] * (1.0f / 255.0f) * r;
        m_Color.g = m_pEst->m_SubColor[1] * (1.0f / 255.0f) * g;
        m_Color.b = m_pEst->m_SubColor[2] * (1.0f / 255.0f) * b;
        if (m_pEst->m_SubColor[3] == 0) {
            m_Color.a = a;
        } else {
            m_Color.a = a * m_pEst->m_SubColor[3] * (1.0f / 255.0f);
        }
        draw();
        setLocalScale(scale);
        m_Color = color;
        m_BlendId = blendId;
        m_pTim2 = pTim2;
        if (m_pEst->m_Flag2 & EST_DATA::FLAG2_SUB_BEHIND) {
            draw();
        }
    } else {
        draw();
    }
}

static sceVu0IVECTOR s_Corner[4]; /* the place of each corner on the screen */

void esp01::draw() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT && !isFlag(BIT_OWN_ALPHA)) {
        return;
    }
    int z;
    {
        int isScaled = 0;
        cVec scale;
        if (isControlled() == true && m_pControl->m_Flag & ESP_CONTROL::FLAG_SCALE) {
            isScaled = 1;
            scale = getLocalScale();
            cVec next = scale;
            next *= m_pControl->m_Scale;
            setLocalScale(next);
        }
        if (!(m_Flag & FLAG_DEPTH)) {
            z = calcCornerFlat(s_Corner);
        } else {
            z = calcCorner(s_Corner);
        }
        if (isScaled == 1) {
            setLocalScale(scale);
        }
    }
    if (z < 0) {
        return;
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
    if (isControlled() == true && (m_pControl->m_Flag >> ESP_CONTROL::BIT_ALPHA) & 1) {
        rate *= m_pControl->m_Alpha;
    }
    int type = cVram::TYPE_ALPHA;
    if (m_Layer >= LAYER_COCKPIT) {
        type = cVram::TYPE_COCKPIT;
    }
    int texNo = cVram_work.load(m_pTim2, type);
    int texW;
    int texH;
    getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &texW, &texH);
    f32 du = (f32)(texW / m_PatCols) / (f32)texW;
    f32 dv = (f32)(texH / m_PatRows) / (f32)texH;
    f32 u = (f32)(m_PatPicNo % m_PatCols) * du;
    f32 v = (f32)(m_PatPicNo / m_PatCols) * dv;
    if (m_Flag & FLAG_FLIP_S) {
        u += du;
        du = -du;
    }
    if (m_Flag & FLAG_FLIP_T) {
        v += dv;
        dv = -dv;
    }
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(BIT_OWN_ALPHA)) {
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    int r = (u8)color.r;
    int g = (u8)color.g;
    int b = (u8)color.b;
    int a = (u8)color.a;
    u8 cornerR[4];
    u8 cornerG[4];
    u8 cornerB[4];
    u8 cornerA[4];
    for (int i = 0; i < ARRAY_NUM(cornerR); i++) {
        cornerR[i] = (int)(r * m_CornerRate[i]);
        cornerG[i] = (int)(g * m_CornerRate[i]);
        cornerB[i] = (int)(b * m_CornerRate[i]);
        if (m_IsCornerAlpha) {
            cornerA[i] = (int)(a * m_CornerRate[i]);
        } else {
            cornerA[i] = a;
        }
    }
    PACKET_HEAD *pPacket = (PACKET_HEAD *)Gp_alloc(0x180);
    if (!pPacket) {
        return;
    }
    pPacket->dma = DMA_TAG_CNT | 0x17;
    pPacket->vif[1] = VIF1_DIRECT | 0x17;
    pPacket->vif[0] = VIF1_NOP;
    g_pEspGifTag = 0;
    u64 *pReg = &pPacket->gif;
    putGifTag(pReg, SCE_GIF_SET_TAG(6, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_WRITE_ALPHA) {
        putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    } else {
        putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000));
    }
    putGsReg(pReg, SCE_GS_CLAMP_1, 0);
    if (m_Flag & FLAG_NO_DEPTH_TEST || m_Layer == LAYER_COCKPIT_TOP) {
        putGsReg(pReg, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    } else {
        putGsReg(pReg, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
    }
    bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
    putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, isMasked));
    setAlphaReg((PACKET_REG *)pReg);
    pReg += 2;
    putGsReg(pReg, SCE_GS_TEX0_1, cVram_work.getTex0(texNo));
    nextGifTag(pReg, SCE_GIF_SET_TAG(12, 1, 0, 0, SCE_GIF_PACKED, 1));
    putPacketSt(pReg, u * g_EspCornerQ[0], v * g_EspCornerQ[0]);
    putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(cornerR[0], cornerG[0], cornerB[0], cornerA[0], *(u32 *)&g_EspCornerQ[0]));
    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(s_Corner[0][0], s_Corner[0][1], s_Corner[0][2] >> 4));
    putPacketSt(pReg, (u + du) * g_EspCornerQ[1], v * g_EspCornerQ[1]);
    putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(cornerR[1], cornerG[1], cornerB[1], cornerA[1], *(u32 *)&g_EspCornerQ[1]));
    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(s_Corner[1][0], s_Corner[1][1], s_Corner[1][2] >> 4));
    putPacketSt(pReg, u * g_EspCornerQ[2], (v + dv) * g_EspCornerQ[2]);
    putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(cornerR[2], cornerG[2], cornerB[2], cornerA[2], *(u32 *)&g_EspCornerQ[2]));
    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(s_Corner[2][0], s_Corner[2][1], s_Corner[2][2] >> 4));
    putPacketSt(pReg, (u + du) * g_EspCornerQ[3], (v + dv) * g_EspCornerQ[3]);
    putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(cornerR[3], cornerG[3], cornerB[3], cornerA[3], *(u32 *)&g_EspCornerQ[3]));
    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(s_Corner[3][0], s_Corner[3][1], s_Corner[3][2] >> 4));
    nextGifTag(pReg, SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1));
    putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 0));
    putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0));
    addOt(z, pPacket, 0);
}
