/* The vibrations of the controller during a scene. */
#ifndef CEVENTVIB_H
#define CEVENTVIB_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqVib;

struct cEventSeqVib {
    u16 field_0x00; /* 0x000 */
    u8 field_0x02;      /* 0x002 */
    u8 field_0x03;      /* 0x003 */
    u8 field_0x04;      /* 0x004 */
    s8 field_0x05;      /* 0x005 */
    s16 field_0x06;     /* 0x006 */
    u8 field_0x08;      /* 0x008 ? */
    u8 field_0x09;      /* 0x009 ? */
    u8 field_0x0a[0x2]; /* 0x00A */
    u8 field_0x0c;      /* 0x00C ? */
    u8 field_0x0d;      /* 0x00D ? */
    u8 field_0x0e;      /* 0x00E ? */
    u8 field_0x0f[0x1]; /* 0x00F */
    u8 field_0x10;      /* 0x010 ? */
    s8 field_0x11;      /* 0x011 */
    u8 field_0x12;      /* 0x012 */
    u8 field_0x13;      /* 0x013 ? */
    f32 field_0x14;     /* 0x014 ? */
    /* size 0x18 or more */
};

class cEventVib : public cEventSeqPlayer<cEventSeqVib> {
public:
    void initPlay();
    void movePlay() const;
    void movePlaySeqData(cEventSeqVib *, cEventSeqVib *) const;
    void movePlaySeqParam(cEventSeqVib *, cEventSeqVib *) const;
    void quitPlay();

    int field_0x18;                          /* 0x018 ? */
    /* size 0x1C */
};

extern cEventVib EventVib;

#endif
