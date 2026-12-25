/* The rows of the file of a scene that one part of it plays: what happens in which cut, at which frame. */
#ifndef CEVENTSEQPLAYER_H
#define CEVENTSEQPLAYER_H

#include "types.h"

struct cEventSeq;

/* one table of rows in the file */
struct EVENT_SEQ_TABLE {
    u8 field_0x00[0x4]; /* 0x00 */
    int m_Num;          /* 0x04 rows */
    u8 field_0x08[0x8]; /* 0x08 */
    u8 m_Seq[1];        /* 0x10 the rows */
};

class cEventSeqPlayerCommon {
public:
    void checkParentObj(cEventSeq *);
    void checkOverCut(cEventSeq *);
    void checkNotMotion(cEventSeq *);
    void checkOverMotion(cEventSeq *);
    int isMotionFrame(const cEventSeq *) const;
    int isFirstLoop(const cEventSeq *) const;

    u8 field_0x00[0x10]; /* 0x00 */
};

template <class T>
class cEventSeqPlayer : public cEventSeqPlayerCommon {
public:
    void setSeq(T *pSeq, int num);        /* GUESS: the names of these two */
    void setSeqTable(EVENT_SEQ_TABLE *pTable); /* 0: nothing to play */
    T *getNextSeqPtr(int) const;
    T *getPrevSeqPtr(int) const;
    T *getInitSeqPtr(int) const;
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

#endif
