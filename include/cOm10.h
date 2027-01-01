#ifndef COM10_H
#define COM10_H

#include "cOmThrow.h"
#include "cScrPiece.h"

class cDamageGive;
class cDamageTake;

class cOm10 : public cOmThrow {
public:
    enum {
        PIECE_NUM = 7
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,   /* until something hits it */
        R0_DAMAGE = 1, /* hit: it rocks */
        R0_BREAK = 2,  /* the pieces fly, then they fade; or the whole object slides */
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_damage */
    enum {
        DAMAGE_INIT = 0,
        DAMAGE_SWING = 1 /* it swings to and fro three times */
    };

    /* the layers of the model */
    enum eLayer {
        LAYER_WHOLE = 0,
        LAYER_BROKEN = 0x40
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_START = 1,
        BREAK_FLY = 2,
        BREAK_FADE = 3,
        BREAK_END = 4,
        BREAK_SLIDE = 5 /* until m_Timer is over; then it has all its hit points again */
    };

    cOm10();
    virtual ~cOm10();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_damage();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();
    virtual void setCarry();
    virtual void setBreak();

    s16 m_Timer;                   /* 0x650: frames, of the states damage and break */
    s16 m_SwingNum;                /* 0x652: how often it has turned back while it rocks */
    cDamageTake *m_pDamageTake;    /* 0x654 */
    cDamageGive *m_pDamageGive;    /* 0x658: the blow of the breaking object */
    u8 field_0x65c;                /* 0x65C */
    cVec m_Speed;                  /* 0x660: of the whole object after a blow */
    cVec m_RotSpeed;               /* 0x670: only x is used */
    cScrPiece m_Piece[PIECE_NUM];  /* 0x680: of the joints from 1 on; the first is not used */
    /* size 0x920 */
};

#endif
