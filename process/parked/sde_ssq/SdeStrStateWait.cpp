/* 84.62%: ours 26, original 26  [regs] same operations, other registers at 4 places. First version, only one or two forms tried. */
void SdeStrStateWait(SDE_STR_WORK *work) {
    if ((work->m_BeFlag & SDE_STR_WORK::BE_FADE) && work->m_Fade[0].m_End == 0) {
        work->m_BeFlag &= ~SDE_STR_WORK::BE_FADE;
        SdeStrWorkEnd(work);
        return;
    }
    if ((work->m_BeFlag & SDE_STR_WORK::BE_PLAY) && work->m_StopReq) {
        work->m_State = SDE_STR_WORK::STATE_PLAY;
        work->m_BeFlag |= SDE_STR_WORK::BE_END;
    }
}
