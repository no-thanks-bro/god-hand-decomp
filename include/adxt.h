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

extern "C" {
int ADXT_GetStat(ADXT adxt);
void ADXT_GetTime(ADXT adxt, int *ncount, int *tscale);
int ADXT_GetNumSmpl(ADXT adxt);
int ADXT_GetSfreq(ADXT adxt);
int ADXT_GetNumChan(ADXT adxt);
int ADXT_GetFmtBps(ADXT adxt);
int ADXT_GetDecNumSmpl(ADXT adxt);
void ADXT_SetOutVol(ADXT adxt, int vol);
void ADXT_SetOutPan(ADXT adxt, int ch, int pan);
void ADXT_SetOutBalance(ADXT adxt, int balance);
void ADXT_SetLpFlg(ADXT adxt, int flg);
void ADXT_StartMemIdx(ADXT adxt, void *acx, int no);

/* These four lock the library and call the function with the name behind them. */
int func_0032B0B0(ADXT adxt);           /* ADXT_GetErrCode */
void func_0032B300(ADXT adxt, int sw);  /* ADXT_Pause */
float func_0032AE10(ADXT adxt);         /* ADXT_GetIbufRemainTime */
int func_0032D0C0(ADXT adxt);           /* ADXT_GetStatRead */
}

#endif
