/* The vertices that a scene moves. */
#ifndef CEVENTVERTEX_H
#define CEVENTVERTEX_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqVertex;

class cEventVertex : public cEventSeqPlayer<cEventSeqVertex> {
public:
    void initPlay();
    void movePlay() const;
    void movePlayActorNoSeq(int) const;
    void movePlayActorDirect(int, const cEventSeqVertex *) const;
    void movePlayActorInter(int, const cEventSeqVertex *, const cEventSeqVertex *) const;
    void quitPlay();

    /* size 0x18 */
};

extern cEventVertex EventVertex;

#endif
