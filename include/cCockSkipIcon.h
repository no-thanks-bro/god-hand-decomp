/* The mark that a scene can be left. */
#ifndef CCOCKSKIPICON_H
#define CCOCKSKIPICON_H

#include "types.h"
#include "cCockBase.h"

class cCockSkipIcon : public cCockBase {
public:
    virtual void systemInit();
    virtual void roomInit();
    virtual void move();
    virtual void trans(); /* does nothing */

    u8 m_IsShow; /* 0x90 asked for in this frame */
    /* size 0xA0 */
};

#endif
