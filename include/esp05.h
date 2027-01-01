#ifndef ESP05_H
#define ESP05_H

#include "types.h"
#include "cParts.h"
#include "espWork.h"
#include "worldLight.h"

/* A light of the room. It has a picture only if it is asked for. */
class esp05 : public espBase {
public:
    virtual ~esp05();
    virtual int setup(tagEFF_PARAM *pParam);
    virtual void update();
    virtual void Trans();

    u16 m_LightType;        /* 0x2B0 LIGHT_DATA_TBL::m_Type */
    u16 m_DelCode;          /* 0x2B2 */
    cObj *m_pLightObj;      /* 0x2B4 */
    f32 m_AttenSq;          /* 0x2B8 LIGHT_DATA_TBL::m_AttenSq */
    u8 field_0x2bc[0x8];    /* 0x2BC */
    u8 m_IsForPl;           /* 0x2C4 this one and the next four: the flag of LIGHT_DATA_TBL with the same name */
    u8 m_IsForEm;           /* 0x2C5 */
    u8 m_IsForOm;           /* 0x2C6 */
    u8 m_IsForEf;           /* 0x2C7 */
    u8 m_IsAlways;          /* 0x2C8 */
    u8 m_IsOffset;          /* 0x2C9 */
    u8 m_IsTurning;         /* 0x2CA it goes round part 0 of the object */
    u8 m_IsPicture;         /* 0x2CB */
    u8 m_TurnSpeed;         /* 0x2CC degrees in a frame */
    u8 m_IsMoving;          /* 0x2CD it moves with the effect */
    u8 m_IsAnim;            /* 0x2CE the light has a movement of its own, m_AnimType */
    s8 m_AnimType;          /* 0x2CF -1: none. GUESS: the name, only the sign is read */
    f32 m_AnimDark;         /* 0x2D0 LIGHT_DATA_TBL::m_AnimDark */
    f32 m_AnimAng;          /* 0x2D4 LIGHT_DATA_TBL::m_AnimAng */
    f32 m_AnimDarkRand;     /* 0x2D8 LIGHT_DATA_TBL::m_AnimDarkRand */
    f32 m_AnimAngRand;      /* 0x2DC LIGHT_DATA_TBL::m_AnimAngRand */
    u32 m_LightAreaNo;      /* 0x2E0 LIGHT_DATA_TBL::AREA_NO: only objects with this cModel::m_LightAreaNo, if the next one is 0 */
    u32 m_IsAllAreas;       /* 0x2E4 LIGHT_DATA_TBL::AREA_ALL */
    cVec m_Offset;          /* 0x2F0 from the part, before it is turned */
    cVec m_Turn;            /* 0x300 */
    cMatrix m_TurnMtx;      /* 0x310 */
    cParts *m_pParts;       /* 0x350 */
    LIGHT_DATA_TBL m_Light; /* 0x360 */
    /* size 0x3D0 */
};

#endif
