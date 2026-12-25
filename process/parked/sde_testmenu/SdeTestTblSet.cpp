/* 48.9%, 2 forms. Same instructions in another order: the block and the entry's address stand in other registers ($v1 and $v0 in the game, ours $a1 and $a0) before the struct copies.
   Tried: the header as a pointer first, or indexed directly. Next: the entry as a pointer of its own. */
void SdeTestTblSet(sdeTestMenu *menu) {
    short blk = menu->m_BlkNo[menu->m_Kind];
    short req = menu->m_ReqNo[menu->m_Kind];
    SDE_ISS_HED *iss;
    SDE_STR_HED *str;
    SDE_SSQ_HED *ssq;

    switch (menu->m_Kind) {
    case sdeTestMenu::KIND_ISS:
        iss = &Sde_iss_hed[blk];
        iss->m_pTbl[req] = menu->m_Iss;
        break;
    case sdeTestMenu::KIND_STR:
        str = &Sde_str_hed[blk];
        str->m_pTbl[req] = menu->m_Str;
        break;
    case sdeTestMenu::KIND_SSQ:
        ssq = &Sde_ssq_hed[blk];
        ssq->m_pTbl[req] = menu->m_Ssq;
        break;
    }
    menu->m_ItemSave[menu->m_Kind] = menu->m_Item;
}
