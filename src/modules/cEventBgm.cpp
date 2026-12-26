#include "cEventBgm.h"
#include "cEventEnv.h"
#include "cSnd.h"
#include "Sys.h"

void cEventBgm::initPlay() {
    mappingSeq("BGM");
    Snd.BgmEventStop(true);
}

void cEventBgm::movePlay() const {
    if (EventEnv.isStreamShotable()) {
        u32 num = m_SeqNum;
        const cEventSeqBgm *pSeq = m_pSeq;
        for (u32 i = 0; i < num; i++, pSeq++) {
            if (!isMotionFrame(pSeq)) {
                continue;
            }
            if (pSeq->m_Flag & cEventSeqBgm::FLAG_END) {
                continue;
            }
            movePlaySeq(pSeq);
        }
    }
}

void cEventBgm::movePlaySeq(const cEventSeqBgm *pSeq) const {
    if (!EventEnv.isQuit() && (pSeq->m_Flag & cEventSeqBgm::FLAG_END)) {
        return;
    }
    if (pSeq->m_Flag & cEventSeqBgm::FLAG_SIGNAL) {
        Snd.BgmEvAllSignal(pSeq->m_Time);
    } else if (pSeq->m_Flag & cEventSeqBgm::FLAG_SUSPEND) {
        Snd.BgmEvAllSuspend(pSeq->m_Time);
    } else if (pSeq->m_Flag & cEventSeqBgm::FLAG_FADE_OUT) {
        Snd.BgmFadeOutAll(pSeq->m_Time, (eBgmPt)pSeq->m_Pt, (eBgmReqNo)pSeq->m_ReqNo);
    } else if (pSeq->m_Flag & cEventSeqBgm::FLAG_FADE_OUT_ALL) {
        Snd.BgmFadeOutAll(pSeq->m_Time, (eBgmPt)0, (eBgmReqNo)-1);
    } else if (pSeq->m_Flag & cEventSeqBgm::FLAG_TBL) {
        if (pSeq->m_Flag & cEventSeqBgm::FLAG_FADE) {
            Snd.SetBgmTblNo(pSeq->m_Param, pSeq->m_Time);
        } else {
            Snd.SetBgmTblNo(pSeq->m_Param, Sys.m_RoomNo);
        }
    } else if (pSeq->m_Flag & cEventSeqBgm::FLAG_HIT_ON) {
        Snd.BgmHitBeSet(true, pSeq->m_Param);
    } else if (pSeq->m_Flag & cEventSeqBgm::FLAG_HIT_OFF) {
        Snd.BgmHitBeSet(false, pSeq->m_Param);
    } else if (pSeq->m_Flag & cEventSeqBgm::FLAG_LEVEL) {
        Snd.SetBgmLevel(pSeq->m_Pt, (eBgmReqNo)pSeq->m_ReqNo, pSeq->m_Param, pSeq->m_Time);
    } else {
        if (pSeq->m_Flag & cEventSeqBgm::FLAG_STOP) {
            Snd.BgmEventStop(true);
        }
        if (pSeq->m_Flag & cEventSeqBgm::FLAG_SET) {
            Snd.BgmEvSet((eBgmPt)pSeq->m_Pt, (eBgmReqNo)pSeq->m_ReqNo);
        }
        if (pSeq->m_Flag & cEventSeqBgm::FLAG_START) {
            Snd.BgmEvStart((eBgmPt)pSeq->m_Pt, (eBgmReqNo)pSeq->m_ReqNo, 0);
        }
        if (pSeq->m_Flag & cEventSeqBgm::FLAG_FADE) {
            Snd.BgmEvFadeSet((eBgmPt)pSeq->m_Pt, (eBgmReqNo)pSeq->m_ReqNo, pSeq->field_0x14, pSeq->m_Time, pSeq->field_0x10);
        }
    }
}

/* plays the rows that are for the end, one after the other in the order of their time */
void cEventBgm::quitPlay() {
    const cEventSeqBgm *pCrnt = 0;
    u32 num = m_SeqNum;
    const cEventSeqBgm *pSeq;
    u32 i;

    for (i = 0, pSeq = m_pSeq; i < num; i++, pSeq++) {
        if (!(pSeq->m_Flag & cEventSeqBgm::FLAG_END)) {
            continue;
        }
        if (pCrnt == 0) {
            pCrnt = pSeq;
        } else {
            if (pCrnt->m_CutNo < pSeq->m_CutNo) {
                continue;
            }
            if (pSeq->m_Frame < pCrnt->m_Frame) {
                pCrnt = pSeq;
            }
        }
    }
    if (pCrnt == 0) {
        return;
    }
    movePlaySeq(pCrnt);
    while (1) {
        const cEventSeqBgm *pNext = 0;

        pSeq = m_pSeq;
        for (u32 i = 0; i < num; i++, pSeq++) {
            if (!(pSeq->m_Flag & cEventSeqBgm::FLAG_END)) {
                continue;
            }
            if (pSeq->m_CutNo < pCrnt->m_CutNo) {
                continue;
            }
            if (pCrnt->m_Frame > pSeq->m_Frame) {
                continue;
            }
            if (pCrnt->m_CutNo == pSeq->m_CutNo && pCrnt->m_Frame == pSeq->m_Frame && pSeq >= pCrnt) {
                continue;
            }
            if (pNext == 0) {
                pNext = pSeq;
            } else {
                if (pNext->m_CutNo < pSeq->m_CutNo) {
                    continue;
                }
                if (pSeq->m_Frame < pNext->m_Frame) {
                    pNext = pSeq;
                }
            }
        }
        if (pNext == 0) {
            break;
        }
        pCrnt = pNext;
        movePlaySeq(pCrnt);
    }
}

cEventBgm EventBgm;
