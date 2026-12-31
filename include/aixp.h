/* The player of AIX files, sounds of several tracks: the functions that the game uses. */
#ifndef AIXP_H
#define AIXP_H

#include "adxt.h"

typedef void *AIXP;

enum {
    AIXP_STAT_STOP = 0,
    AIXP_STAT_PREP = 1,
    AIXP_STAT_PLAYING = 2,
    AIXP_STAT_PLAYEND = 3,
    AIXP_STAT_ERROR = 4
};

/* GUESS: the names of _StartAfs, _GetStat, _Pause, _SetOutVol, _Destroy and _Stop, by their use */
extern "C" {
AIXP AIXP_Create(int maxntr, int maxnch, void *work, int size);   /* makes a player */
void AIXP_Destroy(AIXP aixp);                                     /* removes it */
void AIXP_StartFname(AIXP aixp, const char *fname, void *atr);      /* starts a file */
void AIXP_StartAfs(AIXP aixp, int patid, int fid);                /* starts a file of an open AFS file */
void AIXP_Stop(AIXP aixp);                                        /* stops it */
int AIXP_GetStat(AIXP aixp);                                      /* the state, AIXP_STAT_... */
ADXT AIXP_GetAdxt(AIXP aixp, int trno);                           /* the player of one track */
int AIXP_GetNumSmpl(AIXP aixp);                                   /* the length in samples */
int AIXP_GetNumTrack(AIXP aixp);
int AIXP_GetNumPhrase(AIXP aixp);
int AIXP_GetNumSong(AIXP aixp);
void AIXP_SetLpSw(AIXP aixp, int sw);                             /* repeats the last phrase */
void AIXP_SetReloadTime(AIXP aixp, float time);
void func_0032DEF8(AIXP aixp, int sw);
void func_0032DF70(AIXP aixp, int no, int sw);
void AIXP_Pause(AIXP aixp, int sw);                               /* pause */
void AIXP_SetOutVol(AIXP aixp, int trno, int vol);                /* the volume of one track */
}

#endif
