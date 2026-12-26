/* 69.23%, ours 312, original 307.
   Next: order in which the numbers of the corners are read and the arrays are declared; two early returns are likely tests that enclose the rest. */
void cCollisionScroll::checkLineFace(int no) {
    AKG_FACE *pFace = &m_pFace[no];
    AK_HIT_INFO *pInfo = &m_pAttr[pFace->m_AttrNo];
    if (pFace->m_Flag & (AKG_FACE::FLAG_OFF | AKG_FACE::FLAG_CHECKED)) {
        return;
    }
    pFace->m_Flag |= AKG_FACE::FLAG_CHECKED;
    if (pInfo->m_Flag & m_NoMask) {
        return;
    }
    cVec normal;
    normal.x = m_pNormal[pFace->m_NormalNo].x;
    normal.y = m_pNormal[pFace->m_NormalNo].y;
    normal.z = m_pNormal[pFace->m_NormalNo].z;
    if (sceVu0InnerProduct(m_Dir, normal) >= 0.0f) {
        return;
    }
    u32 no0 = pFace->m_VtxNo[0];
    u32 no1 = pFace->m_VtxNo[1];
    u32 no2 = pFace->m_VtxNo[2];
    u32 no3 = pFace->m_VtxNo[3];
    cVec pos[4];
    cVec hit;
    u32 vtxNo[4] = { no0, no1, no2, no3 };
    cVec min;
    cVec max;
    min.x = m_pVtx[vtxNo[pFace->m_BoundVtx & 3]].x;
    max.x = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 2) & 3]].x;
    min.y = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 4) & 3]].y;
    max.y = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 6) & 3]].y;
    min.z = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 8) & 3]].z;
    max.z = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 10) & 3]].z;
    m_CheckMin = m_From;
    m_CheckMax = m_To;
    sortMinMax(m_CheckMin, m_CheckMax);
    if (!isOverlap(min, max, m_CheckMin, m_CheckMax)) {
        return;
    }
    pos[0].x = m_pVtx[no0].x;
    pos[0].y = m_pVtx[no0].y;
    pos[0].z = m_pVtx[no0].z;
    pos[1].x = m_pVtx[no1].x;
    pos[1].y = m_pVtx[no1].y;
    pos[1].z = m_pVtx[no1].z;
    pos[2].x = m_pVtx[no2].x;
    pos[2].y = m_pVtx[no2].y;
    pos[2].z = m_pVtx[no2].z;
    int isHit;
    if (!(pFace->m_Flag & AKG_FACE::FLAG_QUAD)) {
        isHit = LineTriangle(m_From, m_To, pos, &hit);
    } else {
        pos[3].x = m_pVtx[no3].x;
        pos[3].y = m_pVtx[no3].y;
        pos[3].z = m_pVtx[no3].z;
        isHit = LineSquare(m_From, m_To, pos, normal, &hit);
    }
    if (!isHit) {
        return;
    }
    addInfo(pInfo);
    m_Dist = getDistSq(m_From, hit);
    if (m_Dist <= m_DistMin) {
        m_HitNormal = normal;
        m_DistMin = m_Dist;
        m_HitPos = hit;
        if (m_IsFirst) {
            m_To = m_HitPos;
        }
    }
    m_IsHit = true;
}
