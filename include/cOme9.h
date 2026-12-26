#ifndef COME9_H
#define COME9_H

#include "cOmBase.h"
#include "cScrPiece.h"

/* A thing that swells up and bursts (setSwell); the pieces and an effect of its own fly away. */
class cOme9 : public cOmBase {
public:
    enum {
        PIECE_NUM = 8
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_SWELL = 1,
        R0_BREAK = 2, /* the pieces fly, then they fade */
        R0_DIE = 3
    };

    /* the layers of the model */
    enum eLayer {
        LAYER_WHOLE = 0,
        LAYER_BROKEN = 0x40
    };

    /* values of m_Rno1 in R0_swell */
    enum {
        SWELL_INIT = 0,
        SWELL_MOTION = 1,
        SWELL_WAIT = 2,
        SWELL_END = 3
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    cOme9();
    virtual ~cOme9();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_swell();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();
    void setSwell();

    cScrPiece m_Piece[PIECE_NUM]; /* 0x600: of the joints from 1 on; the first is not used */
    int m_Timer;                  /* 0x900: frames */
    /* size 0x910 */
};

#endif
