#include <new>
#include "cOm2f.h"
#include "cDamageUnit.h"
#include "cSnd.h"

cOm2f::cOm2f() {
}

cOm2f::~cOm2f() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm2f::Initialize() {
    cOmBase::Initialize();

    cVec size(1.4f, 2.2f, 1.4f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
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

void cOm2f::Move() {
    cOmScrfix::Move();
}

void cOm2f::callBreakSe() {
    if (m_BreakSe >= 0) {
        Snd.SeCall(SE_BLK_2, m_BreakSe, *this, 0, 0, 0, 0);
    }
    Snd.SeCall(SE_BLK_2, 0x13, *this, 0, 0, 0, 0);
}
