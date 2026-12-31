#include "objCock.h"
#include "include_asm.h"
#include "Sys.h"
#include "cParts.h"
#include "mtx.h"

objCock::objCock() {}

objCock::~objCock() {}

int objCock::Initialize() {
    field_0x4d4 = 0;
    m_Rno0 = 0;
    m_Rno1 = 0;
    m_Rno2 = 0;
    m_Rno3 = 0;
    m_pParent = 0;
    m_ModelFlag |= 0x80000;
    return 1;
}

void objCock::Move() {
    switch (m_Rno0) {
    case 0:
        break;
    case 1:
        m_Rno0++;
        m_Timer = 300;
        m_pPos->x = 0.0f;
        m_pPos->y = 0.0f;
        m_pPos->z = -150.0f;
        m_RotAdd.x = -180.0f;
        m_RotAdd.y = -30.0f;
        m_RotAdd.z = 0.0f;
    case 2:
        if (--m_Timer == -1) {
            m_Rno0 = 3;
            m_ModelFlag |= 2;
        }
        break;
    case 3:
        m_Rno0 = 4;
        m_ModelFlag |= 2;
        break;
    case 4:
        break;
    }
    if (m_pParent) {
        copyParts(m_pParent);
        calcPartsNoBlend();

        struct {
            int no;
            u8 field_0x04[0x2C];
            u64 test;
            u8 field_0x38[0x18];
        } packet;
        f32 pos[4][4];
        packet.no = 0x20;
        packet.test = 0x32001;
        pos[0][0] = 0.0f;
        pos[0][1] = 0.0f;
        pos[0][2] = 0.0f;
        pos[0][3] = 1.0f;
        pos[1][0] = 128.0f;
        pos[1][1] = 0.0f;
        pos[1][2] = 0.0f;
        pos[1][3] = 1.0f;
        pos[2][0] = 0.0f;
        pos[2][1] = 224.0f;
        pos[2][2] = 0.0f;
        pos[2][3] = 1.0f;
        pos[3][0] = 128.0f;
        pos[3][1] = 224.0f;
        pos[3][2] = 0.0f;
        pos[3][3] = 1.0f;
    }
}

bool objCock::isClip() const {
    if (m_ModelFlag & 2) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void objCock::copyParts(cModel *from) {
    cParts *src = from->m_pNext;
    cParts *parts = m_pNext;
    for (int i = 0; i < m_PartsNum; i++) {
        MtxCopy(parts->m_LocalMtx, src->m_LocalMtx);
        parts->m_PartsFlag |= 1 << cParts::PARTS_NO_CALC_LOCAL;
        parts = parts->m_pNext;
        src = src->m_pNext;
    }
}
