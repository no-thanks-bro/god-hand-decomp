#include <new>
#include "cOm1b.h"
#include "cDamageUnit.h"

cOm1b::cOm1b() {
}

cOm1b::~cOm1b() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm1b::Initialize() {
    cOmBase::Initialize();

    cVec size(1.18f, 1.61f, 0.67f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, size.z * 0.5f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }
    if (m_pDamageTake) {
        bitOn(m_pDamageTake->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
    }

    initHp(1);
    setPieceList(m_Piece, PIECE_NUM);
    m_BreakEffId = eEffId_7;
    m_DamageEffType = eEffDataType_Core;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_Core;
    m_DamageSe = -1;
    m_BreakSe = 0;
    cOmScrfix::Initialize();
    return 1;
}

void cOm1b::Move() {
    cOmScrfix::Move();
}
