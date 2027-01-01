/* The cuts of the camera of a scene. */
#ifndef CEVENTCAMERA_H
#define CEVENTCAMERA_H

#include "types.h"
#include "cEventMotion.h"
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
    void setCameraCut(cEventCameraCut *pCut, u32 base);
    void initPlay();
    void movePlay();
    void quitPlay();
    MOTION_DATA *getCutMotionAddr(int cut) const;
    int getCutLength(int cut) const;
    int getCutType(int cut) const;
    int getMainCutLength(int cut) const;
    int isMotionFrame(u8 cut, f32 frame) const;
    f32 getCutMainPassing(int cut, f32 frame) const;
    int isLoopCut(int cut) const;
    /* GUESS: the name; 0: the cut has no main motion */
    u16 getMainLength(int cut) const {
        MOTION_DATA *pMain = m_pCut[cut].m_pMain;
        if (pMain) {
            return pMain->m_FrameNum;
        }
        return 0;
    }

    cMotCamera *m_pCamera;       /* 0x000 */
    s8 m_CutType;                /* 0x004 eMotionType */
    s16 m_CutNo;                 /* 0x006 */
    int m_LoopTimes;             /* 0x008 */
    f32 m_Frame;                 /* 0x00C */
    MOTION_DATA *m_pMotion;      /* 0x010 the one that is played */
    cEventCameraCut *m_pCut;     /* 0x014 */
    /* size 0x18 */
};

extern cEventCamera EventCamera;

#endif
