/* The motions of the figures of a scene. */
#ifndef CEVENTMOTION_H
#define CEVENTMOTION_H

#include "types.h"

class cObjBase;

/* which of the two motions of a cut runs: the main one first, then the other again and again */
enum eMotionType {
    MOTION_NONE = -1,
    MOTION_MAIN = 0,
    MOTION_LOOP = 1
};

class cEventMotion {
public:
    s8 getObjIndex(u16 id, u8 no) const;
    cObjBase *getObjPtr(u16 id, u8 no) const;
    int isMotionFrame(s8 actor, u8 cut, u8 type, s16 frame) const;
    int getMotionNo(s8 actor) const;
    int getMotionType(s8 actor) const;
    f32 getMotionFrame(s8 actor) const;
    int getMotionLoopTimes(s8 actor) const;
    int isHaveMainMotion(s8 actor, u8 cut);
    s16 debugGetMotionLength(s8 actor, u8 cut, u8 type) const;
    int debugGetObjId(s8 actor) const;
    int debugGetObjNo(s8 actor) const;
};

extern cEventMotion EventMotion;

#endif
