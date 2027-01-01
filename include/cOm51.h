/* GUESS: a sign. It swings when it is hit, falls down at last and can then be read, once for money or tension. */
#ifndef COM51_H
#define COM51_H

#include "types.h"
#include "cOmBase.h"
#include "cScrPiece.h"
#include "vec.h"

class cDamageTake;

class cOm51 : public cOmBase {
public:
    enum { PARTS_PIECE = 1 }; /* the joint of m_Piece */
    /* m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_DAMAGE = 1,
        R0_BREAK = 2,
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_damage */
    enum {
        DAMAGE_INIT = 0,
        DAMAGE_SWING = 1 /* it swings to and fro three times */
    };
    /* m_PieceStep */
    enum {
        PIECE_INIT = 0,
        PIECE_WAIT = 1,
        PIECE_FALL = 2,
        PIECE_START = 3,
        PIECE_LIE = 4, /* on the ground: the player can read it */
        PIECE_READ = 5
    };

    cOm51();
    virtual ~cOm51();
    virtual int Initialize();
    virtual void Move();
    /* GUESS: the names of the functions that are not virtual */
    void R0_wait();
    void R0_damage();
    void R0_break();
    void movePiece();
    static void actRead(cOm51 *pObj);
    static void taskRead(cOm51 *pObj);
    void R0_die();

    s16 m_SwingTimer;           /* 0x600 */
    s16 m_SwingCount;           /* 0x602 */
    u8 m_PieceStep;             /* 0x604 PIECE_.. */
    u8 m_IsBreak;               /* 0x605 the hit points are used up */
    u8 m_IsRead;                /* 0x606 the reward was given */
    cDamageTake *m_pDamageTake; /* 0x608 */
    cVec m_Speed;               /* 0x610 only written */
    cVec m_SwingSpeed;          /* 0x620 */
    cScrPiece m_Piece;          /* 0x630 */
    /* size 0x690 */
};

#endif
