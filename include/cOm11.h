#ifndef COM11_H
#define COM11_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageGive;
class cDamageTake;

/* A board on four posts: when a post is broken the pieces of it fly, at last the board falls and breaks too. */
class cOm11 : public cOmBase {
public:
    enum {
        POST_NUM = 4,
        PIECE_NUM = 25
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
        BREAK_POST = 0,  /* a post breaks, the board falls */
        BREAK_FALL = 1,
        BREAK_BOARD = 2, /* the board breaks */
        BREAK_STAY = 3,  /* the pieces fly */
        BREAK_FADE = 4,
        BREAK_END = 5
    };

    /* the groups of joints */
    enum {
        GROUP_POST_0 = 0,
        GROUP_POST_1 = 1,
        GROUP_POST_2 = 2,
        GROUP_POST_3 = 3,
        GROUP_BOARD = 4,
        GROUP_POST_0_PIECES = 5,
        GROUP_POST_1_PIECES = 6,
        GROUP_POST_2_PIECES = 7,
        GROUP_POST_3_PIECES = 8,
        GROUP_BOARD_PIECES = 9,
        GROUP_NUM = 10
    };

    /* the layers of the meshes: that of a whole post or of the board, and with this bit that of its pieces */
    enum {
        LAYER_PIECES = 0x40
    };

    cOm11();
    virtual ~cOm11();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_damage();
    void R0_break();
    void R0_die();
    void startPiece(int no, const cVec &speed, const cVec &rotSpeed, int group);
    void breakPost(u32 no);
    void breakGroup(u32 no, int group);

    cDamageTake *m_pDamageTake[POST_NUM]; /* 0x600 */
    cDamageGive *m_pDamageGive;           /* 0x610: the falling board */
    cScrPiece m_Piece[PIECE_NUM];         /* 0x620 */
    u32 m_BrokenFlag[1];                  /* 0xF80: a bit for each post and the board */
    s16 m_Timer;                          /* 0xF84: frames */
    s16 field_0xf86;                      /* 0xF86 */
    s16 m_PostHp[POST_NUM];               /* 0xF88 */
    s8 m_BreakPost;                       /* 0xF90: the post that breaks */
    /* size 0xFA0 */
};

#endif
