/* A post with two holes that shoots arrows (two cOmb6) until it is switched off or broken. */
#ifndef COMB5_H
#define COMB5_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageTake;
class cOmb6;

class cOmb5 : public cOmBase {
public:
    enum {
        PIECE_NUM = 6
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_BREAK = 1, /* the pieces fly, then they fade */
        R0_DIE = 2
    };

    /* the layers of the model */
    enum eLayer {
        LAYER_WHOLE = 0,
        LAYER_BROKEN = 0x40
    };

    /* values of m_Rno1 in R0_wait */
    enum {
        WAIT_OFF = 0, /* until it is switched on */
        WAIT_START = 1,
        WAIT_ON = 2
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    cOmb5();
    virtual ~cOmb5();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_break();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();
    void R0_die();
    void setActive(bool on);

    cDamageTake *m_pDamageTake;   /* 0x600 */
    cOmb6 *m_pShot0;              /* 0x604: what it shoots, on the one side */
    cOmb6 *m_pShot1;              /* 0x608: and on the other */
    cScrPiece m_Piece[PIECE_NUM]; /* 0x610: of the joints from 1 on; the first is not used */
    int m_Timer;                  /* 0x850: frames */
    /* size 0x860 */
};

#endif
