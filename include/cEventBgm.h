/* The music of a scene. */
#ifndef CEVENTBGM_H
#define CEVENTBGM_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeq;
struct cEventSeqBgm : public cEventSeq {
    /* m_Flag */
    enum {
        FLAG_SET = 0x01,
        FLAG_START = 0x02,
        FLAG_FADE = 0x04,      /* with FLAG_TBL: the table has a number of its own */
        FLAG_TBL = 0x08,
        FLAG_FADE_OUT = 0x10,  /* all but this one */
        FLAG_FADE_OUT_ALL = 0x20,
        FLAG_END = 0x40,       /* only when the scene ends */
        FLAG_SUSPEND = 0x80,
        FLAG_SIGNAL = 0x100,
        FLAG_LEVEL = 0x200,
        FLAG_HIT_ON = 0x400,
        FLAG_HIT_OFF = 0x800,
        FLAG_STOP = 0x1000
    };

    u16 m_Flag;         /* 0x08 */
    u8 m_Pt;            /* 0x0A eBgmPt */
    u8 field_0x0b[0x1]; /* 0x0B */
    u16 m_ReqNo;        /* 0x0C eBgmReqNo */
    u16 m_Param;        /* 0x0E table, or blow, or level */
    f32 m_VolRate;      /* 0x10: factor for the volume before it fades; below 0: it stays */
    f32 m_FadeVol;      /* 0x14: what it fades to */
    s16 m_Time;         /* 0x18 GUESS: the name */
    u8 field_0x1a[0x2]; /* 0x1A */
};

class cEventBgm : public cEventSeqPlayer<cEventSeqBgm> {
public:
    void initPlay();
    void movePlay() const;
    void movePlaySeq(const cEventSeqBgm *) const;
    void quitPlay();

    /* size 0x18 */
};

extern cEventBgm EventBgm;

#endif
