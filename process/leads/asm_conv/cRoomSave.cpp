#include "cRoomSave.h"
#include "fpu.h"
#include "string.h"

inline void setEm(EM_SAVE *pEm, const EM_SET *pSet) {
    pEm->m_Pos[0] = ftoi(pSet->pos.x * 20.0f);
    pEm->m_Pos[1] = ftoi(pSet->pos.y * 20.0f);
    pEm->m_Pos[2] = ftoi(pSet->pos.z * 20.0f);
    pEm->m_AngY = (s16)(pSet->ang.y * (180.0f / PI));
    pEm->m_Flag = pSet->field_0x20;
    pEm->field_0x0c = pSet->field_0x24;
    pEm->m_AppPattern = pSet->field_0x28;
    pEm->m_Kind = pSet->field_0x29;
    pEm->m_IdLow = pSet->field_0x2a;
    pEm->m_No = pSet->no;
}

void cRoomSave::initEm(u32 num, const EM_SET *pSet) {
    memset(m_pSave->m_Em, 0, sizeof(m_pSave->m_Em));
    setEmNum(num);
    for (u32 i = 0; i < num; i++) {
        setEm(&m_pSave->m_Em[i], &pSet[i]);
    }
}
