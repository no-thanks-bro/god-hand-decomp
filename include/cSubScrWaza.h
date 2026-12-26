/* The sub screen where the blows of the player are chosen. */
#ifndef CSUBSCRWAZA_H
#define CSUBSCRWAZA_H

#include "cSubScrBase.h"

class cSubScrWaza : public cSubScrBase {
public:
    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    cIDWork *m_pWork[60];    /* 0x080 */
    cIDBase field_0x170;     /* 0x170 */
    u8 field_0x1c0[0xB0];    /* 0x1C0 */
    cVec field_0x270;        /* 0x270 */
    u8 field_0x280[0x10];    /* 0x280 */
    cIDBase field_0x290;     /* 0x290 */
    u8 field_0x2e0[0x30];    /* 0x2E0 */
    /* size 0x310 */
};

#endif
