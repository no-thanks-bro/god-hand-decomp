/* The black edges above and below the picture while a scene is played. */
#ifndef CCOCKEVENTEDGE_H
#define CCOCKEVENTEDGE_H

#include "types.h"
#include "cCockBase.h"

class cCockEventEdge : public cCockBase {
public:
    enum {
        COUNT_MAX = 6
    };

    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans();
    bool isOut() const { return m_Count == 0; } /* GUESS: the name */

    s16 m_Count; /* 0x90 0: the edges are there, COUNT_MAX: they are gone */
    u8 m_IsOn;   /* 0x92 */
    u8 m_IsHold; /* 0x93 GUESS: the edges stay as they are */
    /* size 0xA0 */
};

#endif
