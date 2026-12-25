/* The filters of the picture during a scene. */
#ifndef CEVENTFILTER_H
#define CEVENTFILTER_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct CLUT_COLOR_SET_WORK {
    int field_0x00; /* 0x000 ? */
    u8 field_0x04;      /* 0x004 ? */
    u8 field_0x05;      /* 0x005 ? */
    u8 field_0x06;      /* 0x006 ? */
    u8 field_0x07[0x1]; /* 0x007 */
    u8 field_0x08;      /* 0x008 ? */
    u8 field_0x09;      /* 0x009 ? */
    u8 field_0x0a;      /* 0x00A ? */
    u8 field_0x0b[0x5]; /* 0x00B */
    int field_0x10[2];  /* 0x010 ? */
    int field_0x18[2];  /* 0x018 ? */
    int field_0x20;     /* 0x020 */
    u16 field_0x24;     /* 0x024 */
    u16 field_0x26;     /* 0x026 ? */
    int field_0x28[2];  /* 0x028 ? */
    int field_0x30[2];  /* 0x030 ? */
    int field_0x38[7];  /* 0x038 ? */
    u16 field_0x54;     /* 0x054 ? */
    u16 field_0x56;     /* 0x056 ? */
    /* size 0x58 or more */
};

struct cEventSeqFilter {
    int field_0x00[2]; /* 0x000 ? */
    int field_0x08[2];               /* 0x008 ? */
    int field_0x10[2];               /* 0x010 ? */
    f32 field_0x18;                  /* 0x018 */
    f32 field_0x1c;                  /* 0x01C */
    u8 field_0x20;                   /* 0x020 */
    u8 field_0x21[0x3];              /* 0x021 */
    CLUT_COLOR_SET_WORK field_0x24;  /* 0x024 */
    u8 field_0x7c[0xC];              /* 0x07C */
    CLUT_COLOR_SET_WORK field_0x88;  /* 0x088 */
    u8 field_0xe0[0xC];              /* 0x0E0 */
    CLUT_COLOR_SET_WORK field_0xec;  /* 0x0EC */
    u8 field_0x144[0xC];             /* 0x144 */
    CLUT_COLOR_SET_WORK field_0x150; /* 0x150 */
    u8 field_0x1a8[0xC];             /* 0x1A8 */
    CLUT_COLOR_SET_WORK field_0x1b4; /* 0x1B4 */
    u8 field_0x20c[0xC];             /* 0x20C */
    int field_0x218[2];              /* 0x218 ? */
    int field_0x220[2];              /* 0x220 ? */
    int field_0x228[2];              /* 0x228 ? */
    int field_0x230[2];              /* 0x230 ? */
    int field_0x238;                 /* 0x238 ? */
    u8 field_0x23c[0x4];             /* 0x23C */
    int field_0x240[2];              /* 0x240 ? */
    int field_0x248[2];              /* 0x248 ? */
    int field_0x250[2];              /* 0x250 ? */
    u8 field_0x258[0x24];            /* 0x258 */
    u8 field_0x27c;                  /* 0x27C */
    u8 field_0x27d;                  /* 0x27D */
    s16 field_0x27e;                 /* 0x27E */
    s16 field_0x280;                 /* 0x280 */
    u16 field_0x282;                 /* 0x282 */
    CLUT_COLOR_SET_WORK field_0x284; /* 0x284 */
    u8 field_0x2dc[0xC];             /* 0x2DC */
    /* size 0x2E8 or more */
};

class cEventFilter : public cEventSeqPlayer<cEventSeqFilter> {
public:
    void initPlay();
    void movePlay();
    void movePlayDirect(const cEventSeqFilter *) const;
    void movePlayInter(const cEventSeqFilter *, const cEventSeqFilter *) const;
    void quitPlay();
    void copyFrom(cEventSeqFilter *);
    void copyFromRoomData(cEventSeqFilter *, int);
    void copyFromOrigin(cEventSeqFilter *);

    cEventSeqFilter field_0x18;              /* 0x018 */
    cEventSeqFilter field_0x300;             /* 0x300 */
    /* size 0x5E8 */
};

void ClutColorSetWorkInterpolate(CLUT_COLOR_SET_WORK *, const CLUT_COLOR_SET_WORK *, const CLUT_COLOR_SET_WORK *, f32);

extern cEventFilter EventFilter;

#endif
