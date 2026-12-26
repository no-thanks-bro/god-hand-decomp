#include "esp08.h"
#include "cCamera.h"
#include "dbEffErr.h"
#include "display.h"
#include "include_asm.h"
#include "mtx.h"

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
    f32 pivotX = field_0x210.y;
    f32 pivotY = field_0x210.z;
    if (m_Flag & FLAG_FLIP_S) {
        pivotX = 1.0f - pivotX;
    }
    if (m_Flag & FLAG_FLIP_T) {
        pivotY = 1.0f - pivotY;
    }
    cVec size(field_0x210.x * 10.0f, 10.0f, 0.0f);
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
    if (px < 0x800 - DISPLAY_W / 2 - 0x400 || px > 0x800 - DISPLAY_W / 2 + DISPLAY_W + 0x400 || py < DISPLAY_TOP - 0x400 || py > DISPLAY_TOP + DISPLAY_H + 0x400) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM(draw__5esp08);
