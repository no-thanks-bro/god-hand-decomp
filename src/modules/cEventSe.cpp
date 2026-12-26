#include "cEventSe.h"
#include "cEventDebug.h"
#include "cEventEnv.h"
#include "cEventMotion.h"
#include "cObjBase.h"
#include "cSnd.h"

void cEventSe::initPlay() {
    mappingSeq("SE");
}

void cEventSe::movePlay() const {
    if (EventEnv.isMove()) {
        u32 num = m_SeqNum;
        const cEventSeqSe *pSeq = m_pSeq;
        for (u32 i = 0; i < num; i++, pSeq++) {
            if (isMotionFrame(pSeq)) {
                movePlaySeq(pSeq);
            }
        }
    }
    if ((EventDebug.m_Flag & cEventDebug::FLAG_NO_STREAM) == 0) {
        if (EventEnv.isStreamShotable() && EventEnv.m_CutFrame == 0.0f) {
            Snd.BgmEvCutSet(EventEnv.m_CutNo);
        }
    }
}

void cEventSe::movePlaySeq(const cEventSeqSe *pSeq) const {
    u32 flag = (pSeq->m_Flag & cEventSeqSe::FLAG_2) ? 0x40000 : 0;

    if (pSeq->m_ObjId == 0xFFFF) {
        if (pSeq->field_0x14 > 0) {
            f32 pos[4];
            Snd.SeCall((eSeBlk)pSeq->m_Blk, pSeq->m_No, pos, 0, 0);
        } else {
            Snd.SeCall((eSeBlk)pSeq->m_Blk, pSeq->m_No, pSeq->field_0x10, pSeq->field_0x12, flag, 0);
        }
    } else if (pSeq->m_Flag & cEventSeqSe::FLAG_OBJ) {
        cObjBase *pObj = EventMotion.getObjPtr(pSeq->m_SrcObjId, pSeq->m_SrcObjNo);
        if (pObj) {
            Snd.SeCall((eSeBlk)pSeq->m_Blk, pSeq->m_No, *pObj, 0, 0, flag, 0);
        }
    } else if (pSeq->field_0x14 > 0) {
        f32 pos[4];
        Snd.SeCall((eSeBlk)pSeq->m_Blk, pSeq->m_No, pos, 0, 0);
    } else {
        Snd.SeCall((eSeBlk)pSeq->m_Blk, pSeq->m_No, pSeq->field_0x10, pSeq->field_0x12, flag, 0);
    }
}

void cEventSe::quitPlay() {
    Snd.BgmEvDataEnd();
}

cEventSe EventSe;
