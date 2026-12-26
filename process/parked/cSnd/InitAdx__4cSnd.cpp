/* InitAdx__4cSnd: 98.89%, 7 forms. Order only: the addiu of SndFcache comes in front of the constants 0x20 and 0x668, in the game behind them.
   Excluded: six orders of the four stores to fcache. Next: SndFcache through another type (a struct that is aligned to 64), or a local pointer to it. The declarations below belong in front of the constructor. */
/* the list of the files on the disc */
enum {
    FCACHE_FILE_MAX = 32,
    FCACHE_SIZE = 0x668
};
static u8 SndFcache[FCACHE_SIZE] __attribute__((aligned(64)));

/* what the start of the ADX library takes. GUESS: the names of the members */
struct ADX_HOST_PRM {
    const char *m_pRoot;  /* 0x0 */
    int m_Unknown4[3];    /* 0x4 */
};
struct ADX_DVD_PRM {
    int m_Unknown0[5];    /* 0x0 */
};
struct ADX_FCACHE_PRM {
    const char *m_pName;  /* 0x0 */
    int m_FileMax;        /* 0x4 */
    void *m_pWork;        /* 0x8 */
    int m_WorkSize;       /* 0xC */
};
/* the priorities of its threads */
struct ADX_THRD_PRM {
    int m_Prio[6];        /* 0x0 */
};

extern "C" {
void ADXPS2_SetOutputDebugLevel(int level);
void func_003292D8(ADX_HOST_PRM *pPrm);
void ADXPS2_SetupDvdFs(ADX_DVD_PRM *pPrm);
void ADXPS2_LoadFcacheDvd(ADX_FCACHE_PRM *pPrm);
void ADXM_SetupThrd(ADX_THRD_PRM *pPrm);
void func_00326148(int a, int b);
void func_00324950();
void func_0032D1A0();
void func_00329260(int a);
void func_0032BAF0(const char *key);
void func_00329278(int a);
}

void cSnd::InitAdx() {
    ADXPS2_SetOutputDebugLevel(2);
    printf("Setup HOST file system.\n");
    ADX_HOST_PRM host;
    memset(&host, 0, sizeof(host));
    host.m_pRoot = "d:/GodHand/data";
    host.m_Unknown4[0] = 0;
    func_003292D8(&host);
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
    func_00326148(10, 0);
    func_00324950();
    func_0032D1A0();
    func_00329260(1);
    func_0032BAF0("karaage");
    func_00329278(1);
    if (SdeSystemOutModeGet() == 0) {
        ADXT_SetOutputMono(1);
    }
}
