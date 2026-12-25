#include <new>
#include "cOl22.h"
#include "cSnd.h"

static void (cOl22::*R0_func[])() = {
    &cOl22::R0_wait,
    &cOl22::R0_open,
    &cOl22::R0_close,
    &cOl22::R0_die
};

cOl22::cOl22() {
}

cOl22::~cOl22() {
}

int cOl22::Initialize() {
    cOmBase::Initialize();
    m_IsMove = false;
    m_ModelFlag |= 0x10000;
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    return 1;
}

void cOl22::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOl22::R0_wait() {
}

void cOl22::R0_open() {
    switch (m_Rno1) {
    case MOVE_INIT: {
        if (m_IsOpen == true) {
            break;
        }
        cVec ang(-90.0f * (PI / 180.0f), 0.0f, 0.0f);
        m_Sub.initMove1_ang(this, 0, 90, ang, 0.2f, 0.0f, 0);
        m_Sub.setVibration(5, 5, 2.0f, 0.5f, 2.0f);
        m_Timer = 7;
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case MOVE_WAIT:
        if (m_Timer < 0) {
            m_Rno1 = MOVE_TURN;
            m_Rno2 = 0;
            m_Rno3 = 0;
            Snd.SeCall(SE_BLK_2, 0x1F, -1, -1, 0, 0);
        }
        m_Timer--;
        break;
    case MOVE_TURN:
        if (!m_Sub.move()) {
            Snd.SeCall(SE_BLK_2, 0x20, -1, -1, 0, 0);
            m_IsOpen = true;
            m_IsMove = false;
            m_Timer = 15;
            m_Rno1 = MOVE_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case MOVE_END:
        if (m_Timer < 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    }
}

void cOl22::R0_close() {
    switch (m_Rno1) {
    case MOVE_INIT: {
        if (m_IsOpen == false) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        cVec ang(90.0f * (PI / 180.0f), 0.0f, 0.0f);
        m_Sub.initMove1_ang(this, 0, 90, ang, 0.2f, 0.0f, 0);
        m_Sub.setVibration(5, 5, 2.0f, 0.5f, 2.0f);
        m_Timer = 7;
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case MOVE_WAIT:
        if (m_Timer < 0) {
            m_Rno1 = MOVE_TURN;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    case MOVE_TURN:
        if (!m_Sub.move()) {
            m_IsOpen = false;
            m_IsMove = false;
            m_Timer = 15;
            m_Rno1 = MOVE_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case MOVE_END:
        if (m_Timer < 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    }
}

void cOl22::R0_die() {
    dieCommon();
}

void cOl22::setOpen() {
    if (m_IsOpen == false) {
        m_IsMove = true;
        m_Rno0 = R0_OPEN;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl22::setOpenFix() {
    if (m_IsOpen == false) {
        if (getParts(0)) {
            getParts(0)->m_Rot.set(-90.0f * (PI / 180.0f), 0.0f, 0.0f);
        }
        m_IsOpen = true;
        m_IsMove = false;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl22::setCloseFix() {
    if (m_IsOpen == true) {
        if (getParts(1)) {
            getParts(1)->m_Rot.set(90.0f * (PI / 180.0f), 0.0f, 0.0f);
        }
        m_IsOpen = false;
        m_IsMove = false;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

u8 cOl22::isOpen() {
    return m_IsOpen;
}
