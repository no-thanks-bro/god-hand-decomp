#include <new>
#include "cOl23.h"
#include "bit.h"
#include "cDamageUnit.h"

cOl23::cOl23() {
}

cOl23::~cOl23() {
}

int cOl23::Initialize() {
    cOmBase::Initialize();

    cVec size(2.13f, 3.78f, 0.2f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(size.x * -0.5f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(this, 1);
    m_Size = size;
    setObjCollision();
    m_PieceNum = PIECE_NUM;
    m_pPiece = m_Piece;
    cOmDoor::Initialize();
    bitOn(m_OmFlag, OM_FLAG_NO_DAMAGE);
    return 1;
}

void cOl23::Move() {
    cOmDoor::Move();
}
