#include "cEventVertex.h"
#include "cEventActor.h"
#include "cObjBase.h"

void cEventVertex::initPlay() {
    mappingSeq("VERTEX");
}

void cEventVertex::movePlay() const {
    int num = EventActor.m_WorkNum;

    for (int i = 0; i < num; i++) {
        cObjBase *pObj = EventActor.m_pWork[(s8)i].m_pObj;
        if (pObj == 0) {
            continue;
        }
        if (pObj->m_ModelFlag & cObj::MODEL_SUSPEND) {
            continue;
        }
        cEventSeqVertex *pSeq = getPrevSeqPtr(i);
        cEventSeqVertex *pNext = getNextSeqPtr(i);
        if (pSeq == 0) {
            if (pNext) {
                movePlayActorNoSeq(i);
            }
        } else if (pSeq->m_Flag & cEventSeqVertex::FLAG_NONE) {
            movePlayActorNoSeq(i);
        } else if ((pSeq->m_Flag & cEventSeqVertex::FLAG_INTER) && pSeq != pNext && pNext) {
            movePlayActorInter(i, pSeq, pNext);
        } else {
            movePlayActorDirect(i, pSeq);
        }
    }
}

void cEventVertex::movePlayActorNoSeq(int) const {
}

void cEventVertex::movePlayActorDirect(int, const cEventSeqVertex *) const {
}

void cEventVertex::movePlayActorInter(int, const cEventSeqVertex *, const cEventSeqVertex *) const {
}

void cEventVertex::quitPlay() {
}

cEventVertex EventVertex;
