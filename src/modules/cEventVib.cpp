#include "cEventVib.h"
#include "cPadVib.h"
#include "pad.h"
#include "Sys.h"

enum {
    PAD_ACT_SMALL = 0x1000000,
    PAD_ACT_BIG = 0x2000000 /* with the strength in the bits from 16 on */
};

void cEventVib::initPlay() {
    mappingSeq("VIB");
}

void cEventVib::movePlay() const {
    cEventSeqVib *pSeq = getPrevSeqPtr(CAMERA);
    cEventSeqVib *pNext = getNextSeqPtr(CAMERA);

    if (pSeq == 0) {
        return;
    }
    if (pSeq->m_Flag & cEventSeqVib::FLAG_STOP) {
        g_ps2.Pad_act_set(PAD_ACT_BIG, 0);
        g_ps2.Pad_act_set(PAD_ACT_SMALL, 0);
        PadVib.stopSeq();
    } else if (pSeq->m_Flag & cEventSeqVib::FLAG_PARAM) {
        movePlaySeqParam(pSeq, pNext);
    } else {
        movePlaySeqData(pSeq, pNext);
    }
}

void cEventVib::movePlaySeqData(cEventSeqVib *pSeq, cEventSeqVib *pNext) const {
    if (EventEnv.isMove() && pSeq == pNext) {
        PadVib.setSeq(pSeq->m_SeqNo, (pSeq->m_Flag >> 2) & 1, pSeq->m_Power);
    }
}

void cEventVib::movePlaySeqParam(cEventSeqVib *pSeq, cEventSeqVib *pNext) const {
    if (pSeq->m_Flag & cEventSeqVib::FLAG_INTER) {
        if (pNext == 0) {
            return;
        }
        int big;
        int small;
        if (pSeq == pNext) {
            m_SmallCount = 0;
            big = pSeq->m_Big;
            small = pSeq->m_Small;
        } else {
            f32 rate = getInterRate(pSeq, pNext);
            big = (int)(pSeq->m_Big * (1.0f - rate) + pNext->m_Big * rate);
            small = (int)(pSeq->m_Small * (1.0f - rate) + pNext->m_Small * rate);
        }
        g_ps2.Pad_act_set(PAD_ACT_BIG | (big << 16), (1 << Sys.m_Unknown564) << 16);
        m_SmallCount += small;
        if (m_SmallCount >= 0xFF) {
            m_SmallCount -= 0xFF;
            g_ps2.Pad_act_set(PAD_ACT_SMALL, (1 << Sys.m_Unknown564) << 16);
        }
    } else if (EventEnv.isMove()) {
        if (pSeq == pNext) {
            g_ps2.Pad_act_set(PAD_ACT_BIG | (pSeq->m_Big << 16), (pSeq->m_BigTime << Sys.m_Unknown564) << 16);
            g_ps2.Pad_act_set(PAD_ACT_SMALL, (pSeq->m_SmallTime << Sys.m_Unknown564) << 16);
        }
    }
}

void cEventVib::quitPlay() {
}

cEventVib EventVib;
