#ifndef ESP16_H
#define ESP16_H

#include "types.h"
#include "espWork.h"

/* No picture: it makes other effects at its place, once or again and again. */
class esp16 : public espBase
{
public:
    enum eSpace
    {
        SPACE_WORLD,
        SPACE_SCREEN
    };

    esp16();
    virtual ~esp16() {}
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    int m_EffType;    /* 0x2B0 eEffDataType of the effects it makes, -1: they are a group of its own data */
    int m_EffNo;      /* 0x2B4 eEffId - 1, or that group (tagEFF_PARAM::m_Group) */
    int m_Space;      /* 0x2B8 eSpace */
    u16 m_EffEndFrame; /* 0x2BC */
    u8 m_Interval;    /* 0x2BE frames between two effects, 0: only one */
    u8 m_IsOnGround;  /* 0x2BF */
    u8 m_IsKeepScale; /* 0x2C0 its own scale is not handed on */
    f32 m_ParamScale; /* 0x2C4 tagEFF_PARAM::field_0x40 */
    u8 field_0x2c8[0x8]; /* 0x2C8 */
    /* size 0x2D0 */
};

#endif
