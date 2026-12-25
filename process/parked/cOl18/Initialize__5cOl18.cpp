/* 98.7%: 78 of 79. Open: the stores of m_BreakSe and m_DamageSe are swapped; the game loads 5 before -1, but stores -1 (0x5F4) first.
   Excluded: about 580 orders of the member statements. With m_DamageSe before m_BreakSe the store is right and the load of -1 comes too early.
   Also excluded: the orders of the other objects with break effect 17 (damage effect and sound first, then the piece), eight forms.
   Tried: an inline method with the parameters (piece, number, effect, sound) that does bitOn(m_OmFlag, OM_FLAG_HARD) first, then piece, number, effect, the
   damage and break types, m_DamageSe = -1 and m_BreakSe last: 93.7%, but all loads and stores are in the game's order; only $a2 and $t1 are exchanged (the 1 of bitOn
   needs $t1, the 5 needs $a2; 6 places). With bitOn behind the types 87%; `int se = 5;` at the top 85%, behind the effect 87%.
   Next: from that inline method on, tools/lreg.py on the pseudo of the 1 of bitOn. */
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
