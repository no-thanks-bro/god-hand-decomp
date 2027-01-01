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
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollCylinder(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), 4.0f, 0.8f);
    }

    initHp(1);
    setPieceList(m_Piece, PIECE_NUM);
    m_DamageEffType = eEffDataType_Core;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_Core;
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
    SetEffect(eEffDataType_Room, eEffId_4, this, 0, -1, EFF_OWNER_SAME);
}

void cOl04::callBreakSe() {
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_OBJ_BREAK, *this, 0, 0, 0, 0);
    Snd.SeCall(SE_BLK_ROOM, 2, *this, 0, 0, 0, 0);
}
