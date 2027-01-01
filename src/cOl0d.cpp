#include <new>
#include "cOl0d.h"

cOl0d::cOl0d() {
}

cOl0d::~cOl0d() {
}

int cOl0d::Initialize() {
    cOmBase::Initialize();

    cVec size(3.2f, 3.1f, 0.2f);
    m_Size = size;
    setObjCollision();
    cOmDoor2::Initialize();
    setOpenHeight(3.2f);
    m_GameObjFlag |= 1 << GAMEOBJ_HIDE;
    return 1;
}

void cOl0d::Move() {
    cOmDoor2::Move();
}
