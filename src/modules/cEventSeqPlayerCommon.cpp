#include "cEventSeqPlayer.h"
#include "cScenario.h"
#include "string.h"


void cEventSeqPlayerCommon::setName(char *name) {
    strcpy(m_Name, name);
}

/* the parent object has no rows of its own: the camera takes its place */
void cEventSeqPlayerCommon::checkParentObj(cEventSeq *pSeq) {
    if (pSeq->m_ActorNo == PARENT) {
        int num = EventEnv.m_CutNum;
        int cut = pSeq->m_CutNo < num ? pSeq->m_CutNo : num - 1;
        int type = EventCamera.getCutType(cut);
        int frame = EventCamera.getCutLength(cut);
        char name[16];

        if (pSeq->m_CutNo == cut && pSeq->m_Frame < frame) {
            frame = pSeq->m_Frame;
        } else {
            frame--;
        }
        Sce()->getStrFromObjId(name, (eObjId)pSeq->m_ObjId);
        pSeq->m_ActorNo = CAMERA;
        pSeq->m_ObjId = 0xFFFF;
        pSeq->m_ObjNo = 0;
        pSeq->m_CutNo = cut;
        pSeq->m_CutType = type;
        pSeq->m_Frame = frame;
    }
}

/* a row behind the last cut goes to the end of the last motion */
void cEventSeqPlayerCommon::checkOverCut(cEventSeq *pSeq) {
    if (pSeq->m_CutNo >= EventEnv.m_CutNum) {
        int actor = pSeq->m_ActorNo;
        int cut = EventEnv.m_CutNum - 1;
        int type = 1;
        int length = 0;
        char name[16];

        while (cut >= 0) {
            length = EventMotion.debugGetMotionLength(actor, cut, type);
            if (length != 0) {
                break;
            }
            if (type == MOTION_LOOP) {
                type = 0;
            } else {
                cut--;
                type = 1;
            }
        }
        Sce()->getStrFromObjId(name, (eObjId)pSeq->m_ObjId);
        length--;
        pSeq->m_CutNo = cut;
        pSeq->m_CutType = type;
        pSeq->m_Frame = length;
    }
}

/* FAKE: goto, the way out of the four searches */
/* a row in a cut where its actor has no motion goes to the nearest one, else to the camera */
void cEventSeqPlayerCommon::checkNotMotion(cEventSeq *pSeq) {
    if (EventMotion.debugGetMotionLength(pSeq->m_ActorNo, pSeq->m_CutNo, pSeq->m_CutType) == 0) {
        int num = EventEnv.m_CutNum;
        int frame;
        int id;
        int no;
        int actor;
        int cut;
        int type;

        actor = pSeq->m_ActorNo;
        id = pSeq->m_ObjId;
        no = pSeq->m_ObjNo;
        cut = pSeq->m_CutNo;
        type = pSeq->m_CutType;
        while (cut >= 0) {
            frame = EventMotion.debugGetMotionLength(actor, cut, type);
            if (frame != 0) {
                frame--;
                goto found;
            }
            if (type == MOTION_LOOP) {
                type = 0;
            } else {
                cut--;
                type = 1;
            }
        }
        actor = pSeq->m_ActorNo;
        id = pSeq->m_ObjId;
        no = pSeq->m_ObjNo;
        cut = pSeq->m_CutNo;
        type = pSeq->m_CutType;
        while (cut < num) {
            frame = EventMotion.debugGetMotionLength(actor, cut, type);
            if (frame != 0) {
                frame = 0;
                goto found;
            }
            if (type == MOTION_LOOP) {
                cut++;
                type = 0;
            } else {
                type = 1;
            }
        }
        actor = CAMERA;
        id = 0xFFFF;
        no = 0;
        cut = pSeq->m_CutNo;
        type = pSeq->m_CutType;
        while (cut >= 0) {
            frame = EventMotion.debugGetMotionLength(actor, cut, type);
            if (frame != 0) {
                frame--;
                goto found;
            }
            if (type == MOTION_LOOP) {
                type = 0;
            } else {
                cut--;
                type = 1;
            }
        }
        actor = CAMERA;
        id = 0xFFFF;
        no = 0;
        cut = pSeq->m_CutNo;
        type = pSeq->m_CutType;
        frame = 0;
        while (cut < num) {
            frame = EventMotion.debugGetMotionLength(actor, cut, type);
            if (frame != 0) {
                frame = 0;
                goto found;
            }
            if (type == MOTION_LOOP) {
                type = 0;
            } else {
                cut--;
                type = 1;
            }
        }
    found:
        if (pSeq->m_ActorNo != actor) { /* both branches do the same */
            char name[16];

            Sce()->getStrFromObjId(name, (eObjId)pSeq->m_ObjId);
        } else {
            char name[16];

            Sce()->getStrFromObjId(name, (eObjId)pSeq->m_ObjId);
        }
        pSeq->m_ActorNo = actor;
        pSeq->m_ObjId = id;
        pSeq->m_ObjNo = no;
        pSeq->m_CutNo = cut;
        pSeq->m_CutType = type;
        pSeq->m_Frame = frame;
    }
}

/* a row behind the end of its motion goes to the last frame */
void cEventSeqPlayerCommon::checkOverMotion(cEventSeq *pSeq) {
    int length = EventMotion.debugGetMotionLength(pSeq->m_ActorNo, pSeq->m_CutNo, pSeq->m_CutType);

    if (pSeq->m_Frame >= length) {
        char name[16];

        Sce()->getStrFromObjId(name, (eObjId)pSeq->m_ObjId);
        pSeq->m_Frame = length - 1;
    }
}

int cEventSeqPlayerCommon::isMotionFrame(const cEventSeq *pSeq) const {
    return EventMotion.isMotionFrame(pSeq->m_ActorNo, pSeq->m_CutNo, pSeq->m_CutType, pSeq->m_Frame);
}

int cEventSeqPlayerCommon::isFirstLoop(const cEventSeq *pSeq) const {
    return EventMotion.getMotionLoopTimes(pSeq->m_ActorNo) == 0;
}
