#ifndef ESP36_H
#define ESP36_H

#include "types.h"
#include "espStrip.h"

/* The band of esp32, but it gets fainter towards its end. */
class esp36 : public espStrip
{
public:
    esp36();
    virtual ~esp36();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();

    cVec m_Offset;    /* 0x2F0 the place of the second edge, against the effect */
    f32 m_FollowRate; /* 0x300 the part of the way to the point in front of it that a point goes in a frame */
    int m_IsToObj;    /* 0x304 the second edge follows m_pObj */
    int m_PartsNo;    /* 0x308 the part of m_pObj, below 0: the object itself */
    /* size 0x310 */
};

#endif
