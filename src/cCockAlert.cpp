#include <new>
#include "cCockAlert.h"

void cCockAlert::systemInit() {
    field_0x90 = 0;
    m_ID.initialize(ID_DATA_COMMON, ID_NO_ALERT);
    for (u16 i = 0; i < ALERT_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
}

void cCockAlert::roomInit() {
    field_0x90 = 0;
    m_ID.startAnim();
    for (u16 i = 0; i < ALERT_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    m_Flag = 0;
}

void cCockAlert::move() {
    if (m_pWork[0]->isHide() && (m_Flag & FLAG_ALERT0)) {
        m_pWork[0]->show();
    } else if (!m_pWork[0]->isHide() && !(m_Flag & FLAG_ALERT0)) {
        m_pWork[0]->hide();
    }
    if (m_pWork[1]->isHide() && (m_Flag & FLAG_ALERT1)) {
        m_pWork[1]->show();
    } else if (!m_pWork[1]->isHide() && !(m_Flag & FLAG_ALERT1)) {
        m_pWork[1]->hide();
    }
    if (m_pWork[2]->isHide() && (m_Flag & FLAG_ALERT2)) {
        m_pWork[2]->show();
    } else if (!m_pWork[2]->isHide() && !(m_Flag & FLAG_ALERT2)) {
        m_pWork[2]->hide();
    }
    if (m_pWork[3]->isHide() && (m_Flag & FLAG_ALERT3)) {
        m_pWork[3]->show();
    } else if (!m_pWork[3]->isHide() && !(m_Flag & FLAG_ALERT3)) {
        m_pWork[3]->hide();
    }
    m_Flag &= ~FLAG_ALERT0;
    m_Flag &= ~FLAG_ALERT1;
    m_Flag &= ~FLAG_ALERT2;
    m_Flag &= ~FLAG_ALERT3;
    m_ID.move();
}

void cCockAlert::trans() {
    m_ID.trans();
}
