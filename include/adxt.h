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
}

#endif
