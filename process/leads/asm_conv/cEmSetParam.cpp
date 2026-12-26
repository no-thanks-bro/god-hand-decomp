#include "cEmSetParam.h"
#include "cRoomSave.h"
#include "fpu.h"
#include "objId.h"

void cEmSetParam::updateSetDataPos(u32 no, const cVec &pos) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        pSave->m_Pos[0] = ftoi(pos.x * 20.0f);
        pSave->m_Pos[1] = ftoi(pos.y * 20.0f);
        pSave->m_Pos[2] = ftoi(pos.z * 20.0f);
    }
}

cVec cEmSetParam::getSetDataPos(u32 no) {
    EM_SAVE *pSave = g_RoomSave.searchEm(no);
    if (pSave) {
        cVec pos(itof(pSave->m_Pos[0]) * 0.05f, itof(pSave->m_Pos[1]) * 0.05f, itof(pSave->m_Pos[2]) * 0.05f);
        return pos;
    }
    return ZeroVec;
}
