/* The sounds of a scene. */
#ifndef CEVENTSE_H
#define CEVENTSE_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqSe : public cEventSeq {
    enum {
        FLAG_OBJ = 0x01, /* the sound follows the object */
        FLAG_2 = 0x02
    };

    u16 m_SrcObjId;     /* 0x08 the object that makes the sound */
    u8 m_SrcObjNo;      /* 0x0A */
    u8 m_Flag;          /* 0x0B */
    s16 m_Blk;          /* 0x0C eSeBlk */
    s16 m_No;           /* 0x0E */
    s16 m_Vol;          /* 0x10: cSe::m_ReqVol */
    s16 m_Pan;          /* 0x12: cSe::m_ReqPan */
    s16 m_IsPos;        /* 0x14: above 0: a position without a place */
    u8 field_0x16[0xA]; /* 0x16 */
};

class cEventSe : public cEventSeqPlayer<cEventSeqSe> {
public:
    void initPlay();
    void movePlay() const;
    void movePlaySeq(const cEventSeqSe *pSeq) const;
    void quitPlay();

    /* size 0x18 */
};

extern cEventSe EventSe;

#endif
