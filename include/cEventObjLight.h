/* The light of the figures during a scene. */
#ifndef CEVENTOBJLIGHT_H
#define CEVENTOBJLIGHT_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqObjLight;

struct cEventSeqObjLight {
    u8 field_0x00[0x3]; /* 0x000 */
    u8 field_0x03;      /* 0x003 ? */
    u8 field_0x04[0x2]; /* 0x004 */
    s16 field_0x06;     /* 0x006 ? */
    u8 field_0x08[0x4]; /* 0x008 */
    f32 field_0x0c;     /* 0x00C */
    f32 field_0x10;     /* 0x010 */
    f32 field_0x14;     /* 0x014 */
    /* size 0x18 or more */
};

class cEventObjLight : public cEventSeqPlayer<cEventSeqObjLight> {
public:
    void initPlay();
    void movePlay();
    void movePlayDirect(const cEventSeqObjLight *) const;
    void movePlayInter(const cEventSeqObjLight *, const cEventSeqObjLight *) const;
    void quitPlay();
    void copyFrom(cEventSeqObjLight *);
    void copyFromRoomData(cEventSeqObjLight *, int);
    void copyFromOrigin(cEventSeqObjLight *);

    u8 field_0x18[0xC];                      /* 0x018 */
    f32 field_0x24;                          /* 0x024 */
    f32 field_0x28;                          /* 0x028 */
    f32 field_0x2c;                          /* 0x02C */
    f32 field_0x30;                          /* 0x030 ? */
    /* size 0x34 */
};

extern cEventObjLight EventObjLight;

#endif
