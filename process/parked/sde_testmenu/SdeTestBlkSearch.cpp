/* 96.9%, 3 forms. One addu too many and the first blez goes to another block: the address of the header is made in two of three cases in another place.
   Tried: the header indexed directly (87.5%), a pointer for all three cases. Next: a pointer for some of the cases only. */
short SdeTestBlkSearch(sdeTestMenu *menu, short blk, short add) {
    short max = menu->m_BlkMax[menu->m_Kind];
    SDE_ISS_HED *iss;
    SDE_STR_HED *str;
    SDE_SSQ_HED *ssq;

    for (short i = 0; i < max; i++) {
        if (blk < 0) {
            blk = max - 1;
        }
        if (blk >= max) {
            blk = 0;
        }
        switch (menu->m_Kind) {
        case sdeTestMenu::KIND_ISS:
            iss = &Sde_iss_hed[blk];
            if (iss->m_TblMax) {
                return blk;
            }
            break;
        case sdeTestMenu::KIND_STR:
            str = &Sde_str_hed[blk];
            if (str->m_TblMax) {
                return blk;
            }
            break;
        case sdeTestMenu::KIND_SSQ:
            ssq = &Sde_ssq_hed[blk];
            if (ssq->m_TblMax) {
                return blk;
            }
            break;
        }
        blk += add;
    }
    return -1;
}
