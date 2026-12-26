/* 35.23%, ours 704, original 696.
   Next: as checkLineFace, make that one match first. */
void cCollisionScroll::checkSphereFace(int no) {
    AKG_FACE *pFace = &m_pFace[no];
    AK_HIT_INFO *pInfo = &m_pAttr[pFace->m_AttrNo];
    if (pFace->m_Flag & (AKG_FACE::FLAG_OFF | AKG_FACE::FLAG_CHECKED)) {
        return;
    }
    pFace->m_Flag |= AKG_FACE::FLAG_CHECKED;
    if (pInfo->m_Flag & m_NoMask) {
        return;
    }
    u32 no0 = pFace->m_VtxNo[0];
    u32 no1 = pFace->m_VtxNo[1];
    u32 no2 = pFace->m_VtxNo[2];
    u32 no3 = pFace->m_VtxNo[3];
    cVec pos[4];
    u32 vtxNo[4] = { no0, no1, no2, no3 };
    cVec min;
    cVec max;
    min.x = m_pVtx[vtxNo[pFace->m_BoundVtx & 3]].x;
    max.x = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 2) & 3]].x;
    min.y = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 4) & 3]].y;
    max.y = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 6) & 3]].y;
    min.z = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 8) & 3]].z;
    max.z = m_pVtx[vtxNo[(pFace->m_BoundVtx >> 10) & 3]].z;
    int startX = m_StartX;
    int endX = m_EndX;
    int startY = m_StartY;
    int endY = m_EndY;
    int startZ = m_StartZ;
    int endZ = m_EndZ;
    cVec from(m_HitPos.x - m_Radius, m_HitPos.y - m_Radius, m_HitPos.z - m_Radius);
    cVec to(m_HitPos.x + m_Radius, m_HitPos.y + m_Radius, m_HitPos.z + m_Radius);
    if (!setCheckArea(from, to)) {
        return;
    }
    if (startX != m_StartX || endX != m_EndX || startY != m_StartY || endY != m_EndY || startZ != m_StartZ || endZ != m_EndZ) {
        clearChecked(m_StartX, m_EndX, m_StartY, m_EndY, m_StartZ, m_EndZ, m_Mask);
    }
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
    cVec normal;
    cVec nearest;
    int isHit;
    if (!(pFace->m_Flag & AKG_FACE::FLAG_QUAD)) {
        calcNormal(normal, pos[0], pos[1], pos[2]);
        cVec dir[3];
        dir[0] = (pos[0] - m_HitPos).normalize();
        dir[1] = (pos[1] - m_HitPos).normalize();
        dir[2] = (pos[2] - m_HitPos).normalize();
        if (sceVu0InnerProduct(normal, dir[0]) >= 0.0f && sceVu0InnerProduct(normal, dir[1]) >= 0.0f && sceVu0InnerProduct(normal, dir[2]) >= 0.0f) {
            return;
        }
        isHit = SphereTriangle(m_HitPos, m_Radius, pos[0], pos[1], pos[2], &nearest);
    } else {
        pos[3].x = m_pVtx[no3].x;
        pos[3].y = m_pVtx[no3].y;
        pos[3].z = m_pVtx[no3].z;
        calcNormal(normal, pos[0], pos[1], pos[3]);
        cVec dir[4];
        dir[0] = (pos[0] - m_HitPos).normalize();
        dir[1] = (pos[1] - m_HitPos).normalize();
        dir[2] = (pos[2] - m_HitPos).normalize();
        dir[3] = (pos[3] - m_HitPos).normalize();
        if (sceVu0InnerProduct(normal, dir[0]) >= 0.0f && sceVu0InnerProduct(normal, dir[1]) >= 0.0f && sceVu0InnerProduct(normal, dir[2]) >= 0.0f && sceVu0InnerProduct(normal, dir[3]) >= 0.0f) {
            return;
        }
        isHit = SphereSquare(m_HitPos, m_Radius, pos[0], pos[1], pos[2], pos[3], &nearest);
    }
    if (!isHit) {
        return;
    }
    f32 dist = (m_HitPos.x - nearest.x) * (m_HitPos.x - nearest.x) + (m_HitPos.z - nearest.z) * (m_HitPos.z - nearest.z);
    nearest.y = m_SpherePos.y;
    cVec push;
    sceVu0SubVector(push, nearest, m_HitPos);
    sceVu0ScaleVector(push, push, m_Radius);
    sceVu0DivVector(push, push, fpuSqrt(dist));
    sceVu0SubVector(push, nearest, push);
    m_HitPos = push;
    if (m_ppInfo) {
        if (m_InfoNum < m_InfoMax) {
            m_ppInfo[m_InfoNum] = pInfo;
            m_InfoNum++;
        }
    }
    m_IsHit = true;
}
