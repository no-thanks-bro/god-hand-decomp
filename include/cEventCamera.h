/* The cuts of the camera of a scene. */
#ifndef CEVENTCAMERA_H
#define CEVENTCAMERA_H

#include "types.h"

struct cEventCameraCut;
class cMotCamera;

struct cEventCameraCut {
    u8 field_0x00[0x4]; /* 0x000 */
    void *field_0x04;   /* 0x004 */
    void *field_0x08;   /* 0x008 ? */
    u8 field_0x0c[0x4]; /* 0x00C */
    int field_0x10;     /* 0x010 */
    /* size 0x14 or more */
};

class cEventCamera {
public:
    void setCameraCut(cEventCameraCut *, u32);
    void initPlay();
    void movePlay();
    void quitPlay();
    int getCutMotionAddr(int) const;
    int getCutLength(int) const;
    int getCutType(int) const;
    int getMainCutLength(int) const;
    int isMotionFrame(u8, f32) const;
    f32 getCutMainPassing(int, f32) const;
    int isLoopCut(int) const;

    cMotCamera *field_0x00;      /* 0x000 */
    u8 field_0x04;               /* 0x004 ? */
    u8 field_0x05[0x1];          /* 0x005 */
    s16 field_0x06;              /* 0x006 */
    int field_0x08;              /* 0x008 ? */
    f32 field_0x0c;              /* 0x00C */
    int field_0x10;              /* 0x010 ? */
    cEventCameraCut *field_0x14; /* 0x014 ? */
    /* size 0x18 */
};

extern cEventCamera EventCamera;

#endif
