#include <new>
#include "cOm2c.h"
#include "cDamageUnit.h"

cOm2c::cOm2c() {
}

cOm2c::~cOm2c() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm2c::Initialize() {
    cOmBase::Initialize();

    cVec size(3.2f, 1.1f, 1.4f);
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

void cOm2c::Move() {
    cOmScrfix::Move();
}
