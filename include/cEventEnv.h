/* The time of a scene: which cut and which frame is shown, skipping, and what other files let it call. */
#ifndef CEVENTENV_H
#define CEVENTENV_H

#include "types.h"
#include "objId.h"

class cObj;
class cObjBase;

enum eEventPlayMode {
    EVENT_PLAY_NORMAL,
    EVENT_PLAY_EDIT0, /* the whole scene with its loops */
    EVENT_PLAY_EDIT1, /* only the main motions */
    EVENT_PLAY_TOOL   /* GUESS: the name */
};

/* what one cut waits for */
struct EVENT_CUT_WORK {
    enum { SYNC_NONE, SYNC_LOOP, SYNC_STOP, SYNC_CLIP };
    enum { CUT_LAST = 0xFF };
    enum {
        FLAG_SYNC_OBJ = 0x01, /* the motion of m_ObjId has to end */
        FLAG_STAY = 0x02      /* the cut does not end by itself */
    };

    u8 m_Sync;          /* 0x0 */
    u8 m_NextCut;       /* 0x1 */
    u16 m_ObjId;        /* 0x2 */
    u8 m_ObjNo;         /* 0x4 */
    u8 m_Flag;          /* 0x5 */
    f32 m_Length;       /* 0x8 frames */
    f32 m_Start;        /* 0xC its first frame, counted from the start of the scene */
};

class cEventEnv {
public:
    enum eFlag {
        FLAG_MOVE = 0x01, /* GUESS: the frame has moved on; sounds and the pad only play then */
        FLAG_QUIT = 0x02, /* GUESS: the scene ends */
        FLAG_FADE_OUT = 0x04,     /* the picture gets dark at the end */
        FLAG_NO_SKIP = 0x08,      /* for this frame */
        FLAG_NO_STOP = 0x10,      /* setPlayableNoStopMode */
        FLAG_SKIP = 0x20,         /* the player skips the scene */
        FLAG_JUMP = 0x40,         /* the next frame is given by skipToFrame */
        FLAG_MID_SKIP = 0x80,     /* a part of the scene is skipped, dark meanwhile */
        FLAG_STOP = 0x100,
        FLAG_0x10000000 = 0x10000000,
        FLAG_STREAM_SHOT = 0x20000000,
        FLAG_NO_CAMERA = 0x40000000 /* GUESS: the name */
    };

    void setEventNo(int no);
    int allocateWork();
    void releaseWork();
    void debugSetPlayMode(eEventPlayMode mode);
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
    void skipToFrame(int cut, int frame);
    void setCutStay(int cut);
    int isStayCut(int cut);
    void setStop(bool on);
    int getStop();
    void setNotSkip();
    void setPlayable();
    void setPlayableNoStopMode(bool on);
    void setUnplayable();
    void setStartFadeIn();
    void setQuitFadeOut(bool isSkip);
    int isEndQuitFadeOut();
    void setQuitFadeIn();
    void checkSkip();
    int canSkip() const;
    void setMidSkipFadeOut();
    void checkMidSkipFadeOut();
    int isSkipping() const;
    void quitPlay();
    void setNextFrame(int cut, f32 frame);
    f32 getPassFrame() const;
    f32 getPassFrameFrom(int cut, f32 frame) const;
    int isStreamShotable() const;
    int replaceObjId(eObjId id);
    void setCutSyncMess(int cut);
    void setCutSyncMot(int cut, eObjId id, u8 no);
    void setExtraPlayMove(void (&)(int, f32));
    void setExtraPlayMoveObj(void (&)(cObj *, u8, int, f32));
    void setExtraPlayQuit(void (&)(int));
    void callExtraPlayInit();
    void callExtraPlayMove();
    void callExtraPlayMoveObj(cObj *pObj, u8 no);
    void callExtraPlayQuit();
    int debugIsEditMode() const;
    int debugIsToolMode() const;
    f32 debugGetEventLength() const;
    u8 isMove() const { return flagCk(FLAG_MOVE); } /* GUESS: the name */
    u8 isQuit() const { return flagCk(FLAG_QUIT); } /* GUESS: the name */
    u8 isSkip() const { return flagCk(FLAG_SKIP); } /* GUESS: the name */
    bool isNoCamera() const { return flagCk(FLAG_NO_CAMERA); } /* GUESS: the name */
    /* GUESS: the name; a new frame begins */
    void clearFrameFlag() {
        flagSet(FLAG_0x10000000, false);
        flagSet(FLAG_STREAM_SHOT, false);
    }
    void flagSet(eFlag a, bool on) {
        if (on) {
            m_Flag |= a;
        } else {
            m_Flag &= ~a;
        }
    }
    bool flagCk(eFlag a) const { return (m_Flag & a) != 0; }

private:
    /* GUESS: the names of these two */
    void initCut() {
        for (int i = 0; i < m_CutNum; i++) {
            m_pCut[i].m_NextCut = i + 1;
        }
        m_pCut[m_CutNum - 1].m_NextCut = EVENT_CUT_WORK::CUT_LAST;
    }
    void setNextCutStart(int cut) {
        if (cut != m_CutNum - 1) {
            m_pCut[cut + 1].m_Start = m_pCut[cut].m_Start;
            m_pCut[cut + 1].m_Start += m_pCut[cut].m_Length;
        }
    }

public:
    int m_EventNo;                                 /* 0x000 */
    EVENT_CUT_WORK *m_pCut;                        /* 0x004 */
    int m_CutNum;                                  /* 0x008 */
    eEventPlayMode m_PlayMode;                     /* 0x00C */
    int m_CutNo;                                   /* 0x010 */
    f32 m_CutFrame;                                /* 0x014 */
    int m_NextCutNo;                               /* 0x018 */
    f32 m_NextCutFrame;                            /* 0x01C */
    u8 field_0x20[0x8];                            /* 0x020 */
    int m_Flag;                                    /* 0x028 eFlag */
    int m_MidSkipCut;                              /* 0x02C where a skipped part goes on */
    void (*m_pExtraMove)(int, f32);                /* 0x030 what a room adds to its scene */
    void (*m_pExtraMoveObj)(cObj *, u8, int, f32); /* 0x034 */
    void (*m_pExtraQuit)(int);                     /* 0x038 */
    int m_EditFirstCut;                            /* 0x03C */
    int m_EditLastCut;                             /* 0x040 */
    /* size 0x44 */
};

f32 EventInterpolateFloat(f32 from, f32 to, f32 rate);

extern cEventEnv EventEnv;

#endif
