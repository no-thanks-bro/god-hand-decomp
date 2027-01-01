/* The figures of a scene. */
#ifndef CEVENTACTOR_H
#define CEVENTACTOR_H

#include "types.h"
#include "cEventMotion.h"
#include "cObjSimple.h"
#include "motion.h"
#include "objId.h"

class pl01;

/* what a figure does in one cut; places in the file, addresses after setActorCut */
struct cEventActorCut {
    enum {
        FLAG_REPEAT_MOTION = 0x1, /* the loop of the cut before it goes on */
        FLAG_REPEAT_COLOR = 0x2
    };

    /* GUESS: the names of these four; 0: there is none */
    u16 getMainLength() const {
        if (m_pMain) {
            return m_pMain->m_FrameNum;
        }
        return 0;
    }
    u16 getLoopLength() const {
        if (m_pLoop) {
            return m_pLoop->m_FrameNum;
        }
        return 0;
    }
    u16 getMainColorLength() const {
        if (m_pMainColor) {
            return m_pMainColor->m_FrameNum;
        }
        return 0;
    }
    u16 getLoopColorLength() const {
        if (m_pLoopColor) {
            return m_pLoopColor->m_FrameNum;
        }
        return 0;
    }

    u8 m_Flag;                 /* 0x00 */
    MOTION_DATA *m_pMain;      /* 0x04 0: the cut is only a loop */
    MOTION_DATA *m_pLoop;      /* 0x08 */
    u8 m_LoopNo;               /* 0x0C the cut that the loop belongs to */
    u8 m_LoopStartCut;         /* 0x0D where it began */
    s16 m_LoopStartFrame;      /* 0x0E */
    MOTION_DATA *m_pMainColor; /* 0x10 the same for its colour */
    MOTION_DATA *m_pLoopColor; /* 0x14 */
    u8 m_ColorLoopNo;          /* 0x18 */
    u8 m_ColorLoopStartCut;    /* 0x19 */
    s16 m_ColorLoopStartFrame; /* 0x1A */
};

struct cEventActorInfo {
    char m_Name[0x4];   /* 0x0 cScenario::getObjIdFromStr */
    u8 m_ObjNo;         /* 0x4 */
    u8 field_0x05[0x3]; /* 0x5 */
};

class cEventActorWork {
public:
    enum { /* in m_Flag */
        FLAG_CREATED = 0x1,    /* the scene has made it */
        FLAG_SOFT_COLOR = 0x2, /* its colour is not set by the scene */
        FLAG_DATA = 0x4,       /* its file was loaded for the scene */
        FLAG_BUST = 0x8        /* cObjSimple::SetBustFlag */
    };

    void initPlay();
    void movePlay(int cut, f32 frame);
    void movePlaySetMotionParam(int cut, f32 frame);
    void movePlaySetColorParam(int cut, f32 frame);
    void movePlayMotion();
    void movePlayColor();
    void movePlayPendulum();
    void movePlaySuspend();
    void quitPlay();
    int isMotionFrame(u8 cut, u8 type, f32 frame) const;
    f32 getMotMainPassing(u8 cut, u8 type, f32 frame) const;
    /* GUESS: the name; that of the motion that is played */
    f32 getMotMainPassing() const { return getMotMainPassing(m_MotionNo, m_MotionType, m_MotionFrame); }
    s16 getMainMotionLength(int cut) const;
    s16 getLoopMotionLength(int cut) const;
    s16 getMainColorLength(int cut) const;
    s16 getLoopColorLength(int cut) const;
    void ctrlChildObj(bool disp, bool first); /* first: it was hidden until now */

    cObjSimple *m_pObj;          /* 0x00 */
    int m_Id;                    /* 0x04 eObjId */
    u8 m_ObjNo;                  /* 0x08 */
    s8 m_MotionType;             /* 0x09 eMotionType */
    s16 m_MotionNo;              /* 0x0A the cut of the motion */
    int m_LoopTimes;             /* 0x0C */
    f32 m_MotionFrame;           /* 0x10 */
    MOTION_DATA *m_pMotion;      /* 0x14 */
    MOTION_DATA *m_pMotionOld;   /* 0x18 that of the last frame */
    f32 m_ColorFrame;            /* 0x1C */
    MOTION_DATA *m_pColorMotion; /* 0x20 */
    u16 m_Flag;                  /* 0x24 */
    cObjBase *m_pChildParent;    /* 0x28 on whom m_pChild hung before the scene */
    cObj *m_pChild;              /* 0x2C hair, clothes and so on that hang on it */
    u32 m_ChildId;               /* 0x30 eObjId */
    int m_PendulumId;            /* 0x34 eObjId, cObjSimple::SetPendulum */
    cObj *m_pHide;               /* 0x38 GUESS: the name; it is not shown as long as this one is */
    cObj *m_pPaper;              /* 0x3C pl00::m_pPaper */
    int m_ModelId;               /* 0x40 eObjId, the file of its model */
    cEventActorCut *m_pCut;      /* 0x44 one for each cut */
};

class cEventActor {
public:
    enum { /* in m_Flag */
        FLAG_END_CREATE = 0x1,
        FLAG_ERROR = 0x2 /* not all could be made */
    };
    enum { INDEX_NONE = -2 }; /* getObjIndex */

    void setActorInfo(cEventActorInfo *pInfo, int num);
    void setActorCut(cEventActorCut *pCut, u32 base);
    void mapActorCut(cEventActorCut *pCut, int num, u32 base);
    int allocateWork();
    void suspendUnneededObj();
    void unsuspendAllObj();
    void startCreateObj();
    static void threadCreateObj(void *pArg);
    void moveCreateObj();
    int isEndCreateObj() const;
    int isEndNormal() const;
    void startReleaseObj();
    int isEndReleaseObj() const;
    void releaseWork();
    int getCrntCreateObjNo() const;
    void initPlay();
    void movePlay();
    void quitPlay();
    s8 getObjIndex(u16 id, u8 no) const;
    cObjBase *getObjPtr(u16 id, u8 no) const;
    int isMotionFrame(s8 actor, u8 cut, u8 type, f32 frame) const;
    f32 getMotMainPassing(s8 actor, u8 cut, u8 type, f32 frame) const;
    f32 getMotMainPassing(s8 actor) const;
    cObj *searchObj(eObjId id);
    int getMainMotionLength(s8 actor, int cut) const;
    int getLoopMotionLength(s8 actor, int cut) const;
    int getLoopMotionLengthNoRepeat(s8 actor, int cut) const;
    int isRepeatMotion(s8 actor, int cut) const;
    int isHaveMainMotion(s8 actor, int cut) const;
    void setSoftColor(u16 id, u8 no);
    s16 debugGetMotionLength(s8 actor, u8 cut, u8 type) const;
    int debugGetLoopMotionNo(s8 actor, int cut) const;
    int ExtraInitialize(eObjId id, int no); /* 0: something is missing */
    void ExtraRelease(int no);

    u32 m_Flag;               /* 0x00 */
    int m_WorkNum;            /* 0x04 */
    u8 m_CrntCreateObjNo;     /* 0x08 */
    cEventActorInfo *m_pInfo; /* 0x0C */
    cEventActorCut *m_pCut;   /* 0x10 for each figure all its cuts */
    cEventActorWork *m_pWork; /* 0x14 */
    u8 field_0x18[0x4];       /* 0x18 */
};

extern cEventActor EventActor;

#endif
