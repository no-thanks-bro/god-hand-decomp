#include <new>
#include "cOmb2.h"

static void (cOmb2::*R0_func[])() = {
    &cOmb2::R0_wait,
    &cOmb2::R0_move,
    &cOmb2::R0_die
};

cOmb2::cOmb2() {
    field_0x600 = 0;
}

cOmb2::~cOmb2() {
}

int cOmb2::Initialize() {
    cOmBase::Initialize();
    m_Rno0 = R0_WAIT;
    return 1;
}

void cOmb2::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOmb2::R0_wait() {
}

void cOmb2::R0_move() {
    m_Sub.move();
}

void cOmb2::R0_die() {
    dieCommon();
}

void cOmb2::SetMove(cVec rot, cVec move, f32 accel) {
    m_Rot = rot;
    m_Sub.initMove3_y(this, -1, move, accel, -50.0f, 0.0f);
    m_Rno0 = R0_MOVE;
}
