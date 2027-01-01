#include "cMessage.h"
#include "messScript.h"
#include "stageData.h"
#include "Sys.h"

static cMessage MessageWork; /* GUESS: the name */
cMessage *Message = &MessageWork;

void cMessage::systemInit() {
    getMessage()->m_pData[DATA_SYSTEM] = (MESS_DATA *)SearchData(Sys.m_pSysData, "MSD", 0);
    getMessage()->m_pData[DATA_SYSTEM2] = (MESS_DATA *)SearchData(Sys.m_pSysData, "MSD", 1);
    m_Speed = 900;
    m_IsCamKeep = 0;
}

void cMessage::roomInit() {
    MESS_DATA *pData = (MESS_DATA *)SearchData(Sys.m_pRoomData, "MSD", Sys.m_Language);
    getMessage()->m_pData[DATA_ROOM] = pData;
    MessScript *pMess = m_Mess;
    for (int i = 0; i < MESS_NUM - 1; i++) {
        MessScript *pNext = pMess + 1;
        pMess->link(0, pNext, 0, 0);
        pMess = pNext;
    }
    pMess->link(0, 0, 0, 0);
    m_NextId = 1;
    m_pFree = m_Mess;
    m_pTop = 0;
}

const u16 *cMessage::getMessageAddr(u16 no) const {
    MESS_DATA *pData = m_pData[no >> 12];
    return (const u16 *)((u8 *)pData + pData->m_Entry[no & 0xFFF].m_Text);
}

const u16 *cMessage::getRubyAddr(u16 no) const {
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        MESS_DATA *pData = m_pData[no >> 12];
        int ruby = pData->m_Entry[no & 0xFFF].m_Ruby;
        if (ruby != 0) {
            return (const u16 *)((u8 *)pData + ruby);
        }
        return 0;
    }
    return 0;
}

u16 cMessage::getMessNo(u16 kind, u16 no) {
    u16 messNo = m_pData[DATA_ROOM]->m_RoomTop + no;
    return messNo | (DATA_ROOM << 12);
}

int cMessage::create(u32 no, cObj *pObj, u8 group, s16 priority) {
    closeGroup(group);
    MessScript *pMess = newWork(priority);
    if (pMess == 0) {
        return MESS_NONE;
    }
    pMess->init(no, group, pObj);
    return pMess->m_Id;
}

int cMessage::deleteWorkId(u16 id) {
    MessScript *pMess = (MessScript *)searchWorkId(id);
    if (pMess == 0) {
        return 0;
    }
    deleteWork(pMess);
    return 1;
}

int cMessage::deleteMessNo(u16 no) {
    MessScript *pMess = searchMessNo(no);
    if (pMess == 0) {
        return 0;
    }
    deleteWork(pMess);
    return 1;
}

void cMessage::deleteAll() {
    for (MessScript *pMess = m_pTop; pMess;) {
        pMess = deleteWork(pMess);
    }
}

void cMessage::closeAll() {
    for (MessScript *pMess = m_pTop; pMess; pMess = pMess->m_pNext) {
        pMess->startClose();
    }
}

int cMessage::searchWorkId(u16 id) const {
    for (MessScript *pMess = m_pTop; pMess; pMess = pMess->m_pNext) {
        if (pMess->m_Id == id) {
            return (int)pMess;
        }
    }
    return 0;
}

MessScript *cMessage::searchMessNo(u16 no) {
    for (MessScript *pMess = m_pTop; pMess; pMess = pMess->m_pNext) {
        if (pMess->m_No == no) {
            return pMess;
        }
    }
    return 0;
}

int cMessage::closeMessNo(u16 no) {
    MessScript *pMess = searchMessNo(no);
    if (pMess == 0) {
        return 0;
    }
    pMess->startClose();
    return 1;
}

bool cMessage::ckMessage(u16 no) {
    return searchMessNo(no) != 0;
}

int cMessage::getWorkNum(u8 group) {
    int num = 0;
    for (MessScript *pMess = m_pTop; pMess; pMess = pMess->m_pNext) {
        if (pMess->m_Group == group) {
            num++;
        }
    }
    return num;
}

void cMessage::closeGroup(u8 group) {
    for (MessScript *pMess = m_pTop; pMess; pMess = pMess->m_pNext) {
        if (pMess->m_Group == group) {
            pMess->startClose();
        }
    }
}

MessScript *cMessage::newWork(s16 priority) {
    MessScript *pMess = m_pFree;
    if (pMess == 0) {
        return 0;
    }
    m_pFree = pMess->unlink();
    pMess->clear();
    MessScript *pPrev = 0;
    MessScript *pNext;
    for (pNext = m_pTop; pNext; pNext = pNext->m_pNext) {
        if (priority >= pNext->m_Priority) {
            break;
        }
        pPrev = pNext;
    }
    m_NextId++;
    if (m_NextId == MESS_NONE) {
        m_NextId = 0;
    }
    pMess->link(pPrev, pNext, priority, m_NextId);
    if (pPrev == 0) {
        m_pTop = pMess;
    }
    return pMess;
}

MessScript *cMessage::deleteWork(MessScript *pMess) {
    if (pMess->m_pPrev == 0) {
        m_pTop = pMess->m_pNext;
    }
    pMess->end();
    MessScript *pNext = pMess->unlink();
    pMess->link(0, m_pFree, 0, 0);
    m_pFree = pMess;
    return pNext;
}

u8 cMessage::isCamKeep() {
    return m_IsCamKeep;
}

void cMessage::clearCamKeep() {
    m_IsCamKeep = 0;
}

void cMessage::move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_MESSAGE) {
        return;
    }
    MessScript *pMess = m_pTop;
    while (pMess) {
        pMess->move();
        if (pMess->isEnd()) {
            pMess = deleteWork(pMess);
        } else {
            pMess = pMess->m_pNext;
        }
    }
}

void cMessage::draw() {
    for (MessScript *pMess = m_pTop; pMess; pMess = pMess->m_pNext) {
        pMess->draw();
    }
}
