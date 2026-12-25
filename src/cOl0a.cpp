#include <new>
#include "cOl0a.h"

cOl0a::cOl0a() {
}

cOl0a::~cOl0a() {
}

int cOl0a::Initialize() {
    cOmBase::Initialize();

    cVec size(4.0f, 4.1f, 0.2f);
    m_Size = size;
    setObjCollision();
    cOmDoor2::Initialize();
    setOpenHeight(4.2f);
    return 1;
}

void cOl0a::Move() {
    cOmDoor2::Move();
}
