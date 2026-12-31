#include <new>
#include "cOm27.h"
#include "cDamageUnit.h"

cOm27::cOm27() {
}

cOm27::~cOm27() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm27::Initialize() {
    cOmBase::Initialize();

    cVec size(3.6f, 3.5f, 3.6f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(1);
    m_pPiece = m_Piece;
    int num = PIECE_NUM; /* FAKE: the variable; with the constant itself there is one instruction more */
    m_PieceNum = num;
    m_BreakEffId = eEffId_7;
    m_DamageEffType = eEffDataType_0;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_0;
    m_DamageSe = -1;
    m_BreakSe = 0;
    cOmScrfix::Initialize();
    return 1;
}

void cOm27::Move() {
    cOmScrfix::Move();
}
