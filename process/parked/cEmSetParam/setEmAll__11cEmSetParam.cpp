/* setEmAll__11cEmSetParam: 95.6%, [regs], with itof: only stack places differ, as in func_002951B0.
   The helpers itof and ftoi stand in process/leads/asm_itof.md; they wait for the decision there. */
void cEmSetParam::setEmAll() {
    if (m_Stop1Time == 1) {
        m_Stop1Time = 0;
        return;
    }
    SET_EM_DATA data;
    int num = 0;
    u32 i;
    for (i = 0; i < g_RoomSave.getEmNum(); i++) {
        EM_SAVE *pSave = g_RoomSave.getEm(i);
        if (!pSave->isAlive()) continue;
        if (!g_EmdManager.isLoaded((eObjId)(pSave->m_IdLow | OBJ_ID_EM))) {
            g_EmdManager.loadWait((eObjId)(pSave->m_IdLow | OBJ_ID_EM), RoomHeap, true);
        }
        g_EmdManager.loadSeWait((eObjId)(pSave->m_IdLow | OBJ_ID_EM), (eObjId)(pSave->m_Kind | OBJ_ID_EM), pSave->field_0x0c);
        int id = pSave->m_IdLow + OBJ_ID_EM;
        if (id < OBJ_ID_DEVIL && id != 0x23B) {
            num++;
        }
    }
    if (setKeptEm() == true || num != 0) {
        loadExtraEm();
    }
    for (i = 0; i < g_RoomSave.getEmNum(); i++) {
        EM_SAVE *pSave = g_RoomSave.getEm(i);
        if (!pSave->isAlive()) continue;
        if (pSave->m_Flag & 0x80000000) continue;
        data.m_Id = (eObjId)(pSave->m_IdLow + OBJ_ID_EM);
        cVec pos(itof(pSave->m_Pos[0]) * 0.05f, itof(pSave->m_Pos[1]) * 0.05f, itof(pSave->m_Pos[2]) * 0.05f);
        data.m_Pos = cVec(pos);
        data.m_AngY = pSave->m_AngY * (PI / 180.0f);
        data.field_0x28 = pSave->m_Kind + OBJ_ID_EM;
        data.m_Flag = pSave->m_Flag;
        data.field_0x2c = pSave->field_0x0c;
        data.field_0x30 = pSave->m_AppPattern;
        data.m_No = pSave->m_No;
        cEmBase *pEm = g_EmManage.EntryEm(&data, 0, 0);
        if (pEm && pSave->m_Hp > 0) {
            pEm->setHp(pSave->m_Hp);
        }
    }
}
