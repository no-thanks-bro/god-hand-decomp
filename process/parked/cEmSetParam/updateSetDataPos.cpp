/* updateSetDataPos__11cEmSetParamUiRC4cVec: every instruction equal with ftoi, 81.2% without.
   The helpers itof and ftoi stand in process/leads/asm_itof.md; they wait for the decision there. */
void cEmSetParam::updateSetDataPos(u32 no, const cVec &pos) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->m_Pos[0] = ftoi(pos.x * 20.0f);
        pSave->m_Pos[1] = ftoi(pos.y * 20.0f);
        pSave->m_Pos[2] = ftoi(pos.z * 20.0f);
    }
}
