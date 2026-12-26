/* The vertices that a scene moves. */
#ifndef CEVENTVERTEX_H
#define CEVENTVERTEX_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqVertex : public cEventSeq {
    enum {
        FLAG_INTER = 0x01,
        FLAG_NONE = 0x02 /* from here on the actor has none */
    };

    u16 m_Flag;         /* 0x08 */
    u8 field_0x0a[0x2]; /* 0x0A */
};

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
