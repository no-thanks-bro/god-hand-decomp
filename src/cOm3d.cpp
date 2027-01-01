#include <new>
#include "cOm3d.h"
#include "cDamageUnit.h"

cOm3d::cOm3d() {
}

cOm3d::~cOm3d() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm3d::Initialize() {
    cOmBase::Initialize();

    cVec size(0.6f, 0.7f, 0.6f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(1);
    setPieceList(m_Piece, PIECE_NUM);
    m_DamageEffType = eEffDataType_Core;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_Core;
    m_BreakEffId = eEffId_0;
    m_BreakSe = 15;
    m_DamageSe = -1;
    cOmScrfix::Initialize();
    return 1;
}

void cOm3d::Move() {
    cOmScrfix::Move();
}
