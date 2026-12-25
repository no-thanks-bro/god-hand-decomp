#include <new>
#include "cOl16.h"

static void (cOl16::*R0_func[])() = {
    &cOl16::R0_wait,
    &cOl16::R0_fall,
    &cOl16::R0_die
};

cOl16::cOl16() {
}

cOl16::~cOl16() {
}

int cOl16::Initialize() {
    cOmBase::Initialize();
    m_FallSpeed = 0.0f;
    return 1;
}

void cOl16::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
        calcParts();
        calcWorldParts();
    }
}

void cOl16::R0_wait() {
}

void cOl16::R0_fall() {
    m_FallSpeed += 0.008f;
    if (m_FallSpeed >= 2.0f) {
        m_FallSpeed = 2.0f;
    }
    m_Rot.x += m_FallSpeed * m_FallSpeed * (3.14159265f / 180.0f);
    if (m_Rot.x >= 3.14159265f / 2.0f) {
        m_Rot.x = 3.14159265f / 2.0f;
    }
}

void cOl16::R0_die() {
    dieCommon();
}
