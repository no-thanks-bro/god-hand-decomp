/* The cuts of the camera of a scene. */
#ifndef CEVENTCAMERA_H
#define CEVENTCAMERA_H

#include "types.h"
#include "motion.h"

class cMotCamera;

/* the motions of the camera in one cut; places in the file, addresses after setCameraCut */
struct cEventCameraCut {
    u8 field_0x00[0x4];   /* 0x0 */
    MOTION_DATA *m_pMain; /* 0x4 0: the cut is only a loop */
    MOTION_DATA *m_pLoop; /* 0x8 */
};

class cEventCamera {
public:
    void setCameraCut(cEventCameraCut *, u32);
    void initPlay();
    void movePlay();
    void quitPlay();
    MOTION_DATA *getCutMotionAddr(int) const;
    int getCutLength(int) const;
    int getCutType(int) const;
    int getMainCutLength(int) const;
    int isMotionFrame(u8, f32) const;
    f32 getCutMainPassing(int, f32) const;
    int isLoopCut(int) const;
    /* GUESS: the name; 0: the cut has no main motion */
    u16 getMainLength(int cut) const {
        MOTION_DATA *pMain = m_pCut[cut].m_pMain;
        if (pMain) {
            return pMain->m_FrameNum;
        }
        return 0;
    }

    cMotCamera *m_pCamera;       /* 0x000 */
    s8 m_CutType;                /* 0x004 */
    u8 field_0x05[0x1];          /* 0x005 */
    s16 m_CutNo;                 /* 0x006 */
    int m_LoopTimes;             /* 0x008 */
    f32 m_Frame;                 /* 0x00C */
    MOTION_DATA *m_pMotion;      /* 0x010 the one that is played */
    cEventCameraCut *m_pCut;     /* 0x014 */
    /* size 0x18 */
};

extern cEventCamera EventCamera;

#endif
