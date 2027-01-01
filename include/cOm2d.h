#ifndef COM2D_H
#define COM2D_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageTake;

/* An object of two parts that break one after the other: the first drops an item, with the second it is gone. */
class cOm2d : public cOmBase {
public:
    enum {
        PART_NUM = 2,
        PIECE_NUM = 12
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,   /* until something hits it */
        R0_DAMAGE = 1, /* hit, but not broken */
        R0_BREAK = 2,
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_damage */
    enum {
        DAMAGE_INIT = 0,
        DAMAGE_WAIT = 1
    };

    /* the steps of R0_BREAK, in m_Rno1 */
    enum {
        BREAK_PART = 0, /* a part breaks */
        BREAK_FLY = 1,  /* the pieces of the last part fly */
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    /* the groups of joints */
    enum {
        GROUP_PART_0 = 0,
        GROUP_PART_1 = 1,
        GROUP_PART_0_PIECES = 2,
        GROUP_PART_1_PIECES = 3,
        GROUP_NUM = 4
    };

    /* the layers of the meshes: that of a whole part, and with this bit that of its pieces */
    enum {
        LAYER_PIECES = 0x40
    };

    cOm2d();
    virtual ~cOm2d();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_damage();
    void R0_break();
    void R0_die();
    void startPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void breakGroup(u32 no, int group);

    cDamageTake *m_pDamageTake;   /* 0x600 */
    cScrPiece m_Piece[PIECE_NUM]; /* 0x610 */
    s16 m_Timer;                  /* 0xA90: frames */
    s8 m_BrokenNum;               /* 0xA92: how many parts are broken */
    /* size 0xAA0 */
};

#endif
