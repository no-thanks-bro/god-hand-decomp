#ifndef COM71_H
#define COM71_H

#include "cOmBase.h"

/* a small dog; who has it chooses its motions (cR305_Chihuahua, DogRace) */
class cOm71 : public cOmBase {
public:
    /* values of m_Rno0 */
    enum {
        R0_INIT = 0,
        R0_MOVE = 1,
        R0_DIE = 2
    };

    /* the numbers of the bits in m_Stat */
    enum {
        STAT_RUN_NEXT = 3,   /* runs on when the present motion is over */
        STAT_CHK_GROUND = 4, /* stands on the ground of the room */
        STAT_CHK_WALL = 5,   /* the walls of the room stop it */
        STAT_CHK_SOLID = 6,  /* the other objects stop it */
        STAT_NO_SPEED = 7,   /* the motion does not move it, only turns it */
        STAT_MOTION_END = 8  /* the motion came to its end in this frame */
    };

    enum {
        COLOR_NUM = 5
    };

    cOm71();
    virtual ~cOm71();
    virtual int Initialize();
    virtual void Move();
    void R0_init();
    void R0_move();
    void R0_die();
    void SetMotionWait();
    void SetMotionRun();
    void SetMotionTurn();
    void SetMotion010();
    void SetMotionKokeru(); /* falls over */
    void SetMotion100();
    void SetMotion102();
    void SetTexColor(u16 color);
    bool isMotionEnd() const { return (m_Stat & (1 << STAT_MOTION_END)) != 0; } /* GUESS: the name */

    u32 m_Stat;     /* 0x600: STAT_... */
    u16 m_TexColor; /* 0x604: below COLOR_NUM */
    /* size 0x610 */
};

#endif
