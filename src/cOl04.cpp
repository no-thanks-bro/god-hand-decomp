#include <new>
#include "cOl04.h"
#include "cDamageUnit.h"
#include "cSnd.h"

cOl04::cOl04() {
}

cOl04::~cOl04() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOl04::Initialize() {
    cOmBase::Initialize();

    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollCylinder(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), 4.0f, 0.8f);
    }

    initHp(this, 1);
    m_pPiece = m_Piece;
    m_PieceNum = PIECE_NUM;
    m_DamageEffType = eEffDataType_0;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_0;
    m_BreakEffId = eEffId_0;
    m_DamageSe = -1;
    m_BreakSe = 0;
    cOmScrfix::Initialize();
    return 1;
}

void cOl04::Move() {
    cOmScrfix::Move();
}

void cOl04::setBreakEffect() {
    SetEffect(eEffDataType_1, eEffId_4, this, 0, -1, (cObj *)-1);
}

void cOl04::callBreakSe() {
    Snd.SeCall(SE_BLK_2, 0, *this, 0, 0, 0, 0);
    Snd.SeCall(SE_BLK_2, 2, *this, 0, 0, 0, 0);
}
