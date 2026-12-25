#include <new>
#include "cOm43.h"
#include "cDamageUnit.h"

cOm43::cOm43() {
}

cOm43::~cOm43() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm43::Initialize() {
    cOmBase::Initialize();

    cVec size(1.2f, 1.5f, 1.2f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(this, 1);
    m_DamageEffType = eEffDataType_0;
    m_DamageEffId = eEffId_0;
    m_DamageSe = -1;
    m_pPiece = m_Piece;
    m_PieceNum = PIECE_NUM;
    m_BreakEffId = eEffId_17;
    m_BreakSe = 46;
    m_BreakEffType = eEffDataType_0;
    cOmScrfix::Initialize();
    return 1;
}

void cOm43::Move() {
    cOmScrfix::Move();
}
