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
    field_0xbf0 = 0;
}

/* two more `daddu` in the original in front of the loop: the zero arguments of link() */
void cMessage::roomInit() {
    MESS_DATA *data = (MESS_DATA *)SearchData(Sys.m_pRoomData, "MSD", Sys.m_Language);
    getMessage()->m_pData[DATA_ROOM] = data;
    MessScript *mess = m_Mess;
    for (int i = 0; i < MESS_NUM - 1; i++) {
        MessScript *next = mess + 1;
        mess->link(0, next, 0, 0);
        mess = next;
    }
    mess->link(0, 0, 0, 0);
    m_NextId = 1;
    m_pFree = m_Mess;
    m_pTop = 0;
}

const u16 *cMessage::getMessageAddr(u16 no) const {
    MESS_DATA *data = m_pData[no >> 12];
    return (const u16 *)((u8 *)data + data->m_Entry[no & 0xFFF].m_Text);
}

const u16 *cMessage::getRubyAddr(u16 no) const {
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        MESS_DATA *data = m_pData[no >> 12];
        int ruby = data->m_Entry[no & 0xFFF].m_Ruby;
        if (ruby != 0) {
            return (const u16 *)((u8 *)data + ruby);
        }
        return 0;
    }
    return 0;
}

u16 cMessage::getMessNo(u16 kind, u16 no) {
    u16 messNo = m_pData[DATA_ROOM]->m_RoomTop + no;
    return messNo | (DATA_ROOM << 12);
}

int cMessage::create(u32 no, cObj *obj, u8 group, s16 priority) {
    closeGroup(group);
    MessScript *mess = newWork(priority);
    if (mess == 0) {
        return MESS_NONE;
    }
    mess->init(no, group, obj);
    return mess->m_Id;
}

int cMessage::deleteWorkId(u16 id) {
    MessScript *mess = (MessScript *)searchWorkId(id);
    if (mess == 0) {
        return 0;
    }
    deleteWork(mess);
    return 1;
}

int cMessage::deleteMessNo(u16 no) {
    MessScript *mess = searchMessNo(no);
    if (mess == 0) {
        return 0;
    }
    deleteWork(mess);
    return 1;
}

void cMessage::deleteAll() {
    for (MessScript *mess = m_pTop; mess;) {
        mess = deleteWork(mess);
    }
}

void cMessage::closeAll() {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        mess->startClose();
    }
}

int cMessage::searchWorkId(u16 id) const {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        if (mess->m_Id == id) {
            return (int)mess;
        }
    }
    return 0;
}

MessScript *cMessage::searchMessNo(u16 no) {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        if (mess->m_No == no) {
            return mess;
        }
    }
    return 0;
}

int cMessage::closeMessNo(u16 no) {
    MessScript *mess = searchMessNo(no);
    if (mess == 0) {
        return 0;
    }
    mess->startClose();
    return 1;
}

bool cMessage::ckMessage(u16 no) {
    return searchMessNo(no) != 0;
}

int cMessage::getWorkNum(u8 group) {
    int num = 0;
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        if (mess->m_Group == group) {
            num++;
        }
    }
    return num;
}

void cMessage::closeGroup(u8 group) {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        if (mess->m_Group == group) {
            mess->startClose();
        }
    }
}

MessScript *cMessage::newWork(s16 priority) {
    MessScript *mess = m_pFree;
    if (mess == 0) {
        return 0;
    }
    m_pFree = mess->unlink();
    mess->clear();
    MessScript *prev = 0;
    MessScript *next;
    for (next = m_pTop; next; next = next->m_pNext) {
        if (priority >= next->m_Priority) {
            break;
        }
        prev = next;
    }
    m_NextId++;
    if (m_NextId == MESS_NONE) {
        m_NextId = 0;
    }
    mess->link(prev, next, priority, m_NextId);
    if (prev == 0) {
        m_pTop = mess;
    }
    return mess;
}

MessScript *cMessage::deleteWork(MessScript *mess) {
    if (mess->m_pPrev == 0) {
        m_pTop = mess->m_pNext;
    }
    mess->end();
    MessScript *next = mess->unlink();
    mess->link(0, m_pFree, 0, 0);
    m_pFree = mess;
    return next;
}

u8 cMessage::isField0xbf0() {
    return field_0xbf0;
}

void cMessage::clearField0xbf0() {
    field_0xbf0 = 0;
}

void cMessage::move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_MESSAGE) {
        return;
    }
    MessScript *mess = m_pTop;
    while (mess) {
        mess->move();
        if (mess->isEnd()) {
            mess = deleteWork(mess);
        } else {
            mess = mess->m_pNext;
        }
    }
}

void cMessage::draw() {
    for (MessScript *mess = m_pTop; mess; mess = mess->m_pNext) {
        mess->draw();
    }
}
