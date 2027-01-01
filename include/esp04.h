/* A model that falls, lies or bounces on the ground and against walls, and makes another effect where it hits. */
#ifndef ESP04_H
#define ESP04_H

#include "types.h"
#include "cObjTestSet.h"
#include "espWork.h"

class esp04 : public espBase {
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

    esp04() { m_pModel = 0; }
    virtual ~esp04();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();
    int createModel(); /* 0: there is no such model */
    /* GUESS: the names of all four */
    void hitGround(f32 height);
    void checkGroundOnce();
    void checkGround();
    void checkWall();

    cObjTestSet *m_pModel; /* 0x2B0 */
    int m_ModelNo;         /* 0x2B4 for cEspModel::getModel */
    cVec m_Bounce;         /* 0x2C0 x: what is left of the speed along the ground, y: upwards */
    s8 m_GroundEffType;    /* 0x2D0 eEffDataType of the effect on the ground, -1: m_GroundGroup counts */
    u8 m_GroundEffNo;      /* 0x2D1 */
    s8 m_WallEffType;      /* 0x2D2 the same for a wall */
    u8 m_WallEffNo;        /* 0x2D3 */
    u32 m_Type;            /* 0x2D4 eType */
    u32 m_HitType;         /* 0x2D8 eHitType */
    u32 m_State;           /* 0x2DC eState */
    f32 m_GroundY;         /* 0x2E0 */
    u8 m_IsOff;            /* 0x2E4 GUESS: the name; with another value than 0 it is not made */
    u8 m_LieFrame;         /* 0x2E5 frames in which it vanishes, 0: 30 */
    u8 m_GroundGroup;      /* 0x2E6 tagEFF_PARAM::m_Group of the effect on the ground */
    u8 m_WallGroup;        /* 0x2E7 */
    f32 m_ParamScale;      /* 0x2E8 tagEFF_PARAM::m_SizeRate */
    /* size 0x2F0 */
};

#endif
