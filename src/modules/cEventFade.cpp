#include "cEventFade.h"
#include "cEventEnv.h"
#include "classFADE.h"

void cEventFade::initPlay() {
    mappingSeq("FADE");
    m_IsFade = 0;
}

void cEventFade::movePlay() {
    cEventSeqFade *pSeq = getPrevSeqPtr(CAMERA);
    cEventSeqFade *pNext = getNextSeqPtr(CAMERA);

    if (pSeq == 0) {
        killFade();
    } else if ((pSeq->m_Flag & cEventSeqFade::FLAG_INTER) && pNext && pSeq != pNext) {
        movePlayInter(pSeq, pNext);
    } else {
        movePlayDirect(pSeq);
    }
}

void cEventFade::movePlayDirect(const cEventSeqFade *pSeq) {
    setFade(pSeq->m_R, pSeq->m_G, pSeq->m_B, pSeq->m_A);
}

void cEventFade::movePlayInter(const cEventSeqFade *pSeq, const cEventSeqFade *pNext) {
    f32 rate = getInterRate(pSeq, pNext);
    u8 r = (int)EventInterpolateFloat(pSeq->m_R, pNext->m_R, rate);
    u8 g = (int)EventInterpolateFloat(pSeq->m_G, pNext->m_G, rate);
    u8 b = (int)EventInterpolateFloat(pSeq->m_B, pNext->m_B, rate);
    u8 a = (int)EventInterpolateFloat(pSeq->m_A, pNext->m_A, rate);

    setFade(r, g, b, a);
}

void cEventFade::setFade(u8 r, u8 g, u8 b, u8 a) {
    if (EventEnv.isSkip()) {
        return;
    }
    if (a == 0) {
        killFade();
    } else {
        u32 color = (a << 24) | r | (g << 8) | (b << 16);
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST | FADE_NO_ZTEST2, FADE_BLEND_NORMAL, color, color, 0);
        Fade.setOt(OT_TYPE_6, 9);
        m_IsFade = 1;
    }
}

void cEventFade::killFade() {
    if (m_IsFade) {
        Fade.kill();
        m_IsFade = 0;
    }
}

void cEventFade::quitPlay() {
}

cEventFade EventFade;
