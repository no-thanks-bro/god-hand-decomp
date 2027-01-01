#include <new>

#include "cEventEffect.h"
#include "cEventConfig.h"
#include "cEventEnv.h"
#include "cEventMotion.h"
#include "cObjBase.h"
#include "effEvent.h"
#include "espSys.h"
#include "Sys.h"
#include "bit.h"

static eEffDataType EffDataTypeTbl[] = {eEffDataType_Core, eEffDataType_Room, eEffDataType_Event};

void cEventEffect::registEffData(void *pData) {
    EffEventDataRegist(pData);
}

void cEventEffect::initPlay() {
    mappingSeq("EFFECT");
    bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_EFFECT_STOP);
    if (EventConfig.flagCk(cEventConfig::EFFECT_MOVE)) {
        bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_EFFECT_MOVE);
    }
}

void cEventEffect::movePlay() const {
    if (EventEnv.isMove()) {
        u32 num = m_SeqNum;
        const cEventSeqEffect *pSeq = m_pSeq;
        for (u32 i = 0; i < num; i++, pSeq++) {
            if (!isMotionFrame(pSeq)) {
                continue;
            }
            if (pSeq->m_Mode == cEventSeqEffect::MODE_SET) {
                continue;
            }
            if ((pSeq->m_Flag & cEventSeqEffect::FLAG_FIRST_LOOP) && !isFirstLoop(pSeq)) {
                continue;
            }
            movePlaySeqDel(pSeq);
        }
        if (EventEnv.m_CutFrame == 0.0f) {
            SetEventCutEffect(EventEnv.m_CutNo);
        }
        pSeq = m_pSeq;
        for (u32 i = 0; i < num; i++, pSeq++) {
            if (!isMotionFrame(pSeq)) {
                continue;
            }
            if (pSeq->m_Mode != cEventSeqEffect::MODE_SET) {
                continue;
            }
            if ((pSeq->m_Flag & cEventSeqEffect::FLAG_FIRST_LOOP) && !isFirstLoop(pSeq)) {
                continue;
            }
            movePlaySeqSet(pSeq);
        }
    }
}

void cEventEffect::movePlaySeqDel(const cEventSeqEffect *pSeq) const {
    switch (pSeq->m_Mode) {
    case cEventSeqEffect::MODE_KILL_OBJ:
        KillEffect(EventMotion.getObjPtr(pSeq->m_SrcObjId, pSeq->m_SrcObjNo), pSeq->m_OwnerId, eEspEraseMode_Both);
        break;
    case cEventSeqEffect::MODE_KILL_OBJ0:
        KillEffect(EventMotion.getObjPtr(pSeq->m_SrcObjId, pSeq->m_SrcObjNo), pSeq->m_OwnerId, eEspEraseMode_Emitter);
        break;
    case cEventSeqEffect::MODE_VANISH:
        VanishEffect(EffDataTypeTbl[pSeq->m_DataType], (eEffId)pSeq->m_EffId, eEspEraseMode_Both, pSeq->m_VanishTime, true);
        break;
    }
}

void cEventEffect::movePlaySeqSet(const cEventSeqEffect *pSeq) const {
    cObj *pObj = EventMotion.getObjPtr(pSeq->m_SrcObjId, pSeq->m_SrcObjNo);
    eEffDataType type = EffDataTypeTbl[pSeq->m_DataType];

    if (pSeq->m_Mode == cEventSeqEffect::MODE_SET) {
        if (pSeq->m_Flag & cEventSeqEffect::FLAG_POS) {
            tagEFF_PARAM param;

            param.m_PartsNo = pSeq->m_PartsNo;
            param.m_Flag = tagEFF_PARAM::FLAG_EVENT;
            param.m_SizeRate = pSeq->m_Scale;
            param.m_Trans.x = pSeq->m_Pos[0];
            param.m_Trans.y = pSeq->m_Pos[1];
            param.m_Trans.z = pSeq->m_Pos[2];
            SetEffect(type, (eEffId)pSeq->m_EffId, pObj, &param, pSeq->m_OwnerId, EFF_OWNER_SAME);
            if (pSeq->m_Flag & cEventSeqEffect::FLAG_CUT) {
                param.m_Flag |= tagEFF_PARAM::FLAG_EVENT_CUT;
            }
        } else {
            tagEFF_PARAM param;

            param.m_Flag = tagEFF_PARAM::FLAG_EVENT;
            if (pSeq->m_Flag & cEventSeqEffect::FLAG_CUT) {
                param.m_Flag |= tagEFF_PARAM::FLAG_EVENT_CUT;
            }
            SetEffect(type, (eEffId)pSeq->m_EffId, pObj, &param, pSeq->m_OwnerId, EFF_OWNER_SAME);
        }
    }
}

void cEventEffect::quitPlay() {
    EffectEventEndProc();
    EffEventDataRelease();
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_EFFECT_STOP);
}

cEventEffect EventEffect;
