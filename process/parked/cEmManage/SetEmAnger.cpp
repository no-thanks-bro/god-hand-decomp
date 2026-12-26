/* SetEmAnger__9cEmManageG4cVecfff: 88.2%, [flow]: 109 instructions against 110. Everything matches except the first absolute value (the height): the game keeps
   the difference in $f1 and its absolute value in $f0 (bc1f; mov.s; neg.s), ours has both in one register (bc1tl; neg.s); 2.0f then stands outside the loop ($f26).
   absF() must take a const reference; one variable `diff` for both tests brought the second one right, a variable for each gives 87.3%.
   Excluded: absF by value, the result in a local, a bool function for the whole test (it brings andi 0xff).
   Next: what else uses the difference of the heights, so that it stays alive behind its absolute value. */
cEmBase *cEmManage::SetEmAnger(cVec pos, f32 ang, f32 range, f32 angRange) {
    cEmBase *pNear = 0;
    f32 diff;
    f32 nearest = range * range;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) continue;
        if (!isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) continue;
        if (isIdFrom(pEm->m_Id, OBJ_ID_EM + 0x80)) continue;
        if (pEm->m_Hp <= 0) continue;
        diff = pos.y - pEm->m_pPos->y;
        if (absF(diff) > 2.0f) continue;
        f32 dist = capVu0MagnitudeSqXZ(pos, *pEm->m_pPos);
        if (dist > range * range) continue;
        diff = Turn_dest(pos, ang, *pEm->m_pPos, PI);
        if (absF(diff) > angRange) continue;
        if (pEm->setAnger() == 0) continue;
        if (dist <= nearest) {
            nearest = dist;
            pNear = pEm;
        }
    }
    return pNear;
}

