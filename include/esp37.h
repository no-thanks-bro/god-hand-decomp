#ifndef ESP37_H
#define ESP37_H

#include "types.h"
#include "espStrip.h"

struct tagEFF_PARAM;

/* A tube with eight sides between two places. */
class esp37 : public espStrip {
public:
    esp37();
    virtual ~esp37();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    enum
    {
        END_NUM = 2,
        SIDE_NUM = 8 /* sides of the tube */
    };

    f32 m_StartRadiusX;                 /* 0x2F0 */
    f32 m_EndRadiusX;                   /* 0x2F4 */
    f32 m_StartRadiusY;                 /* 0x2F8 */
    f32 m_EndRadiusY;                   /* 0x2FC */
    u32 m_RingPointNum;                 /* 0x300 points of the two rings of a tube */
    u32 m_VertexNum;                    /* 0x304 */
    u32 m_TriangleNum;                  /* 0x308 */
    u32 m_SideNum;                      /* 0x30C */
    u32 m_TubeNum;                      /* 0x310 */
    s8 m_PartsNo[END_NUM];              /* 0x314 with m_IsToObj: the part of m_pObj, -1: the object itself */
    u8 field_0x316[0x2];                /* 0x316 */
    u8 field_0x318;                     /* 0x318 ? */
    bool m_IsToObj[END_NUM];            /* 0x319 the end of the tube follows m_pObj */
    bool m_IsMoving;                    /* 0x31B the second end is on its way to m_Target */
    cVec m_Offset[END_NUM];             /* 0x320 the two ends */
    cVec m_OffsetSpeed;                 /* 0x340 */
    cVec m_Target;                      /* 0x350 */
    cVec *m_pShape;                     /* 0x360 the points of the rings before they are turned */
    ESP_STRIP_PACKET *m_pTubePacket[2]; /* 0x364 one for each frame buffer */
    void *m_pSpareBuffer[2];            /* 0x36C given back at the end, but nothing makes them. GUESS: the name */
    /* size 0x380 or more */
};

#endif
