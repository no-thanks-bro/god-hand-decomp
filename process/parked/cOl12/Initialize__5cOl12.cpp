/* Initialize__5cOl12: 76.4%, [flow]: `bltz` in place of `slti; bnez` five times.
   Common to the family (cOl12, cOl13, cOm07, cOm22, cOm23, cOm11, cOm46, cOm47): the draft is the whole function, only the inline functions are open.
   isInRange (include/cModel.h): the game keeps `andi 0xFF` on its result, and tests `no >= 0` with slti + bnez where the number comes from the table. Here the andi is gone.
   Tried for isInRange: result u8, bool, a u8 local, `if` with a flag, an object with the number in it, the minimum as a parameter (gives slti + bnez here,
   but takes one test for all in startPiece). Next: the minimum by reference, a template with both limits, m_PartsNum through a getter. */
#include <new>
#include "cOl12.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "rnd.h"

/* the first joint of a group and the number of joints */
static const u8 PartsGroup[cOl12::GROUP_NUM][2] = {
    { 0, 1 }, { 1, 1 }, { 2, 1 }, { 3, 5 }, { 8, 5 }, { 13, 6 }
};

int cOl12::Initialize() {
    cOmBase::Initialize();

    cVec boardSize(7.5f, 0.4f, 2.0f);
    cVec boardOfs(0.0f, -0.2f, 0.0f);
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_2, this);
    if (m_pDamageGive) {
        m_pDamageGive->AddDamageCollBox(getParts(PartsGroup[GROUP_BOARD][0])->m_Mtx, boardOfs, cVec(0.0f, 0.0f, 0.0f), boardSize);
        m_pDamageGive->field_0x46 = 0x53;
        m_pDamageGive->m_Damage = 10;
        m_pDamageGive->SetDamageCollActive(false);
    }

    cVec postSize(0.3f, 3.0f, 0.3f);
    cVec postOfs0(0.0f, 0.0f, 0.0f);
    cVec postOfs1(0.0f, 0.0f, 0.0f);
    m_pDamageTake[0] = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    m_pDamageTake[1] = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake[0]) {
        m_pDamageTake[0]->AddDamageCollBox(getParts(PartsGroup[GROUP_POST_0][0])->m_Mtx, postOfs0, cVec(0.0f, 0.0f, 0.0f), postSize);
        m_pDamageTake[0]->m_Flag |= 1;
    }
    if (m_pDamageTake[1]) {
        m_pDamageTake[1]->AddDamageCollBox(getParts(PartsGroup[GROUP_POST_1][0])->m_Mtx, postOfs1, cVec(0.0f, 0.0f, 0.0f), postSize);
        m_pDamageTake[1]->m_Flag |= 1;
    }
    m_PostHp[0] = m_PostHp[1] = 1;

    setMeshDispFromLayer(GROUP_POST_0, true);
    setMeshDispFromLayer(GROUP_POST_1, true);
    setMeshDispFromLayer(GROUP_BOARD, true);
    setMeshDispFromLayer(GROUP_POST_0 | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_POST_1 | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_BOARD | LAYER_PIECES, false);
    calcParts();
    for (int i = GROUP_POST_0_PIECES; i < GROUP_NUM; i++) {
        for (int j = PartsGroup[i][0]; j < PartsGroup[i][0] + PartsGroup[i][1]; j++) {
            if (j >= m_PartsNum) {
                break;
            }
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
    }
    return 1;
}
