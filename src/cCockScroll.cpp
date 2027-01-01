#include "cCockScroll.h"
#include "cMessage.h"

void cCockScroll::systemInit() {
    m_ID.initialize(ID_DATA_COMMON, ID_NO_SCROLL);
    m_OtherID.initialize(ID_DATA_COMMON, ID_NO_SCROLL_OTHER);
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    m_MessNum = 0;
    reset();
}

void cCockScroll::roomInit() {
    reset();
    m_MessNum = 0;
    m_ID.startAnim();
}

void cCockScroll::reset() {
    m_State = STATE_WAIT;
    field_0x7a = 0;
    field_0x7b = 0;
    field_0x7c = 0;
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_ID.resetWork(i);
    }
    m_ID.getIDWork(WORK_ROOT)->m_Y = -50.0f;
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_OtherID.resetWork(i);
    }
    m_OtherID.getIDWork(WORK_ROOT)->m_Y = -50.0f;
    m_Timer = TEXT_TIME;
}

void cCockScroll::OnScroll(u16 no, u16 type) {
    if (m_MessNum < MESS_NUM) {
        switch (type) {
        case TYPE_0:
            m_MessNo[m_MessNum] = no + cMessage::TEXT_COMMAND;
            break;
        case TYPE_1:
            m_MessNo[m_MessNum] = no + cMessage::TEXT_SKILL;
            break;
        }
        if (m_Flag & FLAG_2) {
            m_pWork[WORK_ROOT]->m_X += 50.0f;
        }
        m_Flag &= ~FLAG_2;
        m_Type[m_MessNum] = type;
        m_MessNum++;
    }
}

void cCockScroll::move() {
    if (m_State != STATE_WAIT && m_State != STATE_NEXT) {
        if (m_Type[0] == TYPE_0) {
            for (u16 i = 0; i < WORK_NUM; i++) {
                m_pWork[i] = m_ID.getIDWork(i);
            }
        } else {
            for (u16 i = 0; i < WORK_NUM; i++) {
                m_pWork[i] = m_OtherID.getIDWork(i);
            }
        }
    }
    f32 y = 0.0f;
    if (m_Flag & FLAG_LOW) {
        y = 50.0f;
    }
    m_Flag &= ~FLAG_LOW;
    switch (m_State) {
    case STATE_WAIT:
        if (m_MessNum) {
            m_State++;
        }
        break;
    case STATE_IN:
        m_pWork[WORK_ROOT]->m_Y += 10.0f;
        m_pWork[WORK_ROOT]->m_Rot = (1.0f - (m_pWork[WORK_ROOT]->m_pParam->m_Y - m_pWork[WORK_ROOT]->m_Y) /
            (m_pWork[WORK_ROOT]->m_pParam->m_Y - -50.0f)) * 9.424776f;
        if (m_pWork[WORK_ROOT]->m_Y > m_pWork[WORK_ROOT]->m_pParam->m_Y + y) {
            m_pWork[WORK_ROOT]->m_Rot = 0.0f;
            m_pWork[WORK_ROOT]->m_Y = m_pWork[WORK_ROOT]->m_pParam->m_Y + y;
            m_State++;
        }
        break;
    case STATE_BOARD_IN:
        m_pWork[WORK_BOARD]->m_ScaleX += 0.3f;
        m_pWork[WORK_BOARD]->show();
        if (m_pWork[WORK_BOARD]->m_ScaleX > 1.3f) {
            m_pWork[WORK_BOARD]->m_ScaleX = 1.3f;
            m_Timer = TEXT_TIME;
            m_State++;
        }
        break;
    case STATE_TEXT:
        Message->m_ScrollMessNo = m_MessNo[0];
        m_pWork[WORK_TEXT]->m_MessageNo = cMessage::TEXT_GET;
        m_pWork[WORK_TEXT]->show();
        m_Timer--;
        if (m_Timer < 0) {
            m_pWork[WORK_TEXT]->hide();
            m_State++;
        }
        break;
    case STATE_BOARD_OUT:
        m_pWork[WORK_BOARD]->m_ScaleX -= 0.3f;
        if (m_pWork[WORK_BOARD]->m_ScaleX < 0.0f) {
            m_pWork[WORK_BOARD]->hide();
            m_pWork[WORK_BOARD]->m_ScaleX = 0.0f;
            m_State++;
        }
        break;
    case STATE_OUT:
        m_pWork[WORK_ROOT]->m_X -= 10.0f;
        if (m_pWork[WORK_ROOT]->m_X < -50.0f) {
            m_pWork[WORK_ROOT]->m_Y = -50.0f;
            m_State++;
        }
        break;
    case STATE_NEXT:
        for (u32 i = 0; i < m_MessNum - 1; i++) {
            m_MessNo[i] = m_MessNo[i + 1];
            m_Type[i] = m_Type[i + 1];
        }
        m_MessNo[m_MessNum - 1] = 0;
        m_Type[m_MessNum - 1] = 0;
        m_MessNum--;
        reset();
        m_State = STATE_WAIT;
        break;
    }
    if (m_State != STATE_WAIT && m_State != STATE_NEXT) {
        if (m_Type[0] == TYPE_0) {
            m_pWork[WORK_TITLE]->m_MessageNo = cMessage::TEXT_ROULETTE;
            m_ID.move();
        } else {
            m_pWork[WORK_TITLE]->m_MessageNo = cMessage::TEXT_TECHNIQUE;
            m_OtherID.move();
        }
    }
}

void cCockScroll::trans() {
    if (m_State != STATE_WAIT && m_State != STATE_NEXT) {
        if (m_Type[0] == TYPE_0) {
            m_ID.trans();
        } else {
            m_OtherID.trans();
        }
    }
}
