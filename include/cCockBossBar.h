/* The bar with the vitality of the enemy at the end of a stage. */
#ifndef CCOCKBOSSBAR_H
#define CCOCKBOSSBAR_H

#include "types.h"
#include "cCockBase.h"
#include "cDvd.h"

class cEmBase;

class cCockBossBar : public cCockBase {
public:
    /* bits of m_Flag */
    enum {
        FLAG_SHOW = 0x20000000,
        FLAG_START = 0x40000000 /* the bar belongs to m_pEm already */
    };
    /* the parts of the picture */
    enum {
        WORK_BAR = 0,
        WORK_DAMAGE = 1, /* what was lost just now, behind the bar */
        WORK_NAME = 2,
        WORK_SLIDE_Y = 3,
        WORK_SLIDE_X = 4,
        WORK_NUM = 5
    };
    enum {
        DAMAGE_WAIT = 40 /* frames until WORK_DAMAGE follows the bar */
    };

    virtual void systemInit();
    virtual void roomInit(); /* loads its pictures */
    virtual void move();
    virtual void trans();
    void roomExit(); /* GUESS: the name */
    cEmBase *getEm() const { return m_pEm; } /* GUESS: the name */
    /* GUESS: the names of these four */
    void show() { m_Flag |= FLAG_SHOW; }
    void start() { m_Flag |= FLAG_START; }
    void hide() { m_Flag &= ~FLAG_SHOW; }

    int field_0x90;             /* 0x90 */
    void *m_pIDData;            /* 0x94 the file with its pictures */
    eDvdId m_DvdId;             /* 0x98 */
    cEmBase *m_pEm;             /* 0x9C */
    u32 m_Flag;                 /* 0xA0 */
    f32 field_0xa4;             /* 0xA4 */
    f32 m_DamageRate;           /* 0xA8 the length of WORK_DAMAGE */
    f32 m_Rate;                 /* 0xAC the length of the bar */
    f32 m_DamageStart;          /* 0xB0 m_DamageRate when it begins to follow */
    u16 m_DamageWait;           /* 0xB4 */
    int m_NameNo;               /* 0xB8 its texture, from 1 */
    cIDWork *m_pWork[WORK_NUM]; /* 0xBC */
    /* size 0xD0 */
};

#endif
