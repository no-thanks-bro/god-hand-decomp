#ifndef COM22_H
#define COM22_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageGive;
class cDamageTake;

/* A board on one post: when the post is broken it falls and breaks too. */
class cOm22 : public cOmBase {
public:
    enum {
        POST_NUM = 1,
        PIECE_NUM = 10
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
        BREAK_POST = 0,  /* the post breaks, the board falls */
        BREAK_FALL = 1,
        BREAK_BOARD = 2, /* the board breaks */
        BREAK_STAY = 3,  /* the pieces fly */
        BREAK_FADE = 4,
        BREAK_END = 5
    };

    /* the groups of joints */
    enum {
        GROUP_POST = 0,
        GROUP_BOARD = 1,
        GROUP_POST_PIECES = 2,
        GROUP_BOARD_PIECES = 3,
        GROUP_NUM = 4
    };

    /* the layers of the meshes: that of a whole post or of the board, and with this bit that of its pieces */
    enum {
        LAYER_PIECES = 0x40
    };

    cOm22();
    virtual ~cOm22();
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
    cDamageGive *m_pDamageGive;           /* 0x604: the falling board */
    cScrPiece m_Piece[PIECE_NUM];         /* 0x610 */
    u32 m_BrokenFlag[1];                  /* 0x9D0: a bit for the post and the board */
    s16 m_Timer;                          /* 0x9D4: frames */
    s16 field_0x9d6;                      /* 0x9D6 */
    s16 m_PostHp[POST_NUM];               /* 0x9D8 */
    s8 m_BreakPost;                       /* 0x9DA: the post that breaks */
    /* size 0x9E0 */
};

#endif
