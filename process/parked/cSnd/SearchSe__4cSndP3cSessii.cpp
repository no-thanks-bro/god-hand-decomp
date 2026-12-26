/* SearchSe__4cSndP3cSessii: 89%, one version tried. Two jumps more than the game in the switch: other order of the cases. */
cSe *cSnd::SearchSe(cSe *except, s16 blk, s16 no, int how, int time) {
    cSe *oldest = 0;
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        if (p->m_Blk == blk && p->m_No == no && p != except) {
            switch (how) {
            case SEARCH_WAIT:
                if ((p->m_Flag & cSe::FLAG_PLAY) != 1) {
                    return p;
                }
                break;
            case SEARCH_PLAY:
                if (p->m_Flag & cSe::FLAG_PLAY) {
                    return p;
                }
                break;
            case SEARCH_OLDEST:
                if (p->m_Time <= time) {
                    if (!oldest || p->m_Time < oldest->m_Time) {
                        oldest = p;
                    }
                }
                break;
            }
        }
    }
    return oldest;
}
