/* The light of the scenery during a scene. */
#ifndef CEVENTSCRLIGHT_H
#define CEVENTSCRLIGHT_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqScrLight : public cEventSeq {
    enum {
        FLAG_INTER = 0x01, /* the light goes over to that of the next row */
        FLAG_COPY = 0x02   /* the light is that of number m_CopyNo of the room */
    };
    enum { COPY_ORIGIN = 0xFF }; /* m_CopyNo: the one from before the scene */
    enum { ROOM_LIGHT_NUM = 32 }; /* ? cWorldLight has room for ten */

    u8 m_Flag;          /* 0x08 */
    u8 m_CopyNo;        /* 0x09 */
    u8 field_0x0a[0x2]; /* 0x0A */
    f32 m_ScrColor[4];  /* 0x0C those of cWorldLight with the same names */
    f32 m_AddColor[4];  /* 0x1C */
    u8 m_BgColor[4];    /* 0x2C */
    u8 m_Color1[4];     /* 0x30 */
    u8 m_Color4[4];     /* 0x34 */
    u8 m_Color2[4];     /* 0x38 */
    u8 m_Color3[4];     /* 0x3C */
    f32 m_Range1[2];    /* 0x40 */
    f32 m_Range4[2];    /* 0x48 */
    f32 m_Range2[2];    /* 0x50 */
    f32 m_Range3[2];    /* 0x58 */
};

class cEventScrLight : public cEventSeqPlayer<cEventSeqScrLight> {
public:
    void initPlay();
    void movePlay();
    void movePlayDirect(const cEventSeqScrLight *) const;
    void movePlayInter(const cEventSeqScrLight *, const cEventSeqScrLight *) const;
    void quitPlay();
    void copyFrom(cEventSeqScrLight *);
    void copyFromRoomData(cEventSeqScrLight *, int);
    void copyFromOrigin(cEventSeqScrLight *);

    int m_LightNo;              /* 0x018 cWorldLight::m_CurrentNo before the scene */
    cEventSeqScrLight m_Origin; /* 0x01C as it was before the scene */
    u8 field_0x7c[0x60];        /* 0x07C */
    /* size 0xDC */
};

extern cEventScrLight EventScrLight;

#endif
