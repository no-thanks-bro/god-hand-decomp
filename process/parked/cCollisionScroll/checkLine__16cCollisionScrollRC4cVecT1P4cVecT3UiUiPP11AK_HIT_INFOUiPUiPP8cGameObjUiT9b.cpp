/* 87.23%, ours 329, original 329.
   Next: order of the assignments to the members behind m_Dir (m_Mask first, then the distance). */
int cCollisionScroll::checkLine(const cVec &from, const cVec &to, cVec *pHit, cVec *pNormal, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum,
                                cGameObj **ppObj, u32 objMax, u32 *pObjNum, bool isFirst) {
    if (!m_pData) {
        return 0;
    }
    m_AllFrom = m_From = from;
    m_AllTo = m_To = to;
    m_Dir = (m_AllTo - m_AllFrom).normalize();
    m_Mask = mask;
    m_NoMask = noMask;
    m_ppInfo = ppInfo;
    m_InfoMax = infoMax;
    m_IsFirst = isFirst;
    m_InfoNum = 0;
    m_IsHit = false;
    m_Dist = m_DistMin = getDistSq(from, to);
    if (!setCheckArea(m_AllFrom, m_AllTo)) {
        return 0;
    }
    clearChecked(m_StartX, m_EndX, m_StartY, m_EndY, m_StartZ, m_EndZ, m_Mask);
    u32 no[3]; /* the last one is not used */
    for (u32 x = m_StartX; x <= m_EndX; x++) {
        no[0] = x * m_CellNumY * m_CellNumZ;
        for (u32 y = m_StartY; y <= m_EndY; y++) {
            no[1] = y * m_CellNumZ;
            for (u32 z = m_StartZ; z <= m_EndZ; z++) {
                const AKG_CELL *pCell = &m_pCell[no[0] + no[1] + z];
                if (pCell->m_ListNo == AKG_CELL::EMPTY) {
                    continue;
                }
                const u16 *pList = &m_pFaceList[pCell->m_ListNo];
                if (m_Mask & AK_HIT_INFO::KIND_WALL) {
                    const u16 *pNo = pList;
                    for (u32 n = pCell->m_WallNum; n--;) {
                        checkLineFace(*pNo++);
                    }
                }
                if (m_Mask & AK_HIT_INFO::KIND_FLOOR) {
                    const u16 *pNo = pList + pCell->m_WallNum;
                    for (u32 n = pCell->m_FloorNum; n--;) {
                        checkLineFace(*pNo++);
                    }
                }
                if (m_Mask & AK_HIT_INFO::KIND_CEILING) {
                    const u16 *pNo = pList + pCell->m_WallNum + pCell->m_FloorNum;
                    for (u32 n = pCell->m_CeilingNum; n--;) {
                        checkLineFace(*pNo++);
                    }
                }
            }
        }
    }
    checkLineSolid(ppObj, objMax, pObjNum);
    if (m_IsHit) {
        if (pHit) {
            *pHit = m_HitPos;
        }
        if (pNormal) {
            *pNormal = m_HitNormal.normalize();
        }
        if (pInfoNum) {
            *pInfoNum = m_InfoNum;
        }
    }
    return m_IsHit;
}
