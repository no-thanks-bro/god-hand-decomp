/* A statue of stone that slides when it is hit. */
#ifndef COM5E_H
#define COM5E_H

#include "cOmBase.h"
#include "vec.h"

class cDamageGive;
class cDamageTake;

class cOm5e : public cOmBase {
public:
    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_STOP = 1,
        R0_DIE = 2
    };

    /* values of m_Rno1 in R0_wait */
    enum {
        R1_STAY = 0,
        R1_HIT = 1
    };

    cOm5e();
    virtual ~cOm5e();
    virtual int Initialize();
    virtual void Move();
    /* GUESS: the names of the next six */
    void moveSlide(); /* the speed gets lower, walls and the ground stop it */
    void R0_wait();
    void R1_stay();
    void R1_hit();
    void R0_stop();
    void R0_die();
    void setStop(); /* it cannot be moved any more */

    cDamageTake *m_pDamageTake; /* 0x600 */
    cDamageGive *m_pDamageGive; /* 0x604 */
    cVec m_Speed;               /* 0x610 */
    s16 field_0x620;            /* 0x620 */
    s16 m_EffTimer;             /* 0x622 frames until the next dust */
    u8 m_IsAir;                 /* 0x624 GUESS: the name; a blow threw it up and it is not down again */
    u8 m_IsMove;                /* 0x625 GUESS: the name; it slides */
    /* size 0x630 */
};

#endif
