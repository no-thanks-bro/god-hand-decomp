#ifndef ESP32_H
#define ESP32_H

#include "types.h"
#include "espStrip.h"

/* A band whose one edge follows the effect, the other one a place beside it or a part of its object. */
class esp32 : public espStrip
{
public:
    esp32();
    virtual ~esp32();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();

    cVec m_Offset;    /* 0x2F0 the place of the second edge, against the effect */
    f32 m_FollowRate; /* 0x300 the part of the way to the point in front of it that a point goes in a frame */
    int m_IsToObj;    /* 0x304 the second edge follows m_pObj */
    int m_PartsNo;    /* 0x308 the part of m_pObj, below 0: the object itself */
    /* size 0x310 */
};

#endif
