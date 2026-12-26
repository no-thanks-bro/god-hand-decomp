/* 69.8%, 3 runs. The loop keeps only the upper half of the address of Sys ($s4) and adds the lower half each time; ours keeps the whole address. Excluded: (m_Item + i)->. Next: an inline that gives the room number. */
#include "cCoreSave.h"

void cCoreSave::createSaveItem() {
    if (Sys.m_Stage == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].m_RoomNo != Sys.m_RoomNo) {
            continue;
        }
        cOmItem *pItem = (cOmItem *)CreateObj((eObjId)m_pSave->m_Item[i].m_ObjId, OBJ_ID_NONE);
        if (!pItem) {
            continue;
        }
        pItem->m_ItemNo = m_pSave->m_Item[i].m_No;
        pItem->Initialize();
        pItem->m_DropItem = m_pSave->m_Item[i].m_DropItem;
        pItem->m_pPos->x = m_pSave->m_Item[i].m_Pos[0] * ITEM_POS_UNIT;
        pItem->m_pPos->y = m_pSave->m_Item[i].m_Pos[1] * ITEM_POS_UNIT;
        pItem->m_pPos->z = m_pSave->m_Item[i].m_Pos[2] * ITEM_POS_UNIT;
        pItem->m_Rot.y = m_pSave->m_Item[i].m_AngY * 2.0f * (PI / 180.0f);
        pItem->m_ItemFlag = m_pSave->m_Item[i].m_Flag;
    }
}
