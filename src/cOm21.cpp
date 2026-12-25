#include <new>
#include "cOm21.h"

static void (cOm21::*R0_func[])() = {
    &cOm21::R0_wait,
    &cOm21::R0_die
};

cOm21::~cOm21() {
}

int cOm21::Initialize() {
    cOmBase::Initialize();
    return 1;
}

void cOm21::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm21::R0_wait() {
}

void cOm21::R0_die() {
    dieCommon();
}
