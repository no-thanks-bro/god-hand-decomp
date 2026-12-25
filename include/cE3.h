/* The version for the exhibition: a time limit, and the way back to the title when it is over. */
#ifndef CE3_H
#define CE3_H

#include "types.h"

class cE3 {
public:
    enum eMode {
        MODE_PLAY = 0,
        MODE_ENDING = 1
    };

    cE3() { m_TimeLimit = 15; }

    void init();
    void menu(); /* the time limit can be changed */
    void move();
    void movePlay();
    void moveEnding();
    void setEnding(bool fade); /* fade: the picture is not black yet */

    u8 m_Mode;      /* 0x0 eMode */
    u8 m_Step;      /* 0x1 */
    s8 m_TimeLimit; /* 0x2 minutes, 0: none */
    u8 m_Fade;      /* 0x3 */
};

extern cE3 g_E3;

#endif
