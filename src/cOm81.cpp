#include <new>
#include "cOm81.h"
#include "cDamageUnit.h"

cOm81::cOm81() {
}

cOm81::~cOm81() {
}

int cOm81::Initialize() {
    cOmBase::Initialize();

    cVec size(2.8f, 1.4f, 1.4f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    if (m_pDamageGive) {
        m_pDamageGive->AddDamageCollSphere(m_Mtx, cVec(0.0f, 1.0f, 0.0f), 3.0f);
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

void cOm81::Move() {
    cOmScrfix::Move();
}
