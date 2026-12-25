/* The bar with the vitality of the enemy at the end of a stage. */
#ifndef CCOCKBOSSBAR_H
#define CCOCKBOSSBAR_H

#include "types.h"
#include "cCockBase.h"

struct cIDWork;

class cCockBossBar : public cCockBase {
public:
    virtual void systemInit();
    virtual void roomInit(); /* loads its pictures */
    virtual void move();
    virtual void trans();

    int field_0x90;       /* 0x90 */
    void *m_pIDData;      /* 0x94 the file with its pictures */
    int m_DvdId;          /* 0x98 */
    void *field_0x9c;     /* 0x9C */
    int field_0xa0;       /* 0xA0 */
    f32 field_0xa4;       /* 0xA4 */
    f32 field_0xa8;       /* 0xA8 */
    f32 field_0xac;       /* 0xAC */
    f32 field_0xb0;       /* 0xB0 */
    u16 field_0xb4;       /* 0xB4 */
    int m_Flag;           /* 0xB8 */
    cIDWork *m_pWork[5];  /* 0xBC the parts of the picture */
    /* size 0xD0 */
};

#endif
