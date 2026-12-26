#ifndef COM1F_H
#define COM1F_H

#include "cOmBase.h"
#include "cOmSub.h"
#include "cScrPiece.h"
#include "cSnd.h"

class cDamageGive;
class cDamageTake;
class cCollisionScrollBox;

/* A press that follows the player over a stretch of the floor, comes down on him and can then be broken (r404). */
class cOm1f : public cOmBase {
public:
    /* GUESS: what the two do; the name of the type is the game's */
    enum eSetType {
        SET_TYPE_MOVE = 0, /* follows the player */
        SET_TYPE_STAY = 1  /* its rail is not shown; comes down where it is */
    };

    enum {
        PARTS_RAIL = 1,  /* what goes along the floor */
        PARTS_PRESS = 2, /* what comes down */
        PIECE_BEGIN = 3, /* the joints of the pieces */
        PIECE_NUM = 9    /* with those in front of them */
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0, /* until setStart */
        R0_MOVE = 1,
        R0_BREAK = 2,
        R0_DIE = 3
    };

    /* values of m_Rno1 in R0_move */
    enum {
        R1_CHASE = 0,
        R1_STAY = 1,
        R1_PRESS = 2
    };

    /* values of m_Rno2 in R1_chase */
    enum {
        CHASE_INIT = 0,
        CHASE_WAIT = 1,
        CHASE_MOVE = 2
    };

    /* values of m_Rno2 in R1_press */
    enum {
        PRESS_INIT = 0,
        PRESS_SHAKE = 1,
        PRESS_DOWN = 2,
        PRESS_REST = 3,
        PRESS_UP = 4,
        PRESS_END = 5
    };

    /* values of m_Rno1 in R0_break */
    enum {
        BREAK_INIT = 0,
        BREAK_FLY = 1,
        BREAK_FADE = 2,
        BREAK_END = 3
    };

    /* the layers of the meshes */
    enum {
        LAYER_RAIL = 0,
        LAYER_WHOLE = 2,
        LAYER_BROKEN = 0x42
    };

    cOm1f();
    virtual ~cOm1f();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void checkHit();
    void R0_move();
    void R1_chase();
    void R1_stay();
    void R1_press();
    void R0_break();
    void R0_die();
    void setPiece(int no, const cVec &speed, const cVec &rotSpeed);
    void setAllPiece();
    virtual cVec *getLockOnPos();
    virtual cVec *getHitCheckPos();
    void changeSetType(eSetType type);
    void setStart();
    void setMoveRange(f32 minX, f32 maxX, f32 minZ, f32 maxZ);
    void setHomePos(const cVec &pos);

    eSetType m_SetType;              /* 0x600 */
    cDamageTake *m_pDamageTake;      /* 0x604 */
    cDamageGive *m_pDamageGive;      /* 0x608 */
    int m_TakeCollNo;                /* 0x60C */
    int m_GiveCollNo;                /* 0x610 */
    cCollisionScrollBox *m_pObjColl; /* 0x614 nothing makes it */
    cVec m_LockOnPos;                /* 0x620 */
    cScrPiece m_Piece[PIECE_NUM];    /* 0x630 one for each joint */
    cOmSub m_Sub;                    /* 0x990 */
    s16 m_Timer;                     /* 0xAF0 frames */
    u8 m_Rno1Old;                    /* 0xAF2 where R1_press goes back to */
    u8 m_IsDown;                     /* 0xAF3 it is down: something can be picked up */
    int m_FlashTime;                 /* 0xAF4 frames in which it shines red after a hit */
    f32 m_MinX;                      /* 0xAF8 */
    f32 m_MaxX;                      /* 0xAFC */
    f32 m_MinZ;                      /* 0xB00 */
    f32 m_MaxZ;                      /* 0xB04 */
    f32 m_PressY;                    /* 0xB08 height of the press before it shakes */
    cVec m_HomePos;                  /* 0xB10 goes here when the player is not in the range */
    int m_MoveSe;                    /* 0xB20 the sound of the chase, 0: none */
    /* size 0xB30 */
};

#endif
