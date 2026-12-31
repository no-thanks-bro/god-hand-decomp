/* MATCH with itof() (volatile, "memory") and -mvu0-use-vf0-vf15, together with createEm, setEmAll and getSetDataPos.
   Waits only for the decision on itof() (process/leads/asm_conv_review.md). Then: itof() into include/fpu.h, getPos() as a member of EM_SAVE. */
static inline f32 itof(int x) {
    f32 r;
    __asm__ __volatile__("mtc1 %1, %0\nnop\ncvt.s.w %0, %0" : "=f"(r) : "r"(x) : "memory");
    return r;
}
static inline cVec getPos(EM_SAVE *pSave) {
    cVec pos(itof(pSave->m_Pos[0]) * 0.05f, itof(pSave->m_Pos[1]) * 0.05f, itof(pSave->m_Pos[2]) * 0.05f);
    return pos;
}

cEmBase *cEmSetParam::createEm(EM_SAVE *pSave) {
    SET_EM_DATA data;
    data.m_Id = (eObjId)(pSave->m_IdLow + OBJ_ID_EM);
    data.m_Pos = getPos(pSave);
    data.m_AngY = pSave->m_AngY * (PI / 180.0f);
    data.field_0x28 = pSave->m_Kind + OBJ_ID_EM;
    data.m_Flag = pSave->m_Flag;
    data.field_0x2c = pSave->field_0x0c;
    data.field_0x30 = pSave->m_AppPattern;
    data.m_No = pSave->m_No;
    return g_EmManage.EntryEm(&data, 0, 0);
}
