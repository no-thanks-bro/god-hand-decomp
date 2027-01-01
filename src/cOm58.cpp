#include <new>
#include "cOm58.h"

static void (cOm58::*R0_func[])() = {
    &cOm58::R0_wait,
    &cOm58::R0_die
};

cOm58::cOm58() {
}

cOm58::~cOm58() {
}

int cOm58::Initialize() {
    cOmBase::Initialize();
    m_ModelFlag |= MODEL_CLIP_OFF;
    return 1;
}

void cOm58::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOm58::R0_wait() {
}

void cOm58::R0_die() {
    dieCommon();
}
