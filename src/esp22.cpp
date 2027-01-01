#include "esp22.h"
#include "cCamera.h"
#include "cObj.h"
#include "display.h"
#include "fpu.h"
#include "gp.h"
#include "packet.h"
#include "rnd.h"
#include "texture.h"

static sceVu0IVECTOR s_Corner[4]; /* the place of each corner on the screen */

int esp22::setup(tagEFF_PARAM *pParam) {
    m_Size = m_pEst->m_ParamF[0] + 0.5f;
    m_Front = 0.7f - m_pEst->m_ParamF[1];
    m_Num = (u8)m_pEst->m_ParamB[0] + 1;
    m_Seed = m_RandSeed;
    return 1;
}

void esp22::update() {
    espBase::update();
}

void esp22::Trans() {
    cVec pos = getLocalTranslation();
    cVec next;
    f32 scale = m_Size * 0.01f;
    f32 rate = 1.0f / scale;
    u32 seed = m_Seed;
    cVec camera = CamWork()->m_Pos * 10.0f;
    cVec target = CamWork()->m_Target * 10.0f;
    cVec dir = target - camera;
    dir = dir.normalize() * m_Front * (m_Size * 0.01f) * 100000.0f;
    cVec corner = camera + dir;
    for (u32 i = 0; i < m_Num; i++) {
        next.x = fRand1_1(&seed) * 65535.0f;
        next.y = fRand1_1(&seed) * 65535.0f;
        next.z = fRand1_1(&seed) * 65535.0f;
        next += pos * 10.0f;
        next -= corner;
        next *= rate;
        /* as s16: what leaves the box on one side comes in on the other */
        next.x = (s16)(int)next.x * scale;
        next.y = (s16)(int)next.y * scale;
        next.z = (s16)(int)next.z * scale;
        next += corner;
        next *= 0.1f;
        cVec place = next;
        setLocalTranslation(place);
        drawOne();
    }
    cVec place = pos;
    setLocalTranslation(place);
}

void esp22::drawOne() {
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
    u64 *pReg = (u64 *)Gp_alloc(0x140);
    if (!pReg) {
        return;
    }
    PACKET_HEAD *pPacket = (PACKET_HEAD *)pReg;
    pPacket->dma = DMA_TAG_CNT | 0x13;
    pPacket->vif[1] = VIF1_DIRECT | 0x13;
    pPacket->vif[0] = VIF1_NOP;
    pReg = &pPacket->gif;
    pReg[0] = SCE_GIF_SET_TAG(18, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
    ((u32 *)pReg)[2] = SCE_GIF_PACKED_AD;
    ((u32 *)pReg)[3] = 0;
    pReg += 2;
    if (m_Flag & FLAG_NO_DEPTH_TEST) {
        pReg[0] = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    } else {
        pReg[0] = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
    }
    pReg[1] = SCE_GS_TEST_1;
    pReg += 2;
    int type = cVram::TYPE_ALPHA;
    bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
    pReg[0] = SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, isMasked);
    pReg[1] = SCE_GS_ZBUF_1;
    pReg += 2;
    setAlphaReg((PACKET_REG *)pReg);
    pReg += 2;
    pReg[0] = 0;
    pReg[1] = SCE_GS_CLAMP_1;
    pReg += 2;
    if (m_Layer >= LAYER_COCKPIT) {
        type = cVram::TYPE_COCKPIT;
    }
    int texNo = cVram_work.load(m_pTim2, type);
    pReg[0] = cVram_work.getTex0(texNo);
    pReg[1] = SCE_GS_TEX0_1;
    pReg += 2;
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
    ((f32 *)pReg)[0] = u * g_EspCornerQ[0];
    ((f32 *)pReg)[1] = v * g_EspCornerQ[0];
    pReg[1] = SCE_GS_ST;
    pReg += 2;
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(BIT_OWN_ALPHA)) {
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    u64 rgba = SCE_GS_SET_RGBAQ((u8)(int)color.r, (u8)(int)color.g, (u8)(int)color.b, (u8)(int)color.a, 0);
    pReg[0] = rgba | (u64)*(u32 *)&g_EspCornerQ[0] << 32;
    ((f32 *)pReg)[1] = g_EspCornerQ[0];
    pReg[1] = SCE_GS_RGBAQ;
    pReg += 2;
    pReg[0] = SCE_GS_SET_XYZ(s_Corner[0][0], s_Corner[0][1], s_Corner[0][2] >> 4);
    pReg[1] = SCE_GS_XYZ2;
    pReg += 2;
    ((f32 *)pReg)[0] = (u + du) * g_EspCornerQ[1];
    ((f32 *)pReg)[1] = v * g_EspCornerQ[1];
    pReg[1] = SCE_GS_ST;
    pReg += 2;
    pReg[0] = rgba | (u64)*(u32 *)&g_EspCornerQ[1] << 32;
    ((f32 *)pReg)[1] = g_EspCornerQ[1];
    pReg[1] = SCE_GS_RGBAQ;
    pReg += 2;
    pReg[0] = SCE_GS_SET_XYZ(s_Corner[1][0], s_Corner[1][1], s_Corner[1][2] >> 4);
    pReg[1] = SCE_GS_XYZ2;
    pReg += 2;
    ((f32 *)pReg)[0] = u * g_EspCornerQ[2];
    ((f32 *)pReg)[1] = (v + dv) * g_EspCornerQ[2];
    pReg[1] = SCE_GS_ST;
    pReg += 2;
    pReg[0] = rgba | (u64)*(u32 *)&g_EspCornerQ[2] << 32;
    ((f32 *)pReg)[1] = g_EspCornerQ[2];
    pReg[1] = SCE_GS_RGBAQ;
    pReg += 2;
    pReg[0] = SCE_GS_SET_XYZ(s_Corner[2][0], s_Corner[2][1], s_Corner[2][2] >> 4);
    pReg[1] = SCE_GS_XYZ2;
    pReg += 2;
    ((f32 *)pReg)[0] = (u + du) * g_EspCornerQ[3];
    ((f32 *)pReg)[1] = (v + dv) * g_EspCornerQ[3];
    pReg[1] = SCE_GS_ST;
    pReg += 2;
    pReg[0] = rgba | (u64)*(u32 *)&g_EspCornerQ[3] << 32;
    ((f32 *)pReg)[1] = g_EspCornerQ[3];
    pReg[1] = SCE_GS_RGBAQ;
    pReg += 2;
    pReg[0] = SCE_GS_SET_XYZ(s_Corner[3][0], s_Corner[3][1], s_Corner[3][2] >> 4);
    pReg[1] = SCE_GS_XYZ2;
    pReg += 2;
    pReg[0] = SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 0);
    pReg[1] = SCE_GS_ZBUF_1;
    pReg += 2;
    addOt(z, pPacket, 0);
}
