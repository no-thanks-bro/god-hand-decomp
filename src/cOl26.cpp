#include <new>
#include "cOl26.h"
#include "cEmManage.h"
#include "cSnd.h"

static void (cOl26::*R0_func[])() = {
    &cOl26::R0_wait,
    &cOl26::R0_open,
    &cOl26::R0_die
};

cOl26::cOl26() {
}

cOl26::~cOl26() {
}

int cOl26::Initialize() {
    cOmBase::Initialize();
    m_ModelFlag |= MODEL_CLIP_OFF;
    return 1;
}

void cOl26::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOl26::R0_open() {
    f32 rate = g_EmManage.GetSpeedRate();

    switch (m_Rno1) {
    case OPEN_INIT:
        if (m_IsOpen == 1) {
            break;
        }
        m_Timer = 7.0f;
        m_Rno1 = OPEN_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case OPEN_WAIT:
        m_Timer -= rate;
        if (m_Timer < 0.0f) {
            m_Timer = 25.0f;
            m_OpenSpeed = 0.01f;
            m_Rno1 = OPEN_FALL;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case OPEN_FALL:
        m_Rot.x -= m_OpenSpeed * rate * (PI / 180.0f);
        m_OpenSpeed += m_OpenSpeed * 0.16f * rate;
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            Snd.SeCall(SE_BLK_ROOM, 230, *this, 0, 0, 0, 0);
            m_Timer = 1000.0f;
        }
        if (m_Rot.x <= -PI / 2.0f) {
            SetEffect(eEffDataType_Room, eEffId_1, 0, 0, -1, EFF_OWNER_SAME);
            Snd.SeCall(SE_BLK_ROOM, 231, *this, 0, 0, 0, 0);
            m_Rot.x = -PI / 2.0f;
            m_IsOpen = 1;
            m_Timer = 15.0f;
            m_Rno1 = OPEN_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case OPEN_END:
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            setRno(this, R0_WAIT, 0, 0, 0);
        }
        break;
    }
}

void cOl26::R0_wait() {
}

void cOl26::R0_die() {
    dieCommon();
}

void cOl26::setOpen() {
    if (!m_IsOpen) {
        setRno(this, R0_OPEN, 0, 0, 0);
    }
}

int cOl26::isOpen() {
    return m_IsOpen;
}
