#include "cEventWait.h"

void SetEventFrame(int frame);

void cEventWait::initPlay() {
    mappingSeq("WAIT");
    SetEventFrame(2);
}

void cEventWait::movePlay() const {
    cEventSeqWait *pSeq = getPrevSeqPtr(CAMERA);

    if (pSeq) {
        SetEventFrame(pSeq->m_FrameRate);
    } else {
        SetEventFrame(2);
    }
}

void cEventWait::quitPlay() {
    SetEventFrame(2);
}

cEventWait EventWait;
