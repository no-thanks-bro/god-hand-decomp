#include <new>
#include "esp37.h"
#include "cCamera.h"
#include "cHeap.h"
#include "dbEffErr.h"
#include "display.h"
#include "fpu.h"
#include "memory.h"
#include "mtx.h"
#include "texture.h"

esp37::esp37() {
    m_pPoint = 0;
    m_pShape = 0;
    m_pTubePacket[0] = 0;
    m_pTubePacket[1] = 0;
    m_pSpareBuffer[0] = 0;
    m_pSpareBuffer[1] = 0;
}

esp37::~esp37() {
    if (m_pTubePacket[0]) {
        cHeap::owner(m_pTubePacket[0])->free(m_pTubePacket[0]);
    }
    if (m_pTubePacket[1]) {
        cHeap::owner(m_pTubePacket[1])->free(m_pTubePacket[1]);
    }
    if (m_pSpareBuffer[0]) {
        cHeap::owner(m_pSpareBuffer[0])->free(m_pSpareBuffer[0]);
    }
    if (m_pSpareBuffer[1]) {
        cHeap::owner(m_pSpareBuffer[1])->free(m_pSpareBuffer[1]);
    }
    if (m_pShape) {
        cHeap::owner(m_pShape)->free(m_pShape);
    }
}

int esp37::setup(tagEFF_PARAM *pParam) {
    m_StartRadiusX = m_pEst->m_ParamI[0] / 100.0f;
    m_StartRadiusY = m_pEst->m_ParamI[1] / 100.0f;
    m_EndRadiusX = m_pEst->m_ParamI[2] / 100.0f;
    m_EndRadiusY = m_pEst->m_ParamI[3] / 100.0f;
    m_Offset[0].set(m_pEst->m_ParamF[0], m_pEst->m_ParamF[1], m_pEst->m_ParamF[2], 1.0f);
    m_Offset[1].set(m_pEst->m_ParamF[3], m_pEst->m_ParamF[4], m_pEst->m_ParamF[5], 1.0f);
    m_OffsetSpeed.set(m_pEst->m_ParamF[6], m_pEst->m_ParamF[7], m_pEst->m_ParamF[8], 1.0f);
    m_Target = m_Offset[1];
    m_IsMoving = false;
    if (m_OffsetSpeed != ZeroVec) {
        m_IsMoving = true;
        m_Offset[1] = m_Offset[0];
    }
    m_IsToObj[0] = m_pEst->m_ParamB[0] != 0;
    m_IsToObj[1] = m_pEst->m_ParamB[1] != 0;
    m_PartsNo[0] = m_pEst->m_ParamB[2];
    m_PartsNo[1] = m_pEst->m_ParamB[3];
    field_0x318 = m_pEst->m_ParamB[4] != 0;
    m_TubeNum = 1;
    m_RingPointNum = (SIDE_NUM + 1) * 2;
    m_TriangleNum = SIDE_NUM * 2;
    m_SideNum = SIDE_NUM;
    m_VertexNum = SIDE_NUM * QUAD_VERTEX_NUM;
    u32 size = m_VertexNum * sizeof(ESP_STRIP_PACKET::VERTEX) + PACKET_ALLOC_SIZE;
    m_pTubePacket[0] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pTubePacket[0]) {
        return 0;
    }
    m_pTubePacket[1] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pTubePacket[1]) {
        return 0;
    }
    m_pPoint = (cVec *)_MemoryAlloc(m_RingPointNum * m_TubeNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint) {
        return 0;
    }
    m_pShape = (cVec *)_MemoryAlloc((m_RingPointNum + 2) * sizeof(cVec), 16, EspHeap);
    if (!m_pShape) {
        return 0;
    }
    if (m_StartRadiusY == 0.0f) {
        m_StartRadiusY = 0.1f;
    }
    if (m_StartRadiusX == 0.0f) {
        m_StartRadiusX = 0.1f;
    }
    /* the ring at the start; 1.414f: the root of 2, for the points at 45 degrees */
    m_pShape[0].set(-m_StartRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[1].set(-m_StartRadiusX / 1.414f, m_StartRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[2].set(0.0f, m_StartRadiusY, 0.0f, 1.0f);
    m_pShape[3].set(m_StartRadiusX / 1.414f, m_StartRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[4].set(m_StartRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[5].set(m_StartRadiusX / 1.414f, -m_StartRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[6].set(0.0f, -m_StartRadiusY, 0.0f, 1.0f);
    m_pShape[7].set(-m_StartRadiusX / 1.414f, -m_StartRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[8].set(-m_StartRadiusX, 0.0f, 0.0f, 1.0f);
    if (m_EndRadiusY == 0.0f) {
        m_EndRadiusY = 0.1f;
    }
    if (m_EndRadiusX == 0.0f) {
        m_EndRadiusX = 0.1f;
    }
    m_pShape[9].set(-m_EndRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[10].set(-m_EndRadiusX / 1.414f, m_EndRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[11].set(0.0f, m_EndRadiusY, 0.0f, 1.0f);
    m_pShape[12].set(m_EndRadiusX / 1.414f, m_EndRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[13].set(m_EndRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[14].set(m_EndRadiusX / 1.414f, -m_EndRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[15].set(0.0f, -m_EndRadiusY, 0.0f, 1.0f);
    m_pShape[16].set(-m_EndRadiusX / 1.414f, -m_EndRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[17].set(-m_EndRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[18].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[19].set(0.0f, 0.0f, 0.0f, 1.0f);
    if (m_IsToObj[0] || m_IsToObj[1]) {
        if (!m_pObj) {
            printEffErr(this, "esp36 : Parent Ptr is NULL!");
            return 0;
        }
        for (int i = 0; i < END_NUM; i++) {
            if (m_IsToObj[i] && m_PartsNo[i] != -1 && !m_pObj->getParts(m_PartsNo[i])) {
                printEffErr(this, "esp36 : ParentNo0[%d] is INVALID!", m_PartsNo[i]);
                return 0;
            }
        }
    }
    return 1;
}

void esp37::update() {
    espBase::update();
    if (m_IsMoving) {
        m_Offset[1] += m_OffsetSpeed;
        if (m_OffsetSpeed.x > 0.0f) {
            if (m_Offset[1].x > m_Target.x) {
                m_Offset[1].x = m_Target.x;
            }
        }
        if (m_OffsetSpeed.y > 0.0f) {
            if (m_Offset[1].y > m_Target.y) {
                m_Offset[1].y = m_Target.y;
            }
        }
        if (m_OffsetSpeed.z > 0.0f) {
            if (m_Offset[1].z > m_Target.z) {
                m_Offset[1].z = m_Target.z;
            }
        }
        if (m_OffsetSpeed.x < 0.0f) {
            if (m_Offset[1].x < m_Target.x) {
                m_Offset[1].x = m_Target.x;
            }
        }
        if (m_OffsetSpeed.y < 0.0f) {
            if (m_Offset[1].y < m_Target.y) {
                m_Offset[1].y = m_Target.y;
            }
        }
        if (m_OffsetSpeed.z < 0.0f) {
            if (m_Offset[1].z < m_Target.z) {
                m_Offset[1].z = m_Target.z;
            }
        }
        f32 length[2]; /* the whole way and the part that is done */
        f32 radius[2]; /* x and y */
        length[0] = capVu0LengthAB(m_Offset[0], m_Target);
        length[1] = capVu0LengthAB(m_Offset[0], m_Offset[1]);
        f32 rate = length[1] / length[0];
        radius[0] = m_StartRadiusX + (m_EndRadiusX - m_StartRadiusX) * rate;
        radius[1] = m_StartRadiusY + (m_EndRadiusY - m_StartRadiusY) * rate;
        m_pShape[9].set(-radius[0], 0.0f, 0.0f, 1.0f);
        m_pShape[10].set(-radius[0] / 1.414f, radius[1] / 1.414f, 0.0f, 1.0f);
        m_pShape[11].set(0.0f, radius[1], 0.0f, 1.0f);
        m_pShape[12].set(radius[0] / 1.414f, radius[1] / 1.414f, 0.0f, 1.0f);
        m_pShape[13].set(radius[0], 0.0f, 0.0f, 1.0f);
        m_pShape[14].set(radius[0] / 1.414f, -radius[1] / 1.414f, 0.0f, 1.0f);
        m_pShape[15].set(0.0f, -radius[1], 0.0f, 1.0f);
        m_pShape[16].set(-radius[0] / 1.414f, -radius[1] / 1.414f, 0.0f, 1.0f);
        m_pShape[17].set(-radius[0], 0.0f, 0.0f, 1.0f);
        if (m_Offset[1] == m_Target) {
            m_IsMoving = false;
            m_pShape[9].set(-m_EndRadiusX, 0.0f, 0.0f, 1.0f);
            m_pShape[10].set(-m_EndRadiusX / 1.414f, m_EndRadiusY / 1.414f, 0.0f, 1.0f);
            m_pShape[11].set(0.0f, m_EndRadiusY, 0.0f, 1.0f);
            m_pShape[12].set(m_EndRadiusX / 1.414f, m_EndRadiusY / 1.414f, 0.0f, 1.0f);
            m_pShape[13].set(m_EndRadiusX, 0.0f, 0.0f, 1.0f);
            m_pShape[14].set(m_EndRadiusX / 1.414f, -m_EndRadiusY / 1.414f, 0.0f, 1.0f);
            m_pShape[15].set(0.0f, -m_EndRadiusY, 0.0f, 1.0f);
            m_pShape[16].set(-m_EndRadiusX / 1.414f, -m_EndRadiusY / 1.414f, 0.0f, 1.0f);
            m_pShape[17].set(-m_EndRadiusX, 0.0f, 0.0f, 1.0f);
        }
    }
    cVec pos[END_NUM];
    cMatrix rot;
    cVec offset;
    int i;
    for (i = 0; i < END_NUM; i++) {
        if (m_IsToObj[i]) {
            offset = m_Offset[i];
            if (m_PartsNo[i] == -1) {
                cMatrix mtx(m_pObj->m_Mtx);
                mtx.m[3][0] = mtx.m[3][1] = mtx.m[3][2] = 0.0f;
                sceVu0ApplyMatrix(offset, mtx, offset);
                pos[i] = m_pObj->cParts::getWorldTranslation() + offset;
            } else {
                cParts *pParts = m_pObj->getParts(m_PartsNo[i]);
                if (pParts) {
                    cMatrix mtx(pParts->m_Mtx);
                    mtx.m[3][0] = mtx.m[3][1] = mtx.m[3][2] = 0.0f;
                    sceVu0ApplyMatrix(offset, mtx, offset);
                    pos[i] = pParts->getWorldTranslation() + offset;
                }
            }
        } else {
            pos[i] = m_Offset[i] + getWorldTranslation();
        }
    }
    cVec dir = pos[1] - pos[0];
    f32 lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
    f32 length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    memcpy(m_pPoint, m_pShape, m_RingPointNum * 128 /* bits */ >> 3);
    for (i = m_RingPointNum / 2; i < m_RingPointNum; i++) {
        m_pPoint[i].z = length;
    }
    rot.setUnit();
    sceVu0RotMatrixX(rot, rot, -capVu0Atan2(dir.y, lengthXZ));
    sceVu0RotMatrixY(rot, rot, capVu0Atan2(dir.x, dir.z));
    sceVu0CopyVector(rot[3], pos[0]);
    for (i = 0; i < m_RingPointNum; i++) {
        m_pPoint[i] *= rot;
    }
}

void esp37::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT && !isFlag(BIT_OWN_ALPHA)) {
        return;
    }
    f32 rate = 1.0f;
    if (m_VanishFrame) {
        rate = (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
    }
    u32 pointSize = m_VertexNum * sizeof(ESP_STRIP_PACKET::VERTEX) + PACKET_POINTS_SIZE;
    u32 size = m_VertexNum * sizeof(ESP_STRIP_PACKET::VERTEX) + PACKET_SIZE;
    ESP_STRIP_PACKET *pPacket;
    if (Sys.m_FrameNo & 1) {
        pPacket = m_pTubePacket[0];
    } else {
        pPacket = m_pTubePacket[1];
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
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_WRITE_ALPHA) {
        pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0);
    } else {
        pRegs->frame.data = SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0xFF000000);
    }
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
    pRegs->zbuf.data = SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 1);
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
        cVec pos = getWorldTranslation();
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
    for (i = 0; i < m_TubeNum; i++) {
        u32 first = i * m_RingPointNum;
        for (j = 0; j < m_SideNum; j++) {
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            int outFlag = 0; /* OUT_... */
            pos = m_pPoint[first];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= OUT_TOP_LEFT;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN) || y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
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
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN) || y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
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
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN) || y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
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
                if (x < 0x800 - ESP_CLIP_MARGIN - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + (0x800 + ESP_CLIP_MARGIN) || y < DISPLAY_TOP - ESP_CLIP_MARGIN || y > DISPLAY_TOP + DISPLAY_H + ESP_CLIP_MARGIN) {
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
    u64 *pReg = (u64 *)&pPacket->points.point[no];
    putPacketReg(pReg, SCE_GS_SET_ZBUF(DISP_DEPTH_PAGE, DISP_ZBUF_PSM, 0), SCE_GS_ZBUF_1);
    putPacketReg(pReg, SCE_GS_SET_FRAME(DISP_TEX_PAGE, DISPLAY_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
    addOt(z, pPacket, 0);
}
