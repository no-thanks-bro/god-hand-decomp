#include <new>
#include "cCockActButton.h"
#include "bit.h"

void cCockActButton::systemInit() {
    field_0x90 = 0;
    m_ID.initialize(ID_DATA_COMMON, ID_NO_ACT_BUTTON);
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    m_Pos.x = m_pWork[WORK_ALL]->m_X;
    m_Pos.y = m_pWork[WORK_ALL]->m_Y;
    m_MessNo = -1;
}

void cCockActButton::roomInit() {
    field_0x90 = 0;
    m_ID.startAnim();
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    m_Flag = 0;
    m_Type = 0;
}

void cCockActButton::move() {
    static u8 isTurnRight = 1;

    if (!(m_Flag & FLAG_ON)) {
        return;
    }
    for (u16 i = WORK_BUTTON; i < WORK_BUTTON + TYPE_BUTTON_NUM; i++) {
        m_pWork[i]->hide();
    }
    m_pWork[WORK_DOWN]->hide();
    m_pWork[WORK_TURN]->hide();
    m_pWork[WORK_BUTTON_BACK1]->hide();
    m_pWork[WORK_BUTTON_BACK0]->hide();
    bitOn(m_pWork[WORK_TURN_BACK]->m_Flag, cIDWork::NO_3);
    m_pWork[WORK_LEFT]->hide();
    m_pWork[WORK_ALL]->m_X = m_Pos.x;
    m_pWork[WORK_ALL]->m_Y = m_Pos.y;
    if (m_MessNo != -1) {
        m_pWork[WORK_TEXT0]->show();
        m_pWork[WORK_TEXT0]->m_MessageNo = m_MessNo;
        m_pWork[WORK_TEXT1]->show();
        m_pWork[WORK_TEXT1]->m_MessageNo = m_MessNo;
    } else {
        m_pWork[WORK_TEXT0]->hide();
        m_pWork[WORK_TEXT1]->hide();
    }
    switch (m_Type) {
    case 0:
    case 1:
    case 2:
    case 3:
        m_pWork[WORK_BUTTON_BACK1]->show();
        m_pWork[WORK_BUTTON_BACK0]->show();
        if (m_Type < TYPE_BUTTON_NUM) {
            m_pWork[WORK_BUTTON + m_Type]->show();
        }
        break;
    case TYPE_TURN:
        bitOff(m_pWork[WORK_TURN_BACK]->m_Flag, cIDWork::NO_3);
        m_pWork[WORK_TURN]->show();
        if (isTurnRight == 1) {
            m_pWork[WORK_TURN]->m_Rot += 0.523599f;
            m_pWork[WORK_TURN]->m_X += 5.0f;
            if (m_pWork[WORK_TURN]->m_Rot > 0.5235987f) {
                m_pWork[WORK_TURN]->m_Rot = 0.5235987f;
                m_pWork[WORK_TURN]->m_X = 5.0f;
                isTurnRight = 0;
            }
        } else {
            m_pWork[WORK_TURN]->m_Rot -= 0.523599f;
            m_pWork[WORK_TURN]->m_X -= 5.0f;
            if (m_pWork[WORK_TURN]->m_Rot < -0.5235987f) {
                m_pWork[WORK_TURN]->m_Rot = -0.5235987f;
                m_pWork[WORK_TURN]->m_X = -5.0f;
                isTurnRight = 1;
            }
        }
        if (m_MessNo != -1) {
            m_pWork[WORK_TEXT0]->show();
            m_pWork[WORK_TEXT0]->m_MessageNo = m_MessNo;
            m_pWork[WORK_TEXT1]->show();
            m_pWork[WORK_TEXT1]->m_MessageNo = m_MessNo;
        } else {
            m_pWork[WORK_TEXT0]->hide();
            m_pWork[WORK_TEXT1]->hide();
        }
        break;
    case TYPE_DOWN:
        m_pWork[WORK_DOWN]->show();
        m_pWork[WORK_DOWN]->m_Y += 4.0f;
        if (m_pWork[WORK_DOWN]->m_Y > m_pWork[WORK_DOWN]->m_pParam->m_Y + 10.0f) {
            m_pWork[WORK_DOWN]->m_Y = m_pWork[WORK_DOWN]->m_pParam->m_Y;
        }
        break;
    case TYPE_LEFT:
        m_pWork[WORK_LEFT]->show();
        m_pWork[WORK_LEFT]->m_X -= 6.0f;
        if (m_pWork[WORK_LEFT]->m_X < m_pWork[WORK_LEFT]->m_pParam->m_X - 20.0f) {
            m_pWork[WORK_LEFT]->m_X = m_pWork[WORK_LEFT]->m_pParam->m_X;
        }
        break;
    }
    m_ID.move();
}

void cCockActButton::trans() {
    if (!(m_Flag & FLAG_ON)) {
        return;
    }
    m_ID.trans();
}
