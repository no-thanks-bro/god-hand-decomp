#include <new>
#include "cOm02.h"
#include "cDamageUnit.h"

cOm02::cOm02() {
}

cOm02::~cOm02() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm02::Initialize() {
    cOmBase::Initialize();

    cVec size(2.0f, 2.0f, 1.6f);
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
    m_BreakSe = 137;
    m_BreakEffType = eEffDataType_0;
    cOmScrfix::Initialize();
    return 1;
}

void cOm02::Move() {
    cOmScrfix::Move();
}
