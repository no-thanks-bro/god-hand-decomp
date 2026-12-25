/* The fades of a scene. */
#ifndef CEVENTFADE_H
#define CEVENTFADE_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqFade;

struct cEventSeqFade {
    u8 field_0x00[0x3]; /* 0x000 */
    u8 field_0x03;      /* 0x003 ? */
    u8 field_0x04[0x2]; /* 0x004 */
    s16 field_0x06;     /* 0x006 ? */
    u8 field_0x08[0x4]; /* 0x008 */
    u8 field_0x0c;      /* 0x00C */
    u8 field_0x0d;      /* 0x00D */
    u8 field_0x0e;      /* 0x00E */
    u8 field_0x0f;      /* 0x00F */
    /* size 0x10 or more */
};

class cEventFade : public cEventSeqPlayer<cEventSeqFade> {
public:
    void initPlay();
    void movePlay();
    void movePlayDirect(const cEventSeqFade *);
    void movePlayInter(const cEventSeqFade *, const cEventSeqFade *);
    void setFade(u8, u8, u8, u8);
    void killFade();
    void quitPlay();

    u8 field_0x18;                           /* 0x018 */
    u8 field_0x19[0x3];                      /* 0x019 */
    /* size 0x1C */
};

extern cEventFade EventFade;

#endif
