#include <new>
#include "cOm37.h"
#include "cDamageUnit.h"

cOm37::cOm37() {
}

cOm37::~cOm37() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm37::Initialize() {
    cOmBase::Initialize();

    cVec size(0.8f, 4.6f, 0.8f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, size.z * 0.5f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(this, 1);
    m_pPiece = m_Piece;
    m_PieceNum = PIECE_NUM;
    m_BreakEffId = eEffId_7;
    m_DamageEffType = eEffDataType_0;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_0;
    m_DamageSe = -1;
    m_BreakSe = 0;
    cOmScrfix::Initialize();
    return 1;
}

void cOm37::Move() {
    cOmScrfix::Move();
}
