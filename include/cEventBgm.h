/* The music of a scene. */
#ifndef CEVENTBGM_H
#define CEVENTBGM_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeq;
struct cEventSeqBgm;

struct cEventSeqBgm {
    u8 field_0x00[0x8]; /* 0x000 */
    u16 field_0x08;     /* 0x008 ? */
    u8 field_0x0a;      /* 0x00A ? */
    u8 field_0x0b[0x1]; /* 0x00B */
    u16 field_0x0c;     /* 0x00C ? */
    u16 field_0x0e;     /* 0x00E ? */
    f32 field_0x10;     /* 0x010 ? */
    f32 field_0x14;     /* 0x014 ? */
    s16 field_0x18;     /* 0x018 ? */
    u8 field_0x1a[0x2]; /* 0x01A */
    /* size 0x1C or more */
};

class cEventBgm : public cEventSeqPlayer<cEventSeqBgm> {
public:
    void initPlay();
    void movePlay() const;
    void movePlaySeq(const cEventSeqBgm *) const;
    void quitPlay();

    /* size 0x18 */
};

extern cEventBgm EventBgm;

#endif
