#include <new>
#include "cCockBossBar.h"
#include "bit.h"
#include "cCoreSave.h"
#include "cEmBase.h"
#include "memory.h"
#include "Sys.h"

void cCockBossBar::systemInit() {
    m_pIDData = NULL;
    m_pEm = NULL;
}

void cCockBossBar::roomInit() {
    if (!m_pIDData) {
        char path[64];
        IDManager->getLocalFileName(path, "idbossstage", -1);
        m_DvdId = Dvd.ReadAlloc(path, &m_pIDData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
        Dvd.CheckWait(m_DvdId);
        IDSys->pManager->setIDData(ID_DATA_BOSS_BAR, (unsigned int *)m_pIDData);
        m_ID.initialize(ID_DATA_BOSS_BAR, ID_NO_NONE);
    }
    m_ID.restartAnim();
    m_Flag = FLAG_SHOW;
    field_0xa4 = 1.0f;
    m_DamageWait = 0;
    m_NameNo = 0;
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
}

void cCockBossBar::roomExit() {
    field_0xa4 = 1.0f;
    m_pIDData = NULL;
    m_pEm = NULL;
    m_Flag = 0;
    m_NameNo = 0;
}

void cCockBossBar::move() {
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
    if (Sys.m_Flag5e4[0] & cSys::MASK5E4_EVENT) {
        m_Flag &= ~FLAG_START;
        return;
    }
    if (!(m_Flag & FLAG_START)) {
        m_Rate = (f32)m_pEm->m_Hp / (f32)m_pEm->m_HpMax;
        m_DamageStart = m_Rate;
        switch (m_pEm->m_EmKind) {
        case OBJ_ID_EM50:
            m_NameNo = 1;
            m_pWork[WORK_BAR]->m_U0 = 0.155f;
            m_pWork[WORK_BAR]->m_V0 = 0.5f;
            m_pWork[WORK_BAR]->m_U1 = 0.1715f;
            m_pWork[WORK_BAR]->m_V1 = 0.5625f;
            m_pWork[WORK_DAMAGE]->m_U0 = 0.155f;
            m_pWork[WORK_DAMAGE]->m_V0 = 0.625f;
            m_pWork[WORK_DAMAGE]->m_U1 = 0.1715f;
            m_pWork[WORK_DAMAGE]->m_V1 = 0.6875f;
            break;
        case OBJ_ID_EM51:
            m_NameNo = 1;
            m_pWork[WORK_BAR]->m_U0 = 0.155f;
            m_pWork[WORK_BAR]->m_V0 = 0.5f;
            m_pWork[WORK_BAR]->m_U1 = 0.1715f;
            m_pWork[WORK_BAR]->m_V1 = 0.5625f;
            m_pWork[WORK_DAMAGE]->m_U0 = 0.155f;
            m_pWork[WORK_DAMAGE]->m_V0 = 0.625f;
            m_pWork[WORK_DAMAGE]->m_U1 = 0.1715f;
            m_pWork[WORK_DAMAGE]->m_V1 = 0.6875f;
            break;
        case OBJ_ID_EM60:
            m_NameNo = 9;
            m_pWork[WORK_BAR]->m_U0 = 0.155f;
            m_pWork[WORK_BAR]->m_V0 = 0.758f;
            m_pWork[WORK_BAR]->m_U1 = 0.1715f;
            m_pWork[WORK_BAR]->m_V1 = 0.8125f;
            m_pWork[WORK_DAMAGE]->m_U0 = 0.155f;
            m_pWork[WORK_DAMAGE]->m_V0 = 0.875f;
            m_pWork[WORK_DAMAGE]->m_U1 = 0.1715f;
            m_pWork[WORK_DAMAGE]->m_V1 = 0.9375f;
            break;
        case OBJ_ID_EM52:
            m_NameNo = 4;
            m_pWork[WORK_BAR]->m_U0 = 0.28f;
            m_pWork[WORK_BAR]->m_V0 = 0.5f;
            m_pWork[WORK_BAR]->m_U1 = 0.3005f;
            m_pWork[WORK_BAR]->m_V1 = 0.5625f;
            m_pWork[WORK_DAMAGE]->m_U0 = 0.28f;
            m_pWork[WORK_DAMAGE]->m_V0 = 0.625f;
            m_pWork[WORK_DAMAGE]->m_U1 = 0.3005f;
            m_pWork[WORK_DAMAGE]->m_V1 = 0.6875f;
            break;
        case OBJ_ID_EM64:
            m_NameNo = 10;
            m_pWork[WORK_BAR]->m_U0 = 0.155f;
            m_pWork[WORK_BAR]->m_V0 = 0.758f;
            m_pWork[WORK_BAR]->m_U1 = 0.1715f;
            m_pWork[WORK_BAR]->m_V1 = 0.8125f;
            m_pWork[WORK_DAMAGE]->m_U0 = 0.155f;
            m_pWork[WORK_DAMAGE]->m_V0 = 0.875f;
            m_pWork[WORK_DAMAGE]->m_U1 = 0.1715f;
            m_pWork[WORK_DAMAGE]->m_V1 = 0.9375f;
            break;
        case OBJ_ID_EM65:
            m_NameNo = 6;
            m_pWork[WORK_BAR]->m_U0 = 0.155f;
            m_pWork[WORK_BAR]->m_V0 = 0.758f;
            m_pWork[WORK_BAR]->m_U1 = 0.1715f;
            m_pWork[WORK_BAR]->m_V1 = 0.8125f;
            m_pWork[WORK_DAMAGE]->m_U0 = 0.155f;
            m_pWork[WORK_DAMAGE]->m_V0 = 0.875f;
            m_pWork[WORK_DAMAGE]->m_U1 = 0.1715f;
            m_pWork[WORK_DAMAGE]->m_V1 = 0.9375f;
            break;
        case OBJ_ID_EM56:
            m_pWork[WORK_BAR]->m_U0 = 0.405f;
            m_pWork[WORK_BAR]->m_V0 = 0.5f;
            m_pWork[WORK_BAR]->m_U1 = 0.4305f;
            m_pWork[WORK_BAR]->m_V1 = 0.5625f;
            m_pWork[WORK_DAMAGE]->m_U0 = 0.405f;
            m_pWork[WORK_DAMAGE]->m_V0 = 0.625f;
            m_pWork[WORK_DAMAGE]->m_U1 = 0.4305f;
            m_pWork[WORK_DAMAGE]->m_V1 = 0.6875f;
            if (m_NameNo != 8) {
                m_NameNo = 5;
            }
            break;
        case OBJ_ID_EM7E:
            m_pWork[WORK_BAR]->m_U0 = 0.28f;
            m_pWork[WORK_BAR]->m_V0 = 0.758f;
            m_pWork[WORK_BAR]->m_U1 = 0.3005f;
            m_pWork[WORK_BAR]->m_V1 = 0.8125f;
            m_pWork[WORK_DAMAGE]->m_U0 = 0.28f;
            m_pWork[WORK_DAMAGE]->m_V0 = 0.875f;
            m_pWork[WORK_DAMAGE]->m_U1 = 0.3005f;
            m_pWork[WORK_DAMAGE]->m_V1 = 0.9375f;
            m_NameNo = 11;
            break;
        }
        m_Flag |= FLAG_START;
        m_DamageWait = 0;
    }
    f32 rate = (f32)m_pEm->m_Hp / (f32)m_pEm->m_HpMax;
    if (m_Rate != rate) {
        m_DamageWait = DAMAGE_WAIT;
    }
    m_pWork[WORK_BAR]->m_ScaleX = rate;
    if (m_DamageWait == 0) {
        m_pWork[WORK_DAMAGE]->m_ScaleX = m_DamageRate;
        m_DamageRate -= (m_DamageRate - rate) * 0.07f;
    } else {
        m_DamageWait--;
    }
    m_Rate = rate;
    m_pWork[WORK_SLIDE_Y]->m_Y += 10.0f;
    if (m_pWork[WORK_SLIDE_Y]->m_Y >= m_pWork[WORK_SLIDE_Y]->m_pParam->m_Y) {
        m_pWork[WORK_SLIDE_Y]->m_Y = m_pWork[WORK_SLIDE_Y]->m_pParam->m_Y;
    }
    m_pWork[WORK_SLIDE_X]->m_X += 10.0f;
    if (m_pWork[WORK_SLIDE_X]->m_X >= m_pWork[WORK_SLIDE_X]->m_pParam->m_X) {
        m_pWork[WORK_SLIDE_X]->m_X = m_pWork[WORK_SLIDE_X]->m_pParam->m_X;
    }
    if (!(m_Flag & FLAG_SHOW)) {
        m_pWork[WORK_SLIDE_Y]->m_Y = -100.0f;
        m_pWork[WORK_SLIDE_X]->m_X = -100.0f;
    }
    switch (m_pEm->m_EmKind) {
    case OBJ_ID_EM50:
        break;
    case OBJ_ID_EM51:
        m_NameNo = 1;
        if (m_DamageWait % 3) {
            m_NameNo = 3;
        } else if (rate < 0.5f) {
            m_NameNo = 3;
        }
        break;
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
        if (m_DamageWait == DAMAGE_WAIT - 1) {
            m_DamageStart = m_DamageRate;
        }
        m_pWork[WORK_DAMAGE]->m_Color.c.a = (int)((m_DamageRate - m_Rate) / (m_DamageStart - m_Rate) * 128.0f);
        break;
    }
    m_pWork[WORK_NAME]->m_TexNo = m_NameNo - 1;
    m_ID.move();
}

void cCockBossBar::trans() {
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
    m_ID.trans();
}
