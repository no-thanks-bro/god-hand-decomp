/* The layers of the scenery that a scene shows and hides. */
#ifndef CEVENTSCRLAYER_H
#define CEVENTSCRLAYER_H

#include "types.h"
#include "cEventSeqPlayer.h"

/* one bit for each layer of the scenery */
struct SCR_LAYER_BITS {
    u32 m_Bit[8];
};

struct cEventSeqScrLayer : public cEventSeq {
    SCR_LAYER_BITS m_Suspend; /* 0x08 the layers that are away */
};

class cEventScrLayer : public cEventSeqPlayer<cEventSeqScrLayer> {
public:
    void initPlay();
    void movePlay();
    void quitPlay();

    SCR_LAYER_BITS m_Suspend; /* 0x018 what holds now */
    SCR_LAYER_BITS m_None;    /* 0x038 no layer is away */
    SCR_LAYER_BITS m_View;    /* 0x058 what was seen before the scene */
    /* size 0x78 */
};

extern cEventScrLayer EventScrLayer;

#endif
