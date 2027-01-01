#ifndef COL19_H
#define COL19_H

#include "cOmThrow.h"
#include "cScrPiece.h"

class cDamageTake;

class cOl19 : public cOmThrow {
public:
    enum {
        PIECE_NUM = 6
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,   /* until something hits it */
        R0_DAMAGE = 1, /* hit, but not broken */
        R0_BREAK = 2,  /* the pieces fly, then they fade */
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_damage */
    enum {
        DAMAGE_INIT = 0,
        DAMAGE_WAIT = 1
    };

    /* the layers of the model */
    enum eLayer {
        LAYER_WHOLE = 0,
        LAYER_BROKEN = 0x40
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    cOl19();
    virtual ~cOl19();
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

    cDamageTake *m_pDamageTake;    /* 0x650 */
    s16 m_Timer;                   /* 0x654: frames, of the states damage and break */
    cScrPiece m_Piece[PIECE_NUM];  /* 0x660: of the joints from 1 on; the first is not used */
    /* size 0x8A0 */
};

#endif
