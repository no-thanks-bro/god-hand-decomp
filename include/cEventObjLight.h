/* The light of the figures during a scene. */
#ifndef CEVENTOBJLIGHT_H
#define CEVENTOBJLIGHT_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqObjLight : public cEventSeq {
    enum {
        FLAG_INTER = 0x01, /* the colour goes over to that of the next row */
        FLAG_COPY = 0x02   /* the colour is that of light m_CopyNo of the room */
    };
    enum { COPY_ORIGIN = 0xFF }; /* m_CopyNo: the one from before the scene */
    enum { ROOM_LIGHT_NUM = 32 }; /* ? cWorldLight has room for ten */

    u8 m_Flag;          /* 0x08 */
    u8 m_CopyNo;        /* 0x09 */
    u8 field_0x0a[0x2]; /* 0x0A */
    f32 m_Color[4];     /* 0x0C only three are used */
};

class cEventObjLight : public cEventSeqPlayer<cEventSeqObjLight> {
public:
    void initPlay();
    void movePlay();
    void movePlayDirect(const cEventSeqObjLight *) const;
    void movePlayInter(const cEventSeqObjLight *, const cEventSeqObjLight *) const;
    void quitPlay();
    void copyFrom(cEventSeqObjLight *);
    void copyFromRoomData(cEventSeqObjLight *, int);
    void copyFromOrigin(cEventSeqObjLight *);

    cEventSeqObjLight m_Origin; /* 0x018 as it was before the scene */
    /* size 0x34 */
};

extern cEventObjLight EventObjLight;

#endif
