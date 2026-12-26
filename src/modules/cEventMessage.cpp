#include "cEventMessage.h"
#include "cEvent.h"
#include "cEventConfig.h"
#include "cEventEnv.h"
#include "cMessage.h"
#include "include_asm.h"

INCLUDE_ASM(initPlay__13cEventMessage);

void cEventMessage::movePlay() const {
}

void cEventMessage::quitPlay() {
    if (m_MessNo != cMessage::MESS_NONE) {
        getMessage()->deleteWorkId(m_WorkId);
    }
}

int cEventMessage::isEndMessage() {
    if (m_MessNo == cMessage::MESS_NONE) {
        return 0;
    }
    return getMessage()->searchWorkId(m_WorkId) == 0;
}

void cEventMessage::setMessage(u16 no) {
    if (!EventEnv.debugIsEditMode()) {
        m_MessNo = no;
        m_WorkId = getMessage()->create(no, 0, 0, 0);
    }
}

void cEventMessage::closeMessage(u16 no) {
    if (!EventEnv.debugIsEditMode()) {
        if (no == cMessage::MESS_NONE) {
            getMessage()->closeAll();
        } else {
            getMessage()->closeMessNo(no);
        }
        m_MessNo = cMessage::MESS_NONE;
        m_WorkId = cMessage::MESS_NONE;
    }
}

void cEventMessage::deleteMessage(u16 no) {
    if (!EventEnv.debugIsEditMode()) {
        if (no == cMessage::MESS_NONE) {
            getMessage()->deleteAll();
        } else {
            getMessage()->deleteMessNo(no);
        }
        m_MessNo = cMessage::MESS_NONE;
        m_WorkId = cMessage::MESS_NONE;
    }
}

cEventMessage EventMessage;
