/* The rows of the file of a scene that one part of it plays: what happens in which cut, at which frame. */
#ifndef CEVENTSEQPLAYER_H
#define CEVENTSEQPLAYER_H

#include "types.h"
#include "cEventCamera.h"
#include "cEventEnv.h"
#include "cEventMotion.h"

/* what every row begins with: the object that it is about and the moment */
struct cEventSeq {
    u16 m_ObjId;    /* 0x00 0xFFFF: no object */
    u8 m_ObjNo;     /* 0x02 */
    u8 m_CutNo;     /* 0x03 */
    u8 m_CutType;   /* 0x04 eMotionType */
    s8 m_ActorNo;   /* 0x05 -1: the camera, -2: the parent object */
    s16 m_Frame;    /* 0x06 */
};

/* one table of rows in the file */
struct EVENT_SEQ_TABLE {
    u8 field_0x00[0x4]; /* 0x00 */
    int m_Num;          /* 0x04 rows */
    u8 field_0x08[0x8]; /* 0x08 */
    u8 m_Seq[1];        /* 0x10 the rows */
};

class cEventSeqPlayerCommon {
public:
    enum {
        CAMERA = -1, /* the time of the camera counts, not that of an actor */
        PARENT = -2
    };

    void setName(char *name);
    void checkParentObj(cEventSeq *pSeq);
    void checkOverCut(cEventSeq *pSeq);
    void checkNotMotion(cEventSeq *pSeq);
    void checkOverMotion(cEventSeq *pSeq);
    int isMotionFrame(const cEventSeq *pSeq) const;
    int isFirstLoop(const cEventSeq *pSeq) const;

    /* GUESS: the name; how far the scene is on its way from one row to the next, 0 to 1 */
    f32 getInterRate(const cEventSeq *pSeq, const cEventSeq *pNext) const {
        f32 start = EventCamera.getCutMainPassing(pSeq->m_CutNo, pSeq->m_Frame);
        f32 end = EventCamera.getCutMainPassing(pNext->m_CutNo, pNext->m_Frame);
        f32 now = EventCamera.getCutMainPassing(EventCamera.m_CutNo, EventCamera.m_Frame);
        return 1.0f - (end - now) / (end - start);
    }

    char m_Name[0x10]; /* 0x00 */
};

template <class T>
class cEventSeqPlayer : public cEventSeqPlayerCommon {
public:
    void setSeq(T *pSeq, int num);        /* GUESS: the names of these two */
    void setSeqTable(EVENT_SEQ_TABLE *pTable); /* 0: nothing to play */
    T *getNextSeqPtr(int) const;
    T *getPrevSeqPtr(int) const;
    T *getInitSeqPtr(int) const; /* the row that holds when the scene begins */
    void mappingSeq(char *);

    T *m_pSeq;    /* 0x10 */
    int m_SeqNum; /* 0x14 */
};

template <class T>
void cEventSeqPlayer<T>::setSeq(T *pSeq, int num) {
    m_pSeq = pSeq;
    m_SeqNum = num;
}

template <class T>
void cEventSeqPlayer<T>::setSeqTable(EVENT_SEQ_TABLE *pTable) {
    if (pTable) {
        setSeq((T *)pTable->m_Seq, pTable->m_Num);
    } else {
        setSeq(0, 0);
    }
}

/* the first row that comes after the present moment */
template <class T>
T *cEventSeqPlayer<T>::getNextSeqPtr(int actor) const {
    int cut = EventMotion.getMotionNo(actor);
    int type = EventMotion.getMotionType(actor);
    f32 frame = EventMotion.getMotionFrame(actor);
    T *pRet = 0;
    T *pSeq = m_pSeq;

    if (type == MOTION_NONE) {
        return 0;
    }
    for (int i = 0; i < m_SeqNum; i++, pSeq++) {
        if (pSeq->m_ActorNo != actor) {
            continue;
        }
        if (pSeq->m_CutNo < cut) {
            continue;
        }
        if (pSeq->m_CutNo == cut) {
            if (pSeq->m_CutType == MOTION_MAIN) {
                if (type == MOTION_LOOP) {
                    continue;
                }
                if (pSeq->m_Frame < frame) {
                    continue;
                }
            } else if (type == MOTION_LOOP && pSeq->m_Frame < frame) {
                continue;
            }
        }
        if (pRet) {
            if (pSeq->m_CutNo > pRet->m_CutNo) {
                continue;
            }
            if (pSeq->m_CutNo == pRet->m_CutNo) {
                if (pSeq->m_CutType == MOTION_MAIN) {
                    if (pRet->m_CutType == MOTION_MAIN && pSeq->m_Frame > pRet->m_Frame) {
                        continue;
                    }
                } else {
                    if (pRet->m_CutType == MOTION_MAIN) {
                        continue;
                    }
                    if (pSeq->m_Frame > pRet->m_Frame) {
                        continue;
                    }
                }
            }
        }
        pRet = pSeq;
    }
    return pRet;
}

/* the last row that came before the present moment */
template <class T>
T *cEventSeqPlayer<T>::getPrevSeqPtr(int actor) const {
    int cut = EventMotion.getMotionNo(actor);
    int type = EventMotion.getMotionType(actor);
    f32 frame = EventMotion.getMotionFrame(actor);
    T *pRet = 0;
    T *pSeq = m_pSeq;

    if (type == MOTION_NONE) {
        return 0;
    }
    for (int i = 0; i < m_SeqNum; i++, pSeq++) {
        if (pSeq->m_ActorNo != actor) {
            continue;
        }
        if (pSeq->m_CutNo > cut) {
            continue;
        }
        if (pSeq->m_CutNo == cut) {
            if (pSeq->m_CutType == MOTION_MAIN) {
                if (type == MOTION_MAIN && pSeq->m_Frame > frame) {
                    continue;
                }
            } else {
                if (type == MOTION_MAIN) {
                    continue;
                }
                if (pSeq->m_Frame > frame) {
                    continue;
                }
            }
        }
        if (pRet) {
            if (pSeq->m_CutNo < pRet->m_CutNo) {
                continue;
            }
            if (pSeq->m_CutNo == pRet->m_CutNo) {
                if (pSeq->m_CutType == MOTION_MAIN) {
                    if (pRet->m_CutType == MOTION_LOOP) {
                        continue;
                    }
                    if (pSeq->m_Frame < pRet->m_Frame) {
                        continue;
                    }
                } else if (pRet->m_CutType == MOTION_LOOP && pSeq->m_Frame < pRet->m_Frame) {
                    continue;
                }
            }
        }
        pRet = pSeq;
    }
    return pRet;
}

/* the row that holds when the scene begins */
template <class T>
T *cEventSeqPlayer<T>::getInitSeqPtr(int actor) const {
    int isMain = EventMotion.isHaveMainMotion(actor, 0);
    T *pSeq = m_pSeq;
    T *pRet = 0;

    for (int i = 0; i < m_SeqNum; i++, pSeq++) {
        if (pSeq->m_ActorNo != actor) {
            continue;
        }
        if (pSeq->m_CutNo != 0) {
            continue;
        }
        if (pSeq->m_CutType == MOTION_MAIN) {
            if (pSeq->m_Frame != 0) {
                continue;
            }
        } else {
            if (isMain) {
                continue;
            }
            if (pSeq->m_Frame != 0) {
                continue;
            }
        }
        pRet = pSeq;
    }
    return pRet;
}

/* gives every row its actor and brings its moment into the scene */
template <class T>
void cEventSeqPlayer<T>::mappingSeq(char *name) {
    setName(name);

    T *pSeq = m_pSeq;
    for (int i = 0; i < m_SeqNum; i++, pSeq++) {
        pSeq->m_ObjId = EventEnv.replaceObjId((eObjId)pSeq->m_ObjId);
        pSeq->m_ActorNo = EventMotion.getObjIndex(pSeq->m_ObjId, pSeq->m_ObjNo);
        checkParentObj(pSeq);
        checkOverCut(pSeq);
        checkNotMotion(pSeq);
        checkOverMotion(pSeq);
    }
}

#endif
