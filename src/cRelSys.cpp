#include "cRelSys.h"
#include "cHeap.h"
#include "sndll.h"
#include "include_asm.h"

cRel::cRel() {
    m_pImage = 0;
    m_Linked = 0;
}

INCLUDE_ASM(load__4cRelPc);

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

INCLUDE_ASM(func_002BE6E8);

INCLUDE_ASM(func_002BE708);

void cRelSys::unlinkRoom() {
    unlinkFree(REL_ROOM);
}

unsigned char cRelSys::load(char *path, eRelType type) {
    return m_Rel[type].load(path);
}

INCLUDE_ASM(unlinkFree__7cRelSysQ27cRelSys8eRelType);

unsigned char cRelSys::linkNoAlloc(void *image, const char *path, eRelType type) {
    return m_Rel[type].linkNoAlloc(image);
}

INCLUDE_ASM(unlinkNoFree__7cRelSysQ27cRelSys8eRelType);

INCLUDE_ASM(func_002BE8E8);

INCLUDE_ASM(func_002BE948);
