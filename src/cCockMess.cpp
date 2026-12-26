#include "cCockMess.h"

void cCockMess::systemInit() {
    m_ID.initialize(ID_DATA_COMMON, ID_NO_MESS);
    m_MessNo = MESS_NONE;
}

void cCockMess::roomInit() {
    m_ID.startAnim();
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
}

void cCockMess::move() {
    if (m_MessNo != MESS_NONE) {
        m_pWork[WORK_TEXT0]->m_MessageNo = m_MessNo;
        m_pWork[WORK_TEXT1]->m_MessageNo = m_MessNo;
    }
    m_ID.move();
}

void cCockMess::trans() {
    if (m_MessNo != MESS_NONE) {
        m_ID.trans();
    }
}

void cCockMess::SetMessNo(u16 no, f32 x, f32 y, u8 alpha) {
    if (m_MessNo == MESS_NONE) {
        m_MessNo = no;
        m_pWork[WORK_TEXT0]->m_X = x;
        m_pWork[WORK_TEXT0]->m_Y = y;
        m_pWork[WORK_BACK]->m_Color.c.a = alpha;
    }
}
