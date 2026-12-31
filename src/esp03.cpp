#include <new>
#include "esp03.h"
#include "cCamera.h"
#include "cHeap.h"
#include "cModel.h"
#include "cObj.h"
#include "display.h"
#include "fpu.h"
#include "libvu0.h"
#include "mtx.h"
#include "string.h"
#include "texture.h"
#include "include_asm.h"

esp03::esp03() {
    m_pPoint = 0;
    m_pShape = 0;
    m_pBallShape = 0;
    m_pArmPacket[0] = 0;
    m_pArmPacket[1] = 0;
    field_0x338 = 0;
    field_0x33c = 0;
}

esp03::~esp03() {
    if (m_pArmPacket[0]) {
        cHeap::owner(m_pArmPacket[0])->free(m_pArmPacket[0]);
    }
    if (m_pArmPacket[1]) {
        cHeap::owner(m_pArmPacket[1])->free(m_pArmPacket[1]);
    }
    if (field_0x338) {
        cHeap::owner(field_0x338)->free(field_0x338);
    }
    if (field_0x33c) {
        cHeap::owner(field_0x33c)->free(field_0x33c);
    }
    if (m_pBallShape) {
        cHeap::owner(m_pBallShape)->free(m_pBallShape);
    }
    if (m_pShape) {
        cHeap::owner(m_pShape)->free(m_pShape);
    }
}

INCLUDE_ASM(setup__5esp03P12tagEFF_PARAM);

void esp03::update() {
    espBase::update();
    if (!m_pObj) {
        return;
    }
    cVec start;
    cVec end;
    cMatrix rot;
    cVec offset;
    u32 i;
    cParts *pParts;
    switch (m_ArmNo) {
    case 0:
    default: {
        cParts *pStart = m_pObj->getParts(7);
        pParts = pStart;
        start = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(8);
        pParts = pMiddle;
        end = pParts->getWorldTranslation();
        break;
    }
    case 1: {
        cParts *pStart = m_pObj->getParts(13);
        pParts = pStart;
        start = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(14);
        pParts = pMiddle;
        end = pParts->getWorldTranslation();
        break;
    }
    }
    cVec dir = end - start;
    f32 lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
    f32 length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    memcpy(m_pPoint, m_pShape, m_RingPointNum * 128 >> 3);
    for (i = m_RingPointNum / 2; i < m_RingPointNum; i++) {
        m_pPoint[i].z = length;
    }
    rot.setUnit();
    sceVu0RotMatrixX(rot, rot, -capVu0Atan2(dir.y, lengthXZ));
    sceVu0RotMatrixY(rot, rot, capVu0Atan2(dir.x, dir.z));
    sceVu0CopyVector(rot[3], start);
    for (i = 0; i < m_RingPointNum; i++) {
        m_pPoint[i] *= rot;
    }
    if (m_TubeNum > 1) {
        switch (m_ArmNo) {
        case 0:
        default: {
            cParts *pMiddle = m_pObj->getParts(8);
            pParts = pMiddle;
            start = pParts->getWorldTranslation();
            offset.set(-0.05f, 0.0f, 0.0f);
            offset *= m_pObj->getParts(10)->m_Mtx;
            end = offset;
            break;
        }
        case 1: {
            cParts *pMiddle = m_pObj->getParts(14);
            pParts = pMiddle;
            start = pParts->getWorldTranslation();
            offset.set(0.05f, 0.0f, 0.0f);
            offset *= m_pObj->getParts(16)->m_Mtx;
            end = offset;
            break;
        }
        }
        dir = end - start;
        lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
        length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        u32 size = m_RingPointNum * 128 >> 3;
        memcpy(m_pPoint + m_RingPointNum, m_pShape + m_RingPointNum, size);
        for (i = m_RingPointNum / 2; i < m_RingPointNum; i++) {
            m_pPoint[i + m_RingPointNum].z = length;
        }
        rot.setUnit();
        sceVu0RotMatrixX(rot, rot, -capVu0Atan2(dir.y, lengthXZ));
        sceVu0RotMatrixY(rot, rot, capVu0Atan2(dir.x, dir.z));
        sceVu0CopyVector(rot[3], start);
        for (i = 0; i < m_RingPointNum; i++) {
            m_pPoint[i + m_RingPointNum] *= rot;
        }
    }
    switch (m_ArmNo) {
    case 0:
    default: {
        cParts *pStart = m_pObj->getParts(7);
        pParts = pStart;
        m_pShape[JOINT_NO] = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(8);
        pParts = pMiddle;
        m_pShape[JOINT_NO + 1] = pParts->getWorldTranslation();
        offset.set(-0.05f, 0.0f, 0.0f);
        offset *= m_pObj->getParts(10)->m_Mtx;
        m_pShape[JOINT_NO + 2] = offset;
        break;
    }
    case 1: {
        cParts *pStart = m_pObj->getParts(13);
        pParts = pStart;
        m_pShape[JOINT_NO] = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(14);
        pParts = pMiddle;
        m_pShape[JOINT_NO + 1] = pParts->getWorldTranslation();
        offset.set(0.05f, 0.0f, 0.0f);
        offset *= m_pObj->getParts(16)->m_Mtx;
        m_pShape[JOINT_NO + 2] = offset;
        break;
    }
    }
    int ballNo[BALL_NUM] = {0, 1, 2}; /* the ball of each joint */
    for (u32 j = 0; j < m_BallNum; j++) {
        const int *pBall = &ballNo[j];
        u32 no = getBallPointNo(j, 6);
        u32 shapeNo = getBallPointNo(*pBall, 4);
        for (i = 0; i < m_BallQuadNum; i++) {
            m_pPoint2[no] = m_pBallShape[shapeNo] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 1] = m_pBallShape[shapeNo + 1] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 2] = m_pBallShape[shapeNo + 2] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 3] = m_pBallShape[shapeNo + 1] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 4] = m_pBallShape[shapeNo + 2] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 5] = m_pBallShape[shapeNo + 3] + m_pShape[JOINT_NO + j];
            shapeNo += 4;
            no += 6;
        }
    }
}

void esp03::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (!m_pObj || m_pObj->m_ModelFlag & 2) {
        return;
    }
    f32 rate = 1.0f;
    if (m_VanishFrame) {
        rate = (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
    }
    u32 pointSize = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + 0x30;
    u32 size = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + 0xC0;
    ESP_STRIP_PACKET *pPacket;
    if (Sys.m_FrameNo & 1) {
        pPacket = m_pArmPacket[0];
    } else {
        pPacket = m_pArmPacket[1];
    }
    u32 qwc = (size >> 4) - 1;
    pPacket->vif[0] = VIF1_NOP;
    pPacket->dma = DMA_TAG_CNT | qwc;
    pPacket->vif[1] = VIF1_DIRECT | qwc;
    ESP_STRIP_REGS *pRegs = &pPacket->regs;
    pRegs->gif = SCE_GIF_SET_TAG(7, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
    pRegs->gifRegs[0] = SCE_GIF_PACKED_AD;
    pRegs->gifRegs[1] = 0;
    if (m_Flag & 0x1000) {
        pRegs->test.data = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, 1);
    } else {
        pRegs->test.data = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, 2);
    }
    pRegs->test.addr = SCE_GS_TEST_1;
    setAlphaReg(&pRegs->alpha);
    pRegs->clamp.data = 0;
    pRegs->clamp.addr = SCE_GS_CLAMP_1;
    int texNo = cVram_work.load(m_pTim2, 1);
    pRegs->tex0.data = cVram_work.getTex0(texNo);
    pRegs->tex0.addr = SCE_GS_TEX0_1;
    pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DisplayW() / 64, 0, 0);
    pRegs->frame.addr = SCE_GS_FRAME_1;
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
    pRegs->rgbaq.addr = SCE_GS_RGBAQ;
    pRegs->zbuf.data = SCE_GS_SET_ZBUF(0xF8, 0xA, isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE));
    pRegs->zbuf.addr = SCE_GS_ZBUF_1;
    int w;
    int h;
    getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &w, &h);
    f32 ds = (f32)(w / m_PatCols) / w;
    f32 dt = (f32)(h / m_PatRows) / h;
    f32 s = m_PatPicNo % m_PatCols * ds;
    f32 t = m_PatPicNo / m_PatCols * dt;
    if (m_Flag & FLAG_FLIP_S) {
        s += ds;
        ds = -ds;
    }
    if (m_Flag & FLAG_FLIP_T) {
        t += dt;
        dt = -dt;
    }
    ESP_STRIP_PACKET::POINTS *pPoints = &pPacket->points;
    pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | 0x8000, 0, 1, SCE_GS_PRIM_TRI | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
    pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
    pPoints->gifRegs[1] = 0;
    cMatrix mtx;
    MtxCopy(mtx, CamWork()->m_ScreenMtx);
    int z;
    {
        cVec pos;
        if (m_ArmNo == 0) {
            pos = m_pObj->getParts(8)->getWorldTranslation();
        } else {
            pos = m_pObj->getParts(16)->getWorldTranslation();
        }
        if (m_DepthOffset != 0.0f) {
            cVec way = pos - CamWork()->m_Pos;
            pos += way.normalize() * m_DepthOffset;
        }
        sceVu0FVECTOR screen;
        sceVu0ApplyMatrix(screen, mtx, pos);
        f32 w = screen[3];
        if (w < 1.0f) {
            w = 1.0f;
        }
        z = (int)w;
    }
    cVec pos;
    u32 i;
    u32 j;
    int no = 0;
    u32 first;
    int outFlag;
    for (i = 0; i < m_TubeNum; i++) {
        first = i * m_RingPointNum;
        for (j = 0; j < m_SideNum; j++) {
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            outFlag = 0; /* a bit for each corner */
            pos = m_pPoint[first];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 2;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 2;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 2;
                }
            }
            {
                pPoints->point[no].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s;
                pPoints->point[no].side[0].st.s = u * g_EspCornerQ[0];
                f32 v = t;
                pPoints->point[no].side[0].st.t = v * g_EspCornerQ[0];
                pPoints->point[no].side[0].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint[first + 9];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 4;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 4;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 4;
                }
            }
            {
                pPoints->point[no].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no].side[1].xyz.addr = SCE_GS_XYZ2;
                f32 u = s;
                pPoints->point[no].side[1].st.s = u * g_EspCornerQ[2];
                f32 v = t + dt;
                pPoints->point[no].side[1].st.t = v * g_EspCornerQ[2];
                pPoints->point[no].side[1].st.addr = SCE_GS_ST;
            }
            {
                pPoints->point[no + 1].side[1].xyz.addr = SCE_GS_XYZ2;
                pPoints->point[no + 1].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                f32 u = s;
                pPoints->point[no + 1].side[1].st.s = u * g_EspCornerQ[2];
                f32 v = t + dt;
                pPoints->point[no + 1].side[1].st.t = v * g_EspCornerQ[2];
                pPoints->point[no + 1].side[1].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint[first + 1];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 8;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 8;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 8;
                }
            }
            {
                pPoints->point[no + 1].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 1].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 1].side[0].st.s = u * g_EspCornerQ[1];
                f32 v = t;
                pPoints->point[no + 1].side[0].st.t = v * g_EspCornerQ[1];
                pPoints->point[no + 1].side[0].st.addr = SCE_GS_ST;
            }
            {
                pPoints->point[no + 2].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 2].side[0].st.s = u * g_EspCornerQ[1];
                f32 v = t;
                pPoints->point[no + 2].side[0].st.t = v * g_EspCornerQ[1];
                pPoints->point[no + 2].side[0].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint[first + 10];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 16;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 16;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 16;
                }
            }
            {
                pPoints->point[no + 2].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 2].side[1].st.s = u * g_EspCornerQ[3];
                f32 v = t + dt;
                pPoints->point[no + 2].side[1].st.t = v * g_EspCornerQ[3];
                pPoints->point[no + 2].side[1].st.addr = SCE_GS_ST;
            }
            if (outFlag) {
                pPoints->point[no].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no].side[1].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 1].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 1].side[1].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 2].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ3;
            }
            no += 3;
            first++;
        }
    }
    for (i = 0; i < m_BallNum; i++) {
        first = m_BallQuadNum * 6 * i;
        for (j = 0; j < m_BallQuadNum; j++) {
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            outFlag = 0; /* a bit for each corner */
            u32 p = j * 6 + first;
            pos = m_pPoint2[p];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 2;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 2;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 2;
                }
            }
            {
                pPoints->point[no].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s;
                pPoints->point[no].side[0].st.s = u * g_EspCornerQ[0];
                f32 v = t;
                pPoints->point[no].side[0].st.t = v * g_EspCornerQ[0];
                pPoints->point[no].side[0].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint2[p + 1];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 4;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 4;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 4;
                }
            }
            {
                pPoints->point[no].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no].side[1].xyz.addr = SCE_GS_XYZ2;
                f32 u = s;
                pPoints->point[no].side[1].st.s = u * g_EspCornerQ[2];
                f32 v = t + dt;
                pPoints->point[no].side[1].st.t = v * g_EspCornerQ[2];
                pPoints->point[no].side[1].st.addr = SCE_GS_ST;
            }
            {
                pPoints->point[no + 1].side[1].xyz.addr = SCE_GS_XYZ2;
                pPoints->point[no + 1].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                f32 u = s;
                pPoints->point[no + 1].side[1].st.s = u * g_EspCornerQ[2];
                f32 v = t + dt;
                pPoints->point[no + 1].side[1].st.t = v * g_EspCornerQ[2];
                pPoints->point[no + 1].side[1].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint2[p + 2];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 8;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 8;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 8;
                }
            }
            {
                pPoints->point[no + 1].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 1].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 1].side[0].st.s = u * g_EspCornerQ[1];
                f32 v = t;
                pPoints->point[no + 1].side[0].st.t = v * g_EspCornerQ[1];
                pPoints->point[no + 1].side[0].st.addr = SCE_GS_ST;
            }
            {
                pPoints->point[no + 2].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 2].side[0].st.s = u * g_EspCornerQ[1];
                f32 v = t;
                pPoints->point[no + 2].side[0].st.t = v * g_EspCornerQ[1];
                pPoints->point[no + 2].side[0].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint2[p + 5];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 16;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 16;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 16;
                }
            }
            {
                pPoints->point[no + 2].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ2;
                pPoints->point[no + 2].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 2].side[1].st.s = u * g_EspCornerQ[3];
                f32 v = t + dt;
                pPoints->point[no + 2].side[1].st.t = v * g_EspCornerQ[3];
                pPoints->point[no + 2].side[1].st.addr = SCE_GS_ST;
            }
            if (outFlag) {
                pPoints->point[no].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no].side[1].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 1].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 1].side[1].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 2].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ3;
            }
            no += 3;
        }
    }
    u64 *pReg = (u64 *)&pPacket->points.point[no];
    putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, 0xA, 0), SCE_GS_ZBUF_1);
    putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
    addOt(z, pPacket, 0);
}
