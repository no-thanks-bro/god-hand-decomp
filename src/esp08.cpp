#include "esp08.h"
#include "cCamera.h"
#include "cObj.h"
#include "dbEffErr.h"
#include "display.h"
#include "fpu.h"
#include "gp.h"
#include "mtx.h"
#include "texture.h"

int esp08::setup(tagEFF_PARAM *pParam) {
    m_ShiftS = 0.0f;
    m_ShiftT = 0.0f;
    m_SpeedS = m_pEst->m_ParamF[0] * 0.1f;
    m_SpeedT = m_pEst->m_ParamF[1] * 0.1f;
    m_Num = m_pEst->m_ParamB[0] + 2;
    m_RateS = m_pEst->m_ParamB[1] * 0.1f + 1.0f;
    m_RateT = m_pEst->m_ParamB[2] * 0.1f + 1.0f;
    m_EdgeType = (u8)m_pEst->m_ParamB[3];
    if (m_EdgeType >= EDGE_TYPE_NUM) {
        printEffErr(this, " esp08: c3[%d] invalid.", m_EdgeType);
        m_EdgeType = EDGE_TYPE_NONE;
        return 0;
    }
    if (m_EdgeType != EDGE_TYPE_NONE && m_Num == 2) {
        m_Num = 3;
    }
    return 1;
}

void esp08::update() {
    m_ShiftS += m_SpeedS;
    m_ShiftT += m_SpeedT;
    if (m_ShiftS > 2.0f) {
        m_ShiftS -= 2.0f;
    }
    if (m_ShiftT > 2.0f) {
        m_ShiftT -= 2.0f;
    }
    if (m_ShiftS < -2.0f) {
        m_ShiftS += 2.0f;
    }
    if (m_ShiftT < -2.0f) {
        m_ShiftT += 2.0f;
    }
    espBase::update();
}

int esp08::calcPoint(sceVu0IVECTOR pPoint, f32 *pQ, f32 x, f32 y) {
    int z = 0;
    f32 offset = 0.0f;
    cMatrix mtx;
    if (!(m_Flag & FLAG_DEPTH)) {
        MtxCopy(mtx, getWorldMatrix());
        mtx.m[0][0] *= -0.1f;
        mtx.m[1][1] *= -0.1f;
        mtx.m[3][0] += 0x800 - DISPLAY_W / 2;
        mtx.m[3][1] += DISPLAY_TOP;
        mtx.m[3][2] = 65535.0f;
    } else {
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
        int isOut;
        if (m_DepthOffset != 0.0f) {
            cVec pos = getWorldTranslation();
            isOut = calcDepthOffset(mtx, pos, m_DepthOffset, &z, &offset);
        } else {
            isOut = calcDepth(mtx, &z);
        }
        if (isOut) {
            return 0;
        }
    }
    f32 pivotX = m_PivotX;
    f32 pivotY = m_PivotY;
    if (m_Flag & FLAG_FLIP_S) {
        pivotX = 1.0f - pivotX;
    }
    if (m_Flag & FLAG_FLIP_T) {
        pivotY = 1.0f - pivotY;
    }
    cVec size(m_WidthRate * 10.0f, 10.0f, 0.0f);
    f32 left = size.x * pivotX;
    f32 top = size.y * pivotY;
    f32 right = -size.x * (1.0f - pivotX);
    f32 bottom = -size.y * (1.0f - pivotY);
    sceVu0FVECTOR pos;
    pos[0] = left + (right - left) * x;
    pos[1] = top + (bottom - top) * y;
    pos[2] = 0.0f;
    pos[3] = 1.0f;
    sceVu0FVECTOR point;
    sceVu0ApplyMatrix(point, mtx, pos);
    *pQ = 1.0f / point[3];
    sceVu0ScaleVector(point, point, *pQ);
    sceVu0FTOI4Vector(pPoint, point);
    if (m_DepthOffset != 0.0f) {
        pPoint[2] += (int)offset;
    }
    if (pPoint[2] < 0) {
        return 0;
    }
    int px = pPoint[0] >> 4;
    int py = pPoint[1] >> 4;
    if (px < 0x800 - DISPLAY_W / 2 - ESP_CLIP_MARGIN || px > 0x800 - DISPLAY_W / 2 + DISPLAY_W + ESP_CLIP_MARGIN || py < DISPLAY_TOP - ESP_CLIP_MARGIN || py > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
        return 0;
    }
    return 1;
}

void esp08::draw() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT && !isFlag(BIT_OWN_ALPHA)) {
        return;
    }
    if (m_Flag & FLAG_SCREEN_SIZE) {
        return;
    }
    int z = 0;
    if (m_Flag & FLAG_DEPTH) {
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
        f32 offset = 0.0f;
        int isOut;
        if (m_DepthOffset != 0.0f) {
            cVec pos = getWorldTranslation();
            isOut = calcDepthOffset(mtx, pos, m_DepthOffset, &z, &offset);
        } else {
            isOut = calcDepth(mtx, &z);
        }
        if (isOut) {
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
    u32 r = (u8)(int)color.r;
    u32 g = (u8)(int)color.g;
    u32 b = (u8)(int)color.b;
    u8 a = (u8)(int)color.a;
    u32 pointNum = m_Num * (m_Num - 1) * 2;
    u32 num = pointNum * 3;
    u8 edge;
    PACKET_HEAD *pPacket = (PACKET_HEAD *)Gp_alloc((num + 10) * 16);
    if (!pPacket) {
        return;
    }
    pPacket->dma = DMA_TAG_CNT | (num + 9);
    pPacket->vif[1] = VIF1_DIRECT | (num + 9);
    pPacket->vif[0] = VIF1_NOP;
    u64 *pReg = &pPacket->gif;
    edge = 0;
    int isShaded;
    if (m_EdgeType != EDGE_TYPE_NONE) {
        isShaded = 1;
        if (m_EdgeType == EDGE_TYPE_FULL) {
            edge = a;
        } else if (m_EdgeType == EDGE_TYPE_HALF) {
            edge = a / 2;
        } else if (m_EdgeType == EDGE_TYPE_QUARTER) {
            edge = a / 4;
        }
    } else {
        isShaded = 0;
    }
    g_pEspGifTag = 0;
    putGifTag(pReg, SCE_GIF_SET_TAG(5, 0, 1, (u64)isShaded << 3 /* SCE_GS_PRIM_IIP */ | SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    putGsReg(pReg, SCE_GS_CLAMP_1, 0);
    if (m_Flag & FLAG_NO_DEPTH_TEST) {
        putGsReg(pReg, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS));
    } else {
        putGsReg(pReg, SCE_GS_TEST_1, SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL));
    }
    bool isMasked = isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE);
    putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, isMasked));
    setAlphaReg((PACKET_REG *)pReg);
    pReg += 2;
    putGsReg(pReg, SCE_GS_TEX0_1, cVram_work.getTex0(texNo));
    u64 loop = num;
    nextGifTag(pReg, SCE_GIF_SET_TAG(loop, 1, 0, 0, SCE_GIF_PACKED, 1));
    u32 alpha = a;
    for (u32 i = 0; i < m_Num - 1; i++) {
        u32 outFlag = 2; /* ESP_OUT_...; 2: the first two corners complete no triangle */
        for (u32 j = 0; j < m_Num; j++) {
            for (u32 k = i; k < i + 2; k++) {
                if (m_EdgeType != EDGE_TYPE_NONE) {
                    if (j == 0 || j == m_Num - 1 || k == 0 || k == m_Num - 1) {
                        alpha = 0;
                    } else if (j == 1 || j == m_Num - 2 || k == 1 || k == m_Num - 2) {
                        alpha = edge;
                    } else {
                        alpha = a;
                    }
                }
                f32 x = (f32)j / (f32)(m_Num - 1);
                f32 y = (f32)k / (f32)(m_Num - 1);
                f32 s = u + du * x * m_RateS + m_ShiftS;
                f32 t = v + dv * y * m_RateT + m_ShiftT;
                sceVu0IVECTOR point;
                f32 q;
                int isIn = calcPoint(point, &q, x, y);
                putPacketSt(pReg, s * q, t * q);
                if (!isIn) {
                    outFlag |= ESP_OUT_NEWEST;
                }
                putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, (u8)alpha, *(u32 *)&q));
                if (outFlag & ESP_OUT_ANY) {
                    putGsReg(pReg, SCE_GS_XYZ3, SCE_GS_SET_XYZ(point[0], point[1], point[2] >> 4));
                } else {
                    putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(point[0], point[1], point[2] >> 4));
                }
                outFlag <<= 1;
            }
        }
    }
    nextGifTag(pReg, SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1));
    putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, SCE_GS_PSMZ16S, 0));
    addOt(z, pPacket, 0);
}
