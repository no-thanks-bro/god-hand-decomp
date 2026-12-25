/* 84.72%: the address of the element. The game: (i * 24 + m_pSave) + 0xc, the counter of the bytes from 0; ours: (m_pSave + 0xc) + i * 24.
   Excluded: &m_Em[i], m_Em + i, a reference, a pointer outside of the loop, ROOM_SAVE * in a local (the counter begins at 0xc, 71 instructions).
   isOmBreak and setOmBreak have the same order of the addition from (m_pSave->m_Om + i)->x used directly. Next idea: an inline of ROOM_SAVE. */
inline void setEm(EM_SAVE *pEm, const EM_SET *pSet) {
    pEm->m_Pos[0] = (s16)(pSet->pos.x * 20.0f);
    pEm->m_Pos[1] = (s16)(pSet->pos.y * 20.0f);
    pEm->m_Pos[2] = (s16)(pSet->pos.z * 20.0f);
    pEm->m_AngY = (s16)(pSet->ang.y * (180.0f / PI));
    pEm->field_0x08 = pSet->field_0x20;
    pEm->field_0x0c = pSet->field_0x24;
    pEm->field_0x10 = pSet->field_0x28;
    pEm->field_0x11 = pSet->field_0x29;
    pEm->field_0x12 = pSet->field_0x2a;
    pEm->m_No = pSet->no;
}

void cRoomSave::initEm(u32 num, const EM_SET *pSet) {
    memset(m_pSave->m_Em, 0, sizeof(m_pSave->m_Em));
    setEmNum(num);
    for (u32 i = 0; i < num; i++) {
        setEm(&m_pSave->m_Em[i], &pSet[i]);
    }
}
