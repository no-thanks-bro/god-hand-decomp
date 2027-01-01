#include <new>
#include "cOl1d.h"

cOl1d::cOl1d() {
}

cOl1d::~cOl1d() {
}

int cOl1d::Initialize() {
    cOmBase::Initialize();

    cVec size(4.22f, 3.812f, 0.2f);
    m_Size = size;
    setObjCollision();
    cOmDoor2::Initialize();
    setOpenHeight(4.0f);
    m_GameObjFlag |= 1 << GAMEOBJ_HIDE;
    return 1;
}

void cOl1d::Move() {
    cOmDoor2::Move();
}
