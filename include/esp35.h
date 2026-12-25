#ifndef ESP35_H
#define ESP35_H

#include "types.h"
#include "espWork.h"

/* One of many effects that fill a box around the camera: what leaves the box on one side comes back on the other. */
class esp35 : public espBase
{
public:
    esp35();
    virtual ~esp35() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    int m_IsAroundTarget; /* 0x2B0 it begins around the target of the camera */
    u32 m_Seed;           /* 0x2B4 */
    f32 m_Range;          /* 0x2B8 half the length of the box */
    f32 m_FadeLength;     /* 0x2BC the part of m_Range in which it gets fainter */
    /* size 0x2C0 */
};

#endif
