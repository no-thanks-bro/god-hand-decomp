/* The motions of the models. */
#ifndef MOTION_H
#define MOTION_H

#include "types.h"

class cObjBase;

/* the head of a motion file. GUESS: the names of this type and of its members */
struct MOTION_DATA {
    u8 field_0x00[0x4]; /* 0x00 */
    u16 m_FrameNum;     /* 0x04 */
};

int setMotionInfo(cObjBase *obj, u32 no, u32 blend, u32 flag, f32 speed, f32 frame, u16 mode);
int moveMotion(cObjBase *obj); /* return type ? */
void SetMotionStep(cObjBase *obj, f32 step); /* how far moveMotion goes; 1 = as usual */
/* the number of the first sound in SE_BLK_EM that belongs to the motions of this one */
void SetSeqSEBase(cObjBase *obj, int no); /* GUESS: the name */
int GetSeqSEBase(cObjBase *obj);

/* A motion can hold numbers of its own beside those of the parts, as a colour (partsNo -1) */
int MotionIsHaveParam(void *pMotion, int partsNo, int no);
f32 MotionGetParam(void *pMotion, int partsNo, int no, f32 frame);

int GetSeqSEBase(cObjBase *obj); /* the number of the first sound of an enemy in its file */

#endif
