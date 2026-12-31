#include <new>
#include "esp31.h"
#include "cHeap.h"
#include "capVu0.h"
#include "fpu.h"
#include "memory.h"
#include "mtx.h"
#include "rnd.h"
#include "include_asm.h"

esp31::esp31() {
    m_pSpeed = 0;
}

esp31::~esp31() {
    if (m_pSpeed) {
        cHeap::owner(m_pSpeed)->free(m_pSpeed);
    }
}

int esp31::setup(tagEFF_PARAM *pParam) {
    m_PointNum = m_pEst->m_ParamB[1];
    if (m_PointNum > POINT_NUM_MAX || m_PointNum == 0) {
        m_PointNum = POINT_NUM_DEFAULT;
    }
    if (!espStrip::createBuffer(pParam, m_PointNum)) {
        return 0;
    }
    m_pSpeed = (cVec *)_MemoryAlloc(m_PointNum * sizeof(cVec), 16, EspHeap);
    if (!m_pSpeed) {
        return 0;
    }
    for (int i = 0; i < m_PointNum; i++) {
        m_pSpeed[i].set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    m_SwingAng = fRand1_1(&m_RandSeed) * PI;
    m_MaxLength = m_pEst->m_ParamF[0];
    m_Spring = m_pEst->m_ParamF[1];
    m_SpeedKeep = 1.0f - m_pEst->m_ParamF[2];
    m_Force.x = m_pEst->m_ParamF[3];
    m_Force.y = m_pEst->m_ParamF[4];
    m_Force.z = m_pEst->m_ParamF[5];
    m_SwingEnd = m_pEst->m_ParamB[2] + 2;
    m_SwingSize = itof(m_pEst->m_ParamB[3]) * 0.03f;
    m_SwingSpeed = itof(m_pEst->m_ParamB[4]) * 0.01f;
    m_AngY = (m_pEst->m_ParamB[5] + m_pEst->m_ParamB[7] * fRand1_1(&m_RandSeed)) * PI / 128.0f;
    m_AngZ = (m_pEst->m_ParamB[6] + m_pEst->m_ParamB[8] * fRand1_1(&m_RandSeed)) * PI / 128.0f;
    m_AngY = Adjust_theta(m_AngY);
    m_AngZ = Adjust_theta(m_AngZ);
    cVec pos = getWorldTranslation();
    for (int i = 0; i < m_PointNum; i++) {
        m_pPoint[i] = pos;
        m_pPacket[0]->regs.rgbaq.data = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE);
        m_pPacket[0]->regs.rgbaq.addr = SCE_GS_RGBAQ;
        m_pPacket[1]->regs.rgbaq.data = SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, PACKET_Q_ONE);
        m_pPacket[1]->regs.rgbaq.addr = SCE_GS_RGBAQ;
        f32 s = 1.0f;
        if (m_Flag & FLAG_FLIP_S) {
            s = -1.0f;
        }
        f32 t = 1.0f;
        if (m_Flag & FLAG_FLIP_T) {
            t = -1.0f;
        }
        m_pPacket[0]->points.point[i].side[0].st.s = 0.0f;
        m_pPacket[0]->points.point[i].side[0].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[0]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pPacket[0]->points.point[i].side[1].st.s = s;
        m_pPacket[0]->points.point[i].side[1].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[0]->points.point[i].side[1].st.addr = SCE_GS_ST;
        m_pPacket[1]->points.point[i].side[0].st.s = 0.0f;
        m_pPacket[1]->points.point[i].side[0].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[1]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pPacket[1]->points.point[i].side[1].st.s = s;
        m_pPacket[1]->points.point[i].side[1].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[1]->points.point[i].side[1].st.addr = SCE_GS_ST;
    }
    cMatrix mtx;
    MtxCopy(mtx, getWorldMatrix());
    cVec zero;
    MtxSetTrans(mtx, zero);
    return 1;
}

void esp31::update() {
    f32 rate = 1.0f;
    espStrip::update();
    m_SwingAng += m_SwingSpeed;
    m_SwingAng = Adjust_theta(m_SwingAng);
    cMatrix mtx;
    cVec rot;
    rot.y = m_AngY;
    rot.z = m_AngZ;
    rot.x = 0.0f;
    scaleSpeed(rot);
    MtxInitRotVec(mtx, rot, 4);
    static cVec s_Swing;
    s_Swing.x = m_SwingSize * capVu0Sin(m_SwingAng);
    s_Swing.z = m_SwingSize * capVu0Cos(m_SwingAng * 1.3f);
    s_Swing.y = 0.0f;
    s_Swing *= mtx;
    cVec force = m_Force;
    scaleSpeed(force);
    force *= mtx;
    for (int i = m_PointNum - 1; i > 0; i--) {
        cVec pull = m_pPoint[i - 1] - m_pPoint[i];
        sceVu0ScaleVector(pull, (const cVec &)pull, m_Spring);
        m_pSpeed[i] += pull;
    }
    for (int i = 0; i < m_PointNum - 1; i++) {
        cVec way = m_pPoint[i + 1] - m_pPoint[i];
        cVec pull;
        if (m_MaxLength != 0.0f) {
            f32 length = way.magnitude();
            if (length > m_MaxLength) {
                way *= m_MaxLength / length;
                m_pPoint[i + 1] = m_pPoint[i] + way;
                way = m_pPoint[i + 1] - m_pPoint[i];
                m_pSpeed[i + 1] -= way * m_Spring * 0.1f;
            }
        }
        VecScale(pull.v, way.v, m_Spring);
        m_pSpeed[i] += pull;
    }
    for (int i = 1; i < m_PointNum; i++) {
        if (m_pEst->m_ParamB[11] && i < m_SwingEnd) {
            m_pPoint[i] += s_Swing * rate;
            rate *= 0.97f;
        }
        m_pSpeed[i] += force;
        sceVu0ScaleVector(m_pSpeed[i], (const cVec &)m_pSpeed[i], m_SpeedKeep);
        m_pPoint[i] += m_pSpeed[i];
    }
    m_pPoint[0] = getWorldTranslation();
}
