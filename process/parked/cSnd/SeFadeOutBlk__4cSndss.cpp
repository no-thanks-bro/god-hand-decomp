/* SeFadeOutBlk__4cSndss: 68%, one version tried. The 1 of the comparison stays in $s3 over the loop; the two arms change places. */
void cSnd::SeFadeOutBlk(s16 blk, s16 time) {
    for (cSe *p = m_pSeTop; p; p = p->m_pNext) {
        if (p->m_Blk == blk) {
            if ((p->m_Flag & cSe::FLAG_PLAY) == 1) {
                SdeIssStop(p->m_Id, time);
            } else {
                p->Stop();
            }
        }
    }
}
