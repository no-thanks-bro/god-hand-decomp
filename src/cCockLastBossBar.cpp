#include <new>
#include "cCockLastBossBar.h"
#include "bit.h"
#include "cCoreSave.h"
#include "cEmBase.h"
#include "memory.h"
#include "Sys.h"

void cCockLastBossBar::systemInit() {
    m_pIDData = NULL;
    m_pEm = NULL;
}

void cCockLastBossBar::roomInit() {
    if (!m_pIDData) {
        char path[64];
        IDManager->getLocalFileName(path, "idlastbossstage", -1);
        m_DvdId = Dvd.ReadAlloc(path, &m_pIDData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
        Dvd.CheckWait(m_DvdId);
        IDSys->pManager->setIDData(ID_DATA_LAST_BOSS_BAR, (unsigned int *)m_pIDData);
        m_ID.initialize(ID_DATA_LAST_BOSS_BAR, ID_NO_NONE);
    }
    m_ID.restartAnim();
    m_Flag = FLAG_SHOW;
    field_0xa4 = 1.0f;
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    clearState();
}

void cCockLastBossBar::roomExit() {
    if (m_pIDData) {
        m_ID.release();
        m_pIDData = NULL;
        field_0xa4 = 1.0f;
        m_pEm = NULL;
        m_Flag = 0;
    }
    field_0xa4 = 1.0f;
    m_pIDData = NULL;
    m_pEm = NULL;
    m_Flag = 0;
}

void cCockLastBossBar::move() {
    if (!m_pIDData) {
        return;
    }
    if (!m_pEm) {
        return;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME)) {
        return;
    }
    if (!m_pEm->m_HpMax) {
        return;
    }
    if (Sys.m_Flag5e4[0] & cSys::MASK5E4_SOFT_EVENT_PLAY) {
        return;
    }
    if (!(m_Flag & FLAG_START)) {
        m_RateOld = m_DamageRate = 1.0f;
        m_pWork[WORK_BAR1]->m_ScaleY = m_DamageRate;
        m_pWork[WORK_BAR0]->m_ScaleY = m_DamageRate;
        m_pWork[WORK_DAMAGE1]->m_ScaleY = m_DamageRate;
        m_pWork[WORK_DAMAGE0]->m_ScaleY = m_DamageRate;
        m_Flag |= FLAG_START;
    }
    f32 rate = (f32)m_pEm->m_Hp / (f32)m_pEm->m_HpMax * 2.0f;
    if (m_RateOld != rate) {
        m_DamageWait = DAMAGE_WAIT;
    }
    m_Rate = rate;
    if (m_DamageWait == 0) {
        m_DamageDisp = m_DamageRate;
        m_DamageRate -= (m_DamageRate - rate) * 0.07f;
    } else {
        m_DamageWait--;
    }
    m_DamageAlpha = (int)((m_DamageRate - rate) / (m_DamageStart - rate) * 128.0f);
    m_RateOld = rate;

    f32 bar0;
    f32 bar1;
    if (m_Rate > 1.0f) {
        bar1 = m_Rate - 1.0f;
        bar0 = 1.0f;
    } else {
        bar1 = 0.0f;
        bar0 = m_Rate;
    }
    f32 damage0;
    f32 damage1;
    if (m_DamageDisp > 1.0f) {
        damage1 = m_DamageDisp - 1.0f;
        damage0 = 1.0f;
    } else {
        damage1 = 0.0f;
        damage0 = m_DamageDisp;
    }
    m_pWork[WORK_BAR1]->m_ScaleY = bar1;
    m_pWork[WORK_BAR0]->m_ScaleY = bar0;
    m_pWork[WORK_DAMAGE1]->m_ScaleY = damage1;
    m_pWork[WORK_DAMAGE0]->m_ScaleY = damage0;
    m_pWork[WORK_DAMAGE1]->m_Color.c.a = m_DamageAlpha;
    m_pWork[WORK_DAMAGE0]->m_Color.c.a = m_DamageAlpha;
    if (m_DamageWait == DAMAGE_WAIT - 1) {
        m_DamageStart = m_DamageRate;
    }
    m_ID.move();
}

void cCockLastBossBar::trans() {
    if (!m_pIDData) {
        return;
    }
    if (!m_pEm) {
        return;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        return;
    }
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME)) {
        return;
    }
    if (!m_pEm->m_HpMax) {
        return;
    }
    if (!(m_Flag & FLAG_SHOW)) {
        return;
    }
    if (CoreSave.isBossBar()) {
        return;
    }
    if (Sys.m_Flag5e4[0] & cSys::MASK5E4_SOFT_EVENT_PLAY) {
        return;
    }
    m_ID.trans();
}
