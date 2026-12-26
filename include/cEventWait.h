/* The places where a scene waits. */
#ifndef CEVENTWAIT_H
#define CEVENTWAIT_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqWait : public cEventSeq {
    u8 m_FrameRate;     /* 0x08 for SetEventFrame() */
    u8 field_0x09[0x3]; /* 0x09 */
};

class cEventWait : public cEventSeqPlayer<cEventSeqWait> {
public:
    void initPlay();
    void movePlay() const;
    void quitPlay();

    /* size 0x18 */
};

extern cEventWait EventWait;

#endif
