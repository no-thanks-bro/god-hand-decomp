#include "cEventFilter.h"
#include "cEventConfig.h"
#include "cEventEnv.h"
#include "string.h"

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
    cFilter_tag.m_Work.m_MonoClut = m_Origin.m_Filter.m_MonoClut;
}

void cEventFilter::movePlayInter(const cEventSeqFilter *pSeq, const cEventSeqFilter *pNext) const {
    f32 rate = getInterRate(pSeq, pNext);

    m_Inter = *pSeq;

    const FILTER_WORK *pFrom = &pSeq->m_Filter;
    const FILTER_WORK *pTo = &pNext->m_Filter;
    FILTER_WORK *pWork = &m_Inter.m_Filter;

    pWork->m_DepthBlurNear = EventInterpolateFloat(pFrom->m_DepthBlurNear, pTo->m_DepthBlurNear, rate);
    pWork->m_DepthBlurFar = EventInterpolateFloat(pFrom->m_DepthBlurFar, pTo->m_DepthBlurFar, rate);
    pWork->m_AfterImageAlpha = (int)EventInterpolateFloat(pFrom->m_AfterImageAlpha, pTo->m_AfterImageAlpha, rate);
    pWork->field_0x26c = (int)EventInterpolateFloat(pFrom->field_0x26c, pTo->field_0x26c, rate);
    pWork->m_BlurNum = (int)EventInterpolateFloat(pFrom->m_BlurNum, pTo->m_BlurNum, rate);
    pWork->m_DepthBlur2Near = (int)EventInterpolateFloat(pFrom->m_DepthBlur2Near, pTo->m_DepthBlur2Near, rate);
    pWork->m_DepthBlur2Far = (int)EventInterpolateFloat(pFrom->m_DepthBlur2Far, pTo->m_DepthBlur2Far, rate);
    pWork->m_BlurDist = (int)EventInterpolateFloat(pFrom->m_BlurDist, pTo->m_BlurDist, rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.m_BlurClut, &pSeq->m_Filter.m_BlurClut, &pNext->m_Filter.m_BlurClut, rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG], &pSeq->m_Filter.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG], &pNext->m_Filter.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.m_Clut[FILTER_WORK::CLUT_COLOR], &pSeq->m_Filter.m_Clut[FILTER_WORK::CLUT_COLOR], &pNext->m_Filter.m_Clut[FILTER_WORK::CLUT_COLOR], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR], &pSeq->m_Filter.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR], &pNext->m_Filter.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.m_Clut[FILTER_WORK::CLUT_3], &pSeq->m_Filter.m_Clut[FILTER_WORK::CLUT_3], &pNext->m_Filter.m_Clut[FILTER_WORK::CLUT_3], rate);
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

    if (no >= FILTER_FILE::ROOM_FILTER_NUM) {
        pRoom = &cFilter_tag.m_File.m_DefaultFilter;
    } else {
        pRoom = &cFilter_tag.m_File.m_RoomFilter[no];
    }

    pSeq->m_Filter.m_Flag = pRoom->m_Flag;
    pSeq->m_Filter.m_DepthBlurNear = pRoom->m_DepthBlurNear;
    pSeq->m_Filter.m_DepthBlurFar = pRoom->m_DepthBlurFar;
    pSeq->m_Filter.m_AfterImageAlpha = pRoom->m_AfterImageAlpha;
    pSeq->m_Filter.m_BlurClut = pRoom->m_BlurClut;
    pSeq->m_Filter.m_Clut[FILTER_WORK::CLUT_DEPTH_FOG] = pRoom->m_Clut[FILTER_WORK::CLUT_DEPTH_FOG];
    pSeq->m_Filter.m_Clut[FILTER_WORK::CLUT_COLOR] = pRoom->m_Clut[FILTER_WORK::CLUT_COLOR];
    pSeq->m_Filter.m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR] = pRoom->m_Clut[FILTER_WORK::CLUT_DEPTH_COLOR];
    pSeq->m_Filter.m_Clut[FILTER_WORK::CLUT_3] = pRoom->m_Clut[FILTER_WORK::CLUT_3];
    pSeq->m_Filter.field_0x26c = pRoom->field_0x26c;
    pSeq->m_Filter.m_BlurNum = pRoom->m_BlurNum;
    pSeq->m_Filter.m_DepthBlur2Near = pRoom->m_DepthBlur2Near;
    pSeq->m_Filter.m_DepthBlur2Far = pRoom->m_DepthBlur2Far;
    pSeq->m_Filter.m_BlurDist = pRoom->m_BlurDist;
    pSeq->m_Filter.field_0x274 = pRoom->field_0x274;
}

void cEventFilter::copyFromOrigin(cEventSeqFilter *pSeq) {
    pSeq->m_Filter = m_Origin.m_Filter;
}

void ClutColorSetWorkInterpolate(CLUT_COLOR_SET_WORK *pWork, const CLUT_COLOR_SET_WORK *pFrom, const CLUT_COLOR_SET_WORK *pTo, f32 rate) {
    if (pTo == 0 || rate == 0.0f) {
        *pWork = *pFrom;
        return;
    }
    if (rate == 1.0f) {
        *pWork = *pTo;
        return;
    }
    if (pFrom->m_ColorNum != pTo->m_ColorNum || pFrom->m_AlphaNum != pTo->m_AlphaNum) {
        *pWork = *pFrom;
        return;
    }

    f32 rest = 1.0f - rate;

    *pWork = *pFrom;
    for (int i = 0; i < pFrom->m_ColorNum; i++) {
        f32 r0 = (u8)pFrom->m_Color[i].rgba;
        f32 g0 = (u8)(pFrom->m_Color[i].rgba >> 8);
        f32 b0 = (u8)(pFrom->m_Color[i].rgba >> 16);
        f32 r1 = (u8)pTo->m_Color[i].rgba;
        f32 g1 = (u8)(pTo->m_Color[i].rgba >> 8);
        f32 b1 = (u8)(pTo->m_Color[i].rgba >> 16);
        pWork->m_Color[i].rgba = (u8)(r0 * rest + r1 * rate) | ((u8)(g0 * rest + g1 * rate) << 8) | ((u8)(b0 * rest + b1 * rate) << 16);
        pWork->m_ColorPos[i] = (int)EventInterpolateFloat(pFrom->m_ColorPos[i], pTo->m_ColorPos[i], rate);
    }
    pWork->m_ColorPos[pFrom->m_ColorNum - 1] = CLUT_COLOR_SET_WORK::POS_LAST;
    for (int i = 0; i < pFrom->m_AlphaNum; i++) {
        f32 a0 = (u8)(pFrom->m_Alpha[i].rgba >> 24);
        f32 a1 = (u8)(pTo->m_Alpha[i].rgba >> 24);
        pWork->m_Alpha[i].rgba = (int)(a0 * rest + a1 * rate) << 24;
        pWork->m_AlphaPos[i] = (int)EventInterpolateFloat(pFrom->m_AlphaPos[i], rest + pTo->m_AlphaPos[i], rate);
    }
    pWork->m_AlphaPos[pFrom->m_AlphaNum - 1] = CLUT_COLOR_SET_WORK::POS_LAST;
}

cEventFilter EventFilter;
