#include <new>
#include "esp03.h"
#include "cCamera.h"
#include "cHeap.h"
#include "capVu0.h"
#include "cObj.h"
#include "display.h"
#include "fpu.h"
#include "libvu0.h"
#include "manParts.h"
#include "memory.h"
#include "mtx.h"
#include "string.h"
#include "texture.h"

esp03::esp03() {
    m_pPoint = 0;
    m_pShape = 0;
    m_pBallShape = 0;
    m_pArmPacket[0] = 0;
    m_pArmPacket[1] = 0;
    m_pSpareBuffer[0] = 0;
    m_pSpareBuffer[1] = 0;
}

esp03::~esp03() {
    if (m_pArmPacket[0]) {
        cHeap::owner(m_pArmPacket[0])->free(m_pArmPacket[0]);
    }
    if (m_pArmPacket[1]) {
        cHeap::owner(m_pArmPacket[1])->free(m_pArmPacket[1]);
    }
    if (m_pSpareBuffer[0]) {
        cHeap::owner(m_pSpareBuffer[0])->free(m_pSpareBuffer[0]);
    }
    if (m_pSpareBuffer[1]) {
        cHeap::owner(m_pSpareBuffer[1])->free(m_pSpareBuffer[1]);
    }
    if (m_pBallShape) {
        cHeap::owner(m_pBallShape)->free(m_pBallShape);
    }
    if (m_pShape) {
        cHeap::owner(m_pShape)->free(m_pShape);
    }
}

int esp03::setup(tagEFF_PARAM *pParam) {
    int layerNum = BALL_DIV_NUM; /* from below to the top */
    int sideNum = BALL_DIV_NUM;  /* around */
    m_RadiusX = m_pEst->m_ParamF[0];
    m_RadiusY = m_pEst->m_ParamF[1];
    m_RingPointNum = m_pEst->m_ParamB[0] + 1;
    field_0x328 = m_pEst->m_ParamB[1] != 0;
    m_ArmNo = m_pEst->m_ParamB[2];
    m_TubeNum = TUBE_NUM;
    m_BallNum = BALL_NUM;
    m_RingPointNum = TUBE_POINT_NUM;
    m_TriangleNum = SIDE_NUM * 2;
    m_SideNum = SIDE_NUM;
    u32 quadNum = layerNum * sideNum;
    m_BallPointNum = quadNum * QUAD_POINT_NUM;
    m_BallQuadNum = quadNum;
    m_BallTriangleNum = quadNum * 2;
    m_BallVertexNum = m_BallQuadNum * m_BallNum * QUAD_VERTEX_NUM;
    m_TubeVertexNum = m_SideNum * m_TubeNum * QUAD_VERTEX_NUM;
    u32 size = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + PACKET_ALLOC_SIZE;
    m_pArmPacket[0] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pArmPacket[0]) {
        return 0;
    }
    m_pArmPacket[1] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pArmPacket[1]) {
        return 0;
    }
    m_pPoint = (cVec *)_MemoryAlloc(m_RingPointNum * m_TubeNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint) {
        return 0;
    }
    m_pShape = (cVec *)_MemoryAlloc((m_RingPointNum * 2 + m_BallNum) * sizeof(cVec), 16, EspHeap);
    if (!m_pShape) {
        return 0;
    }
    /* the sizes of the parameters do not count. The upper arm: two rings of the same size; 1.414f: the root of 2, for the points at 45 degrees */
    m_RadiusX = m_RadiusY = 0.1f;
    m_pShape[0].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[1].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[2].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[3].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[4].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[5].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[6].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[7].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[8].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[9].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[10].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[11].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[12].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[13].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[14].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[15].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[16].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[17].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    /* the lower arm gets thinner towards the hand */
    m_pShape[18].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[19].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[20].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[21].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[22].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[23].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[24].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[25].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[26].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_RadiusX = m_RadiusY = 0.075f;
    m_pShape[27].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[28].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[29].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[30].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[31].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[32].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[33].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[34].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[35].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO + 1].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO + 2].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pBallShape = (cVec *)_MemoryAlloc(m_BallPointNum * (BALL_NUM * sizeof(cVec)), 16, EspHeap);
    if (!m_pBallShape) {
        return 0;
    }
    m_pPoint2 = (cVec *)_MemoryAlloc(m_BallVertexNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint2) {
        return 0;
    }
    f32 radius[BALL_NUM] = {0.115f, 0.1f, 0.075f}; /* shoulder, elbow, hand */
    int no = 0;
    for (u32 i = 0; i < BALL_NUM; i++) {
        for (int j = -layerNum / 2 + 1; j < layerNum / 2 + 1; j++) {
            f32 y0;
            f32 ang0 = (j - 1) * PI / layerNum;
            y0 = capVu0Sin(Adjust_theta(ang0)) * radius[i];
            f32 ang1 = j * PI / layerNum;
            f32 y1 = capVu0Sin(Adjust_theta(ang1)) * radius[i];
            f32 radius0 = capVu0Cos(Adjust_theta(ang0)) * radius[i];
            f32 radius1 = capVu0Cos(Adjust_theta(ang1)) * radius[i];
            for (int k = 0; k < sideNum; k++) {
                f32 angle0 = (k + 0.0f + (j & 1) * 0.5f) / sideNum * (PI * 2.0f) - PI;
                f32 sin0 = capVu0Sin(Adjust_theta(angle0));
                f32 cos0 = capVu0Cos(Adjust_theta(angle0));
                f32 angle1 = (k + 0.5f + (j & 1) * 0.5f) / sideNum * (PI * 2.0f) - PI;
                f32 sin1 = capVu0Sin(Adjust_theta(angle1));
                f32 cos1 = capVu0Cos(Adjust_theta(angle1));
                f32 angle2 = (k + 1.0f + (j & 1) * 0.5f) / sideNum * (PI * 2.0f) - PI;
                f32 sin2 = capVu0Sin(Adjust_theta(angle2));
                f32 cos2 = capVu0Cos(Adjust_theta(angle2));
                f32 angle3 = (k + 1.5f + (j & 1) * 0.5f) / sideNum * (PI * 2.0f) - PI;
                f32 sin3 = capVu0Sin(Adjust_theta(angle3));
                f32 cos3 = capVu0Cos(Adjust_theta(angle3));
                m_pBallShape[no++] = cVec(sin0 * radius1, y1, cos0 * radius1);
                m_pBallShape[no++] = cVec(sin1 * radius0, y0, cos1 * radius0);
                m_pBallShape[no++] = cVec(sin2 * radius1, y1, cos2 * radius1);
                m_pBallShape[no++] = cVec(sin3 * radius0, y0, cos3 * radius0);
            }
        }
    }
    return 1;
}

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
    case ARM_R:
    default: {
        cParts *pStart = m_pObj->getParts(MAN_SHOULDER_R);
        pParts = pStart;
        start = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(MAN_ELBOW_R);
        pParts = pMiddle;
        end = pParts->getWorldTranslation();
        break;
    }
    case ARM_L: {
        cParts *pStart = m_pObj->getParts(MAN_SHOULDER_L);
        pParts = pStart;
        start = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(MAN_ELBOW_L);
        pParts = pMiddle;
        end = pParts->getWorldTranslation();
        break;
    }
    }
    cVec dir = end - start;
    f32 lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
    f32 length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    memcpy(m_pPoint, m_pShape, m_RingPointNum * 128 /* bits */ >> 3);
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
        case ARM_R:
        default: {
            cParts *pMiddle = m_pObj->getParts(MAN_ELBOW_R);
            pParts = pMiddle;
            start = pParts->getWorldTranslation();
            offset.set(-0.05f, 0.0f, 0.0f);
            offset *= m_pObj->getParts(MAN_HAND_R)->m_Mtx;
            end = offset;
            break;
        }
        case ARM_L: {
            cParts *pMiddle = m_pObj->getParts(MAN_ELBOW_L);
            pParts = pMiddle;
            start = pParts->getWorldTranslation();
            offset.set(0.05f, 0.0f, 0.0f);
            offset *= m_pObj->getParts(MAN_HAND_L)->m_Mtx;
            end = offset;
            break;
        }
        }
        dir = end - start;
        lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
        length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        u32 size = m_RingPointNum * 128 /* bits */ >> 3;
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
    case ARM_R:
    default: {
        cParts *pStart = m_pObj->getParts(MAN_SHOULDER_R);
        pParts = pStart;
        m_pShape[JOINT_NO] = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(MAN_ELBOW_R);
        pParts = pMiddle;
        m_pShape[JOINT_NO + 1] = pParts->getWorldTranslation();
        offset.set(-0.05f, 0.0f, 0.0f);
        offset *= m_pObj->getParts(MAN_HAND_R)->m_Mtx;
        m_pShape[JOINT_NO + 2] = offset;
        break;
    }
    case ARM_L: {
        cParts *pStart = m_pObj->getParts(MAN_SHOULDER_L);
        pParts = pStart;
        m_pShape[JOINT_NO] = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(MAN_ELBOW_L);
        pParts = pMiddle;
        m_pShape[JOINT_NO + 1] = pParts->getWorldTranslation();
        offset.set(0.05f, 0.0f, 0.0f);
        offset *= m_pObj->getParts(MAN_HAND_L)->m_Mtx;
        m_pShape[JOINT_NO + 2] = offset;
        break;
    }
    }
    int ballNo[BALL_NUM] = {0, 1, 2}; /* the ball of each joint */
    for (u32 j = 0; j < m_BallNum; j++) {
        const int *pBall = &ballNo[j];
        u32 no = getBallPointNo(j, QUAD_VERTEX_NUM);
        u32 shapeNo = getBallPointNo(*pBall, QUAD_POINT_NUM);
        for (i = 0; i < m_BallQuadNum; i++) {
            m_pPoint2[no] = m_pBallShape[shapeNo] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 1] = m_pBallShape[shapeNo + 1] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 2] = m_pBallShape[shapeNo + 2] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 3] = m_pBallShape[shapeNo + 1] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 4] = m_pBallShape[shapeNo + 2] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 5] = m_pBallShape[shapeNo + 3] + m_pShape[JOINT_NO + j];
            shapeNo += QUAD_POINT_NUM;
            no += QUAD_VERTEX_NUM;
        }
    }
}

void esp03::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (!m_pObj || m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT) {
        return;
    }
    f32 rate = 1.0f;
    if (m_VanishFrame) {
        rate = (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
    }
    u32 pointSize = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + PACKET_POINTS_SIZE;
    u32 size = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + PACKET_SIZE;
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
    if (m_Flag & FLAG_NO_DEPTH_TEST) {
        pRegs->test.data = SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZALWAYS);
    } else {
        pRegs->test.data = SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_ZGEQUAL);
    }
    pRegs->test.addr = SCE_GS_TEST_1;
    setAlphaReg(&pRegs->alpha);
    pRegs->clamp.data = 0;
    pRegs->clamp.addr = SCE_GS_CLAMP_1;
    int texNo = cVram_work.load(m_pTim2, cVram::TYPE_ALPHA);
    pRegs->tex0.data = cVram_work.getTex0(texNo);
    pRegs->tex0.addr = SCE_GS_TEX0_1;
    pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DisplayW() / 64, SCE_GS_PSMCT32, 0);
    pRegs->frame.addr = SCE_GS_FRAME_1;
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(BIT_OWN_ALPHA)) {
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
    pRegs->rgbaq.addr = SCE_GS_RGBAQ;
    pRegs->zbuf.data = SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE));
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
    /* g_EspCornerQ below is still that of the sprite that was drawn last: nothing sets it here */
    ESP_STRIP_PACKET::POINTS *pPoints = &pPacket->points;
    pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | GIF_EOP, 0, 1, SCE_GS_PRIM_TRI | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
    pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
    pPoints->gifRegs[1] = 0;
    cMatrix mtx;
    MtxCopy(mtx, CamWork()->m_ScreenMtx);
    int z;
    {
        cVec pos;
        if (m_ArmNo == ARM_R) {
            pos = m_pObj->getParts(MAN_ELBOW_R)->getWorldTranslation();
        } else {
            pos = m_pObj->getParts(MAN_HAND_L)->getWorldTranslation();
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
            outFlag = 0; /* OUT_... */
            pos = m_pPoint[first];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= OUT_TOP_LEFT;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= OUT_TOP_LEFT;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= OUT_TOP_LEFT;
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
            pos = m_pPoint[first + (SIDE_NUM + 1)];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= OUT_BOTTOM_LEFT;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= OUT_BOTTOM_LEFT;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= OUT_BOTTOM_LEFT;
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
                outFlag |= OUT_TOP_RIGHT;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= OUT_TOP_RIGHT;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= OUT_TOP_RIGHT;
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
            pos = m_pPoint[first + (SIDE_NUM + 2)];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= OUT_BOTTOM_RIGHT;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= OUT_BOTTOM_RIGHT;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= OUT_BOTTOM_RIGHT;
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
        first = m_BallQuadNum * QUAD_VERTEX_NUM * i;
        for (j = 0; j < m_BallQuadNum; j++) {
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            outFlag = 0; /* OUT_... */
            u32 p = j * QUAD_VERTEX_NUM + first;
            pos = m_pPoint2[p];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= OUT_TOP_LEFT;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= OUT_TOP_LEFT;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= OUT_TOP_LEFT;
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
                outFlag |= OUT_BOTTOM_LEFT;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= OUT_BOTTOM_LEFT;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= OUT_BOTTOM_LEFT;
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
                outFlag |= OUT_TOP_RIGHT;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= OUT_TOP_RIGHT;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= OUT_TOP_RIGHT;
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
                outFlag |= OUT_BOTTOM_RIGHT;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN)) {
                    outFlag |= OUT_BOTTOM_RIGHT;
                } else if (y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
                    outFlag |= OUT_BOTTOM_RIGHT;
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
    putPacketReg(pReg, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 0), SCE_GS_ZBUF_1);
    putPacketReg(pReg, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
    addOt(z, pPacket, 0);
}
