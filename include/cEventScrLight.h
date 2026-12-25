/* The light of the scenery during a scene. */
#ifndef CEVENTSCRLIGHT_H
#define CEVENTSCRLIGHT_H

#include "types.h"
#include "cEventSeqPlayer.h"
#include "vec.h"

struct cEventSeqScrLight;

struct cEventSeqScrLight {
    u8 field_0x00[0x3]; /* 0x000 */
    u8 field_0x03;      /* 0x003 ? */
    u8 field_0x04[0x2]; /* 0x004 */
    s16 field_0x06;     /* 0x006 ? */
    u8 field_0x08[0x4]; /* 0x008 */
    f32 field_0x0c;     /* 0x00C */
    f32 field_0x10;     /* 0x010 */
    f32 field_0x14;     /* 0x014 */
    f32 field_0x18;     /* 0x018 */
    f32 field_0x1c;     /* 0x01C */
    f32 field_0x20;     /* 0x020 */
    f32 field_0x24;     /* 0x024 */
    f32 field_0x28;     /* 0x028 */
    u8 field_0x2c;      /* 0x02C */
    u8 field_0x2d;      /* 0x02D */
    u8 field_0x2e;      /* 0x02E */
    u8 field_0x2f;      /* 0x02F */
    u8 field_0x30;      /* 0x030 */
    u8 field_0x31;      /* 0x031 */
    u8 field_0x32;      /* 0x032 */
    u8 field_0x33;      /* 0x033 */
    u8 field_0x34;      /* 0x034 */
    u8 field_0x35;      /* 0x035 */
    u8 field_0x36;      /* 0x036 */
    u8 field_0x37;      /* 0x037 */
    u8 field_0x38;      /* 0x038 */
    u8 field_0x39;      /* 0x039 */
    u8 field_0x3a;      /* 0x03A */
    u8 field_0x3b;      /* 0x03B */
    u8 field_0x3c;      /* 0x03C */
    u8 field_0x3d;      /* 0x03D */
    u8 field_0x3e;      /* 0x03E */
    u8 field_0x3f;      /* 0x03F */
    f32 field_0x40;     /* 0x040 */
    f32 field_0x44;     /* 0x044 */
    f32 field_0x48;     /* 0x048 */
    f32 field_0x4c;     /* 0x04C */
    f32 field_0x50;     /* 0x050 */
    f32 field_0x54;     /* 0x054 */
    f32 field_0x58;     /* 0x058 */
    f32 field_0x5c;     /* 0x05C */
    /* size 0x60 or more */
};

class cEventScrLight : public cEventSeqPlayer<cEventSeqScrLight> {
public:
    void initPlay();
    void movePlay();
    void movePlayDirect(const cEventSeqScrLight *) const;
    void movePlayInter(const cEventSeqScrLight *, const cEventSeqScrLight *) const;
    void quitPlay();
    void copyFrom(cEventSeqScrLight *);
    void copyFromRoomData(cEventSeqScrLight *, int);
    void copyFromOrigin(cEventSeqScrLight *);

    int field_0x18;                          /* 0x018 ? */
    u8 field_0x1c[0xC];                      /* 0x01C */
    f32 field_0x28;                          /* 0x028 */
    f32 field_0x2c;                          /* 0x02C */
    f32 field_0x30;                          /* 0x030 */
    f32 field_0x34;                          /* 0x034 */
    f32 field_0x38;                          /* 0x038 */
    f32 field_0x3c;                          /* 0x03C */
    f32 field_0x40;                          /* 0x040 */
    f32 field_0x44;                          /* 0x044 */
    u8 field_0x48;                           /* 0x048 */
    u8 field_0x49;                           /* 0x049 */
    u8 field_0x4a;                           /* 0x04A */
    u8 field_0x4b;                           /* 0x04B */
    u8 field_0x4c;                           /* 0x04C */
    u8 field_0x4d;                           /* 0x04D */
    u8 field_0x4e;                           /* 0x04E */
    u8 field_0x4f;                           /* 0x04F */
    u8 field_0x50;                           /* 0x050 */
    u8 field_0x51;                           /* 0x051 */
    u8 field_0x52;                           /* 0x052 */
    u8 field_0x53;                           /* 0x053 */
    u8 field_0x54;                           /* 0x054 */
    u8 field_0x55;                           /* 0x055 */
    u8 field_0x56;                           /* 0x056 */
    u8 field_0x57;                           /* 0x057 */
    u8 field_0x58;                           /* 0x058 */
    u8 field_0x59;                           /* 0x059 */
    u8 field_0x5a;                           /* 0x05A */
    u8 field_0x5b;                           /* 0x05B */
    f32 field_0x5c;                          /* 0x05C */
    f32 field_0x60;                          /* 0x060 */
    f32 field_0x64;                          /* 0x064 */
    f32 field_0x68;                          /* 0x068 */
    f32 field_0x6c;                          /* 0x06C */
    f32 field_0x70[4];                          /* 0x070 ? */
    u8 field_0x80[0x5C];                     /* 0x080 */
    /* size 0xDC */
};

extern cEventScrLight EventScrLight;

#endif
