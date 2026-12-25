/* 87.30%: the original makes the end of a buffer from its start ("addiu $a1, $a0, 0x7FF"), ours loads it anew. Next: the start as a local pointer, or an inline function with (buffer, size). */
void SdeSystemSend() {
    SDE_SYSTEM_WORK *sys = &Sde_system;
    int sec;
    int usec;

    sys->m_SendFlag = 0;
    int startTime = GetTimerSystemTime();
    unsigned int start = *T1_COUNT;
    SyncDCache(Sde_voice_out, (char *)Sde_voice_out + SDE_IOP_BUF_SIZE - 1);
    SyncDCache(Sde_voice_stat, (char *)Sde_voice_stat + SDE_IOP_BUF_SIZE - 1);
    SdeRpcCall(SDE_RPC::CMD_FRAME);
    unsigned int end = *T1_COUNT;
    int endTime = GetTimerSystemTime();
    if (end < start) {
        sys->m_SendTime = 0;
    } else {
        sys->m_SendTime = end - start;
    }
    TimerBusClock2USec((unsigned int)(endTime - startTime), &sec, &usec);
    sys->m_SendUsec = usec;
    if (sys->m_SendTime > sys->m_SendTimeMax) {
        sys->m_SendTimeMax = sys->m_SendTime;
    }
    if (sys->m_SendUsec > sys->m_SendUsecMax) {
        sys->m_SendUsecMax = sys->m_SendUsec;
    }
}
