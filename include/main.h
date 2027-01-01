/* The start of the program, the picture on the screen and the files that are loaded first. */
#ifndef MAIN_H
#define MAIN_H

#include "types.h"
#include "objId.h"

/* a file of the player: its object, and its place in PlFile */
struct PL_FILE_TBL {
    eObjId m_Id;
    int m_No;
};

enum {
    PL_FILE_BODY = 0,
    PL_FILE_HAIR = 1,
    PL_FILE_NUM = 43
};

extern u32 *PlFile[PL_FILE_NUM];
extern const PL_FILE_TBL *PlFileTbl;

extern volatile int TimerReset; /* 1: the interrupt of the picture sets the counter of timer 0 to 0, once */

/* How long the parts of a frame took, in counts of T1; most count with the sign changed. GUESS: the names */
extern int SyncTime;       /* from the last picture until the next one was ready */
extern int UnusedTime1[2]; /* nothing uses these in this version */
extern int FrameTime;      /* the last frame */
extern int UnusedTime2;
extern int ObjTime;
extern int CollisionTime;
extern int EffectTime;     /* the last MoveEffect */
extern int UnusedTime3;
extern u32 FilterTime;
extern int UnusedTime4[11];
extern int UnusedTime5;    /* only set to 0 */
extern int UnusedTime6;
extern int MoveTime;

/* Names the next part for measuring the time; it does nothing in this version. GUESS: known are only its texts */
inline void markTime(const char *) {
}

void SetEventFrame(int frame);
void loadPlayer(eObjId id);
void BootMovieTask();

#endif
