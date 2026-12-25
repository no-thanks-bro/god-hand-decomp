/* 46.15%: ours 49, original 52  [flow] +bnel x2 -b x4 -bnez; 9 blocks, the original 9. First version, only one or two forms tried. */
void SdeSsqCmdMain(SDE_SSQ_WORK *work) {
    while (work->m_Wait == 0) {
        int ret = Sde_ssq_cmd[work->m_Cmd](work, &work->m_Note[work->m_Trk]);

        if (work->m_BeFlag & SDE_SSQ_WORK::BE_END) {
            return;
        }
        if (ret == 0) {
            work->m_pCmd++;
        }
        work->m_Wait = work->m_pCmd->m_Wait;
        work->m_Trk = work->m_pCmd->m_Trk;
        work->m_Cmd = work->m_pCmd->m_Cmd;
    }
    work->m_Wait--;
}
