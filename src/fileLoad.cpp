#include <new>
#include "cDir.h"
#include "adxf.h"
#include "ctype.h"
#include "libgraph.h"
#include "memory.h"
#include "sifdev.h"
#include "stdio.h"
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

int cDir::init(const char *path) {
    HEADER header;
    int size = sizeof(header);
    int i;
    memset(m_Config, 0, sizeof(m_Config));
    strcpy(m_Config, "Release");
    char *src = getConfig();
    char *dst = getConfig();
    for (i = 0; dst[i] != 0; i++, src = getConfig()) {
        dst[i] = tolower(src[i]);
    }
    i = 0;
    loadPartition("_DATA.AFS");
    m_pName = (char *)loadFile("GodHand.fst");
    memcpy(&header, m_pName, size);
    m_pEntry = (ENTRY *)(m_pName + header.entryOffset);
    m_pName += header.nameOffset;
    ENTRY *p = m_pEntry;
    for (; i < m_Num; i++, p++) {
        if (p->type == ENTRY_DIR && p->pChild != 0) {
            p->pChild = (ENTRY *)((u32)p->pChild + (u32)m_pEntry);
        }
        p->pName += (u32)m_pName;
    }
    return 1;
}

/* Reads an entry of a directory on the computer of the programmers.
   GUESS: nothing calls this function, all that is left of it in the game are its text and the size of its frame */
void cDir::readHost(const char *path) {
    sce_dirent entry;
    int ret = sceDread(sceDopen(path), &entry);
    if (ret <= 0) {
        printf("cDir::sceDread End code[%d]\n", ret);
    }
}

/* Adds a file to the list of a directory; that of the modules becomes the one of the tools.
   GUESS: nothing calls this function, all that is left of it in the game are its texts */
void cDir::addHostFile(char *list, const char *path, const char *name) {
    if (strcmp(path, "host0:d:/GodHand/data/dll") == 0) {
        path = "host0:d:/GodHand/data/dlltool";
    }
    if (strcmp(name, "data.afs") != 0) {
        sprintf(list, "%s/%s", path, name);
        strcat(list, "\\\n");
    }
}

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

