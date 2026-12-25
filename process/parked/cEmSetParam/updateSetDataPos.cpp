/* updateSetDataPos__11cEmSetParamUiRC4cVec: 81.2%, [regs]: 6 places. Stuck: trunc.w.s f0,f0 in the game, f2,f0 here.
   Tried: casts to s16 and to int, a setter of EM_SAVE. Next: the conversion as an inline function that gives an s16 (updateSetDataRot matches without one). */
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
void cEmSetParam::updateSetDataPos(u32 no, const cVec &pos) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->setPos(pos);
    }
}
