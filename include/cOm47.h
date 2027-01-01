#ifndef COM47_H
#define COM47_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageTake;

/* A board on two posts: when both posts are broken it falls and breaks too. */
class cOm47 : public cOmBase {
public:
    enum {
        POST_NUM = 2,
        PIECE_NUM = 20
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
        GROUP_BOARD = 2,
        GROUP_POST_0_PIECES = 3,
        GROUP_POST_1_PIECES = 4,
        GROUP_BOARD_PIECES = 5,
        GROUP_NUM = 6
    };

    /* the layers of the meshes: that of a whole post or of the board, and with this bit that of its pieces */
    enum {
        LAYER_PIECES = 0x40
    };

    cOm47();
    virtual ~cOm47();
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
    cScrPiece m_Piece[PIECE_NUM];         /* 0x610 */
    u32 m_BrokenFlag[1];                  /* 0xD90: a bit for each post and the board */
    int m_BrokenNum;                      /* 0xD94: broken posts */
    s16 m_Timer;                          /* 0xD98: frames */
    s16 m_PostHp[POST_NUM];               /* 0xD9A */
    s8 m_BreakPost;                       /* 0xD9E: the post that breaks */
    u8 m_FirstBreak;                      /* 0xD9F: 1 while the first post breaks: its pieces fly further */
    /* size 0xDA0 */
};

#endif
