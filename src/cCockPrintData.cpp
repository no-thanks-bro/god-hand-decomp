#include "cCockPrintData.h"
#include "cCoreSave.h"
#include "cScenario.h"

void cCockPrintData::systemInit() {
    m_ID.initialize(ID_DATA_COMMON, ID_NO_GOLD);
    m_AddID.initialize(ID_DATA_COMMON, ID_NO_GOLD_ADD);
}

void cCockPrintData::roomInit() {
    m_ID.startAnim();
    m_Gold = CoreSave.getGold();
    u16 i;
    for (i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    for (i = 0; i < ADD_NUM; i++) {
        m_IsAdd[i] = 0;
    }
    m_pWork[WORK_MESS]->hide();
    m_pWork[WORK_GOLD]->m_Number = m_Gold;
    CoreSave.initAddGold();
    m_Flag = 0;
}

void cCockPrintData::move() {
    m_pWork[WORK_MESS]->hide();
    if (m_pWork[WORK_GOLD]->m_Number + 1000 < m_Gold) {
        m_pWork[WORK_GOLD]->m_Number += 1000;
    } else if (m_pWork[WORK_GOLD]->m_Number + 100 < m_Gold) {
        m_pWork[WORK_GOLD]->m_Number += 100;
    } else if (m_pWork[WORK_GOLD]->m_Number + 10 < m_Gold) {
        m_pWork[WORK_GOLD]->m_Number += 10;
    } else {
        m_pWork[WORK_GOLD]->m_Number++;
    }
    if (m_pWork[WORK_GOLD]->m_Number > m_Gold) {
        m_pWork[WORK_GOLD]->m_Number = m_Gold;
    }
    if (CoreSave.getGold() != m_Gold && CoreSave.getAddGoldNum() != 0) {
        u16 no = 0;
        m_ID.restartWorkAnim(m_pWork[WORK_ADD], 0);
        m_pWork[WORK_ADD]->show();
        for (u16 i = 0; i < ADD_NUM; i++) {
            if (no >= CoreSave.getAddGoldNum()) {
                break;
            }
            if (m_IsAdd[i] == 0) {
                m_IsAdd[i] = 1;
                m_AddY[i] = (f32)((i + 1) * 20);
                m_AddAlpha[i] = 128;
                m_AddGold[i] = CoreSave.getAddGold(no);
                m_AddWait[i] = 20;
                no++;
            }
        }
    }
    m_Gold = CoreSave.getGold();
    for (u16 i = 0; i < ADD_NUM; i++) {
        if (m_IsAdd[i] == 1) {
            m_AddWait[i]--;
            if (m_AddWait[i] > 0) {
                m_Gold -= m_AddGold[i];
            } else {
                m_AddY[i] *= 0.5f;
                if (m_AddY[i] < 0.1f) {
                    m_IsAdd[i] = 0;
                }
                m_AddAlpha[i] = (u8)(int)((f32)m_AddAlpha[i] * 0.8f);
            }
        }
    }
    CoreSave.initAddGold();
    if ((m_Flag & FLAG_MESS) && !(m_Flag & FLAG_NO_MESS) && !Sce()->m_IsExtraGame) {
        m_pWork[WORK_MESS]->show();
        m_pWork[WORK_MESS]->m_MessageNo = 0x3010;
        m_pWork[WORK_MESS_2]->m_MessageNo = 0x3010;
    }
    m_Flag &= ~(FLAG_MESS | FLAG_NO_MESS);
    m_ID.move();
}

void cCockPrintData::trans() {
    m_ID.trans();
    cIDWork *pWork = m_AddID.getIDWork(0);
    for (u16 i = 0; i < ADD_NUM; i++) {
        if (m_IsAdd[i] == 1) {
            pWork->m_Y = pWork->m_pParam->m_Y + m_AddY[i];
            pWork->m_Color.c.a = m_AddAlpha[i];
            pWork->m_Number = m_AddGold[i];
            m_AddID.move();
            m_AddID.trans();
        }
    }
}

void cCockPrintData::resetGold() {
    if (m_pWork[WORK_GOLD]) {
        m_Gold = CoreSave.getGold();
        m_pWork[WORK_GOLD]->m_Number = CoreSave.getGold();
        CoreSave.initAddGold();
    }
}
