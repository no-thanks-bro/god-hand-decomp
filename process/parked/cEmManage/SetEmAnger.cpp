/* SetEmAnger__9cEmManageG4cVecfff: 64.5%, [flow]: 99 instructions against 110. Missing: `xori v0,1` behind the test of 0x280 (see ckNearActiveEm) and the two absolute values, which the game makes with a compare, a branch and neg.s, not with abs.s.
   Next: an inline function with if (x < 0) in place of fabsf. */
cEmBase *cEmManage::SetEmAnger(cVec pos, f32 ang, f32 range, f32 angRange) {
    cEmBase *pNear = 0;
    f32 nearest = range * range;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) continue;
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) continue;
        if (pEm->m_Id >= 0x280) continue;
        if (pEm->m_Hp <= 0) continue;
        if (fabsf(pos.y - pEm->m_pPos->y) > 2.0f) continue;
        f32 dist = capVu0MagnitudeSqXZ(pos, *pEm->m_pPos);
        if (dist > range * range) continue;
        if (fabsf(Turn_dest(pos, ang, *pEm->m_pPos, PI)) > angRange) continue;
        if (pEm->vfunc_24() == 0) continue;
        if (dist <= nearest) {
            nearest = dist;
            pNear = pEm;
        }
    }
    return pNear;
}
