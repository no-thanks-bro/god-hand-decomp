/* The shop. */
#ifndef CSUBSCRSHOPMAIN_H
#define CSUBSCRSHOPMAIN_H

#include "cSubScrBase.h"

class cSubScrShopMain : public cSubScrBase {
public:
    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    cIDWork *m_pWork[20];    /* 0x080 */
    cIDBase field_0xd0;      /* 0x0D0 */
    u8 field_0x120[0xD0];    /* 0x120 */
    cVec field_0x1f0;        /* 0x1F0 */
    u8 field_0x200[0x10];    /* 0x200 */
    cIDBase field_0x210;     /* 0x210 */
    u8 field_0x260[0x30];    /* 0x260 */
    /* size 0x290 */
};

#endif
