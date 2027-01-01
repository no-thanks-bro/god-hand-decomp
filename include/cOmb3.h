/* A machine that walks from point to point and spins (r300 gives it its points). */
#ifndef COMB3_H
#define COMB3_H

#include "types.h"
#include "cOmBase.h"
#include "cScrPiece.h"
#include "cSnd.h"

class cCollisionScrollBox;
class cDamageGive;
class cDamageTake;

class cOmb3 : public cOmBase {
public:
    enum {
        PIECE_NUM = 8,
        PARTS_CORE = 8,  /* its size shows how fast it spins */
        PARTS_ARM_L = 9, /* GUESS: the names; these two go apart when it is hit */
        PARTS_ARM_R = 10
    };

    /* the bits of m_Flag */
    enum {
        FLAG_BACK = 0,       /* it goes from the last point to the first */
        FLAG_TO_AND_FRO = 1, /* at the end of the points it turns round */
        FLAG_2 = 2,
        FLAG_HIT = 4         /* it is red and shakes, for m_HitTime */
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_SHAKE = 1, /* before it spins */
        R0_SPIN = 2,
        R0_BREAK = 3,
        R0_DIE = 4
    };

    /* values of m_Rno1 in R0_wait and R0_shake */
    enum {
        WAIT_INIT = 0,
        WAIT_TIME = 1, /* until m_WaitTime is over */
        SHAKE_INIT = 0,
        SHAKE_MOVE = 1,
        SHAKE_END = 2
    };

    /* values of m_Rno1 in R0_spin */
    enum {
        SPIN_INIT = 0,
        SPIN_START = 1,
        SPIN_LOOP = 2,
        SPIN_STOP = 3
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    /* values of m_Rno2: what moveSpin does */
    enum {
        SPEED_INIT = 0,
        SPEED_NONE = 1,
        SPEED_UP = 2,
        SPEED_DOWN = 3
    };

    /* the layers of the model */
    enum eLayer {
        LAYER_WHOLE = 0,
        LAYER_1 = 1,
        LAYER_BROKEN = 0x40
    };

    cOmb3();
    virtual ~cOmb3();
    virtual int Initialize();
    virtual void Move();
    /* GUESS: the names of all functions but SetPointTbl and SetNextPoint */
    void R0_wait();
    void R0_shake();
    void R0_spin();
    void moveSpin();
    void R0_break();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();
    void R0_die();
    void SetPointTbl(cVec *pPoint, u16 num);
    void SetNextPoint(u16 no);
    int moveToPoint(); /* 1: it has arrived, and the next point is chosen */
    void startHit();
    void moveHit();
    void releaseColl();

    u32 m_Flag;                      /* 0x600 */
    cVec *m_pPoint;                  /* 0x604 */
    u16 m_PointNum;                  /* 0x608 */
    u16 m_NextPoint;                 /* 0x60A */
    f32 m_SpeedMax;                  /* 0x60C */
    f32 m_Speed;                     /* 0x610 */
    f32 m_SpeedUp;                   /* 0x614 */
    f32 m_SpeedDown;                 /* 0x618 */
    f32 m_SpinMax;                   /* 0x61C: radians in a frame */
    f32 m_Spin;                      /* 0x620 */
    f32 m_SpinUp;                    /* 0x624 */
    f32 m_SpinDown;                  /* 0x628 */
    f32 m_WaitTimeMax;               /* 0x62C */
    f32 m_WaitTime;                  /* 0x630 */
    f32 m_SpinTimeMin;               /* 0x634 */
    f32 m_SpinTime;                  /* 0x638 */
    int m_ShakeTime;                 /* 0x63C */
    f32 m_ShakeAng;                  /* 0x640: m_Rot.y before it shook */
    s16 m_HitTime;                   /* 0x644 */
    int m_SeId;                      /* 0x648: of the sound while it spins */
    cCollisionScrollBox *m_pObjColl; /* 0x64C */
    cDamageTake *m_pDamageTake;      /* 0x650 */
    cDamageGive *m_pDamageGive[2];   /* 0x654: against the player, and against the enemies */
    cScrPiece m_Piece[PIECE_NUM];    /* 0x660: of the joints from 1 on; the first is not used */
    s16 m_Timer;                     /* 0x960: frames, of the state break */
    f32 m_Lean;                      /* 0x964: how far PARTS_ARM_L and PARTS_ARM_R are apart */
    /* size 0x970 */
};

#endif
