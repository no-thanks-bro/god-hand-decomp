/* The lights that a scene adds. */
#ifndef CEVENTADDITIONALLIGHT_H
#define CEVENTADDITIONALLIGHT_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeq;
struct cEventSeqAdditionalLight;

struct cEventSeqAdditionalLight {
    u8 field_0x00[0xC]; /* 0x000 */
    u8 field_0x0c;      /* 0x00C */
    u8 field_0x0d;      /* 0x00D ? */
    u8 field_0x0e;      /* 0x00E ? */
    u8 field_0x0f;      /* 0x00F ? */
    u16 field_0x10;     /* 0x010 */
    u8 field_0x12[0x2]; /* 0x012 */
    f32 field_0x14;     /* 0x014 ? */
    f32 field_0x18;     /* 0x018 ? */
    f32 field_0x1c;     /* 0x01C ? */
    f32 field_0x20;     /* 0x020 ? */
    f32 field_0x24;     /* 0x024 ? */
    f32 field_0x28;     /* 0x028 ? */
    f32 field_0x2c;     /* 0x02C ? */
    f32 field_0x30;     /* 0x030 ? */
    f32 field_0x34;     /* 0x034 ? */
    f32 field_0x38;     /* 0x038 ? */
    u8 field_0x3c;      /* 0x03C ? */
    u8 field_0x3d;      /* 0x03D ? */
    u16 field_0x3e;     /* 0x03E ? */
    u16 field_0x40;     /* 0x040 ? */
    u16 field_0x42;     /* 0x042 ? */
    /* size 0x44 or more */
};

class cEventAdditionalLight : public cEventSeqPlayer<cEventSeqAdditionalLight> {
public:
    void initPlay();
    void movePlay() const;
    void movePlaySeqDel(const cEventSeqAdditionalLight *) const;
    void movePlaySeqSet(const cEventSeqAdditionalLight *) const;
    void quitPlay();
    void movePlayInter() const;

    u8 field_0x18[0x4];    /* 0x018 */
    /* size 0x1C */
};

extern cEventAdditionalLight EventAdditionalLight;

#endif
