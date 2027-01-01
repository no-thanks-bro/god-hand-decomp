#include <new>
#include "cOm55.h"
#include "cCollisionScroll.h"

static void (cOm55::*R0_func[])() = {
    &cOm55::R0_wait,
    &cOm55::R0_die
};

cOm55::cOm55() {
    m_pObjColl = 0;
}

cOm55::~cOm55() {
    if (m_pObjColl) {
        g_CollScr.release(m_pObjColl);
        m_pObjColl = 0;
    }
}

int cOm55::Initialize() {
    cOmBase::Initialize();

    cVec size(1.5f, 0.2f, 1.5f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, size.y * 0.5f, 0.0f);
    cVec rot(0.0f, 0.0f, 0.0f);
    AK_HIT_INFO attr[6] = {
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_OBJECT },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING, AK_HIT_INFO::FLAG_OBJECT },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT }
    };
    const cMatrix *mtx = &m_Mtx;
    m_pObjColl = g_CollScr.createBox(this, mtx, ofs, rot, box, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    return 1;
}

void cOm55::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm55::R0_wait() {
}

void cOm55::R0_die() {
    dieCommon();
}
