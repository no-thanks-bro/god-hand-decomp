#include <new>
#include "cOl18.h"
#include "cDamageUnit.h"

cOl18::cOl18() {
}

cOl18::~cOl18() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

/* GUESS: that it exists, and the name; the sounds when it breaks and when it is hit, -1 = none */
static inline void initSe(cOmBase *pObj, int breakSe, int damageSe) {
    pObj->m_DamageSe = damageSe;
    pObj->m_BreakSe = breakSe;
}

int cOl18::Initialize() {
    cOmBase::Initialize();

    cVec size(4.8f, 3.0f, 4.8f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        bitOn(m_pDamageTake->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
    }

    initHp(1);
    setPieceList(m_Piece, PIECE_NUM);
    m_BreakEffId = eEffId_11;
    m_DamageEffType = eEffDataType_Core;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_Core;
    initSe(this, 5, -1);
    bitOn(m_OmFlag, OM_FLAG_HARD);
    cOmScrfix::Initialize();
    return 1;
}

void cOl18::Move() {
    cOmScrfix::Move();
}
