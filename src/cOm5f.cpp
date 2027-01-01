#include <new>
#include "cOm5f.h"

cOm5f::cOm5f() {
}

cOm5f::~cOm5f() {
}

int cOm5f::Initialize() {
    cOmBase::Initialize();

    cVec size(1.5f, 2.4f, 0.1f);
    m_Size = size;
    setObjCollision();
    cOmDoor2::Initialize();
    setOpenHeight(2.5f);
    m_GameObjFlag |= 1 << GAMEOBJ_HIDE;
    return 1;
}

void cOm5f::Move() {
    cOmDoor2::Move();
}
