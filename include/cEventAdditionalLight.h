/* The lights that a scene adds. */
#ifndef CEVENTADDITIONALLIGHT_H
#define CEVENTADDITIONALLIGHT_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqAdditionalLight : public cEventSeq {
    /* m_Action */
    enum {
        ACTION_SET,
        ACTION_DEL,
        ACTION_ON, /* it gets back the type that it had before ACTION_OFF */
        ACTION_OFF
    };
    /* m_Flag */
    enum {
        FLAG_CUT = 0x01,   /* deleted when the next cut begins */
        FLAG_HIGHLIGHT = 0x02, /* the flags of LIGHT_DATA_TBL */
        FLAG_INTER = 0x04, /* the light goes over to the next row with the same number */
        FLAG_SHADOW = 0x08,
        FLAG_ANIM = 0x10
    };

    /* m_Target: what it shines on */
    enum {
        TARGET_ALL, /* every other number does the same */
        TARGET_PL,  /* and the objects of OBJ_ID_EL */
        TARGET_EM,
        TARGET_OM,
        TARGET_EF
    };

    u8 field_0x08[0x4]; /* 0x08 */
    u8 m_Action;        /* 0x0C */
    u8 m_Flag;          /* 0x0D */
    u8 m_Type;          /* 0x0E LIGHT_DATA_TBL::m_Type */
    u8 m_Target;        /* 0x0F TARGET_... */
    u16 m_DelCode;      /* 0x10 the number of the light */
    f32 m_Pos[3];       /* 0x14 */
    f32 m_Dir[3];       /* 0x20 the members of LIGHT_DATA_TBL with the same names */
    f32 m_Color[3];     /* 0x2C */
    f32 m_AttenSq;      /* 0x38 LIGHT_DATA_TBL::m_AttenSq */
    u8 m_AnimType;      /* 0x3C LIGHT_DATA_TBL::m_AnimType */
    u8 m_AnimDarkRand;  /* 0x3D LIGHT_DATA_TBL::m_AnimDarkRand */
    u16 m_AnimAngRand;  /* 0x3E LIGHT_DATA_TBL::m_AnimAngRand */
    u16 m_AnimDark;     /* 0x40 LIGHT_DATA_TBL::m_AnimDark */
    u16 m_AnimAng;      /* 0x42 LIGHT_DATA_TBL::m_AnimAng */
};

class cEventAdditionalLight : public cEventSeqPlayer<cEventSeqAdditionalLight> {
public:
    void initPlay();
    void movePlay() const;
    void movePlaySeqDel(const cEventSeqAdditionalLight *pSeq) const;
    void movePlaySeqSet(const cEventSeqAdditionalLight *pSeq) const;
    void quitPlay();
    void movePlayInter() const;

    u8 field_0x18[0x4]; /* 0x18 */
    /* size 0x1C */
};

extern cEventAdditionalLight EventAdditionalLight;

#endif
