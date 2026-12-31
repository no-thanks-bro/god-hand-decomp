#include <new>
#include "cCockItem.h"
#include "bit.h"
#include "cCoreSave.h"
#include "memory.h"
#include "Sys.h"

void cCockItem::systemInit() {
    m_ID.initialize(ID_DATA_COMMON, ID_NO_ITEM);
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    m_pTicketData = NULL;
}

void cCockItem::roomInit() {
    m_IsTicketNum2 = 0;
}

void cCockItem::roomExit() {
    if (m_pTicketData) {
        m_pTicketData = NULL;
    }
}

void cCockItem::LoadTicket() {
    if (m_pTicketData) {
        return;
    }
    char path[64];
    IDManager->getLocalFileName(path, "iditem", -1);
    m_DvdId = Dvd.ReadAlloc(path, &m_pTicketData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    Dvd.CheckWait(m_DvdId);
    IDSys->pManager->setIDData(ID_DATA_TICKET, (unsigned int *)m_pTicketData);
    m_TicketID.initialize(ID_DATA_TICKET, ID_NO_NONE);
    m_TicketID.startAnim();
}

void cCockItem::move() {
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME)) {
        return;
    }
    if (!m_pWork[WORK_KEY_CARD]) {
        return;
    }
    if (CoreSave.getKeyCardNum() > 0) {
        m_pWork[WORK_KEY_CARD]->show();
        m_pWork[WORK_KEY_CARD]->m_Number = CoreSave.getKeyCardNum();
    } else {
        m_pWork[WORK_KEY_CARD]->hide();
    }
    if (CoreSave.getKeyNum() > 0) {
        m_pWork[WORK_KEY]->show();
        m_pWork[WORK_KEY]->m_Number = CoreSave.getKeyNum();
    } else {
        m_pWork[WORK_KEY]->hide();
    }
    m_ID.move();
    if (m_pTicketData) {
        if (m_TicketNum) {
            m_TicketID.getIDWork(TICKET_WORK_NUM)->show();
            m_TicketID.getIDWork(TICKET_WORK_NUM)->m_Number = m_TicketNum;
        } else {
            m_TicketID.getIDWork(TICKET_WORK_NUM)->hide();
        }
        m_TicketID.move();
        if (m_IsTicketNum2 == 1) {
            m_TicketID.getIDWork(TICKET_WORK_NUM2)->show();
            m_TicketID.getIDWork(TICKET_WORK_NUM2)->m_Number = m_TicketNum;
        } else {
            m_TicketID.getIDWork(TICKET_WORK_NUM2)->hide();
        }
        m_TicketID.move();
    }
}

void cCockItem::trans() {
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME)) {
        return;
    }
    if (Sys.m_Stage) {
        m_ID.trans();
    }
    if (m_pTicketData) {
        m_TicketID.trans();
    }
}
