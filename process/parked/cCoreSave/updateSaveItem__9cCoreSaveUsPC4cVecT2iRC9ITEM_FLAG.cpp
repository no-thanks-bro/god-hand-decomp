/* 46.4%, 3 runs. the conversion of a float to a whole number stays in one register (cvt.w.s $f0, $f0), ours goes from $f0 to $f1 or $f4. The form for that conversion is under review. The loop has one pointer to the item for all members (m_No at 0x6 of it), ours one for each member. */
#include "cCoreSave.h"

void cCoreSave::updateSaveItem(u16 no, const cVec *pos, const cVec *ang, int dropItem, const ITEM_FLAG &flag) {
    if (Sys.m_Stage == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].m_RoomNo == SAVE_ITEM_FREE) {
            continue;
        }
        if (m_pSave->m_Item[i].m_No == no) {
            m_pSave->m_Item[i].m_Pos[0] = pos->x * ITEM_POS_SCALE;
            m_pSave->m_Item[i].m_Pos[1] = pos->y * ITEM_POS_SCALE;
            m_pSave->m_Item[i].m_Pos[2] = pos->z * ITEM_POS_SCALE;
            m_pSave->m_Item[i].m_AngY = ang->y * (180.0f / PI) * 0.5f;
            m_pSave->m_Item[i].m_DropItem = dropItem;
            m_pSave->m_Item[i].m_Flag = flag;
            return;
        }
    }
}
