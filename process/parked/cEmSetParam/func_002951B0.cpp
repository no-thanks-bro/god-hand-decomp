/* func_002951B0: 88.7%, [regs], with itof: only stack places differ (pos at 0x40, the game 0x50).
   The helpers itof and ftoi stand in process/leads/asm_itof.md; they wait for the decision there.
   Next: x, y, z come from an inline function of EM_SAVE that returns a cVec: its copy is the missing 16 bytes. */
extern "C" cEmBase *func_002951B0(cEmSetParam *, EM_SAVE *pSave) {
    SET_EM_DATA data;
    data.m_Id = (eObjId)(pSave->m_IdLow + OBJ_ID_EM);
    cVec pos(itof(pSave->m_Pos[0]) * 0.05f, itof(pSave->m_Pos[1]) * 0.05f, itof(pSave->m_Pos[2]) * 0.05f);
    data.m_Pos = cVec(pos);
    data.m_AngY = pSave->m_AngY * (PI / 180.0f);
    data.field_0x28 = pSave->m_Kind + OBJ_ID_EM;
    data.m_Flag = pSave->m_Flag;
    data.field_0x2c = pSave->field_0x0c;
    data.field_0x30 = pSave->m_AppPattern;
    data.m_No = pSave->m_No;
    return g_EmManage.EntryEm(&data, 0, 0);
}
