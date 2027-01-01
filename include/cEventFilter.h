/* The filters of the picture during a scene. */
#ifndef CEVENTFILTER_H
#define CEVENTFILTER_H

#include "types.h"
#include "cEventSeqPlayer.h"
#include "classCFILTER_TAG.h"

struct cEventSeqFilter : public cEventSeq {
    enum {
        FLAG_INTER = 0x01, /* the filters go over to those of the next row */
        FLAG_COPY = 0x02   /* the filters are those of number m_CopyNo of the room */
    };
    enum { COPY_ORIGIN = 0xFF }; /* m_CopyNo: the ones from before the scene */

    u8 m_Flag;            /* 0x08 */
    u8 m_CopyNo;          /* 0x09 */
    FILTER_WORK m_Filter; /* 0x10 */
};

class cEventFilter : public cEventSeqPlayer<cEventSeqFilter> {
public:
    void initPlay();
    void movePlay();
    void movePlayDirect(const cEventSeqFilter *pSeq) const;
    void movePlayInter(const cEventSeqFilter *pSeq, const cEventSeqFilter *pNext) const;
    void quitPlay();
    void copyFrom(cEventSeqFilter *pSeq);
    void copyFromRoomData(cEventSeqFilter *pSeq, int no);
    void copyFromOrigin(cEventSeqFilter *pSeq);

    cEventSeqFilter m_Origin;        /* 0x018 as it was before the scene */
    mutable cEventSeqFilter m_Inter; /* 0x300 between two rows */
    /* size 0x5E8 */
};

void ClutColorSetWorkInterpolate(CLUT_COLOR_SET_WORK *pWork, const CLUT_COLOR_SET_WORK *pFrom, const CLUT_COLOR_SET_WORK *pTo, f32 rate);

extern cEventFilter EventFilter;

#endif
