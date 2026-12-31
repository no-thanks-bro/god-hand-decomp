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
static inline void initSe(cOmBase *obj, int breakSe, int damageSe) {
    obj->m_DamageSe = damageSe;
    obj->m_BreakSe = breakSe;
}

int cOl18::Initialize() {
    cOmBase::Initialize();

    cVec size(4.8f, 3.0f, 4.8f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        m_pDamageTake->m_Flag |= 1;
    }

    initHp(1);
    m_pPiece = m_Piece;
    m_PieceNum = PIECE_NUM;
    m_BreakEffId = eEffId_17;
    m_DamageEffType = eEffDataType_0;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_0;
    initSe(this, 5, -1);
    bitOn(m_OmFlag, OM_FLAG_HARD);
    cOmScrfix::Initialize();
    return 1;
}

void cOl18::Move() {
    cOmScrfix::Move();
}
