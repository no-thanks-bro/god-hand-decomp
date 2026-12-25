/* func_002951B0: 50.7%, [order]: 71 instructions, the same operations. Stuck: the game converts and multiplies x, y, z one after the other, here the three loads come first (as in getSetDataPos).
   Tried: the products as arguments, in locals, with and without a local vector. Next: the constructor of cVec from s16 numbers, or a conversion helper with a parameter by value. It was tried with EM_SAVE::getPos, below. */
/* helpers of EM_SAVE (cRoomSave.h):
    cVec getPos() {
        f32 x = m_Pos[0] * 0.05f;
        f32 y = m_Pos[1] * 0.05f;
        f32 z = m_Pos[2] * 0.05f;
        cVec pos(x, y, z);
        return pos;
    }
    void setPos(const cVec &pos) {
        m_Pos[0] = (int)(pos.x * 20.0f);
        m_Pos[1] = (int)(pos.y * 20.0f);
        m_Pos[2] = (int)(pos.z * 20.0f);
    }
*/
cEmBase *func_002951B0(cEmSetParam *, EM_SAVE *pSave) {
    SET_EM_DATA data;
    data.m_Id = (eObjId)(pSave->m_IdLow + OBJ_ID_EM);
    data.m_Pos = pSave->getPos();
    data.m_AngY = pSave->m_AngY * (PI / 180.0f);
    data.field_0x28 = pSave->m_Kind + OBJ_ID_EM;
    data.m_Flag = pSave->m_Flag;
    data.field_0x2c = pSave->field_0x0c;
    data.field_0x30 = pSave->m_AppPattern;
    data.m_No = pSave->m_No;
    return g_EmManage.EntryEm(&data, 0, 0);
}
