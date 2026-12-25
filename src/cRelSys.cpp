#include <new>
#include "cRelSys.h"
#include "cDvd.h"
#include "cScenario.h"
#include "memory.h"
#include "sndll.h"
#include "Sys.h"
#include "stdio.h"

cRelSys RelSys;

enum {
    STAGE_TOOL = 0xF /* the modules of this one are kept apart */
};

cRel::cRel() {
    m_pImage = 0;
    m_Linked = 0;
}

unsigned char cRel::load(char *path) {
    Dvd.CheckSleep(Dvd.ReadAlloc(path, &m_pImage, RoomHeap, DVD_ID_NONE, 0, 0, 0));
    m_Linked = link();
    if (!m_Linked) {
        if (m_pImage) {
            cHeap::owner(m_pImage)->free(m_pImage);
        }
        m_pImage = 0;
    }
    return m_Linked;
}

void cRel::unlinkFree() {
    unlink();
    if (m_pImage) {
        cHeap::owner(m_pImage)->free(m_pImage);
    }
    m_Linked = 0;
    m_pImage = 0;
}

unsigned char cRel::linkNoAlloc(void *image) {
    m_pImage = image;
    m_Linked = link();
    if (!m_Linked) {
        m_pImage = 0;
    }
    return m_Linked;
}

void cRel::unlinkNoFree() {
    unlink();
    m_Linked = 0;
    m_pImage = 0;
}

unsigned char cRel::link() {
    return snDllLoaded(m_pImage, 0) == 0;
}

void cRel::unlink() {
    snDllUnload(m_pImage);
}

void cRelSys::init() {
    snInitDllSystem(0);
}

void cRelSys::loadRoom(unsigned short room) {
    SCE_ROOM_DATA *pData = Sce()->getRoomData(room);
    if (pData && pData->hasModule == 1) {
        int stage = room >> 8;
        int no = room & 0xFF;
        if (stage == 0) {
            switch (no) {
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x43:
            case 0x44:
            case 0x45:
            case 0x4C:
            case 0x4D:
                no = 0x40;
                break;
            }
        }
        char path[64];
        if (Sys.m_Flag58c[1] & cSys::FLAG58C_HOST_DLL) {
            if (stage == STAGE_TOOL) {
                sprintf(path, "host0:d:/godhand/localdll/dlltool/Release/r%x%02x.rel", stage, no);
            } else {
                sprintf(path, "host0:d:/godhand/localdll/dll/Release/r%x%02x.rel", stage, no);
            }
        } else {
            if (stage == STAGE_TOOL) {
                sprintf(path, "dlltool/Release/r%x%02x.rel", stage, no);
            } else {
                sprintf(path, "dll/Release/r%x%02x.rel", stage, no);
            }
        }
        load(path, REL_ROOM);
    }
}

void cRelSys::unlinkRoom() {
    unlinkFree(REL_ROOM);
}

unsigned char cRelSys::load(char *path, eRelType type) {
    return m_Rel[type].load(path);
}

void cRelSys::unlinkFree(eRelType type) {
    if (m_Rel[type].isLinked() == 1) {
        m_Rel[type].unlinkFree();
    }
}

unsigned char cRelSys::linkNoAlloc(void *image, const char *path, eRelType type) {
    return m_Rel[type].linkNoAlloc(image);
}

void cRelSys::unlinkNoFree(eRelType type) {
    if (m_Rel[type].isLinked() == 1) {
        m_Rel[type].unlinkNoFree();
    }
}
