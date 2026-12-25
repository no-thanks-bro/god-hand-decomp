/* The layers of the scenery that a scene shows and hides. */
#ifndef CEVENTSCRLAYER_H
#define CEVENTSCRLAYER_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqScrLayer;

class cEventScrLayer : public cEventSeqPlayer<cEventSeqScrLayer> {
public:
    void initPlay();
    void movePlay();
    void quitPlay();

    u8 field_0x18[0x20];                     /* 0x018 */
    u32 field_0x38;                          /* 0x038 */
    u8 field_0x3c[0x1C];                     /* 0x03C */
    u32 field_0x58;                          /* 0x058 */
    u8 field_0x5c[0x1C];                     /* 0x05C */
    /* size 0x78 */
};

extern cEventScrLayer EventScrLayer;

#endif
