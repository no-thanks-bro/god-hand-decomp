#include <new>
#include "cPlBase.h"
#include "cCollisionSolidManage.h"

cPlBase::cPlBase() {
    m_pClassName = "cPlBase";
}

cPlBase::~cPlBase() {
    g_CollSolidManage.ReleaseUnit(this);
}

void cPlBase::Move() {
}

int cPlBase::Initialize() {
    return 1;
}
