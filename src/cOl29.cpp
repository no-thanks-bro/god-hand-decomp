#include <new>
#include "cOl29.h"
#include "cSnd.h"
#include "mtx.h"

static void (cOl29::*R0_func[])() = {
    &cOl29::R0_wait,
    &cOl29::R0_open,
    &cOl29::R0_close,
    &cOl29::R0_die
};

cOl29::cOl29() {
}

cOl29::~cOl29() {
}

int cOl29::Initialize() {
    cOmBase::Initialize();
    return 1;
}

void cOl29::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOl29::R0_wait() {
    m_IsMove = false;
    m_IsOpen = false;
}

void cOl29::R0_open() {
    switch (m_Rno1) {
    case MOVE_INIT: {
        if (m_IsOpen == true) {
            break;
        }
        cVec move;
        cVec pos(-0.7f, 0.0f, 0.0f);
        pos *= m_Mtx;
        move = *m_pPos - pos;
        m_Sub.initMove1_pos(this, -1, 10, move, 0.1f, 0.1f);
        Snd.SeCall(SE_BLK_2, 0x6B, *this, 0, 0, 0, 0);
        m_IsMove = true;
        m_Rno1 = MOVE_SLIDE;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case MOVE_SLIDE:
        if (!m_Sub.move()) {
            m_IsOpen = true;
            m_IsMove = false;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOl29::R0_close() {
    switch (m_Rno1) {
    case MOVE_INIT: {
        if (m_IsOpen == false) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        cVec move;
        cVec pos(0.7f, 0.0f, 0.0f);
        pos *= m_Mtx;
        move = *m_pPos - pos;
        m_Sub.initMove1_pos(this, -1, 10, move, 0.1f, 0.1f);
        Snd.SeCall(SE_BLK_2, 0x6B, *this, 0, 0, 0, 0);
        m_IsMove = true;
        m_Rno1 = MOVE_SLIDE;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case MOVE_SLIDE:
        if (!m_Sub.move()) {
            m_IsOpen = false;
            m_IsMove = false;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOl29::R0_die() {
    dieCommon();
}

void cOl29::setOpen() {
    if (m_IsOpen == false) {
        m_Rno0 = R0_OPEN;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl29::setClose() {
    if (m_IsOpen == true) {
        m_Rno0 = R0_CLOSE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl29::setOpenFix() {
    if (m_IsOpen == false) {
        cVec pos = *getPos();
        setPos(pos);
        m_IsOpen = true;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl29::setCloseFix() {
    if (m_IsOpen == true) {
        cVec pos = *getPos();
        setPos(pos);
        m_IsOpen = false;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

u8 cOl29::isOpen() {
    return m_IsOpen;
}
