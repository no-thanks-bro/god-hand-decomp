/* InitAdx__4cSnd: 98.89%, with and without -mvu0-use-vf0-vf15. Order only: the addiu of SndFcache comes in front of the constants 0x20 and 0x668, in the game behind them (the only such place in the whole game).
   The first scheduling prefers it because it ends the life of the register of the lui (weight 0, the constants 1); in the game its weight is 1 or its store waits for the other three.
   Excluded (more in process/leads/cSnd.md): all 24 orders of the four stores, SndFcache as a struct, u32, static of the function, extern; getters and setters around the address or the struct; a pointer to the struct for any of the stores; the address in a variable that is set twice;
   3 minutes of tools/permute.py. */
void cSnd::InitAdx() {
    ADXPS2_SetOutputDebugLevel(2);
    printf("Setup HOST file system.\n");
    ADX_HOST_PRM host;
    memset(&host, 0, sizeof(host));
    host.m_pRoot = "d:/GodHand/data";
    host.m_Unknown4[0] = 0;
    ADXPS2_SetupHostFs(&host);
    ADX_DVD_PRM dvd;
    memset(&dvd, 0, sizeof(dvd));
    dvd.m_Unknown0[0] = 0;
    dvd.m_Unknown0[1] = 0;
    dvd.m_Unknown0[2] = 0;
    dvd.m_Unknown0[3] = 0;
    dvd.m_Unknown0[4] = 0;
    ADXPS2_SetupDvdFs(&dvd);
    ADX_FCACHE_PRM fcache;
    memset(&fcache, 0, sizeof(fcache));
    fcache.m_pName = "0flistdv.dir";
    fcache.m_FileMax = FCACHE_FILE_MAX;
    fcache.m_WorkSize = FCACHE_SIZE;
    fcache.m_pWork = SndFcache;
    ADXPS2_LoadFcacheDvd(&fcache);
    ADX_THRD_PRM thrd;
    memset(&thrd, 0, sizeof(thrd));
    thrd.m_Prio[0] = 1;
    thrd.m_Prio[1] = 8;
    thrd.m_Prio[2] = 0x10;
    thrd.m_Prio[3] = 0x12;
    thrd.m_Prio[4] = 0x18;
    thrd.m_Prio[5] = 0x60;
    ADXM_SetupThrd(&thrd);
    ADXPS2_SetupVoice(10, 0);
    ADXT_Init();
    AIXP_Init();
    func_00329260(1);
    ADXT_SetKeyString("karaage");
    func_00329278(1);
    if (SdeSystemOutModeGet() == 0) {
        ADXT_SetOutputMono(1);
    }
}
