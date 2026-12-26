/* The time of a scene: which cut and which frame is shown, skipping, and what other files let it call. */
#ifndef CEVENTENV_H
#define CEVENTENV_H

#include "types.h"
#include "objId.h"

class cObj;
class cObjBase;

enum eEventPlayMode {
    eEventPlayMode_0
};

/* what one cut waits for */
struct EVENT_CUT_WORK {
    u8 m_Sync;          /* 0x0 0: nothing */
    u8 m_NextCut;       /* 0x1 0xFF: it is the last one */
    u8 field_0x02[0xE]; /* 0x2 */
};

class cEventEnv {
public:
    enum eFlag {
        FLAG_MOVE = 0x01, /* GUESS: the frame has moved on; sounds and the pad only play then */
        FLAG_QUIT = 0x02, /* GUESS: the scene ends */
        FLAG_SKIP = 0x20 /* the player skips the scene */
    };

    void setEventNo(int);
    int allocateWork();
    void releaseWork();
    void debugSetPlayMode(eEventPlayMode);
    void debugSetPlayModeEdit0();
    void debugSetPlaymodeEdit1();
    void initPlay();
    void movePlay();
    int canUpdateFrame();
    void updateFrame();
    int calcNextFrame();
    void calcNextFrameNormal();
    void calcNextFrameLoop();
    void calcNextFrameStop();
    int calcObjSync();
    void calcNextFrameClip();
    void calcNextFrameSetNextCut();
    void skipToFrame(int, int);
    void setCutStay(int);
    int isStayCut(int);
    void setStop(bool);
    int getStop();
    void setNotSkip();
    void setPlayable();
    void setPlayableNoStopMode(bool);
    void setUnplayable();
    void setStartFadeIn();
    void setQuitFadeOut(bool);
    int isEndQuitFadeOut();
    void setQuitFadeIn();
    void checkSkip();
    int canSkip() const;
    void setMidSkipFadeOut();
    void checkMidSkipFadeOut();
    int isSkipping() const;
    void quitPlay();
    void setNextFrame(int, f32);
    cObjBase *getPassFrame() const;
    f32 getPassFrameFrom(int, f32) const;
    int isStreamShotable() const;
    int replaceObjId(eObjId);
    void setCutSyncMess(int);
    void setCutSyncMot(int, eObjId, u8);
    void setExtraPlayMove(void (&)(int, f32));
    void setExtraPlayMoveObj(void (&)(cObj *, u8, int, f32));
    void setExtraPlayQuit(void (&)(int));
    void callExtraPlayInit();
    void callExtraPlayMove();
    void callExtraPlayMoveObj(cObj *, u8);
    void callExtraPlayQuit();
    int debugIsEditMode() const;
    int debugIsToolMode() const;
    int debugGetEventLength() const;
    inline void flagSet(eFlag, bool); /* inline, not written yet */
    u8 isMove() const { return flagCk(FLAG_MOVE); } /* GUESS: the name */
    u8 isQuit() const { return flagCk(FLAG_QUIT); } /* GUESS: the name */
    u8 isSkip() const { return flagCk(FLAG_SKIP); } /* GUESS: the name */
    bool flagCk(eFlag a) const { return (m_Flag & a) != 0; }

    int m_EventNo;        /* 0x000 */
    EVENT_CUT_WORK *m_pCut; /* 0x004 */
    int m_CutNum;         /* 0x008 */
    int field_0x0c;       /* 0x00C */
    int m_CutNo;          /* 0x010 */
    f32 m_CutFrame;       /* 0x014 */
    int field_0x18;       /* 0x018 */
    f32 field_0x1c;       /* 0x01C */
    u8 field_0x20[0x8];   /* 0x020 */
    int m_Flag;           /* 0x028 eFlag */
    int field_0x2c;       /* 0x02C */
    int extraPlayMove;    /* 0x030 */
    int extraPlayMoveObj; /* 0x034 */
    int extraPlayQuit;    /* 0x038 */
    int field_0x3c;       /* 0x03C */
    int field_0x40;       /* 0x040 */
    /* size 0x44 */
};

f32 EventInterpolateFloat(f32, f32, f32);

extern cEventEnv EventEnv;

#endif
