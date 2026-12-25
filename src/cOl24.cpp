#include <new>
#include "cOl24.h"

cOl24::cOl24() {
}

cOl24::~cOl24() {
}

int cOl24::Initialize() {
    cOmBase::Initialize();

    cVec size(5.78f, 5.5f, 0.2f);
    m_Size = size;
    setObjCollision();
    cOmDoor2::Initialize();
    setOpenHeight(5.6f);
    return 1;
}

void cOl24::Move() {
    cOmDoor2::Move();
}
