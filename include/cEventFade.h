/* The fades of a scene. */
#ifndef CEVENTFADE_H
#define CEVENTFADE_H

#include "types.h"
#include "cEventSeqPlayer.h"

struct cEventSeqFade : public cEventSeq {
    enum { FLAG_INTER = 0x01 }; /* the colour goes over to that of the next row */

    u8 m_Flag;          /* 0x08 */
    u8 field_0x09[0x3]; /* 0x09 */
    u8 m_R;             /* 0x0C */
    u8 m_G;             /* 0x0D */
    u8 m_B;             /* 0x0E */
    u8 m_A;             /* 0x0F 0: no fade */
};

class cEventFade : public cEventSeqPlayer<cEventSeqFade> {
public:
    void initPlay();
    void movePlay();
    void movePlayDirect(const cEventSeqFade *pSeq);
    void movePlayInter(const cEventSeqFade *pSeq, const cEventSeqFade *pNext);
    void setFade(u8 r, u8 g, u8 b, u8 a);
    void killFade();
    void quitPlay();

    u8 m_IsFade;                             /* 0x018 Fade is in use for it */
    /* size 0x1C */
};

extern cEventFade EventFade;

#endif
