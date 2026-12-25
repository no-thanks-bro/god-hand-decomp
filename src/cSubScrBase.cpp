#include <new>
#include "cSubScrBase.h"
#include "memory.h"
#include "cIDManager.h"
#include "Sys.h"

void cSubScrBase::init() {
    m_NextId = SUB_SCR_NONE;
    m_Locked = 0;
    m_Hidden = 0;
    m_pData = 0;
    m_Mode = 0;
    m_Cursor = 0;
    m_Cursor2 = 0;
    m_Cursor3 = 0;
    m_Unknown5D = 0;
}

void *cSubScrBase::load(char *name) {
    if (m_pData == 0) {
        char path[64];
        IDManager->getLocalFileName(path, name, -1);
        m_DvdId = Dvd.ReadAlloc(path, &m_pData, SubScrHeap, DVD_ID_NONE, 0, 0, 0);
        Dvd.CheckWait(m_DvdId);
    }
    return m_pData;
}

void cSubScrBase::release() {
    SubScrHeap.clear();
    m_NextId = SUB_SCR_NONE;
    m_Mode = 0;
    m_pData = 0;
}

void cSubScrBase::open() {
    m_StopFlag = Sys.m_StopFlag[0];
    m_StopFlag2 = Sys.m_StopFlag2;
}

void cSubScrBase::close() {
    Sys.m_StopFlag[0] = m_StopFlag;
    Sys.m_StopFlag2 = m_StopFlag2;
}

void cSubScrBase::move() {
}

void cSubScrBase::trans() {
}

void cSubScrBase::control() {
}
