/* Something that is everywhere around the camera, dust or snow: the same picture many times, in a box that goes with the camera. */
#ifndef ESP22_H
#define ESP22_H

#include "types.h"
#include "espWork.h"

class esp22 : public espBase
{
public:
    esp22();
    virtual ~esp22() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    void drawOne(); /* one of the pictures */

    u32 m_Num;        /* 0x2B0 */
    u32 m_Seed;       /* 0x2B4 for the places of the pictures */
    f32 m_Size;       /* 0x2B8 of the box, in 100 * 655.35 */
    f32 m_Front;      /* 0x2BC so far in front of the camera its middle is, 0 to 1 */
    /* size 0x2C0 */
};

#endif
