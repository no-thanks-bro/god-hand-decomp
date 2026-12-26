#ifndef COM5D_H
#define COM5D_H

#include "cOmBase.h"
#include "cOmSub.h"
#include "cScrPiece.h"

class cDamageGive;
class cDamageTake;

/* Stands under the ground, comes up when the player is near, stays for a while and sinks again. It can be broken and leaves an item. */
class cOm5d : public cOmBase {
public:
    enum {
        PIECE_BEGIN = 2, /* the joints of the pieces */
        PIECE_NUM = 9    /* with those in front of them */
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_BREAK = 1,
        R0_DIE = 2
    };

    /* values of m_Rno1 in R0_wait */
    enum {
        R1_HIDE = 0, /* under the ground and on its way up */
        R1_STAY = 1,
        R1_SINK = 2
    };

    /* values of m_Rno2 in R1_hide */
    enum {
        HIDE_INIT = 0,
        HIDE_SEARCH = 1, /* until the player is near */
        HIDE_WAIT = 2,   /* m_WaitType */
        HIDE_RISE = 3,
        HIDE_END = 4
    };

    /* values of m_Rno2 in R1_sink */
    enum {
        SINK_INIT = 0,
        SINK_MOVE = 1,
        SINK_END = 2
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    /* how long it waits before it comes up, by chance */
    enum eWaitType {
        WAIT_TYPE_NONE = 0, /* not chosen yet */
        WAIT_TYPE_NO = 1,
        WAIT_TYPE_SHORT = 2,
        WAIT_TYPE_LONG = 3
    };

    /* the layers of the meshes */
    enum {
        LAYER_WHOLE_0 = 0,
        LAYER_WHOLE_1 = 1,
        LAYER_WHOLE_2 = 2,
        LAYER_WHOLE_3 = 3,
        LAYER_BROKEN = 0x40
    };

    cOm5d();
    virtual ~cOm5d();
    virtual int Initialize();
    virtual void Move();
    void startShake(s16 time);
    void moveShake();
    void R0_wait();
    void R1_hide();
    void R1_stay();
    void R1_sink();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();
    void setDamageLook();
    void setDropItem();

    cDamageTake *m_pDamageTake;   /* 0x600 */
    cDamageGive *m_pDamageGive;   /* 0x604 never made */
    s16 m_Timer;                  /* 0x608 frames */
    f32 m_PartsY;                 /* 0x60C height of the joint that goes down with the hit points */
    u8 field_0x610[0x10];         /* 0x610 */
    cScrPiece m_Piece[PIECE_NUM]; /* 0x620 one for each joint */
    int m_WaitType;               /* 0x980 eWaitType */
    s16 m_Wait;                   /* 0x984 frames until it comes up or sinks */
    s16 m_ShakeTime;              /* 0x986 frames after a hit */
    f32 m_ShakeAng;               /* 0x988 the angle around which it shakes */
    cOmSub m_Sub;                 /* 0x990 */
    u8 m_IsUp;                    /* 0xAF0 */
    int m_MoveSe;                 /* 0xAF4 the sound while it moves, 0: none */
    /* size 0xB00 */
};

#endif
