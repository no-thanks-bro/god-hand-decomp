/* A lift: enemies get on and off, it waits and rises. */
#ifndef COM53_H
#define COM53_H

#include "types.h"
#include "cOmBase.h"

class cOm53 : public cOmBase {
public:
    enum {
        EM_MAX = 16,
        EM_NONE = 0xFF
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_DIE = 1
    };

    /* values of m_Rno1 in R0_wait */
    enum {
        R1_STAY = 0,
        R1_RIDE = 1
    };

    /* values of m_Rno2 in R1_ride */
    enum {
        RIDE_INIT = 0,
        RIDE_DOWN = 1,
        RIDE_GET_OFF = 2,
        RIDE_WAIT = 3,
        RIDE_UP = 4
    };

    /* the joints, one at each side of the basket. GUESS: what they are */
    enum {
        PARTS_DOOR_1 = 1,
        PARTS_DOOR_2 = 2,
        PARTS_DOOR_3 = 3,
        PARTS_DOOR_4 = 4
    };

    /* values of m_DoorStep */
    enum {
        DOOR_CLOSED = 0,
        DOOR_OPEN = 1,
        DOOR_WAIT = 2,
        DOOR_CLOSE = 3
    };

    cOm53();
    virtual ~cOm53();
    virtual int Initialize();
    virtual void Move();
    /* GUESS: the names of the next five */
    void R0_wait();
    void R1_stay();
    void R1_ride();
    void R0_die();
    int setGetOnEm(u32 no); /* the enemy gets on; 0: the lift is full */
    int setGetOffEm(u32 num); /* so many enemies get off below */
    int moveEmOff(); /* returns how many got off */
    void setRiseWaitTime(u32 time);
    void setDownPos(f32 pos);

    /* GUESS: the names of the members */
    u8 m_EmNo[EM_MAX];  /* 0x600 a ring; EM_NONE: free */
    u8 m_OnNo;          /* 0x610 where the search for a free place begins */
    u8 m_OffNo;         /* 0x611 the last that got off */
    u8 m_EmNum;         /* 0x612 */
    u8 m_DoorStep;      /* 0x613 DOOR_... */
    u8 m_IsRise;        /* 0x614 it rises without waiting */
    u8 m_OffNum;        /* 0x615 how many are to get off */
    s16 m_WaitTimer;    /* 0x616 */
    s16 m_DoorTimer;    /* 0x618 */
    f32 m_GroundY;      /* 0x61C */
    f32 m_DownPos;      /* 0x620 0: it is searched below the lift */
    f32 m_UpPos;        /* 0x624 */
    u32 m_RiseWaitTime; /* 0x628 */
    /* size 0x630 */
};

#endif
