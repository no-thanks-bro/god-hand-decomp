/* 91.43%, ours 70, original 70.
   Next: the game counts the offset of the face up twice, once for each arm. */
void cCollisionScroll::SetCollEnable(u64 name, bool enable) {
    if (!m_pData) {
        return;
    }
    for (u32 i = 0; i < m_pData->m_GroupNum; i++) {
        if (name == getName(m_pGroup[i].m_Name)) {
            u32 no = m_pGroup[i].m_FaceNo;
            for (u32 n = m_pGroup[i].m_FaceNum; n--; no++) {
                if (enable) {
                    m_pFace[no].m_Flag &= ~(u32)AKG_FACE::FLAG_OFF;
                } else {
                    m_pFace[no].m_Flag |= AKG_FACE::FLAG_OFF;
                }
            }
            return;
        }
    }
}
