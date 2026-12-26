#include <new>
#include "cCockMiddleBoss.h"
#include "bit.h"
#include "cCoreSave.h"
#include "cEmBase.h"
#include "memory.h"
#include "Sys.h"
#include "include_asm.h"

void cCockMiddleBoss::systemInit() {
    m_pIDData = NULL;
    for (u16 i = 0; i < BAR_NUM; i++) {
        m_pEm[i] = NULL;
    }
    m_EmNum = 0;
}

void cCockMiddleBoss::roomInit() {
    if (!m_pIDData) {
        char path[64];
        IDManager->getLocalFileName(path, "idmiddlebossstage1", -1);
        m_DvdId = Dvd.ReadAlloc(path, &m_pIDData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
        Dvd.CheckWait(m_DvdId);
        IDSys->pManager->setIDData(ID_DATA_MIDDLE_BOSS, (unsigned int *)m_pIDData);
        m_ID.initialize(ID_DATA_MIDDLE_BOSS, ID_NO_NONE);
        m_ID.resetAnim();
        m_ID.getIDWork(WORK_ROOT)->m_X = -100.0f;
        m_Flag = 0;
        for (u16 i = 0; i < BAR_NUM; i++) {
            m_BarID[i].initialize(ID_DATA_MIDDLE_BOSS, ID_NO_MIDDLE_BOSS_BAR);
            m_BarID[i].resetAnim();
            m_Alpha[i] = 1.0f;
            m_DamageRate[i] = 1.0f;
            m_Rate[i] = 1.0f;
            m_DamageWait[i] = 0;
            m_pFaceTex[i] = NULL;
            m_BarFlag[i] = 0;
            m_BarID[i].getIDWork(BAR_WORK_ROOT)->m_Y = m_ID.getIDWork(WORK_ROOT)->m_Y;
        }
    }
    m_Flag = FLAG_SHOW;
}

void cCockMiddleBoss::roomExit() {
    for (s16 i = BAR_NUM - 1; i >= 0; i--) {
        m_pEm[i] = NULL;
        m_Alpha[i] = 1.0f;
        m_BarFlag[i] = 0;
    }
    m_pIDData = NULL;
    m_EmNum = 0;
    m_ChangeWait = 0;
}

void cCockMiddleBoss::setObj(cObj *pObj) {
    if (Sys.m_Flag5e4[0] & 0x20000000) {
        return;
    }
    if (pObj->field_0x2f0 & 0x1000) {
        return;
    }
    for (u8 i = m_EmNum; i < BAR_NUM; i++) {
        m_pEm[i] = (cEmBase *)pObj;
        m_pDispID[i] = &m_BarID[i];
        m_BarFlag[i] = 0;
        m_EmNum++;
        break;
    }
}

INCLUDE_ASM(move__15cCockMiddleBoss);

void cCockMiddleBoss::trans() {
    if (!m_pIDData) {
        return;
    }
    if (flagTest(Sys.m_Flag584, 3)) {
        return;
    }
    if (Sys.m_Flag58c[0] & 0x80000000) {
        return;
    }
    if (!(m_Flag & FLAG_SHOW)) {
        return;
    }
    if (CoreSave.isBossBar()) {
        return;
    }
    for (u16 i = 0; i < m_EmNum; i++) {
        if (!m_pDispID[i]) {
            break;
        }
        m_pDispID[i]->trans();
    }
    m_ID.trans();
}

void cCockMiddleBoss::setFront(int no, int force) {
    if (m_ChangeWait && !force) {
        return;
    }
    m_ChangeWait += CHANGE_WAIT;
    int num = 1;
    m_pDispID[0] = &m_BarID[no];
    m_pDispID[0]->getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x80;
    for (int i = no - 1; i >= 0; i--) {
        m_pDispID[num++] = &m_BarID[i];
        m_BarID[i].getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x20;
    }
    for (int i = no + 1; i < m_EmNum; i++) {
        m_pDispID[num++] = &m_BarID[i];
        m_BarID[i].getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x20;
    }
}

INCLUDE_ASM(removeDead__15cCockMiddleBoss);
