/* A piece of the scenery that moves by itself. */
#ifndef OBJSCROLL_H
#define OBJSCROLL_H

#include "cObj.h"

class objScroll : public cObj {
public:
    /* numbers of the bits of m_ScrollFlag, from the highest one */
    enum {
        FLAG_ROT = 3 /* m_RotSpeed counts */
    };

    /* GUESS: the names of these three */
    void onFlag(u32 no);
    void offFlag(u32 no);
    void setRotSpeed(const cVec &speed) {
        m_RotSpeed = speed;
        offFlag(FLAG_ROT);
        if (speed.x != 0.0f || speed.y != 0.0f || speed.z != 0.0f) {
            onFlag(FLAG_ROT);
        }
    }

    u8 field_0x310[0x30]; /* 0x310 */
    cVec m_RotSpeed;     /* 0x340 for each frame. GUESS: the names of the members */
    u32 m_ScrollFlag[4]; /* 0x350 */
    /* size 0x360 */
};

#endif
