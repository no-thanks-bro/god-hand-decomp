/* The effects of a scene. */
#ifndef CEVENTEFFECT_H
#define CEVENTEFFECT_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeq;
struct cEventSeqEffect;

struct cEventSeqEffect {
    u8 field_0x00[0x8]; /* 0x000 */
    u16 field_0x08;     /* 0x008 */
    u8 field_0x0a;      /* 0x00A */
    u8 field_0x0b;      /* 0x00B ? */
    int field_0x0c;     /* 0x00C */
    u8 field_0x10;      /* 0x010 */
    u8 field_0x11;      /* 0x011 */
    u8 field_0x12;      /* 0x012 */
    u8 field_0x13;      /* 0x013 ? */
    f32 field_0x14;     /* 0x014 ? */
    f32 field_0x18;     /* 0x018 ? */
    f32 field_0x1c;     /* 0x01C ? */
    f32 field_0x20;     /* 0x020 ? */
    u8 field_0x24[0x4]; /* 0x024 */
    u8 field_0x28;      /* 0x028 ? */
    u8 field_0x29[0x3]; /* 0x029 */
    /* size 0x2C or more */
};

class cEventEffect : public cEventSeqPlayer<cEventSeqEffect> {
public:
    void registEffData(void *);
    void initPlay();
    void movePlay() const;
    void movePlaySeqDel(const cEventSeqEffect *) const;
    void movePlaySeqSet(const cEventSeqEffect *) const;
    void quitPlay();

    /* size 0x18 */
};

extern cEventEffect EventEffect;

#endif
