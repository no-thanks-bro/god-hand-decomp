#include <new>
#include "cOm05.h"
#include "cDamageUnit.h"

cOm05::cOm05() {
}

cOm05::~cOm05() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm05::Initialize() {
    cOmBase::Initialize();

    cVec size(4.4f, 1.234f, 0.3f);
    cVec box(size.x, 1.6f, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(this, 1);
    m_pPiece = m_Piece;
    m_PieceNum = PIECE_NUM;
    m_BreakEffId = eEffId_201;
    m_DamageEffType = eEffDataType_0;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_0;
    m_DamageSe = -1;
    m_BreakSe = 0;
    cOmScrfix::Initialize();
    return 1;
}

void cOm05::Move() {
    cOmScrfix::Move();
}
