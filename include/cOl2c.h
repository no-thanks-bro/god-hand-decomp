#ifndef COL2C_H
#define COL2C_H

#include "cOmBase.h"
#include "cOmSub.h"

class cDamageTake;

/* Its hit points come back while nobody hits it. When they are used up it opens and burns. */
class cOl2c : public cOmBase {
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_OPEN = 1,
        R0_END = 2,
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_open */
    enum {
        OPEN_INIT = 0,
        OPEN_WAIT = 1,   /* until m_Timer is over */
        OPEN_TURN = 2,   /* the first joint turns */
        OPEN_BACK = 3,   /* and a little back */
        OPEN_SECOND = 4, /* the second joint turns */
        OPEN_END = 5
    };

    cOl2c();
    virtual ~cOl2c();
    virtual int Initialize();
    void updateMesh();
    virtual void Move();
    void moveShake();
    void R0_wait();
    void R1_wait();
    void R0_open();
    void R0_end();
    void R0_die();
    u8 isFireStart();
    u8 isFire();

    s16 m_ShakeTimer;            /* 0x600: frames */
    f32 m_ShakePosY;             /* 0x604: the height before it shakes */
    s16 m_Timer;                 /* 0x608 */
    s8 m_HealTimer;              /* 0x60A: frames until the next hit point comes back */
    cDamageTake *m_pDamageTake;  /* 0x60C */
    cOmSub m_Sub;                /* 0x610 */
    u8 m_IsFireStart;            /* 0x770: it opens */
    u8 m_IsFire;                 /* 0x771: it is open */
    /* size 0x780 */
};

#endif
