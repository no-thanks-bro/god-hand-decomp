/* 96.55%: ours 29, original 29  [regs] same operations, other registers at 1 places. First version, only one or two forms tried. */
void SdeStrFadeTrk(SDE_STR_WORK *work, int no) {
    int bit = 1 << no;

    if (work->m_FadeBit & bit) {
        if (work->m_Fade[no].m_Vol == work->m_Fade[no].m_End) {
            work->m_FadeBit &= ~bit;
        } else {
            SdeFadeStep(&work->m_Fade[no]);
            work->m_SetFlag |= SDE_STR_WORK::SET_VOL;
        }
    }
}
