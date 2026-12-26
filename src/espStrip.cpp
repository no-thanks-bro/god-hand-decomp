#include "espStrip.h"
#include "cHeap.h"
#include "cSpline.h"
#include "memory.h"
#include "mtx.h"
#include "include_asm.h"

espStrip::~espStrip() {
    if (m_pColorPacket[0]) {
        cHeap::owner(m_pColorPacket[0])->free(m_pColorPacket[0]);
    }
    if (m_pColorPacket[1]) {
        cHeap::owner(m_pColorPacket[1])->free(m_pColorPacket[1]);
    }
    if (m_pPacket[0]) {
        cHeap::owner(m_pPacket[0])->free(m_pPacket[0]);
    }
    if (m_pPacket[1]) {
        cHeap::owner(m_pPacket[1])->free(m_pPacket[1]);
    }
    if (m_pPoint) {
        cHeap::owner(m_pPoint)->free(m_pPoint);
    }
    if (m_pPoint2) {
        cHeap::owner(m_pPoint2)->free(m_pPoint2);
    }
}

INCLUDE_ASM(createBuffer__8espStripP12tagEFF_PARAMUi);

esp09::esp09() {
}

esp09::~esp09() {
}

int esp09::setup(tagEFF_PARAM *pParam) {
    m_PointNum = m_pEst->m_ParamB[1];
    if (m_PointNum > POINT_NUM_MAX || m_PointNum == 0) {
        m_PointNum = POINT_NUM_DEFAULT;
    }
    if (!espStrip::createBuffer(pParam, m_PointNum)) {
        return 0;
    }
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
        if (!(m_Flag & FLAG_FLIP_T)) {
            t = -1.0f;
        }
        m_pPacket[0]->points.point[i].side[0].st.s = 0.0f;
        m_pPacket[0]->points.point[i].side[0].st.t = t * i / (m_PointNum - 1) * m_RepeatT;
        m_pPacket[0]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pPacket[0]->points.point[i].side[1].st.s = s;
        m_pPacket[0]->points.point[i].side[1].st.t = m_pPacket[0]->points.point[i].side[0].st.t;
        m_pPacket[0]->points.point[i].side[1].st.addr = SCE_GS_ST;
        m_pPacket[1]->points.point[i].side[0].st.s = 0.0f;
        m_pPacket[1]->points.point[i].side[0].st.t = m_pPacket[0]->points.point[i].side[0].st.t;
        m_pPacket[1]->points.point[i].side[0].st.addr = SCE_GS_ST;
        m_pPacket[1]->points.point[i].side[1].st.s = s;
        m_pPacket[1]->points.point[i].side[1].st.t = m_pPacket[0]->points.point[i].side[0].st.t;
        m_pPacket[1]->points.point[i].side[1].st.addr = SCE_GS_ST;
    }
    cMatrix mtx;
    MtxCopy(mtx, getWorldMatrix());
    cVec zero;
    MtxSetTrans(mtx, zero);
    m_DivNum = (u8)m_pEst->m_ParamB[0] + 1;
    if (m_pEst->m_ParamB[2]) {
        m_StripFlag |= STRIP_THIN_ENDS;
    }
    return 1;
}

void esp09::update() {
    espStrip::update();
    for (int i = m_PointNum - 1; i > 0; i--) {
        m_pPoint[i] = m_pPoint[i - 1];
    }
    m_pPoint[0] = getWorldTranslation();
    if (!(m_Flag & FLAG_DEPTH)) {
        for (int i = 0; i < m_PointNum - 1; i++) {
            m_pPoint[i].z = 65520.0f;
        }
    }
}

void espStrip::update() {
    espBase::update();
    if (m_ScrollSpeed != 0.0f) {
        m_Scroll += m_ScrollSpeed;
        if (m_Scroll > 1.0f) {
            m_Scroll -= 1.0f;
        }
        if (m_Scroll < 0.0f) {
            m_Scroll += 1.0f;
        }
    }
}

INCLUDE_ASM(Trans__8espStrip);

void espStrip::getSmoothPoint(cVec *pPoint, cVec &out, int no) {
    f32 rate = (f32)(no % m_DivNum) / m_DivNum;
    int first = no / m_DivNum;
    if (first == 0) {
        Spline.setBasePoint(pPoint);
        Spline.getPoint(out, rate);
    } else {
        Spline.setBasePoint(&pPoint[first - 1]);
        Spline.getPoint(out, rate + 1.0f);
    }
}

INCLUDE_ASM(TransSmooth__8espStrip);
