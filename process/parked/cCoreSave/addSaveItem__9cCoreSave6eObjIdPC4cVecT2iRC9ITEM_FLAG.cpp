/* 50.9%, 3 runs. the conversion of a float to a whole number stays in one register (cvt.w.s $f0, $f0), ours goes from $f0 to $f1 or $f4. The form for that conversion is under review. */
#include "cCoreSave.h"

int cCoreSave::addSaveItem(eObjId id, const cVec *pos, const cVec *ang, int dropItem, const ITEM_FLAG &flag) {
    if (!m_pSave) {
        return 0;
    }
    if (Sys.m_Stage == 0) {
        return 0;
    }
    u32 i;
    for (i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].m_RoomNo == SAVE_ITEM_FREE) {
            u16 no = m_pSave->m_ItemNo++;
            m_pSave->m_Item[i].m_No = no;
            m_pSave->m_Item[i].m_RoomNo = Sys.m_RoomNo;
            m_pSave->m_Item[i].m_ObjId = id;
            m_pSave->m_Item[i].m_Pos[0] = pos->x * ITEM_POS_SCALE;
            m_pSave->m_Item[i].m_Pos[1] = pos->y * ITEM_POS_SCALE;
            m_pSave->m_Item[i].m_Pos[2] = pos->z * ITEM_POS_SCALE;
            m_pSave->m_Item[i].m_AngY = ang->y * (180.0f / PI) * 0.5f;
            m_pSave->m_Item[i].m_DropItem = dropItem;
            m_pSave->m_Item[i].m_Flag = flag;
            return no;
        }
    }
    /* all are used: the oldest one goes */
    u32 oldNo = m_pSave->m_ItemNo;
    u32 old = 0;
    for (i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].m_No < oldNo) {
            oldNo = m_pSave->m_Item[i].m_No;
            old = i;
        }
    }
    m_pSave->m_Item[old].m_RoomNo = SAVE_ITEM_FREE;
    int no = addSaveItem(id, pos, ang, dropItem, flag);
    return no;
}
