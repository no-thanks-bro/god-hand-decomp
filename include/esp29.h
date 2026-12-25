#ifndef ESP29_H
#define ESP29_H

#include "types.h"
#include "espWork.h"

/* An effect that begins to fly to a part of an object at some moment, and slowly at first. */
class esp29 : public espBase
{
public:
    esp29();
    virtual ~esp29();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    void getTargetPos(cVec &pos);

    f32 m_Distance;      /* 0x2B0 to the target, when it begins to fly */
    f32 m_ShakeSpeed;    /* 0x2B4 */
    f32 m_ShakeStart;    /* 0x2B8 */
    s16 m_StartPatNo;    /* 0x2BC m_PatNo at which it begins to fly */
    u8 m_ShakePatNo;     /* 0x2BE */
    u8 m_TargetPartsNo;  /* 0x2BF */
    cObj *m_pTarget;     /* 0x2C0 0: m_TargetPos is a place in the world */
    u8 field_0x2c4[0xC]; /* 0x2C4 */
    cVec m_TargetPos;    /* 0x2D0 place on m_TargetPartsNo */
    u8 field_0x2e0;      /* 0x2E0 */
    u8 field_0x2e1[0xF]; /* 0x2E1 */
    /* size 0x2F0 */
};

#endif
