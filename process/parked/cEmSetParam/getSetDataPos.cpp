/* getSetDataPos__11cEmSetParamUi: 61.7%, [order]: the same cause as in func_002951B0: x, y, z are converted one after the other. */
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
cVec cEmSetParam::getSetDataPos(u32 no) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        return pSave->getPos();
    }
    return ZeroVec;
}
