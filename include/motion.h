/* The motions of the models. */
#ifndef MOTION_H
#define MOTION_H

#include "types.h"

class cObjBase;

/* one number of a part that changes with the time. GUESS: the names of this type and of its members */
struct MOTION_TRACK {
    int m_PartsNo : 8;  /* 0x0 -1: a number of the motion itself */
    u32 m_No : 4;       /* which number of the part */
    u32 m_Type : 4;     /* how the number is kept, see MotionTrackFunc */
    u16 m_KeyNum;       /* 0x2 */
    u8 m_Axis;          /* 0x4 for IK: 1 to 6, the axis of the joint is z, -z, -x, x, y or -y; 0: none. GUESS: the name */
    union {
        f32 m_Value;    /* 0x8 for a number that never changes */
        u32 m_Offset;   /* 0x8 the keys, from the head of the motion */
    };
    /* size 0xC */
};

/* the head of a motion file. GUESS: the names of this type and of its members */
struct MOTION_DATA {
    u16 getFrameNum() const { return m_FrameNum; } /* GUESS: the name */

    u8 field_0x00[0x4];      /* 0x00 */
    u16 m_FrameNum;          /* 0x04 */
    u8 m_TrackNum;           /* 0x06 */
    u8 m_Flag;               /* 0x07 1: begins again at its end */
    MOTION_TRACK m_Track[1]; /* 0x08 m_TrackNum of them */
};

/* the number of a track in a frame. GUESS: the name */
extern f32 (*MotionTrackFunc[])(void *pMotion, MOTION_TRACK *track, f32 frame);

/* data: MOTION_DATA, seq: SEQ_DATA_HEADER_1, blend: the frames until it has taken the place of the old motion */
int setMotionInfo(cObjBase *pObj, u32 data, u32 seq, u32 blend, f32 speed, f32 frame, u16 mode);
int moveMotion(cObjBase *pObj); /* 1: it has come to its end */
/* moves the motion on; begins it first if another one is played. GUESS: the name */
int changeMotion(cObjBase *pObj, u32 data, u32 seq, u32 blend, f32 speed, f32 frame, u16 mode);
void Add_nullspeed(cObjBase *pObj);
void SetMotionStep(cObjBase *pObj, f32 step); /* how far moveMotion goes; 1 = as usual */
/* the number of the first sound in SE_BLK_EM that belongs to the motions of this one */
void SetSeqSEBase(cObjBase *pObj, int no); /* GUESS: the name */
int GetSeqSEBase(cObjBase *pObj);

/* A motion can hold numbers of its own beside those of the parts, as a colour (partsNo -1) */
int MotionIsHaveParam(void *pMotion, int partsNo, int no);
f32 MotionGetParam(void *pMotion, int partsNo, int no, f32 frame);

int GetSeqSEBase(cObjBase *pObj); /* the number of the first sound of an enemy in its file */

#endif
