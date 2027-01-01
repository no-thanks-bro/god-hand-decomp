#ifndef ESP03_H
#define ESP03_H

#include "types.h"
#include "espStrip.h"

struct tagEFF_PARAM;

/* A layer around an arm: a tube with eight sides around each half of it and a ball around each of its three joints.
   GUESS: which arm is which */
class esp03 : public espStrip {
public:
    enum { /* m_ArmNo */
        ARM_R = 0,
        ARM_L = 1
    };

    esp03();
    virtual ~esp03();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    enum
    {
        SIDE_NUM = 8,                         /* sides of a tube */
        TUBE_NUM = 2,
        TUBE_POINT_NUM = (SIDE_NUM + 1) * 2,  /* the two rings of a tube */
        BALL_NUM = 3,
        BALL_DIV_NUM = 6,                     /* parts of a ball around and from below to the top */
        JOINT_NO = TUBE_POINT_NUM * TUBE_NUM  /* from here on the places of the joints stand in m_pShape */
    };

    /* the first point of a ball; pointNum: QUAD_POINT_NUM in m_pBallShape, QUAD_VERTEX_NUM in m_pPoint2. GUESS: the name */
    u32 getBallPointNo(u32 no, u32 pointNum) const { return m_BallQuadNum * (no * pointNum); }

    f32 m_RadiusX;                     /* 0x2F0 */
    f32 m_RadiusY;                     /* 0x2F4 */
    u32 m_RingPointNum;                /* 0x2F8 points of the two rings of a tube */
    u32 m_TubeVertexNum;               /* 0x2FC of all tubes */
    u32 m_TriangleNum;                 /* 0x300 of a tube */
    u32 m_SideNum;                     /* 0x304 */
    u32 m_TubeNum;                     /* 0x308 */
    cVec *m_pShape;                    /* 0x30C the points of the rings before they are turned, then the joints */
    u32 m_BallPointNum;                /* 0x310 */
    u32 m_BallVertexNum;               /* 0x314 of all balls */
    u32 m_BallTriangleNum;             /* 0x318 of a ball */
    u32 m_BallQuadNum;                 /* 0x31C of a ball */
    u32 m_BallNum;                     /* 0x320 */
    cVec *m_pBallShape;                /* 0x324 the points of the balls around 0, 0, 0 */
    bool field_0x328;                  /* 0x328 ? */
    int m_ArmNo;                       /* 0x32C ARM_... */
    ESP_STRIP_PACKET *m_pArmPacket[2]; /* 0x330 one for each frame buffer */
    void *m_pSpareBuffer[2];           /* 0x338 given back at the end, but nothing makes them. GUESS: the name */
    /* size 0x340 or more */
};

#endif
