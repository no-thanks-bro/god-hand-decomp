#include <new>
#include "cDir.h"
#include "adxf.h"
#include "ctype.h"
#include "include_asm.h"
#include "libgraph.h"
#include "memory.h"
#include "string.h"

#define FILE_NUM 3072

cDir Dir __attribute__((aligned(64)));
static u32 PtInfo[FILE_NUM] __attribute__((aligned(64)));

cDir::cDir() {
    m_pEntry = 0;
    m_Unknown8 = 0;
    m_pName = 0;
    m_Unknown14 = 0;
    m_Num = FILE_NUM;
    memset(PtInfo, 0, sizeof(PtInfo));
}

INCLUDE_ASM(init__4cDir);

int cDir::getFileNo(const char *path, u32 *pSize, char *) {
    if (pSize != 0) {
        *pSize = 0;
    }
    ENTRY *p = search(path);
    if (p == 0) {
        return -1;
    }
    if (pSize != 0) {
        *pSize = getSize(p);
    }
    return p->no;
}

u32 cDir::getFileSize(const char *path) {
    ENTRY *p = search(path);
    if (p == 0) {
        return 0;
    }
    return getSize(p);
}

cDir::ENTRY *cDir::search(const char *path) {
    char name[64];
    if (m_pEntry != 0) {
        char *s = name;
        strcpy(name, path);
        for (; *s != 0; s++) {
            if (*s == '/') {
                *s = '\\';
            }
            *s = tolower(*s);
        }
        ENTRY *p = m_pEntry;
        for (char *token = strtok(name, "\\\n"); token != 0; token = strtok(0, "\\\n")) {
            while (p->type != ENTRY_DIR_END) {
                if (p->type == ENTRY_FILE) {
                    if (strcmp(p->pName, token) == 0) {
                        return p;
                    }
                } else if (p->type == ENTRY_DIR) {
                    if (strcmp(p->pName, token) == 0 || strcmp(m_Config, token) == 0) {
                        p = p->pChild;
                        break;
                    }
                }
                p++;
            }
            if (p->type == ENTRY_END) {
                break;
            }
        }
    }
    return 0;
}

void cDir::loadPartition(const char *fname) {
    if (ADXF_LoadPartitionNw(0, fname, 0, PtInfo) == 0) {
        m_Loading = 1;
        while (ADXF_GetPtStat(0) != ADXF_STAT_READEND) {
            sceGsSyncV(0);
        }
        m_Loading = 0;
    }
}

void *cDir::loadFile(const char *fname) {
    ADXF adxf = ADXF_Open(fname, 0);
    int sectors = ADXF_GetFsizeSct(adxf);
    void *p = _MemoryAlloc(sectors * 2048, 64, SystemHeap);
    ADXF_ReadNw(adxf, sectors, p);
    while (ADXF_GetStat(adxf) != ADXF_STAT_READEND) {
        sceGsSyncV(0);
    }
    return p;
}

void cDir::read(const char *path, void *buf) {
    u32 size;
    int no = Dir.getFileNo(path, &size, 0);
    if (no >= 0) {
        ADXF adxf = ADXF_OpenAfs(0, no);
        ADXF_ReadNw(adxf, size, buf);
        while (ADXF_GetStat(adxf) != ADXF_STAT_READEND) {
            sceGsSyncV(0);
        }
        ADXF_Close(adxf);
    }
}

u32 cDir::getSize(ENTRY *p) {
    return (p->sizeLow + (p->sizeHigh << 16)) * 16;
}

