#include <new>
#include "cIDManager.h"
#include "bit.h"
#include "cDvd.h"
#include "stageData.h"
#include "stdio.h"
#include "string.h"
#include "Sys.h"

static cIDManager Manager;
static ID_SYS System;

ID_SYS *IDSys = &System;
cIDManager *IDManager = &Manager;

void cIDManager::systemInit(unsigned int *pFile) {
    memset(m_Record, 0, sizeof(m_Record));
    m_WorkNum = 0;
    m_RecordNum = 0;
    clearData();
    setIDData(ID_DATA_COMMON, pFile);
}

void cIDManager::clearData() {
    memset(m_Data, 0, sizeof(m_Data));
}

void cIDManager::setIDData(eIdData data, unsigned int *pFile) {
    m_Data[data].pGroup = SearchData(pFile, "TBL", 0);
    m_Data[data].pTex = SearchData(pFile, "TBL", 1);
}

u32 *cIDManager::getGroupAddr(eIdData data, unsigned int no) {
    u32 *p;
    if (data == ID_DATA_DEFAULT || no == 0 || (p = m_Data[data].pGroup) == 0 || p[0] < no) {
        return 0;
    }
    return p[no] ? (u32 *)(p[no] + (u32)p) : 0;
}

static inline u32 *getDefaultTex() {
    return (u32 *)(Sys.m_pTex[2] + (u32)Sys.m_pTex);
}

u32 *cIDManager::getTexAddr(eIdData data, unsigned int no) {
    if (data == ID_DATA_DEFAULT) {
        return getDefaultTex();
    }
    if (no == 0) {
        return getDefaultTex();
    }
    u32 *p = m_Data[data].pTex;
    if (!p || p[0] < no) {
        return getDefaultTex();
    }
    return p[no] ? (u32 *)(p[no] + (u32)p) : 0;
}

u32 *cIDManager::getCommonTexAddr(unsigned int no) {
    return getTexAddr(ID_DATA_COMMON, no);
}

cIDWork *cIDManager::allocWork(int num, eIdData data, eIdNo no) {
    if (num == 0) {
        return 0;
    }
    if (WORK_NUM - m_WorkNum < num) {
        return 0;
    }
    cIDWork *pWork = &m_Work[m_WorkNum];
    m_Record[m_RecordNum].used = 1;
    m_Record[m_RecordNum].pWork = pWork;
    m_Record[m_RecordNum].num = num;
    m_Record[m_RecordNum].data = data;
    m_Record[m_RecordNum].no = no;
    m_RecordNum++;
    m_WorkNum += num;
    memset(pWork, 0, num * sizeof(cIDWork));
    return pWork;
}

int cIDManager::releaseWork(cIDWork *pWork, eIdData data, eIdNo) {
    if (m_WorkNum == 0) {
        return 0;
    }
    if (m_Record[m_RecordNum - 1].data != data) {
        return 0;
    }
    int num = m_Record[m_RecordNum - 1].num;
    if (&m_Work[m_WorkNum - num] != pWork) {
        return 0;
    }
    m_RecordNum--;
    num = m_Record[m_RecordNum].num;
    m_WorkNum -= num;
    return 1;
}

int cIDManager::getLocalFileName(char *path, char *name, signed char language) {
    char file[128] = "";
    if (language == -1) {
        language = Sys.m_Language;
    }
    switch (language) {
    case cSys::LANGUAGE_JP:
        sprintf(file, "id/%s.idd", name);
        break;
    case cSys::LANGUAGE_US:
        sprintf(file, "id/local/US/%s_US.idd", name);
        break;
    case cSys::LANGUAGE_EN:
        sprintf(file, "id/local/EN/%s_EN.idd", name);
        break;
    case cSys::LANGUAGE_FR:
        sprintf(file, "id/local/FR/%s_FR.idd", name);
        break;
    case cSys::LANGUAGE_GE:
        sprintf(file, "id/local/GE/%s_GE.idd", name);
        break;
    case cSys::LANGUAGE_IT:
        sprintf(file, "id/local/IT/%s_IT.idd", name);
        break;
    case cSys::LANGUAGE_SP:
        sprintf(file, "id/local/SP/%s_SP.idd", name);
        break;
    }
    if (Dvd.FileExist(file)) {
        strcpy(path, file);
        return 1;
    }
    sprintf(file, "id/%s.idd", name);
    strcpy(path, file);
    return 0;
}

int cIDManager::releaseRoom() {
    enum {
        FOUND_OTHER = 0,         /* bits of flag */
        FOUND_COMMON_BEHIND = 1, /* nothing can be given back */
        FOUND_BOTH = 1 << FOUND_OTHER | 1 << FOUND_COMMON_BEHIND
    };
    if (m_WorkNum == 0) {
        return 0;
    }
    u32 last = 0;
    u32 flag = 0;
    int num = 0;
    for (u32 i = 0; i < m_RecordNum; i++) {
        if (m_Record[i].data == ID_DATA_COMMON) {
            num += m_Record[i].num;
            last = i;
            if (flag & (1 << FOUND_OTHER)) {
                bitOn(flag, FOUND_COMMON_BEHIND);
            }
        } else {
            bitOn(flag, FOUND_OTHER);
        }
    }
    if ((flag & FOUND_BOTH) == FOUND_BOTH) {
        return 0;
    }
    m_RecordNum = last + 1;
    m_WorkNum = num;
    return 1;
}
