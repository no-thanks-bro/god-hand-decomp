/* 58.5%, 3 runs. the conversion of a float to a whole number stays in one register (cvt.w.s $f0, $f0), ours goes from $f0 to $f1 or $f4. The form for that conversion is under review. m_pSave is loaded again for each of the three coordinates that are read (ours once), and pos = mtx * pos has one copy more on the stack (0x10). */
#include "cCoreSave.h"

void cCoreSave::translateSaveItem(u16 roomTo, u16 roomFrom, const cMatrix &mtx) {
    if (Sys.m_Stage == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].m_RoomNo == roomFrom) {
            m_pSave->m_Item[i].m_RoomNo = roomTo;
            cVec pos(m_pSave->m_Item[i].m_Pos[0] * ITEM_POS_UNIT, m_pSave->m_Item[i].m_Pos[1] * ITEM_POS_UNIT,
                     m_pSave->m_Item[i].m_Pos[2] * ITEM_POS_UNIT);
            pos = mtx * pos;
            m_pSave->m_Item[i].m_Pos[0] = pos.x * ITEM_POS_SCALE;
            m_pSave->m_Item[i].m_Pos[1] = pos.y * ITEM_POS_SCALE;
            m_pSave->m_Item[i].m_Pos[2] = pos.z * ITEM_POS_SCALE;
        }
    }
}
