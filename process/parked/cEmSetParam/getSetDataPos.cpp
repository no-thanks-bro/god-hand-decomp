/* getSetDataPos__11cEmSetParamUi: every instruction equal with itof, 61.7% without.
   The helpers itof and ftoi stand in process/leads/asm_itof.md; they wait for the decision there. */
cVec cEmSetParam::getSetDataPos(u32 no) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        cVec pos(itof(pSave->m_Pos[0]) * 0.05f, itof(pSave->m_Pos[1]) * 0.05f, itof(pSave->m_Pos[2]) * 0.05f);
        return pos;
    }
    return ZeroVec;
}
