#include <new>
#include "cDvd.h"
#include "cDir.h"
#include "cTaskManager.h"
#include "include_asm.h"
#include "libcdvd.h"
#include "memory.h"
#include "string.h"

#define SECTOR_SIZE 2048
#define SECTORS(size) (((size) + SECTOR_SIZE - 1) / SECTOR_SIZE)

enum {
    PARTITION_DATA = 0, /* data.afs */
    ERROR_TIME = 90
};

cDvd Dvd;

cDvd::cDvd() {
}

void cDvd::Init() {
    for (int i = 0; i < REQUEST_NUM; i++) {
        Clear(&m_Request[i]);
    }
    m_LastId = 0;
    m_Step = STEP_IDLE;
    m_pReading = 0;
}

void cDvd::Move() {
    switch (m_Step) {
    case STEP_START:
        Start();
        break;
    case STEP_READ:
        Reading();
        break;
    case STEP_IDLE:
    default:
        Idle();
        break;
    }
}

eDvdId cDvd::Read(const char *path, void *buf, eDvdId id, unsigned int size, unsigned int offset, unsigned int priority) {
    if ((u32)buf & 0x3F) {
        buf = (void *)(((u32)buf + 0x3F) & ~0x3F);
    }
    REQUEST *p = GetFree();
    if (!p) {
        return DVD_ID_NONE;
    }
    p->fileNo = Dir.getFileNo(path, &p->fileSize, p->path);
    p->pHeap = 0;
    p->sectors = SECTORS(p->fileSize);
    if (p->fileNo < 0) {
        return DVD_ID_NONE;
    }
    p->used = 1;
    if (id == DVD_ID_NONE) {
        p->id = NewId();
    } else {
        p->id = id;
    }
    p->pData = buf;
    p->priority = priority;
    p->offset = offset;
    if (size) {
        p->sectors = SECTORS(size);
    }
    if (!m_pReading) {
        Start();
    }
    return p->id;
}

eDvdId cDvd::ReadAlloc(const char *path, void **data, cHeap &heap, eDvdId id, unsigned int size, unsigned int offset, unsigned int priority) {
    *data = 0;
    REQUEST *p = GetFree();
    if (!p) {
        return DVD_ID_NONE;
    }
    p->fileNo = Dir.getFileNo(path, &p->fileSize, p->path);
    p->pHeap = &heap;
    p->sectors = SECTORS(p->fileSize);
    if (p->fileNo < 0) {
        return DVD_ID_NONE;
    }
    p->used = 1;
    if (id == DVD_ID_NONE) {
        p->id = NewId();
    } else {
        p->id = id;
    }
    p->pData = 0;
    p->priority = priority;
    p->offset = offset;
    if (size) {
        p->sectors = SECTORS(size);
    }
    p->pData = _MemoryAlloc(p->sectors * SECTOR_SIZE, 128, heap);
    if (!p->pData) {
        Clear(p);
        return DVD_ID_NONE;
    }
    *data = p->pData;
    if (!m_pReading) {
        Start();
    }
    return p->id;
}

eDvdId cDvd::ReadAllocSize(const char *path, void **data, cHeap &heap, eDvdId id, unsigned int *pSize, unsigned int offset, unsigned int priority) {
    *data = 0;
    REQUEST *p = GetFree();
    if (!p) {
        return DVD_ID_NONE;
    }
    p->fileNo = Dir.getFileNo(path, &p->fileSize, p->path);
    p->pHeap = &heap;
    p->sectors = SECTORS(p->fileSize);
    if (p->fileNo < 0) {
        return DVD_ID_NONE;
    }
    p->used = 1;
    if (id == DVD_ID_NONE) {
        p->id = NewId();
    } else {
        p->id = id;
    }
    p->pData = 0;
    p->priority = priority;
    p->offset = offset;
    p->pData = _MemoryAlloc(p->sectors * SECTOR_SIZE, 128, heap);
    if (!p->pData) {
        Clear(p);
        return DVD_ID_NONE;
    }
    if (pSize) {
        *pSize = p->sectors * SECTOR_SIZE;
    }
    *data = p->pData;
    if (!m_pReading) {
        Start();
    }
    return p->id;
}

int cDvd::Cancel(eDvdId id) {
    int found = 0;
    if (!m_pReading) {
        return 0;
    }
    if (m_pReading->id == id) {
        if (m_pReading->adxf) {
            ADXF_StopNw(m_pReading->adxf);
            End();
        }
        m_pReading = 0;
        Start();
        found = 1;
    } else {
        for (int i = 0; i < REQUEST_NUM; i++) {
            if (m_Request[i].id == id) {
                Clear(&m_Request[i]);
                found = 1;
            }
        }
    }
    return found;
}

void cDvd::CancelAll() {
    if (m_pReading) {
        if (m_pReading->adxf) {
            ADXF_StopNw(m_pReading->adxf);
            End();
        }
        m_pReading = 0;
    }
    for (int i = 0; i < REQUEST_NUM; i++) {
        Clear(&m_Request[i]);
    }
    m_Step = STEP_IDLE;
}

int cDvd::Check(eDvdId id) {
    if (id == DVD_ID_NONE) {
        return CHECK_DONE;
    }
    if (m_pReading && m_pReading->id == id) {
        return CHECK_READING;
    }
    for (int i = 0; i < REQUEST_NUM; i++) {
        if (m_Request[i].used && m_Request[i].id == id) {
            return CHECK_WAITING;
        }
    }
    return CHECK_DONE;
}

void cDvd::CheckSleep(eDvdId id) {
    while (Check(id)) {
        taskSleep(1);
    }
    taskSleep(1);
}

void cDvd::CheckWait(eDvdId id) {
    while (Check(id)) {
        Move();
    }
}

void cDvd::WaitReading() {
    while (m_pReading) {
        Move();
    }
}

bool cDvd::FileExist(const char *path) {
    return Dir.search(path) != 0;
}

void cDvd::Clear(REQUEST *p) {
    memset(p, 0, sizeof(REQUEST));
}

void cDvd::Idle() {
    for (int i = 0; i < REQUEST_NUM; i++) {
        if (m_Request[i].used) {
            m_Step = STEP_START;
            break;
        }
    }
}

/* Moves the requests to the front, sorts them and begins with the first one. */
void cDvd::Start() {
    int i;
    int j;
    for (i = 0; i < REQUEST_NUM; i++) {
        if (!m_Request[i].used) {
            for (j = i + 1; j < REQUEST_NUM; j++) {
                if (m_Request[j].used) {
                    m_Request[i] = m_Request[j];
                    Clear(&m_Request[j]);
                    break;
                }
            }
            if (j == REQUEST_NUM) {
                break;
            }
        }
    }
    for (i = 0; i < REQUEST_NUM - 1 && m_Request[i].used; i++) {
        REQUEST *p = &m_Request[i];
        for (j = i + 1; j < REQUEST_NUM; j++) {
            if (m_Request[j].used && p->priority < m_Request[j].priority) {
                p = &m_Request[j];
            }
        }
        if (&m_Request[i] != p) {
            REQUEST tmp = m_Request[i];
            m_Request[i] = *p;
            *p = tmp;
        }
    }
    if (m_Request[0].used) {
        m_pReading = m_Request;
        Open(m_Request);
        m_Step = STEP_READ;
    } else {
        m_Step = STEP_IDLE;
    }
}

void cDvd::Reading() {
    switch (GetStat()) {
    case ADXF_STAT_STOP:
    case ADXF_STAT_READEND:
        End();
        m_Step = STEP_START;
        Start();
        break;
    case ADXF_STAT_READING:
        break;
    }
}

eDvdId cDvd::NewId() {
    if (++m_LastId == DVD_ID_NONE) {
        m_LastId = 1;
    }
    return (eDvdId)m_LastId;
}

cDvd::REQUEST *cDvd::GetFree() {
    int i;
    for (i = 0; i < REQUEST_NUM; i++) {
        if (!m_Request[i].used) {
            return &m_Request[i];
        }
    }
    WaitReading();
    for (i = 0; i < REQUEST_NUM; i++) {
        if (!m_Request[i].used) {
            return &m_Request[i];
        }
    }
    return 0;
}

void cDvd::Open(REQUEST *p) {
    p->adxf = ADXF_OpenAfs(PARTITION_DATA, p->fileNo);
    if (!p->adxf) {
        memset(m_pReading, 0, sizeof(REQUEST));
        m_pReading = 0;
        m_Step = STEP_START;
        Start();
        return;
    }
    if (p->offset) {
        ADXF_Seek(p->adxf, p->offset, ADXF_SEEK_SET);
    }
    ADXF_ReadNw(p->adxf, p->sectors, p->pData);
}

int cDvd::GetStat() {
    return ADXF_GetStat(m_pReading->adxf);
}

void cDvd::End() {
    if (m_pReading) {
        ADXF_Close(m_pReading->adxf);
        m_pReading->adxf = 0;
        if (m_pReading->pHeap) {
            m_pReading->pHeap->shrink(m_pReading->pData, m_pReading->fileSize);
        }
        memset(m_pReading, 0, sizeof(REQUEST));
        m_pReading = 0;
    }
}

u8 cDvd::CheckDisc() {
    if (func_00329298() == 1) {
        m_DiscError = 1;
        m_ErrorTime = ERROR_TIME;
    } else if (m_DiscError == 1 && IsDriveReady() == 1 && !m_pReading && !IsWrongDisc()) {
        if (m_ErrorTime == 0) {
            m_DiscError = 0;
        } else {
            m_ErrorTime--;
        }
    }
    return m_DiscError;
}

u8 cDvd::IsDiscError() {
    return m_DiscError;
}

int cDvd::IsWrongDisc() {
    if (sceCdGetDiskType() != SCECdPS2DVD) {
        return 1;
    }
    ADXF adxf = ADXF_Open("SLUS_215.03", 0);
    if (!adxf) {
        return 1;
    }
    ADXF_Close(adxf);
    return 0;
}

int cDvd::IsDriveReady() {
    return sceCdDiskReady(1) == SCECdComplete;
}
