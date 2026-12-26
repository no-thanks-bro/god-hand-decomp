/* A picture that is drawn as a net, with an edge that gets fainter, and that may move over it. */
#ifndef ESP08_H
#define ESP08_H

#include "types.h"
#include "espWork.h"

class esp08 : public espBase
{
public:
    enum eEdgeType
    {
        EDGE_TYPE_NONE,    /* the same everywhere */
        EDGE_TYPE_FULL,    /* 0 at the edge, all of it one point farther inside */
        EDGE_TYPE_HALF,    /* half of it there */
        EDGE_TYPE_QUARTER, /* a quarter */
        EDGE_TYPE_NUM
    };

    esp08();
    virtual ~esp08() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    int calcPoint(sceVu0IVECTOR pPoint, f32 *pQ, f32 x, f32 y); /* a place on the picture, 0 to 1, on the screen; 0: far outside. GUESS: the name */
    virtual void draw();

    f32 m_RateS;    /* 0x2B0 so often the picture is repeated */
    f32 m_RateT;    /* 0x2B4 */
    f32 m_ShiftS;   /* 0x2B8 */
    f32 m_ShiftT;   /* 0x2BC */
    f32 m_SpeedS;   /* 0x2C0 */
    f32 m_SpeedT;   /* 0x2C4 */
    u32 m_Num;      /* 0x2C8 points on each side */
    u32 m_EdgeType; /* 0x2CC eEdgeType */
    /* size 0x2D0 */
};

#endif
