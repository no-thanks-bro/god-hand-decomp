/* The filters that change the finished picture; only what other files use. */
#ifndef CLASSCFILTER_TAG_H
#define CLASSCFILTER_TAG_H

#include "types.h"

/* a run of colours and one of strengths over a palette: up to eight points each, the colours between them follow */
struct CLUT_COLOR_SET_WORK {
    enum { POINT_NUM = 8, POS_LAST = 0xFF };

    union COLOR {
        struct {
            u8 r, g, b, a;
        } c;
        u32 rgba;
    };

    u16 m_ColorNum;             /* 0x00 */
    u16 m_AlphaNum;             /* 0x02 */
    COLOR m_Color[POINT_NUM];   /* 0x04 */
    u16 m_ColorPos[POINT_NUM];  /* 0x24 0 to POS_LAST */
    COLOR m_Alpha[POINT_NUM];   /* 0x34 only a is used */
    u16 m_AlphaPos[POINT_NUM];  /* 0x54 */
};

/* the filters that are on */
struct FILTER_WORK {
    u64 field_0x000;                    /* 0x000 */
    f32 field_0x008;                    /* 0x008 */
    f32 field_0x00c;                    /* 0x00C */
    u8 field_0x010;                     /* 0x010 */
    CLUT_COLOR_SET_WORK field_0x014;    /* 0x014 */
    CLUT_COLOR_SET_WORK field_0x078[4]; /* 0x078 */
    CLUT_COLOR_SET_WORK field_0x208;    /* 0x208 a scene does not touch it */
    u8 field_0x26c;                     /* 0x26C */
    u8 field_0x26d;                     /* 0x26D */
    s16 field_0x26e;                    /* 0x26E */
    s16 field_0x270;                    /* 0x270 */
    u16 field_0x272;                    /* 0x272 */
    CLUT_COLOR_SET_WORK field_0x274;    /* 0x274 */
};

/* those of one part of a room; the members have the names of FILTER_WORK */
struct ROOM_FILTER_DATA {
    u64 field_0x000;                    /* 0x000 */
    CLUT_COLOR_SET_WORK field_0x078[4]; /* 0x008 */
    CLUT_COLOR_SET_WORK field_0x274;    /* 0x198 */
    CLUT_COLOR_SET_WORK field_0x014;    /* 0x1FC */
    f32 field_0x008;                    /* 0x260 */
    f32 field_0x00c;                    /* 0x264 */
    u8 field_0x26c;                     /* 0x268 */
    u8 field_0x26d;                     /* 0x269 */
    u8 field_0x010;                     /* 0x26A */
    s16 field_0x26e;                    /* 0x26C */
    s16 field_0x270;                    /* 0x26E */
    u16 field_0x272;                    /* 0x270 */
};

class classCFILTER_TAG {
public:
    enum { ROOM_FILTER_NUM = 32 };

    void initialize();
    void roomInit();
    void Filter_main();

    u8 field_0x00000[0x140C8];                      /* 0x00000 */
    FILTER_WORK m_Work;                             /* 0x140C8 */
    u8 field_0x143a0[0x10];                         /* 0x143A0 */
    ROOM_FILTER_DATA m_DefaultFilter;               /* 0x143B0 */
    ROOM_FILTER_DATA m_RoomFilter[ROOM_FILTER_NUM]; /* 0x14628 */
    /* size 0x19528 or more */
};

extern classCFILTER_TAG cFilter_tag;

#endif
