/* The number that rises where the player gets something, as the gold in r408. */
#ifndef CCOCKGETPOINT_H
#define CCOCKGETPOINT_H

#include "types.h"
#include "cCockBase.h"
#include "vec.h"

struct cIDWork;

class cCockGetPoint : public cCockBase {
public:
    virtual ~cCockGetPoint();
    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    void setData(cVec pos, u16 num, s16 a);

    u8 field_0x90[0x1C];      /* 0x090 */
    u8 field_0xac;            /* 0x0AC ? */
    u8 field_0xad[0x23];      /* 0x0AD */
    f32 field_0xd0;           /* 0x0D0 ? */
    u8 field_0xd4[320];       /* 0x0D4 ?: 4 of 0x50 bytes, u16 first in each */
    u8 field_0x214[0x2C];     /* 0x214 */
    u32 field_0x240;          /* 0x240 ? */
    int field_0x244;          /* 0x244 ? */
    int field_0x248;          /* 0x248 ? */
    u8 field_0x24c[0x4];      /* 0x24C */
    int field_0x250;          /* 0x250 ? */
    int field_0x254;          /* 0x254 ? */
    u8 field_0x258[0xB8];     /* 0x258 */
    cIDWork *field_0x310[11]; /* 0x310 ? */
    s8 field_0x33c;           /* 0x33C ? */
    u8 field_0x33d[0x3];      /* 0x33D */
    u8 field_0x340[0x10];     /* 0x340 */
    /* size 0x350: cCockItem follows in cCockpit */
};

#endif
