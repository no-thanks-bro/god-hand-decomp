/* 61%, with a cast of bitTest() to int 95%: the constant 1, see canTarget__7cOmBase.cpp. Needs cEmManage.h: CreateItem(const cVec &, eObjId, u32). */
#include "cOmBase.h"

void cOmBase::dropItem() {
    if (bitTest(m_OmStat, OM_STAT_DROPPED) == true) {
        return;
    }
    bitOn(m_OmStat, OM_STAT_DROPPED);
    if (canItemDrop() == true) {
        if (m_DropItem != 0xFFFF) {
            g_EmManage.CreateItem(*m_pPos, (eObjId)m_DropItem, 0);
        } else {
            g_EmManage.CreateItem(*m_pPos, (eObjId)0xFFFF, 0);
        }
    }
}
