/* The sounds of a scene. */
#ifndef CEVENTSE_H
#define CEVENTSE_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqSe;

struct cEventSeqSe {
    u16 field_0x00; /* 0x000 ? */
    u8 field_0x02[0x6]; /* 0x002 */
    u16 field_0x08;     /* 0x008 ? */
    u8 field_0x0a;      /* 0x00A ? */
    u8 field_0x0b;      /* 0x00B ? */
    s16 field_0x0c;     /* 0x00C ? */
    s16 field_0x0e;     /* 0x00E ? */
    s16 field_0x10;     /* 0x010 ? */
    s16 field_0x12;     /* 0x012 ? */
    s16 field_0x14;     /* 0x014 ? */
    u8 field_0x16[0x2]; /* 0x016 */
    /* size 0x18 or more */
};

class cEventSe : public cEventSeqPlayer<cEventSeqSe> {
public:
    void initPlay();
    void movePlay() const;
    void movePlaySeq(const cEventSeqSe *) const;
    void quitPlay();

    /* size 0x18 */
};

extern cEventSe EventSe;

#endif
