/* 88.14%: ours 59, original 59  [order] same operations, other order at 9 places, also other registers. First version, only one or two forms tried. */
void SdeWorkInit() {
    SDE_SYSTEM_WORK *sys = &Sde_system;

    memset(sys, 0, sizeof(SDE_SYSTEM_WORK));
    strcpy(Sde_system.m_Version, "Version 1.100");
    sys->m_Rnd = SDE_RND_SEED;
    sys->m_IopStat[0] = -1;
    sys->m_VoiceGet = 1;
    SdeEfxInit();
    memset(&Sde_rpc, 0, sizeof(SDE_RPC));
    memset(Sde_voice_out, 0, SDE_IOP_BUF_SIZE);
    memset(Sde_voice_stat, 0, SDE_IOP_BUF_SIZE);
    SdeIssInit();
    SdeStrInit();
    SdeSsqInit();
    SdeVoiceWorkInit();
    SdeTestMenuInit();
}
