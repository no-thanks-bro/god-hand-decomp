/* The vibrations of the controller during a scene. */
#ifndef CEVENTVIB_H
#define CEVENTVIB_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqVib : public cEventSeq {
    enum {
        FLAG_STOP = 0x01,
        FLAG_PARAM = 0x02, /* the two motors are set here, not by a sequence */
        FLAG_LOOP = 0x04,
        FLAG_INTER = 0x08  /* the strength goes over to that of the next row */
    };

    u8 m_Flag;          /* 0x08 */
    u8 m_SeqNo;         /* 0x09 for cPadVib */
    u8 field_0x0a[0x2]; /* 0x0A */
    f32 m_Power;        /* 0x0C GUESS: the name; for cPadVib */
    u8 field_0x10[0x4]; /* 0x10 */
    u8 m_Big;           /* 0x14 strength of the large motor */
    u8 m_BigTime;       /* 0x15 */
    u8 m_Small;         /* 0x16 strength of the small motor: it runs in this part of the frames */
    u8 m_SmallTime;     /* 0x17 */
};

class cEventVib : public cEventSeqPlayer<cEventSeqVib> {
public:
    void initPlay();
    void movePlay() const;
    void movePlaySeqData(cEventSeqVib *, cEventSeqVib *) const;
    void movePlaySeqParam(cEventSeqVib *, cEventSeqVib *) const;
    void quitPlay();

    mutable u32 m_SmallCount; /* 0x018 */
    /* size 0x1C */
};

extern cEventVib EventVib;

#endif
