#include "cOtManager.h"
#include "cCamera.h"
#include "eekernel.h"
#include "eeregs.h"
#include "fpu.h"
#include "libgraph.h"
#include "libvu0.h"
#include "string.h"
#include "Sys.h"

cOtManager OtManager;

void cOtManager::init() {
    for (int i = 0; i < 2; i++) {
        m_Ot0[i].alloc(2);
        m_Ot1[i].alloc(0x10);
        m_Ot3[i].alloc(6);
        m_Ot2[i].alloc(0x400);
        m_Ot4[i].alloc(0xD);
        m_Ot5[i].alloc(0x400);
        m_Ot6[i].alloc(9);
        m_Ot7[i].alloc(2);
        m_Ot8[i].alloc(3);
        m_Ot9[i].alloc(2);
    }
    m_Shift = 0;
    memset(m_pOt, 0, sizeof(m_pOt));
    setOt(0, m_Ot0);
    setOt(1, m_Ot1);
    setOt(3, m_Ot3);
    setOt(2, m_Ot2);
    setOt(4, m_Ot4);
    setOt(5, m_Ot5);
    setOt(6, m_Ot6);
    setOt(7, m_Ot7);
    setOt(8, m_Ot8);
    setOt(9, m_Ot9);
    clearOt(10);
}

void cOtManager::setOt(int type, cOt *ot) {
    m_pOt[type][0] = &ot[0];
    m_pOt[type][1] = &ot[1];
}

void cOtManager::clearOt(int type) {
    m_pOt[type][0] = NULL;
    m_pOt[type][1] = NULL;
}

void cOtManager::reset() {
    int no = Sys.m_FrameNo & 1;
    m_Ot0[no].clear();
    m_Ot1[no].clear();
    m_Ot3[no].clear();
    m_Ot2[no].clear();
    m_Ot4[no].clear();
    m_Ot5[no].clear();
    m_Ot6[no].clear();
    m_Ot7[no].clear();
    m_Ot8[no].clear();
    if (!(Sys.m_Flag584 & cSys::FLAG584_NO_SCENE)) {
        m_Ot0[no].link(&m_Ot1[no]);
        m_Ot1[no].link(&m_Ot2[no]);
        m_Ot2[no].link(&m_Ot3[no]);
        m_Ot3[no].link(&m_Ot4[no]);
        m_Ot4[no].link(&m_Ot5[no]);
        m_Ot5[no].link(&m_Ot6[no]);
        m_Ot6[no].link(&m_Ot7[no]);
        m_Ot7[no].link(&m_Ot8[no]);
    } else {
        m_Ot0[no].link(&m_Ot4[no]);
        m_Ot4[no].link(&m_Ot5[no]);
        m_Ot5[no].link(&m_Ot6[no]);
        m_Ot6[no].link(&m_Ot7[no]);
        m_Ot7[no].link(&m_Ot8[no]);
    }
    if (Sys.isType578()) {
        m_Ot9[no].clear();
        m_Ot8[no].link(&m_Ot9[no]);
    }
}

void cOtManager::send() {
    int no = Sys.m_FrameNo & 1;
    if (Sys.m_Flag584 & cSys::FLAG584_INTERRUPT) {
        iFlushCache(WRITEBACK_DCACHE);
    } else {
        FlushCache(WRITEBACK_DCACHE);
    }
    sceGsSyncPath(0, 0);
    *D_STAT = 2;
    *D_PCR = 2;
    *D1_QWC = 0;
    *D1_TADR = (u32)(m_Ot0 + no)->m_pTag;
    *D1_CHCR = 0x45;
    *D1_CHCR = 0x145;
}

void cOtManager::add(eOtType type, u32 no, void *packet) {
    if (type < OT_NUM) {
        m_pOt[type][Sys.m_FrameNo & 1]->add(no, packet, packet);
    }
}

void cOtManager::add(eOtType type, u32 no, void *first, void *last) {
    if (type < OT_NUM) {
        if (last == NULL) {
            last = first;
        }
        m_pOt[type][Sys.m_FrameNo & 1]->add(no, first, last);
    }
}

inline u32 toNo(f32 z) {
    if (z < 0.0f) {
        return 0;
    }
    return ftoi(z);
}

u32 cOtManager::getNo(const cVec &pos) {
    f32 v[4] __attribute__((aligned(16)));
    sceVu0ApplyMatrix(v, CamWork()->m_ScreenMtx, pos.v);
    return toNo(v[3] * 10.0f) >> m_Shift;
}
