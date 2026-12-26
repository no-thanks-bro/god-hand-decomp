#ifndef COL0E_H
#define COL0E_H

#include "cOmBase.h"
#include "cScrPiece.h"

class cDamageGive;
class cDamageTake;
class cCollisionScrollBox;

/* A pillar that breaks at its foot and falls. One that is a fake cannot be hit and fades when the player comes near. */
class cOl0e : public cOmBase {
public:
    enum {
        FOOT_NUM = 1,
        PIECE_NUM = 20
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0, /* until something hits it */
        R0_FAKE = 1,
        R0_BREAK = 2,
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_fake */
    enum {
        FAKE_INIT = 0,
        FAKE_SHOWN = 1,
        FAKE_FADE_OUT = 2,
        FAKE_HIDDEN = 3,
        FAKE_FADE_IN = 4
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_FOOT = 0,   /* the foot breaks, the pillar falls */
        BREAK_FALL = 1,   /* until it touches the ground */
        BREAK_BOUNCE = 2,
        BREAK_PILLAR = 3, /* the pillar breaks */
        BREAK_STAY = 4,   /* the pieces fly */
        BREAK_FADE = 5,
        BREAK_END = 6
    };

    /* the groups of joints */
    enum {
        GROUP_FOOT = 0,
        GROUP_PILLAR = 1,
        GROUP_FOOT_PIECES = 2,
        GROUP_PILLAR_PIECES = 3,
        GROUP_NUM = 4
    };

    /* the layers of the meshes: that of the foot or of the pillar, and with this bit that of its pieces */
    enum {
        LAYER_PIECES = 0x40
    };

    enum {
        FADE_TIME = 60 /* R0_fake: frames */
    };

    cOl0e();
    virtual ~cOl0e();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_fake();
    void R0_break();
    void R0_die();
    void startShake();
    void moveShake();
    void startPiece(int no, const cVec &speed, const cVec &rotSpeed, int group);
    void breakFoot(u32 no);
    void breakGroup(u32 no, int group);
    void setFake(bool on);

    cDamageTake *m_pDamageTake[FOOT_NUM]; /* 0x600 */
    cDamageGive *m_pDamageGive;           /* 0x604 never made */
    cScrPiece m_Piece[PIECE_NUM];         /* 0x610 */
    u32 m_BrokenFlag[1];                  /* 0xD90 a bit for the foot and one for the pillar */
    s16 m_Timer;                          /* 0xD94 frames */
    s16 field_0xd96;                      /* 0xD96 */
    s16 m_FootHp[FOOT_NUM];               /* 0xD98 */
    s8 m_BreakFoot;                       /* 0xD9A the foot that breaks */
    u8 m_IsFake;                          /* 0xD9B */
    f32 m_GroundY;                        /* 0xD9C where the falling pillar stops */
    s16 m_ShakeTime;                      /* 0xDA0 frames after a hit */
    f32 m_ShakeY;                         /* 0xDA4 the height around which it shakes */
    cCollisionScrollBox *m_pObjColl;      /* 0xDA8 */
    /* size 0xDB0 */
};

#endif
