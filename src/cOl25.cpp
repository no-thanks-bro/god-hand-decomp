#include <new>
#include "cOl25.h"

static void (cOl25::*R0_func[])() = {
    &cOl25::R0_wait,
    &cOl25::R0_die
};

cOl25::cOl25() {
}

cOl25::~cOl25() {
    EspSys.effDataRelease(eEffDataType_Ol25);
}

int cOl25::Initialize() {
    cOmBase::Initialize();
    EspSys.effDataRegist(eEffDataType_Ol25, (void *)(m_pData[3] + (u32)m_pData));
    SetEffect(eEffDataType_Ol25, eEffId_1, this, 0, -1, (cObj *)-1);
    return 1;
}

void cOl25::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOl25::R0_wait() {
}

void cOl25::R0_die() {
    dieCommon();
}
