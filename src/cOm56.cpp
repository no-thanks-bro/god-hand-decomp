#include <new>
#include "cOm56.h"

static void (cOm56::*R0_func[])() = {
    &cOm56::R0_wait,
    &cOm56::R0_die
};

cOm56::cOm56() {
}

cOm56::~cOm56() {
}

int cOm56::Initialize() {
    cOmBase::Initialize();
    return 1;
}

void cOm56::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOm56::R0_wait() {
}

void cOm56::R0_die() {
    dieCommon();
}
