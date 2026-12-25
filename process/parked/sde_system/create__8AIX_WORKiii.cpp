/* 72.31%, only the order of the first block: the original divides by 1000 before all else and has the 1000 in $v0, ours in $t0.
   The helpers getReadSize and getWorkSize stand in src/sde_system.cpp. Excluded: the size as a macro (35%). Next: the helper with trk as a parameter. */
int AIX_WORK::create(int rate, int time, int trk) {
    int size = getWorkSize(m_ChNum, rate, time);

    m_WorkSize = size * trk + ADX_WORK_ALIGN;
    m_pWork = func_0031C8E0(m_WorkSize, ADX_WORK_ALIGN, SoundHeap);
    if (m_pWork == 0) {
        return 0;
    }
    m_Handle = AIXP_Create(trk, m_ChNum, m_pWork, m_WorkSize);
    if (m_Handle == 0) {
        func_0031C928(m_pWork, SoundHeap);
        m_pWork = 0;
        return 0;
    }
    return 1;
}
