#include "cCockLoading.h"

void cCockLoading::systemInit() {
    m_ID.initialize(ID_DATA_COMMON, ID_NO_LOADING);
    m_MessNo = MESS_NONE;
}

void cCockLoading::roomInit() {
    cIDWork *pWork[3];

    m_ID.resetWork(WORK_LIGHT0);
    m_ID.resetWork(WORK_LIGHT1);
    m_ID.resetWork(WORK_LINE);
    m_ID.resetWork(WORK_TEXT);
    m_ID.startAnim();
    pWork[0] = m_ID.getIDWork(WORK_LIGHT0);
    pWork[1] = m_ID.getIDWork(WORK_LIGHT1);
    cIDWork *pLine = m_ID.getIDWork(WORK_LINE);
    pWork[2] = m_ID.getIDWork(WORK_TEXT);
    for (u16 i = 0; i < LIGHT_NUM; i++) {
        m_Uv[i].u1 = 1.0f;
        m_Uv[i].u0 = 2.0f;
        m_Uv[i].v0 = pWork[i]->m_V0;
        m_Uv[i].v1 = pWork[i]->m_V1;
    }
    m_LineX = pLine->m_X;
    m_LineW = LINE_W;
    m_LineOffsetX = 0.0f;
    field_0xbc = 0;
}

void cCockLoading::move() {
    cIDWork *pWork[3];

    pWork[0] = m_ID.getIDWork(WORK_LIGHT0);
    pWork[1] = m_ID.getIDWork(WORK_LIGHT1);
    cIDWork *pLine = m_ID.getIDWork(WORK_LINE);
    pWork[2] = m_ID.getIDWork(WORK_TEXT);
    for (u16 i = 0; i < LIGHT_NUM; i++) {
        m_Uv[i].u1 += 0.03f;
        m_Uv[i].u0 += 0.03f;
        if (m_Uv[i].u1 >= 2.0f) {
            m_Uv[i].u1 = 0.0f;
            m_LineW = 0.0f;
            m_LineOffsetX = 0.0f;
        }
        if (m_Uv[i].u0 >= 3.0f) {
            m_Uv[i].u0 = 1.0f;
        }
        pWork[i]->m_U0 = m_Uv[i].u0;
        pWork[i]->m_U1 = m_Uv[i].u1;
        pWork[i]->m_V0 = m_Uv[i].v0;
        pWork[i]->m_V1 = m_Uv[i].v1;
    }
    if (m_Uv[0].u1 < 1.0f) {
        m_LineW = m_Uv[0].u1 * 256.0f;
    } else if (m_Uv[0].u1 > 1.0f) {
        m_LineOffsetX = (m_Uv[0].u1 - 1.0f) * 256.0f;
    }
    pLine->m_X = m_LineX + m_LineOffsetX;
    pLine->m_W = m_LineW;
    if (m_MessNo != MESS_NONE) {
        pWork[2]->show();
        pWork[2]->m_MessageNo = m_MessNo;
    } else {
        pWork[2]->hide();
        pWork[2]->m_MessageNo = 0xFFFF;
    }
    m_ID.move();
}

void cCockLoading::trans() {
    m_ID.trans();
}
