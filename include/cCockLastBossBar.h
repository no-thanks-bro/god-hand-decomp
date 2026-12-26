/* The bar with the vitality of the last enemy of the game: two lines, the upper one goes first. */
#ifndef CCOCKLASTBOSSBAR_H
#define CCOCKLASTBOSSBAR_H

#include "types.h"
#include "cCockBase.h"
#include "cDvd.h"

class cEmBase;

class cCockLastBossBar : public cCockBase {
public:
    /* bits of m_Flag */
    enum {
        FLAG_SHOW = 0x20000000,
        FLAG_START = 0x40000000 /* the bar belongs to m_pEm already */
    };
    /* the parts of the picture */
    enum {
        WORK_BAR1 = 0,    /* the second half of the vitality */
        WORK_DAMAGE1 = 1, /* what was lost just now, behind the bar */
        WORK_BAR0 = 2,
        WORK_DAMAGE0 = 3,
        WORK_NUM = 4
    };
    enum {
        DAMAGE_WAIT = 40 /* frames until the parts for the damage follow the bars */
    };

    virtual void systemInit();
    virtual void roomInit(); /* loads its pictures */
    virtual void move();
    virtual void trans();
    void roomExit(); /* GUESS: the name */
    void clearState() { /* GUESS: the name */
        m_State = 0;
        field_0x7a = 0;
        field_0x7b = 0;
        field_0x7c = 0;
    }
    /* GUESS: the names of these four */
    void show() { m_Flag |= FLAG_SHOW; }
    void start() { m_Flag |= FLAG_START; }
    void hide() { m_Flag &= ~FLAG_SHOW; }
    bool isShow() const { return m_pEm && (m_Flag & FLAG_SHOW); }

    int field_0x90;             /* 0x90 */
    void *m_pIDData;            /* 0x94 the file with its pictures */
    eDvdId m_DvdId;             /* 0x98 */
    cEmBase *m_pEm;             /* 0x9C */
    u32 m_Flag;                 /* 0xA0 */
    f32 field_0xa4;             /* 0xA4 */
    f32 m_DamageRate;           /* 0xA8 0 to 2, as the other three */
    f32 m_RateOld;              /* 0xAC */
    f32 m_DamageStart;          /* 0xB0 m_DamageRate when it begins to follow */
    f32 m_Rate;                 /* 0xB4 */
    f32 m_DamageDisp;           /* 0xB8 m_DamageRate as it is drawn */
    u8 m_DamageAlpha;           /* 0xBC */
    u16 m_DamageWait;           /* 0xBE */
    cIDWork *m_pWork[WORK_NUM]; /* 0xC0 */
    /* size 0xD0 */
};

#endif
