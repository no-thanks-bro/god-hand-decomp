#ifndef ESPSTRIP_H
#define ESPSTRIP_H

#include "types.h"
#include "espWork.h"
#include "packet.h"

/* The registers at the start of the packet of a strip */
struct ESP_STRIP_REGS {
    u64 gif;          /* 0x00 */
    u32 gifRegs[2];   /* 0x08 */
    PACKET_REG test;  /* 0x10 */
    PACKET_REG alpha; /* 0x20 */
    PACKET_REG clamp; /* 0x30 */
    PACKET_REG tex0;  /* 0x40 */
    PACKET_REG rgbaq; /* 0x50 */
    PACKET_REG zbuf;  /* 0x60 */
    PACKET_REG frame; /* 0x70 */
};

/* These two come once more behind the last point. */
struct ESP_STRIP_END {
    PACKET_REG zbuf;  /* 0x00 */
    PACKET_REG frame; /* 0x10 */
};

/* The packet of a strip: the registers, then two corners for each point. */
struct ESP_STRIP_PACKET {
    struct VERTEX
    {
        PACKET_REG st;
        PACKET_REG xyz;
    };
    struct POINT
    {
        VERTEX side[2];
    };
    struct POINTS
    {
        u64 gif;        /* 0x00 */
        u32 gifRegs[2]; /* 0x08 */
        POINT point[1]; /* 0x10 as many as the strip has */
    };

    u64 dma;             /* 0x00 */
    u32 vif[2];          /* 0x08 */
    ESP_STRIP_REGS regs; /* 0x10 */
    POINTS points;       /* 0x90 */
};

/* The same with a colour for each corner. */
struct ESP_STRIP_COLOR_PACKET {
    struct VERTEX
    {
        PACKET_REG st;
        PACKET_REG rgbaq;
        PACKET_REG xyz;
    };
    struct POINT
    {
        VERTEX side[2];
    };
    struct POINTS
    {
        u64 gif;        /* 0x00 */
        u32 gifRegs[2]; /* 0x08 */
        POINT point[1]; /* 0x10 as many as the strip has */
    };

    u64 dma;             /* 0x00 */
    u32 vif[2];          /* 0x08 */
    ESP_STRIP_REGS regs; /* 0x10 */
    POINTS points;       /* 0x90 */
};

/* A band along a row of points that follow the effect. */
class espStrip : public espBase {
public:
    enum eStripFlag
    {
        STRIP_PICTURE = 1,     /* the texture has more than one picture, or the picture moves */
        STRIP_THIN_ENDS = 2,   /* widest in the middle */
        STRIP_SECOND_ROW = 4,  /* the other edge of the band has points of its own, m_pPoint2 */
        STRIP_COLORS = 8       /* a colour for each corner, m_pColorPacket */
    };
    enum
    {
        POINT_NUM_DEFAULT = 16,
        POINT_NUM_MAX = 120
    };

    espStrip()
        : field_0x2b0(0), field_0x2b4(0), field_0x2b8(0), m_pPoint(0), m_pPoint2(0), m_RepeatT(1.0f) {
        m_pPacket[0] = 0;
        m_pPacket[1] = 0;
        m_Scroll = 0.0f;
        m_ScrollSpeed = 0.0f;
    }
    virtual ~espStrip();
    virtual int createBuffer(tagEFF_PARAM *pParam, u32 num); /* 0: no memory. GUESS: the name */
    virtual void update();
    virtual void Trans();
    void getSmoothPoint(cVec *pPoint, cVec &out, int no); /* no counts the places between the points too. GUESS: the name */
    void TransSmooth();                                   /* Trans with m_DivNum places for each point. GUESS: the name */

    int field_0x2b0;                           /* 0x2B0 ? */
    int field_0x2b4;                           /* 0x2B4 ? */
    int field_0x2b8;                           /* 0x2B8 ? */
    cVec *m_pPoint;                            /* 0x2BC m_PointNum, the first one is the newest */
    cVec *m_pPoint2;                           /* 0x2C0 only with STRIP_SECOND_ROW */
    ESP_STRIP_PACKET *m_pPacket[2];            /* 0x2C4 one for each frame buffer */
    ESP_STRIP_COLOR_PACKET *m_pColorPacket[2]; /* 0x2CC with STRIP_COLORS, instead of m_pPacket */
    f32 m_RepeatT;                             /* 0x2D4 how often the picture is repeated along the strip */
    f32 m_Scroll;                              /* 0x2D8 0 to 1 */
    f32 m_ScrollSpeed;                         /* 0x2DC */
    int m_StripFlag;                           /* 0x2E0 eStripFlag */
    int m_DivNum;                              /* 0x2E4 places from one point to the next, 1: straight lines */
    /* size 0x2F0 or more */
};

class esp09 : public espStrip {
public:
    esp09();
    virtual ~esp09();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    /* size 0x2F0 or more */
};

#endif
