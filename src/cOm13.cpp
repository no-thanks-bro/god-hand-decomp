#include <new>
#include "cOm13.h"
#include "cDamageUnit.h"

cOm13::cOm13() {
}

cOm13::~cOm13() {
}

int cOm13::Initialize() {
    cOmBase::Initialize();

    cVec size(1.449f, 2.4318f, 0.2f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(size.x * -0.5f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(this, 1);
    m_Size = size;
    setObjCollision();
    m_pPiece = m_Piece;
    m_PieceNum = PIECE_NUM;
    cOmDoor::Initialize();
    return 1;
}

void cOm13::Move() {
    cOmDoor::Move();
}
