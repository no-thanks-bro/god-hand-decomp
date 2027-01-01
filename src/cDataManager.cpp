#include <new>
#include "cDataManager.h"
#include "cHeap.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSnd.h"
#include "Sys.h"

static cDataHolder DataHolder[80];
cDataManager g_DataManager(DataHolder, 80);

cDataManager::cDataManager(cDataHolder *pHolder, int num) {
    m_Num = num;
    m_pHolder = pHolder;
}

void cDataManager::systemInit(cHeap *pHeap) {
    int i = m_Num;
    while (i--) {
        m_pHolder[i].systemInit();
    }
    m_pHeap = pHeap;
}

void cDataManager::move() {
    int i = m_Num;
    while (i--) {
        m_pHolder[i].move();
        if (m_pHolder[i].isLinked(cDataHolder::LINK_PARENT)) {
            if (m_pHolder[i].m_State == cDataHolder::STATE_UNLOADED) {
                int id = m_pHolder[i].m_Id;
                m_pHolder[i].unlink(cDataHolder::LINK_PARENT);
                int j = m_Num;
                while (j--) {
                    if (m_pHolder[j].isUsed() && m_pHolder[j].isLinked(id) && m_pHolder[j].unlink(id)) {
                        m_pHolder[j].m_RefNum = 0;
                        m_pHolder[j].release(false);
                    }
                }
            }
        }
    }
}

void *cDataManager::loadWait(eObjId id, cHeap &heap, bool use) {
    int no = getNo(id);
    if (no >= 0) {
        m_pHolder[no].use();
        return m_pHolder[no].m_pData;
    }
    no = getFreeNo();
    if (no < 0) {
        return 0;
    }
    void *pData = m_pHolder[no].load(id, &heap);
    while (!m_pHolder[no].isLoaded()) {
        taskSleep(1);
    }
    if (use) {
        m_pHolder[no].use();
    } else {
        m_pHolder[no].m_RefNum = cDataHolder::REF_LOCKED;
    }
    return pData;
}

bool cDataManager::isLoaded(eObjId id) {
    int no = getNo(id);
    if (no >= 0) {
        return m_pHolder[no].isLoaded();
    }
    return false;
}

void *cDataManager::seeDataAddress(eObjId id) {
    int no = getNo(id);
    if (no >= 0) {
        return m_pHolder[no].m_pData;
    }
    return 0;
}

void *cDataManager::getDataAddress(eObjId id) {
    int no = getNo(id);
    if (no >= 0) {
        m_pHolder[no].use();
        return m_pHolder[no].m_pData;
    }
    return 0;
}

void cDataManager::loadSeWait(eObjId id, eObjId seId, u32 flag) {
    int no = getNo(id);
    if (no < 0) {
        return;
    }
    if (flag & EM_SAVE::KIND_FLAG_OTHER) {
        switch (seId) {
        case OBJ_ID_EM00:
            seId = OBJ_ID_EM27;
            break;
        case OBJ_ID_EM03:
            seId = OBJ_ID_EM2A;
            break;
        case OBJ_ID_EM04:
            seId = OBJ_ID_EM2B;
            break;
        case OBJ_ID_EM1A:
            seId = OBJ_ID_EM2C;
            break;
        case OBJ_ID_EM1D:
            seId = OBJ_ID_EM2E;
            break;
        case OBJ_ID_EM1E:
            seId = OBJ_ID_EM2F;
            break;
        case OBJ_ID_EM1B:
            seId = OBJ_ID_EM2D;
            break;
        case OBJ_ID_EM25:
            seId = OBJ_ID_EM4D;
            break;
        case OBJ_ID_EM40:
            seId = OBJ_ID_EM4A;
            break;
        case OBJ_ID_EM42:
            seId = OBJ_ID_EM43;
            break;
        case OBJ_ID_EM49:
            seId = OBJ_ID_EM4E;
            break;
        }
    }
    if (Sys.m_RoomNo == 0x504 && (seId == OBJ_ID_EM50 || seId == OBJ_ID_EM51)) {
        return;
    }
    m_pHolder[no].loadSe(seId);
    switch (id) {
    case OBJ_ID_EM64:
        m_pHolder[no].loadSe(OBJ_ID_EM63);
        break;
    case OBJ_ID_EM78:
        m_pHolder[no].loadSe(OBJ_ID_EM0F);
        break;
    case OBJ_ID_EM11:
        m_pHolder[no].loadSe(OBJ_ID_EM00);
        m_pHolder[no].loadSe(OBJ_ID_EM03);
        m_pHolder[no].loadSe(OBJ_ID_EM27);
        m_pHolder[no].loadSe(OBJ_ID_EM2A);
        break;
    }
    while (!m_pHolder[no].isLoaded()) {
        taskSleep(1);
    }
}

int cDataManager::remove(eObjId id) {
    int no = getNo(id);
    if (no < 0) {
        return 0;
    }
    m_pHolder[no].systemInit();
    return 1;
}

int cDataManager::setData(eObjId id, void *pData) {
    if (getNo(id) >= 0) {
        remove(id);
    }
    int no = getFreeNo();
    if (no < 0) {
        return 0;
    }
    m_pHolder[no].set(id, pData);
    m_pHolder[no].m_RefNum = cDataHolder::REF_LOCKED;
    return 1;
}

void cDataManager::release(eObjId id, bool force) {
    for (int i = 0; i < m_Num; i++) {
        if (m_pHolder[i].m_Id == id) {
            m_pHolder[i].release(force);
        }
    }
}

int cDataManager::getNo(eObjId id) {
    int i = m_Num;
    while (i--) {
        if (m_pHolder[i].isUsed() && m_pHolder[i].m_Id == id) {
            return i;
        }
    }
    return -1;
}

int cDataManager::getFreeNo() {
    for (int i = 0; i < m_Num; i++) {
        if (!m_pHolder[i].isUsed() && !flagTest(m_pHolder[i].m_Flag, cDataHolder::FLAG_SE_RELEASE)) {
            return i;
        }
    }
    return -1;
}

void cDataManager::clear() {
    int i = m_Num;
    while (i--) {
        m_pHolder[i].clear();
    }
}

int cDataManager::isUnload(eObjId id) {
    int i = m_Num;
    while (i--) {
        if (m_pHolder[i].m_Id == id && m_pHolder[i].m_State != cDataHolder::STATE_UNLOADED) {
            return 0;
        }
    }
    return 1;
}

void cDataHolder::systemInit() {
    m_State = STATE_FREE;
    m_RefNum = 0;
    m_FileNo = -1;
    m_pData = 0;
    m_Flag = 0;
    m_DvdId = DVD_ID_NONE;
    m_Id = ID_NONE;
    m_LinkId[0] = ID_NONE;
    m_LinkId[1] = ID_NONE;
    m_LinkId[2] = ID_NONE;
    m_LinkId[3] = ID_NONE;
    m_SeNum = 0;
    for (int i = 0; i < SE_NUM; i++) {
        m_SeNo[i] = -1;
    }
    m_pHeap = 0;
}

void cDataHolder::use() {
    if (m_RefNum >= 0) {
        m_RefNum++;
    }
    m_State = STATE_USED;
}

void cDataHolder::unuse() {
    if (m_RefNum > 0) {
        m_RefNum--;
    }
    if (m_RefNum == 0) {
        m_State = STATE_UNUSED;
    }
}

bool cDataHolder::isUsed() {
    if (m_RefNum != 0) {
        return true;
    }
    if (flagTest(m_Flag, FLAG_SE_RELEASE)) {
        return false;
    }
    return m_pData != 0;
}

void cDataHolder::move() {
    switch (m_State) {
    case STATE_FREE:
        break;
    case STATE_LOADING:
        isLoaded();
        break;
    case STATE_LOADED:
    case STATE_USED:
    case STATE_UNUSED:
        break;
    case STATE_RELEASE:
        m_State = STATE_RELEASE_2;
        break;
    case STATE_RELEASE_2:
        m_State = STATE_RELEASE_3;
        break;
    case STATE_RELEASE_3:
        checkUnload();
        break;
    case STATE_UNLOADED:
        break;
    }
}

void *cDataHolder::load(eObjId id, cHeap *pHeap) {
    char name[16];
    int fileNo = FileNoFromObjId(id);
    m_pHeap = pHeap;
    FileNameFromObjId(name, id);
    m_DvdId = Dvd.ReadAlloc(name, &m_pData, *m_pHeap, DVD_ID_NONE, 0, 0, 0);
    if (m_DvdId == DVD_ID_NONE) {
        return 0;
    }
    m_FileNo = fileNo;
    m_State = STATE_LOADING;
    m_Flag |= 1 << FLAG_LOADING;
    m_Id = id;
    return m_pData;
}

bool cDataHolder::isLoaded() {
    if (m_Flag & (1 << FLAG_LOADING)) {
        int check = Dvd.Check(m_DvdId);
        if (check == cDvd::CHECK_WAITING) {
            return false;
        }
        switch (check) {
        case cDvd::CHECK_DONE:
            m_Flag &= ~(1 << FLAG_LOADING);
            break;
        case cDvd::CHECK_READING:
            return false;
        }
    }
    if (m_Id != ID_NONE && !isSeLoaded()) {
        return false;
    }
    m_State = STATE_LOADED;
    return true;
}

void cDataHolder::release(bool force) {
    if (force) {
        m_RefNum = 0;
    }
    unuse();
    if (m_RefNum == 0) {
        releaseSe();
        m_State = STATE_RELEASE;
    } else {
        m_State = STATE_USED;
    }
}

bool cDataHolder::checkUnload() {
    if (m_RefNum < 0) {
        return false;
    }
    if (m_RefNum > 0) {
        return true;
    }
    if (flagTest(m_Flag, FLAG_KEEP)) {
        return false;
    }
    if (!isSeReleased()) {
        return false;
    }
    unload();
    return true;
}

void cDataHolder::unload() {
    m_RefNum = 0;
    m_Flag = 0;
    if (m_pData) {
        cHeap::owner(m_pData)->free(m_pData);
    }
    m_pData = 0;
    m_FileNo = -1;
    m_DvdId = DVD_ID_NONE;
    m_SeNum = 0;
    for (int i = 0; i < SE_NUM; i++) {
        Snd.SeDataRelease(m_SeNo[i]);
        m_SeNo[i] = -1;
    }
    m_State = STATE_UNLOADED;
}

void cDataHolder::clear() {
    if (m_RefNum >= 0) {
        unload();
    }
}

void cDataHolder::set(eObjId id, void *pData) {
    m_RefNum = 1;
    m_FileNo = FileNoFromObjId(id);
    m_pData = pData;
    m_Id = id;
    m_State = STATE_LOADED;
}

void cDataHolder::loadSe(eObjId id) {
    if (id >= 0x200 && id < 0x2FF) {
        m_SeNo[m_SeNum] = Snd.SeDataLoad(id);
        if (m_SeNo[m_SeNum] != -1) {
            m_SeNum++;
        }
    }
}

bool cDataHolder::isSeLoaded() {
    for (int i = 0; i < SE_NUM; i++) {
        if (!Snd.SeDataLoadCk(m_SeNo[i])) {
            return false;
        }
    }
    return true;
}

void cDataHolder::releaseSe() {
    for (int i = 0; i < SE_NUM; i++) {
        if (m_SeNo[i] >= 0) {
            m_Flag |= 1 << FLAG_SE_RELEASE;
            Snd.SeDataRelease(m_SeNo[i]);
            m_SeNo[i] = -1;
        }
    }
}

bool cDataHolder::isSeReleased() {
    bool released = true;
    for (int i = 0; i < SE_NUM; i++) {
        if (m_SeNo[i] >= 0) {
            if (Snd.SeDataReleaseCk(m_SeNo[i])) {
                m_SeNo[i] = -1;
                m_Flag &= ~(1 << FLAG_SE_RELEASE);
                released = true;
            } else if (released) {
                released = false;
            }
        }
    }
    return released;
}

bool cDataHolder::isLinked(u32 id) {
    for (u32 i = 0; i < LINK_NUM; i++) {
        if (m_LinkId[i] == id) {
            return true;
        }
    }
    return false;
}

bool cDataHolder::unlink(u32 id) {
    int free = 0;
    int found = 0;
    for (u32 i = 0; i < LINK_NUM; i++) {
        if (m_LinkId[i] == id) {
            m_LinkId[i] = ID_NONE;
            found = 1;
        } else if (m_LinkId[i] == ID_NONE) {
            free++;
        }
    }
    if (free == LINK_NUM - 1 && found) {
        return true;
    }
    return false;
}
