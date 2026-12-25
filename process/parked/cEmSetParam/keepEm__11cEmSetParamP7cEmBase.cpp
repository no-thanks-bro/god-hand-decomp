/* keepEm__11cEmSetParamP7cEmBase: 92.6%, [flow], with ftoi. Left: the game loads m_Id and field_0x564 whole (lhu, lw), here as bytes; the end of the energy.
   The helpers itof and ftoi stand in process/leads/asm_itof.md; they wait for the decision there.
   Next: the values through inline functions with an int parameter; m_Hp through one that sets 0 below 1. */
/* the enemy has a copy of its SET_EM_DATA at 0x1620, a member of cEm00 */
struct EM00_SET {
    u8 field_0x0000[0x1620];
    SET_EM_DATA m_Set;
};
void cEmSetParam::keepEm(cEmBase *pEm) {
    if (g_Sce->m_IsExtraGame == 1) {
        return;
    }
    if (pEm == 0 || !isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) || pEm->m_Hp <= 0) {
        return;
    }
    if (pEm->m_Id != 0x220 && pEm->m_Id != 0x223) {
        return;
    }
    EM_SAVE *pSave = getFreeSlot();
    if (pSave == 0) {
        return;
    }
    SET_EM_DATA *pSet = &((EM00_SET *)pEm)->m_Set;
    pSave->m_IdLow = pEm->m_Id;
    pSave->m_Kind = pEm->field_0x564;
    pSave->m_Flag = pSet->m_Flag;
    pSave->field_0x0c = pSet->field_0x2c;
    pSave->m_AppPattern = 30;
    cVec *pPos = pEm->getPos();
    pSave->m_Pos[0] = ftoi(pPos->x * 20.0f);
    pSave->m_Pos[1] = ftoi(pPos->y * 20.0f);
    pSave->m_Pos[2] = ftoi(pPos->z * 20.0f);
    pSave->m_AngY = (s16)(pEm->getRot()->y * (180.0f / PI));
    if (pEm->m_Hp > 0) {
        pSave->m_Hp = pEm->m_Hp;
    } else {
        pSave->m_Hp = 0;
    }
    pSave->m_No = 0xFF;
}
