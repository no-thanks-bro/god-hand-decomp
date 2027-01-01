/* The player of the ADX library: the functions that the game uses. */
#ifndef ADXT_H
#define ADXT_H

typedef void *ADXT;

enum {
    ADXT_STAT_STOP = 0,
    ADXT_STAT_DECINFO = 1,
    ADXT_STAT_PREP = 2,
    ADXT_STAT_PLAYING = 3,
    ADXT_STAT_DECEND = 4,
    ADXT_STAT_PLAYEND = 5,
    ADXT_STAT_ERROR = 6
};

/* what the start of the ADX library takes. GUESS: the names of the members, after the functions of the library that get them */
struct ADX_HOST_PRM {
    const char *m_pRootDir; /* 0x0 */
    int m_OpenMode;         /* 0x4 */
    int m_Is64Bit;          /* 0x8 */
    int m_IsLock;           /* 0xC */
};
struct ADX_DVD_PRM {
    const char *m_pRootDir; /* 0x0 */
    int m_IsSync;           /* 0x4: 1: a read waits for the drive */
    int m_TryCount;         /* 0x8: these three are the mode of sceCdRead */
    int m_SpindleCtrl;      /* 0xC */
    int m_DataPattern;      /* 0x10 */
};
struct ADX_FCACHE_PRM {
    const char *m_pName;  /* 0x0 */
    int m_FileMax;        /* 0x4 */
    void *m_pWork;        /* 0x8 */
    int m_WorkSize;       /* 0xC */
};
/* the priorities of its threads */
struct ADX_THRD_PRM {
    int m_Lock;           /* 0x00: of the one that has the lock */
    int m_Thread[3];      /* 0x04 */
    int m_Main;           /* 0x10: of the one that calls */
    int m_Idle;           /* 0x14 */
};

/* GUESS: the names of _StartFname and _SetOutputMono, by their use */
extern "C" {
ADXT ADXT_Create(int maxnch, void *work, int size);
ADXT ADXT_Create3D(void *work, int size); /* one channel with a place in the room */
void ADXT_Destroy(ADXT adxt);
void ADXT_Stop(ADXT adxt);
int ADXT_GetStat(ADXT adxt);
void ADXT_GetTime(ADXT adxt, int *ncount, int *tscale);
int ADXT_GetNumSmpl(ADXT adxt);
int ADXT_GetSfreq(ADXT adxt);
int ADXT_GetNumChan(ADXT adxt);
int ADXT_GetFmtBps(ADXT adxt);
int ADXT_GetDecNumSmpl(ADXT adxt);
void ADXT_SetOutVol(ADXT adxt, int vol);
void ADXT_SetOutPan(ADXT adxt, int ch, int pan);
void ADXT_SetOutPos(ADXT adxt, int x, int y);
void ADXT_SetOutputMono(int flg); /* for all players */
void ADXT_SetOutBalance(ADXT adxt, int balance);
int ADXT_GetOutBalance(ADXT adxt);
void ADXT_SetLpFlg(ADXT adxt, int flg);
void ADXT_StartFname(ADXT adxt, const char *fname);
void ADXT_StartAfs(ADXT adxt, int patid, int fid);
void ADXT_StartMemIdx(ADXT adxt, void *acx, int no);
int ADXT_GetErrCode(ADXT adxt);
void ADXT_ClearErrCode(ADXT adxt);
void ADXT_Pause(ADXT adxt, int sw);
void ADXT_SetReloadTime(ADXT adxt, float time, int nch, int sfreq); /* seconds left in the buffer when it reads again */
float ADXT_GetIbufRemainTime(ADXT adxt);
int ADXT_GetStatRead(ADXT adxt);
int ADXT_GetNumSctIbuf(ADXT adxt);
int ADXPS2_GetNumDataSjtmp(ADXT adxt, int ch); /* samples that wait in the memory of the EE */
int ADXPS2_GetNumDataSjiop(ADXT adxt, int ch); /* and in that of the IOP */

/* the start and the end. GUESS: the names of _SetupHostFs, ADXPS2_SetupVoice, _ExecMain, _ExecVint, _Init and _Finish, by their use */
void ADXPS2_SetOutputDebugLevel(int level);
void ADXPS2_SetupHostFs(ADX_HOST_PRM *pPrm);
void ADXPS2_SetupDvdFs(ADX_DVD_PRM *pPrm);
int ADXPS2_LoadFcacheDvd(ADX_FCACHE_PRM *pPrm);
void ADXPS2_SetupVoice(int a, int b);
void ADXM_SetupThrd(ADX_THRD_PRM *pPrm);
void ADXM_ShutdownThrd();
void ADXM_ExecMain();
void ADXM_ExecVint(int a);
void ADXT_Init();
void ADXT_Finish();
void ADXT_SetKeyString(const char *key);
void func_00329260(int a);
void func_00329278(int a);
}

#endif
