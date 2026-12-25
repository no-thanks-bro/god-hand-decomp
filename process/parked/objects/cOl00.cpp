#include <new>
#include "cOl00.h"
#include "cDamageUnit.h"
#include "espSys.h"
#include "include_asm.h"

INCLUDE_ASM(__5cOl00);

cOl00::~cOl00() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    EspSys.effDataRelease(eEffDataType_Ol00);
}

int cOl00::Initialize() {
    cOmBase::Initialize();

    cVec size(1.6f, 1.0f, 1.2f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
    }

    initHp(1);
    m_pPiece = m_Piece;
    m_PieceNum = PIECE_NUM;
    m_DamageEffType = eEffDataType_Ol00;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_Ol00;
    m_BreakEffId = eEffId_1;
    m_DamageSe = -1;
    m_BreakSe = 0;
    cOmScrfix::Initialize();
    EspSys.effDataRegist(eEffDataType_Ol00, (void *)(((u32 *)field_0x304)[3] + (u32)field_0x304));
    return 1;
}

void cOl00::Move() {
    cOmScrfix::Move();
}

void cOl00::setBreakEffect() {
    if (m_BreakEffId) {
        SetEffect(m_BreakEffType, m_BreakEffId, this, 0, -1, (cObj *)-1);
    }
}

INCLUDE_ASM(setActive__9cScrPieceUc);
