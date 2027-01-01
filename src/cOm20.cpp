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
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        bitOn(m_pDamageTake->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
    }

    initHp(1);
    m_DamageEffType = eEffDataType_Core;
    m_DamageEffId = eEffId_0;
    m_DamageSe = -1;
    setPieceList(m_Piece, PIECE_NUM);
    m_BreakEffId = eEffId_7;
    m_BreakSe = 10;
    m_BreakEffType = eEffDataType_Core;
    cOmScrfix::Initialize();
    return 1;
}

void cOm20::Move() {
    cOmScrfix::Move();
}
