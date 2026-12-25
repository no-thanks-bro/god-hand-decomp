/* 98.7%: 78 of 79. Open: the stores of m_BreakSe and m_DamageSe are swapped; the game loads 5 before -1, but stores -1 (0x5F4) first.
   Excluded: about 580 orders of the member statements. With m_DamageSe before m_BreakSe the store is right and the load of -1 comes too early.
   Also excluded: the orders of the other objects with break effect 17 (damage effect and sound first, then the piece), eight forms.
   Next: the game loads piece, 18, 17, 5 in a row and only then -1: an inline function with the parameters (piece, number, effect, sound), or `int se = 5;`
   in front of m_DamageSe = -1. Not tried yet. */
#include "cOl18.h"
#include "cDamageUnit.h"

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

    initHp(this, 1);
    m_pPiece = m_Piece;
    m_PieceNum = PIECE_NUM;
    m_BreakEffId = eEffId_17;
    m_DamageEffType = eEffDataType_0;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_0;
    bitOn(m_OmFlag, OM_FLAG_HARD);
    m_BreakSe = 5;
    m_DamageSe = -1;
    cOmScrfix::Initialize();
    return 1;
}
