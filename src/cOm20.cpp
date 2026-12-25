#include <new>
#include "cOm20.h"
#include "cDamageUnit.h"

cOm20::cOm20() {
}

cOm20::~cOm20() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm20::Initialize() {
    cOmBase::Initialize();

    cVec size(5.2f, 0.8f, 2.4f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, -0.4f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        m_pDamageTake->m_Flag |= 1;
    }

    initHp(this, 1);
    m_DamageEffType = eEffDataType_0;
    m_DamageEffId = eEffId_0;
    m_DamageSe = -1;
    m_pPiece = m_Piece;
    m_PieceNum = PIECE_NUM;
    m_BreakEffId = eEffId_7;
    m_BreakSe = 10;
    m_BreakEffType = eEffDataType_0;
    cOmScrfix::Initialize();
    return 1;
}

void cOm20::Move() {
    cOmScrfix::Move();
}
