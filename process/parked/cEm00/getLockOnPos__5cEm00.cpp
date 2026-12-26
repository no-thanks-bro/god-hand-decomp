/* 98.8% (250 of 251). Each part but the last (14) goes through $a1 before it gets $s0; here the pointer is copied by hand, one copy is missing.
   Excluded: one pointer for the whole function, one per block, assignment inside the if. Next: another getter for a joint. */
cVec *cEm00::getLockOnPos() {
    cPlBase *pPl = Getplayer();
    cVec pos;
    cParts *pParts;
    m_LockOnPos = *m_pPos;
    switch (field_0x564) {
    case OBJ_ID_EM64: {
        pParts = getParts(4);
        f32 distSq = m_TgtDistSq;
        if (pParts) {
            distSq = capVu0MagnitudeSqXZ(*pPl->m_pPos, *pParts->m_pPos);
            m_LockOnPos = *pParts->m_pPos;
            m_LockOnPos.y = m_pPos->y;
        }
        cParts *pParts1 = getParts(37);
        pParts = pParts1;
        if (pParts) {
            if (capVu0MagnitudeSqXZ(*pPl->m_pPos, *pParts->m_pPos) < distSq) {
                m_LockOnPos = *pParts->m_pPos;
                m_LockOnPos.y = m_pPos->y;
            }
        }
        break;
    }
    case OBJ_ID_EM65: {
        cParts *pParts2 = getParts(2);
        pParts = pParts2;
        if (pParts) {
            m_LockOnPos = *pParts->m_pPos;
            m_LockOnPos.y = m_pPos->y;
        }
        if (field_0x744) {
            cParts *pParts3 = field_0x744->getParts(3);
            pParts = pParts3;
            if (pParts) {
                if (capVu0MagnitudeSqXZ(*pPl->m_pPos, *pParts->m_pPos) < m_TgtDistSq) {
                    m_LockOnPos = *pParts->m_pPos;
                    m_LockOnPos.y = m_pPos->y;
                }
            }
        }
        break;
    }
    case OBJ_ID_EM6A: {
        cParts *pParts4 = getParts(16);
        pParts = pParts4;
        if (pParts) {
            pos.set(0.0f, 0.2f, 0.0f);
            pos *= pParts->m_Mtx;
            pos.y = pPl->m_pPos->y;
            m_LockOnPos = pos;
            capVu0MagnitudeSqXZ(*pPl->m_pPos, pos);
        }
        if (m_Flag & 0x1000000) {
            cParts *pParts5 = getParts(9);
            pParts = pParts5;
            if (pParts) {
                pos.set(0.0f, 0.1f, 0.0f);
                pos *= pParts->m_Mtx;
                pos.y = pPl->m_pPos->y;
                m_LockOnPos = pos;
            }
        }
        if (m_Flag & 0x2000000) {
            cParts *pParts6 = getParts(14);
            pParts = pParts6;
            if (pParts) {
                pos.set(0.0f, 0.1f, 0.0f);
                pos *= pParts->m_Mtx;
                pos.y = pPl->m_pPos->y;
                m_LockOnPos = pos;
            }
        }
        break;
    }
    }
    return &m_LockOnPos;
}
