#ifndef ESPSTRIP_H
#define ESPSTRIP_H

#include "types.h"
#include "espWork.h"
#include "packet.h"

/* The packet of a strip: the registers, then two corners for each point. The registers zbuf and frame come once more behind the last point. */
struct ESP_STRIP_PACKET
{
    struct VERTEX
    {
        PACKET_REG st;
        PACKET_REG xyz;
    };
    struct POINT
    {
        VERTEX side[2];
    };

    PACKET_HEAD head;    /* 0x00 */
    PACKET_REG test;     /* 0x20 */
    PACKET_REG alpha;    /* 0x30 */
    PACKET_REG clamp;    /* 0x40 */
    PACKET_REG tex0;     /* 0x50 */
    PACKET_REG rgbaq;    /* 0x60 */
    PACKET_REG zbuf;     /* 0x70 */
    PACKET_REG frame;    /* 0x80 */
    u64 pointGif;        /* 0x90 the tag of the points */
    u64 pointGifRegs;    /* 0x98 */
    POINT point[1];      /* 0xA0 as many as the strip has */
};

/* A band along a row of points that follow the effect. */
class espStrip : public espBase
{
public:
    enum eStripFlag
    {
        STRIP_SECOND_ROW = 4 /* the other edge of the band has points of its own, m_pPoint2 */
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

    int field_0x2b0;                /* 0x2B0 ? */
    int field_0x2b4;                /* 0x2B4 ? */
    int field_0x2b8;                /* 0x2B8 ? */
    cVec *m_pPoint;                 /* 0x2BC m_PointNum, the first one is the newest */
    cVec *m_pPoint2;                /* 0x2C0 only with STRIP_SECOND_ROW */
    ESP_STRIP_PACKET *m_pPacket[2]; /* 0x2C4 one for each frame buffer */
    void *m_pPacketSub[2];          /* 0x2CC with flag 8 of m_StripFlag */
    f32 m_RepeatT;                  /* 0x2D4 how often the picture is repeated along the strip */
    f32 m_Scroll;                   /* 0x2D8 0 to 1 */
    f32 m_ScrollSpeed;              /* 0x2DC */
    int m_StripFlag;                /* 0x2E0 eStripFlag */
    int field_0x2e4;                /* 0x2E4 */
    u8 field_0x2e8[0x8];            /* 0x2E8 */
    /* size 0x2F0 or more */
};

class esp09 : public espStrip
{
public:
    esp09();
    virtual ~esp09();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    /* size 0x2F0 or more */
};

class esp15 : public espBase
{
public:
    virtual ~esp15();
    esp15();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    /* size 0x2B0 or more */
};

#endif
