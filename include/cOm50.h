#ifndef COM50_H
#define COM50_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageGive;
class cDamageTake;

/* moves once by its motion and hurts who is near, then it breaks into pieces */
class cOm50 : public cOmBase
{
public:
    enum {
        PIECE_NUM = 7 /* with the joint of the whole object */
    };

    /* values of m_Rno0 */
    enum {
        R0_MOVE = 0,
        R0_BREAK = 1,
        R0_DIE = 2
    };

    /* the layers of the meshes */
    enum {
        LAYER_WHOLE = 0,
        LAYER_BROKEN = 0x40
    };

    /* values of m_Rno1 in R0_move */
    enum {
        MOVE_INIT = 0,
        MOVE_HIT = 1,  /* hurts who touches it */
        MOVE_REST = 2, /* does not */
        MOVE_LAST = 3  /* hurts again, until the motion is over */
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    cOm50();
    virtual ~cOm50();
    virtual int Initialize();
    virtual void Move();
    void R0_move();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();

    cVec field_0x600;             /* 0x600 */
    cVec field_0x610;             /* 0x610 */
    cDamageGive *m_pDamageGive;   /* 0x620 */
    cDamageTake *m_pDamageTake;   /* 0x624 */
    s16 m_Timer;                  /* 0x628: frames */
    cScrPiece m_Piece[PIECE_NUM]; /* 0x630: one for each joint; the first is not used */
    /* size 0x8D0 */
};

#endif
