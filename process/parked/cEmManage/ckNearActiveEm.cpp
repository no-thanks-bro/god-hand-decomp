/* ckNearActiveEm__9cEmManageRC4cVecP7cEmBasef: 96.0%, [flow]: 49 instructions against 50. Stuck: the test of the upper bound 0x250 has `xori v0,1` in front of its `bnel` in the game (as the test of 0x280 in SetEmAnger).
   Tried: both limits in one test, in two, with an int local. Next: the helper that gives this test as a value (a bool of its own), the same one in SetEmAnger. */
bool cEmManage::ckNearActiveEm(const cVec &pos, cEmBase *pSelf, f32 range) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) continue;
        if (pEm == pSelf) continue;
        int id = pEm->m_Id;
        if (id < OBJ_ID_EM) continue;
        if (id >= 0x250) continue;
        if (!func_0026ECC0((cEm00 *)pEm)) continue;
        if (capVu0MagnitudeSqXZ(*pEm->m_pPos, pos) < range * range) {
            return true;
        }
    }
    return false;
}
