#include <new>
#include "cOm18.h"
#include "cDamageUnit.h"

cOm18::cOm18() {
}

cOm18::~cOm18() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm18::Initialize() {
    cOmBase::Initialize();

    cVec size0(0.4f, 1.2f, 2.3f);
    cVec size1(2.3f, 1.2f, 0.4f);
    cVec box0(size0.x, size0.y, size0.z);
    cVec box1(size1.x, size1.y, size1.z);
    cVec ofs0(0.0f, 0.0f, 1.0f);
    cVec ofs1(-1.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs0, cVec(0.0f, 0.0f, 0.0f), box0);
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs1, cVec(0.0f, 0.0f, 0.0f), box1);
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

void cOm18::Move() {
    cOmScrfix::Move();
}
