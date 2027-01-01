/* A platform that floats between two places and takes along who stands on it. */
#ifndef COL21_H
#define COL21_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cCollisionScrollBoard;

class cOl21 : public cOmBase {
public:
    /* values of m_Rno0 */
    enum {
        R0_MOVE,
        R0_DIE
    };
    /* values of m_Rno1 */
    enum {
        R1_FLOAT,
        R1_STOP /* it rests where it began */
    };
    enum {
        SIDE_NUM = 4,
        WALL_NUM = SIDE_NUM * 2 /* four that keep who stands on it from falling, four around them against those from outside */
    };

    cOl21();
    virtual ~cOl21();
    virtual int Initialize();
    virtual void Move();
    void R0_move();
    void R0_die();
    void initMove(const cVec &from, const cVec &to, f32 time);
    void createCollision();
    void releaseCollision();
    void setCollisionActive(bool on, f32 time);
    int isNear(const cVec &pos, f32 distance); /* distance: its square, without the height */

    u8 field_0x600[0x4];                      /* 0x600 */
    f32 m_Timer;                              /* 0x604 until it stops or goes on */
    f32 m_CollTimer;                          /* 0x608 GUESS: until the room switches the walls again */
    cVec m_BasePos;                           /* 0x610 where it stood at the start */
    cVec m_From;                              /* 0x620 */
    cVec m_To;                                /* 0x630 */
    cVec m_Speed;                             /* 0x640 */
    u8 m_IsPlLand;                            /* 0x650 the player is on the ground */
    cCollisionScrollBoard *m_pWall[WALL_NUM]; /* 0x654 */
    cCollisionScrollBoard *m_pFloor;          /* 0x674 */
    /* size 0x680 */
};

#endif
