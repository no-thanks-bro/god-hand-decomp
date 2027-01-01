/* A picture that falls, lies or bounces on the ground and against walls, and makes another effect where it hits. */
#ifndef ESP02_H
#define ESP02_H

#include "types.h"
#include "espWork.h"

class esp02 : public espBase {
public:
    enum eType
    {
        TYPE_FLAT,   /* the ground is looked for once */
        TYPE_GROUND, /* the ground is looked for in each frame */
        TYPE_WALL,   /* walls as well */
        TYPE_NUM
    };

    enum eHitType
    {
        HIT_TYPE_BOUNCE,
        HIT_TYPE_EFFECT_END,    /* makes the other effect and is gone */
        HIT_TYPE_EFFECT_BOUNCE, /* makes the other effect and bounces */
        HIT_TYPE_END,
        HIT_TYPE_NUM
    };

    enum eState
    {
        STATE_LIES = 1,   /* does not move any more */
        STATE_GROUND = 2, /* m_GroundY is known */
        STATE_VANISH = 4  /* vanishes when it lies */
    };

    virtual ~esp02() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    /* GUESS: the names of all four */
    void hitGround(f32 height);
    void checkGroundOnce();
    void checkGround();
    void checkWall();

    cVec m_Bounce;       /* 0x2B0 x: what is left of the speed along the ground, y: upwards */
    s8 m_GroundEffType;  /* 0x2C0 eEffDataType of the effect on the ground, -1: m_GroundGroup counts */
    u8 m_GroundEffNo;    /* 0x2C1 */
    s8 m_WallEffType;    /* 0x2C2 the same for a wall */
    u8 m_WallEffNo;      /* 0x2C3 */
    u32 m_Type;          /* 0x2C4 eType */
    u32 m_HitType;       /* 0x2C8 eHitType */
    u32 m_State;         /* 0x2CC eState */
    f32 m_GroundY;       /* 0x2D0 */
    u8 m_IsOff;          /* 0x2D4 GUESS: the name; with another value than 0 it is not made */
    u8 m_LieFrame;       /* 0x2D5 frames in which it vanishes, 0: 30 */
    u8 m_GroundGroup;    /* 0x2D6 tagEFF_PARAM::m_Group of the effect on the ground */
    u8 m_WallGroup;      /* 0x2D7 */
    /* size 0x2E0 */
};

#endif
