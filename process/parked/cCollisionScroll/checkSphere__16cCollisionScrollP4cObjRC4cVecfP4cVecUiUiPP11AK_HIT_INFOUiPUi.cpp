/* 97.10%, ours 241, original 241.
   Stuck: only the stack places of three addresses that gcse keeps (&m_HitPos, &m_SpherePos, x + 1). They are numbered by their place in its table, whose size is
   (instructions / 2) | 1 = 109 here. The game's order comes out with 111: the source has one to four instructions more in front of gcse that vanish later.
   `return m_IsHit ? 1 : 0;` gives the right order, but one sltu too many (99.59%). Excluded: bool as the return type, forms of the color, of the end, of `no`.
   Next: `gcse.py --variants` with small forms that add instructions. */
int cCollisionScroll::checkSphere(cObj *pObj, const cVec &pos, f32 radius, cVec *pHit, u32 mask, u32 noMask, AK_HIT_INFO **ppInfo, u32 infoMax, u32 *pInfoNum) {
    if (!m_pData) {
        return 0;
    }
    m_Mask = mask;
    m_NoMask = noMask;
    m_ppInfo = ppInfo;
    m_InfoMax = infoMax;
    m_InfoNum = 0;
    m_IsHit = false;
    m_SpherePos = pos;
    m_HitPos = m_SpherePos;
    m_Radius = radius;
    cVec from(m_SpherePos.x - radius, m_SpherePos.y - radius, m_SpherePos.z - radius);
    cVec to(m_SpherePos.x + radius, m_SpherePos.y + radius, m_SpherePos.z + radius);
    if (!setCheckArea(from, to)) {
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
                        checkSphereFace(*pNo++);
                    }
                }
                if (m_Mask & AK_HIT_INFO::KIND_FLOOR) {
                    const u16 *pNo = pList + pCell->m_WallNum;
                    for (u32 n = pCell->m_FloorNum; n--;) {
                        checkSphereFace(*pNo++);
                    }
                }
                if (m_Mask & AK_HIT_INFO::KIND_CEILING) {
                    const u16 *pNo = pList + pCell->m_WallNum + pCell->m_FloorNum;
                    for (u32 n = pCell->m_CeilingNum; n--;) {
                        checkSphereFace(*pNo++);
                    }
                }
            }
        }
    }
    checkSphereSolid(pObj);
    if (m_IsHit) {
        if (pHit) {
            *pHit = m_HitPos;
        }
        if (pInfoNum) {
            *pInfoNum = m_InfoNum;
        }
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_DRAW_COLL)) {
        Circle_line2(m_SpherePos, m_Radius, m_IsHit ? 0x800000FF : 0x80FF0000, true, 1);
    }
    return m_IsHit;
}
