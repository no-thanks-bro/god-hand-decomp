/* The places where a scene waits. */
#ifndef CEVENTWAIT_H
#define CEVENTWAIT_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqWait;

class cEventWait : public cEventSeqPlayer<cEventSeqWait> {
public:
    void initPlay();
    void movePlay() const;
    void quitPlay();

    /* size 0x18 */
};

extern cEventWait EventWait;

#endif
