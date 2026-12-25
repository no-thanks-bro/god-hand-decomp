/* The motions of the figures of a scene. */
#ifndef CEVENTMOTION_H
#define CEVENTMOTION_H

#include "types.h"

class cObjBase;

class cEventMotion {
public:
    int getObjIndex(u16, u8) const;
    cObjBase *getObjPtr(u16, u8) const;
    void isMotionFrame(s8, u8, u8, s16) const;
    int getMotionNo(s8) const;
    int getMotionType(s8) const;
    f32 getMotionFrame(s8) const;
    int getMotionLoopTimes(s8) const;
    int isHaveMainMotion(s8, u8);
    int debugGetMotionLength(s8, u8, u8) const;
    int debugGetObjId(s8) const;
    int debugGetObjNo(s8) const;
};

extern cEventMotion EventMotion;

#endif
