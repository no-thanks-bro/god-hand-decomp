#include <new>

#include "cEventFilter.h"
#include "cEventConfig.h"
#include "cEventEnv.h"
#include "string.h"
#include "include_asm.h"

void cEventFilter::initPlay() {
    mappingSeq("FILTER");
    memset(&m_Origin, 0, sizeof(m_Origin));
    m_Origin.m_Filter = cFilter_tag.m_Work;
}

void cEventFilter::movePlay() {
    cEventSeqFilter *pSeq = getPrevSeqPtr(CAMERA);
    cEventSeqFilter *pNext = getNextSeqPtr(CAMERA);

    if (pSeq == 0) {
        pSeq = &m_Origin;
    }
    if (pSeq && (pSeq->m_Flag & cEventSeqFilter::FLAG_COPY)) {
        copyFrom(pSeq);
    }
    if (pNext && (pNext->m_Flag & cEventSeqFilter::FLAG_COPY)) {
        copyFrom(pNext);
    }
    if ((pSeq->m_Flag & cEventSeqFilter::FLAG_INTER) && pNext && pSeq != pNext) {
        movePlayInter(pSeq, pNext);
    } else {
        movePlayDirect(pSeq);
    }
}

void cEventFilter::movePlayDirect(const cEventSeqFilter *pSeq) const {
    cFilter_tag.m_Work = pSeq->m_Filter;
    cFilter_tag.m_Work.field_0x208 = m_Origin.m_Filter.field_0x208;
}

void cEventFilter::movePlayInter(const cEventSeqFilter *pSeq, const cEventSeqFilter *pNext) const {
    f32 rate = getInterRate(pSeq, pNext);

    m_Inter = *pSeq;

    const FILTER_WORK *pFrom = &pSeq->m_Filter;
    const FILTER_WORK *pTo = &pNext->m_Filter;
    FILTER_WORK *pWork = &m_Inter.m_Filter;

    pWork->field_0x008 = EventInterpolateFloat(pFrom->field_0x008, pTo->field_0x008, rate);
    pWork->field_0x00c = EventInterpolateFloat(pFrom->field_0x00c, pTo->field_0x00c, rate);
    pWork->field_0x010 = (int)EventInterpolateFloat(pFrom->field_0x010, pTo->field_0x010, rate);
    pWork->field_0x26c = (int)EventInterpolateFloat(pFrom->field_0x26c, pTo->field_0x26c, rate);
    pWork->field_0x26d = (int)EventInterpolateFloat(pFrom->field_0x26d, pTo->field_0x26d, rate);
    pWork->field_0x26e = (int)EventInterpolateFloat(pFrom->field_0x26e, pTo->field_0x26e, rate);
    pWork->field_0x270 = (int)EventInterpolateFloat(pFrom->field_0x270, pTo->field_0x270, rate);
    pWork->field_0x272 = (int)EventInterpolateFloat(pFrom->field_0x272, pTo->field_0x272, rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x014, &pSeq->m_Filter.field_0x014, &pNext->m_Filter.field_0x014, rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x078[0], &pSeq->m_Filter.field_0x078[0], &pNext->m_Filter.field_0x078[0], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x078[1], &pSeq->m_Filter.field_0x078[1], &pNext->m_Filter.field_0x078[1], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x078[2], &pSeq->m_Filter.field_0x078[2], &pNext->m_Filter.field_0x078[2], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x078[3], &pSeq->m_Filter.field_0x078[3], &pNext->m_Filter.field_0x078[3], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x274, &pSeq->m_Filter.field_0x274, &pNext->m_Filter.field_0x274, rate);
    movePlayDirect(&m_Inter);
}

void cEventFilter::quitPlay() {
    if (!EventConfig.flagCk(cEventConfig::KEEP_FILTER)) {
        movePlayDirect(&m_Origin);
    }
}

void cEventFilter::copyFrom(cEventSeqFilter *pSeq) {
    if (pSeq->m_CopyNo == cEventSeqFilter::COPY_ORIGIN) {
        copyFromOrigin(pSeq);
    } else {
        copyFromRoomData(pSeq, pSeq->m_CopyNo);
    }
}

void cEventFilter::copyFromRoomData(cEventSeqFilter *pSeq, int no) {
    const ROOM_FILTER_DATA *pRoom;

    if (no >= classCFILTER_TAG::ROOM_FILTER_NUM) {
        pRoom = &cFilter_tag.m_DefaultFilter;
    } else {
        pRoom = &cFilter_tag.m_RoomFilter[no];
    }

    pSeq->m_Filter.field_0x000 = pRoom->field_0x000;
    pSeq->m_Filter.field_0x008 = pRoom->field_0x008;
    pSeq->m_Filter.field_0x00c = pRoom->field_0x00c;
    pSeq->m_Filter.field_0x010 = pRoom->field_0x010;
    pSeq->m_Filter.field_0x014 = pRoom->field_0x014;
    pSeq->m_Filter.field_0x078[0] = pRoom->field_0x078[0];
    pSeq->m_Filter.field_0x078[1] = pRoom->field_0x078[1];
    pSeq->m_Filter.field_0x078[2] = pRoom->field_0x078[2];
    pSeq->m_Filter.field_0x078[3] = pRoom->field_0x078[3];
    pSeq->m_Filter.field_0x26c = pRoom->field_0x26c;
    pSeq->m_Filter.field_0x26d = pRoom->field_0x26d;
    pSeq->m_Filter.field_0x26e = pRoom->field_0x26e;
    pSeq->m_Filter.field_0x270 = pRoom->field_0x270;
    pSeq->m_Filter.field_0x272 = pRoom->field_0x272;
    pSeq->m_Filter.field_0x274 = pRoom->field_0x274;
}

void cEventFilter::copyFromOrigin(cEventSeqFilter *pSeq) {
    pSeq->m_Filter = m_Origin.m_Filter;
}

INCLUDE_ASM(ClutColorSetWorkInterpolate__FP19CLUT_COLOR_SET_WORKPC19CLUT_COLOR_SET_WORKT1f);

cEventFilter EventFilter;
