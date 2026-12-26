/* 81.9%, 125 of 127 instructions. The game computes hand << 2 again behind CreateObj and keeps the address of field_0x6e4 in $s5;
   here gcse keeps hand << 2 instead, so that hand leaves its saved register ($s2) and this takes it.
   Excluded: an inline getter, setter or test (int, u32, bool, both tests in one), a pointer to the array, a second variable for hand.
   Next idea: the first test of the hand goes through a function shared with throwBomb and dropBomb (all three compute the address in the same order). */
void cEm00::createBomb(int hand) {
    cVec pos;
    cVec rot;
    int parts;

    if (isNoHand(hand)) {
        return;
    }
    cOm60 **ppBomb = field_0x6e4;
    if (ppBomb[hand]) {
        return;
    }
    switch (hand) {
    case 0:
    default:
        parts = 10;
        pos.set(-0.1f, -0.2f, -0.05f);
        break;
    case 1:
        parts = 16;
        pos.set(0.1f, -0.2f, -0.05f);
        break;
    }
    cParts *pParts = getParts(parts);
    if (pParts == 0) {
        return;
    }
    cOm60 *pBomb = (cOm60 *)CreateObj(OBJ_ID_OM64, OBJ_ID_NONE);
    ppBomb[hand] = pBomb;
    if (pBomb == 0) {
        return;
    }
    pBomb->Initialize();
    *pBomb->m_pPos = *pParts->m_pPos;
    pBomb->m_PosOld = *pBomb->m_pPos;
    pBomb->m_Rot.set(0.0f, 0.0f, 0.0f);
    pBomb->setBounceSe(SE_BLK_EM, GetSeqSEBase(this) + 0x11);
    rot.set(0.0f, 0.0f, 0.0f);
    pBomb->setParent(this, parts, pos, rot);
    field_0x1714 = 150.0f;
}
