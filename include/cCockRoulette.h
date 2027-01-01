/* The wheel with the special blows of the player: five of them can be seen, the one in the middle is chosen. */
#ifndef CCOCKROULETTE_H
#define CCOCKROULETTE_H

#include "types.h"
#include "cCockBase.h"
#include "cIDBase.h"
#include "vec.h"

class cCockRoulette : public cCockBase {
public:
    enum {
        SKILL_MAX = 35,
        REEL_NUM = 5, /* so many can be seen */
        WORK_NUM = 5,
        CLOCK_POINT_NUM = 33 /* points of the fan that shows m_Timer */
    };
    /* bits of m_Flag */
    enum {
        FLAG_DECIDE = 0x10000000, /* GUESS: chosen by the program */
        FLAG_CLOSE = 0x20000000,
        FLAG_OPEN = 0x40000000
    };
    /* the parts of the picture of one blow */
    enum {
        WORK_BASE = 0,
        WORK_SKILL = 1,
        WORK_BACK = 2,  /* GUESS */
        WORK_LIGHT = 3, /* when it is chosen */
        WORK_COST = 4
    };
    /* m_Mode */
    enum {
        MODE_WAIT = 0,
        MODE_OPEN = 1,
        MODE_SELECT = 2,
        MODE_DECIDE = 3,
        MODE_CLOSE = 4
    };

    virtual void systemInit();
    virtual void roomInit();
    /* GUESS: the names of all that are not virtual */
    void reset();
    void start(u32 **pTex, s16 *pSkill, u8 *pUsed, s16 num, u16 select);
    void setSkill(s16 *pSkill, s16 num);
    void setTex(u32 **pTex, s16 num);
    void setCost(s16 *pCost);
    void setUsed(u8 *pUsed, s16 num);
    int getSkill(); /* the one that was chosen, -1: not yet, -2: the wheel is not there */
    virtual void move();
    void moveWait();
    void moveOpen();
    void moveSelect();
    void moveDecide();
    void moveClose();
    virtual void trans();

    u32 m_Flag;                           /* 0x090 */
    cIDWork *m_pWork[REEL_NUM][WORK_NUM]; /* 0x094 */
    cIDBase m_ReelID[REEL_NUM];           /* 0x100 */
    cVec m_Pos;                           /* 0x290 */
    f32 field_0x2a0;                      /* 0x2A0 */
    f32 m_ScrollY;                        /* 0x2A4 the way that is left to the next blow */
    u32 *m_pTex[SKILL_MAX];               /* 0x2A8 */
    s16 m_TexNum;                         /* 0x334 */
    f32 m_Rate;                           /* 0x338 of the movement that runs, 1 to 0 */
    f32 m_PosY[REEL_NUM];                 /* 0x33C */
    f32 m_PosX[REEL_NUM];                 /* 0x350 */
    u32 m_BaseColor;                      /* 0x364 */
    u32 m_LightColor;                     /* 0x368 */
    s16 m_Skill[SKILL_MAX];               /* 0x36C */
    s16 m_SkillNum;                       /* 0x3B2 */
    s16 m_Cost[SKILL_MAX];                /* 0x3B4 */
    u8 m_Used[SKILL_MAX];                 /* 0x3FA bit 0: it cannot be chosen */
    s16 m_Mode;                           /* 0x41E */
    s16 m_Step;                           /* 0x420 in the mode */
    s16 m_Select;                         /* 0x422 the one above the middle */
    cIDBase m_ClockID;                    /* 0x430 */
    cIDBase m_ClockFrontID;               /* 0x480 */
    s16 m_Timer;                          /* 0x4D0 frames that are left to choose */
    /* size 0x4E0 */
};

#endif
