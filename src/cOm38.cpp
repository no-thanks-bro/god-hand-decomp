#include <new>
#include "cOm38.h"
#include "cDamageUnit.h"

cOm38::cOm38() {
}

cOm38::~cOm38() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm38::Initialize() {
    cOmBase::Initialize();

    cVec size(0.6f, 1.0f, 0.6f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    if (m_pDamageGive) {
        m_pDamageGive->AddDamageCollSphere(m_Mtx, cVec(0.0f, 1.0f, 0.0f), 1.0f);
        m_pDamageGive->m_DamageNo = DAMAGE_NO_WEAPON1;
        m_pDamageGive->m_Damage = 0;
        m_pDamageGive->SetDamageCollActive(false);
        bitOn(m_pDamageGive->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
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

void cOm38::Move() {
    cOmScrfix::Move();
}
