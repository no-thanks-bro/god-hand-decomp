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
        FLAG_0x02 = 0x02,
        FLAG_INTER = 0x04, /* the light goes over to the next row with the same number */
        FLAG_0x08 = 0x08,
        FLAG_0x10 = 0x10
    };

    u8 field_0x08[0x4]; /* 0x08 */
    u8 m_Action;        /* 0x0C */
    u8 m_Flag;          /* 0x0D */
    u8 m_Type;          /* 0x0E LIGHT_DATA_TBL::m_Type */
    u8 m_Target;        /* 0x0F what gets its light, 0: everything */
    u16 m_DelCode;      /* 0x10 the number of the light */
    f32 m_Pos[3];       /* 0x14 */
    f32 field_0x20[3];  /* 0x20 the members of LIGHT_DATA_TBL with the same names */
    f32 m_Color[3];     /* 0x2C */
    f32 field_0x38;     /* 0x38 LIGHT_DATA_TBL::field_0x40 */
    u8 field_0x3c;      /* 0x3C LIGHT_DATA_TBL::field_0x60 */
    u8 field_0x3d;      /* 0x3D LIGHT_DATA_TBL::field_0x61 */
    u16 field_0x3e;     /* 0x3E LIGHT_DATA_TBL::field_0x62 */
    u16 field_0x40;     /* 0x40 LIGHT_DATA_TBL::field_0x5e */
    u16 field_0x42;     /* 0x42 LIGHT_DATA_TBL::field_0x5c */
};

class cEventAdditionalLight : public cEventSeqPlayer<cEventSeqAdditionalLight> {
public:
    void initPlay();
    void movePlay() const;
    void movePlaySeqDel(const cEventSeqAdditionalLight *) const;
    void movePlaySeqSet(const cEventSeqAdditionalLight *) const;
    void quitPlay();
    void movePlayInter() const;

    u8 field_0x18[0x4]; /* 0x18 */
    /* size 0x1C */
};

extern cEventAdditionalLight EventAdditionalLight;

#endif
