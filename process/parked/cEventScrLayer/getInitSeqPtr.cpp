/* 95.1% in cEventScrLayer. Stuck: the compiler makes `movz` of the last test, the game has a branch over a move (`beql v0,zero; daddu a1,v1`).
   Excluded: the test nested, by `continue`, written out in both arms (70.7%), `continue` behind the store.
   Next: pRet in a small object or set by an inline function; belongs into include/cEventSeqPlayer.h behind getPrevSeqPtr. */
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
        if (pSeq->m_CutType == 0 || !isMain) {
            if (pSeq->m_Frame == 0) {
                pRet = pSeq;
            }
        }
    }
    return pRet;
}

