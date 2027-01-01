#include <new>
#include "cOm49.h"
#include "bit.h"
#include "cDamageUnit.h"
#include "cSnd.h"

cOm49::cOm49() {
}

cOm49::~cOm49() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOm49::Initialize() {
    cOmBase::Initialize();

    cVec size(1.6f, 2.2f, 1.6f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollCylinder(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box.y, box.x * 0.5f);
        bitOn(m_pDamageTake->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
    }
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    if (m_pDamageGive) {
        m_pDamageGive->AddDamageCollSphere(m_Mtx, cVec(0.0f, 3.0f, 0.0f), 1.5f);
        m_pDamageGive->m_DamageNo = DAMAGE_NO_BOMB2;
        m_pDamageGive->m_Damage = 20;
        m_pDamageGive->SetDamageCollActive(false);
    }

    initHp(50);
    setPieceList(m_Piece, PIECE_NUM);
    m_DamageEffId = eEffId_1;
    m_BreakEffId = eEffId_2;
    m_DamageEffType = eEffDataType_Core;
    m_BreakEffType = eEffDataType_Core;
    m_DamageSe = 0x2D;
    m_BreakSe = 0x2E;
    cOmScrfix::Initialize();
    bitOn(m_OmFlag, 7);
    bitOn(m_OmFlag, OM_FLAG_TARGET);
    return 1;
}

void cOm49::Move() {
    cOmScrfix::Move();
    setPickUpButton(2.0f);
}

/* at the side that was hit, a little outside */
void cOm49::setDamageEffect() {
    cVec pos;
    if (m_pDamageTake) {
        pos = cVec(m_pDamageTake->m_HitPos);
    }
    cVec center(getPos()->x, pos.y, getPos()->z);
    cVec dir;
    dir = pos - center;
    dir = dir.normalize() * 0.2f;
    center += dir;
    SetEffectPos(eEffDataType_Room, m_DamageEffId, 0, center, 1.0f, -1);
    Snd.SeCall(SE_BLK_CORE, SE_NO_HIT, *this, 0, 0, 0, 0);
}

void cOm49::setBreakEffect() {
    cVec pos;
    pos = *getPos();
    SetEffectPos(eEffDataType_Room, m_BreakEffId, 0, pos, 1.0f, -1);
}
