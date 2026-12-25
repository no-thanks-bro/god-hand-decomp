#include <new>
#include "bit.h"
#include "cOm14.h"
#include "cDamageUnit.h"

cOm14::cOm14() {
}

cOm14::~cOm14() {
}

int cOm14::Initialize() {
    cOmBase::Initialize();

    cVec size(1.45f, 3.0f, 0.2f);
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
    bitOn(m_OmFlag, 1);
    return 1;
}

void cOm14::Move() {
    cOmDoor::Move();
}
