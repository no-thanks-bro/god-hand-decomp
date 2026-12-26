/* 71.4%, 3 runs. Two pointers to the item run through the loop, both at its start (m_No is read at 0x6 of one); ours has the second at m_No itself. Excluded: a pointer variable that is counted up, (m_Item + i)->. Next: an inline of ITEM_SAVE that asks for the number, as in updateSaveItem. */
#include "cCoreSave.h"

void cCoreSave::deleteSaveItem(u16 no) {
    if (Sys.m_Stage == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].m_No == no) {
            m_pSave->m_Item[i].m_RoomNo = SAVE_ITEM_FREE;
            return;
        }
    }
}
