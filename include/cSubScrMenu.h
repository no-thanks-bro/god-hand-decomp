/* The sub screen that START opens: from here to the others. */
#ifndef CSUBSCRMENU_H
#define CSUBSCRMENU_H

#include "cSubScrBase.h"

class cSubScrMenu : public cSubScrBase {
public:
    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    cIDWork *m_pWork[32];    /* 0x080 */
    cIDBase field_0x100;     /* 0x100 */
    u8 field_0x150[0x30];    /* 0x150 */
    cIDBase field_0x180;     /* 0x180 */
    u8 field_0x1d0[0x60];    /* 0x1D0 */
    cIDBase field_0x230;     /* 0x230 */
    u8 field_0x280[0x30];    /* 0x280 */
    /* size 0x2B0 */
};

#endif
