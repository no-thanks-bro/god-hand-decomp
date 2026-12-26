#include "cEventScrLayer.h"
#include "setScrollFlagScrollLayer.h"
#include "string.h"
#include "include_asm.h"

INCLUDE_DATA

void cEventScrLayer::initPlay() {
    mappingSeq("SCRLAYER");
    memset(&m_Suspend, 0, sizeof(m_Suspend));
    memset(&m_None, 0, sizeof(m_None));
    memset(&m_View, 0, sizeof(m_View));
    GetViewScrollIdAll(m_View.m_Bit);
    SetViewScrollIdAll(m_None.m_Bit);

    cEventSeqScrLayer *pSeq = getInitSeqPtr(CAMERA);
    SCR_LAYER_BITS *pSuspend = pSeq ? &pSeq->m_Suspend : &m_None;
    pSuspend->m_Bit[0] &= ~0x80000000;
    SetSuspendScrollLayerAll(pSuspend->m_Bit);
    m_Suspend = *pSuspend;
}

void cEventScrLayer::movePlay() {
    cEventSeqScrLayer *pSeq = getPrevSeqPtr(CAMERA);
    SCR_LAYER_BITS *pSuspend = pSeq ? &pSeq->m_Suspend : &m_None;

    pSuspend->m_Bit[0] &= ~0x80000000;
    if (memcmp(pSuspend, &m_Suspend, sizeof(m_Suspend)) != 0) {
        SetSuspendScrollLayerAll(pSuspend->m_Bit);
        m_Suspend = *pSuspend;
    }
}

void cEventScrLayer::quitPlay() {
    SetSuspendScrollLayerAll(m_None.m_Bit);
    SetViewScrollIdAll(m_View.m_Bit);
}

cEventScrLayer EventScrLayer;
