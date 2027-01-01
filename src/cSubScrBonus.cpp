#include <new>
#include "cSubScrBonus.h"
#include "cIDManager.h"
#include "cSnd.h"
#include "range.h"
#include "Sys.h"

void cSubScrBonus::init() {
    cSubScrBase::init();
}

void cSubScrBonus::open() {
    cSubScrBase::open();
    if (load("idsubscrbonus")) {
        IDSys->pManager->setIDData(ID_DATA_BONUS, (u32 *)m_pData);
        m_IdBase.initialize(ID_DATA_BONUS, ID_NO_NONE);
        m_IdBase.resetAnim();
        m_IdBase.m_IsAnim = 1;
        m_NextId = SUB_SCR_BONUS;
        m_Cursor = 0;
        m_Cursor2 = 0;
        m_Cursor3 = 0;
        m_Unknown5D = 0;
    }
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    m_MovieNo = 0;
}

void cSubScrBonus::close() {
    cSubScrBase::close();
    m_IdBase.release();
    IDSys->pManager->releaseIDData(ID_DATA_BONUS);
    release();
}

void cSubScrBonus::move() {
    for (u32 i = 0; i < MOVIE_NUM; i++) {
        m_pWork[WORK_CURSOR + i]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_NAME + i]->m_Flag |= cIDWork::HIDE;
    }
    m_pWork[WORK_CURSOR + m_MovieNo]->m_Flag &= ~cIDWork::HIDE;
    m_pWork[WORK_NAME + m_MovieNo]->m_Flag &= ~cIDWork::HIDE;
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_BONUS_MOVIE)) {
        m_pWork[WORK_LOCKED]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_LOCKED + 1]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_LOCKED + 2]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_PICTURE]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_PICTURE + 1]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_PICTURE + 2]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_PICTURE + 3]->m_Flag &= ~cIDWork::HIDE;
    } else {
        m_pWork[WORK_LOCKED]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_LOCKED + 1]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_LOCKED + 2]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_PICTURE]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_PICTURE + 1]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_PICTURE + 2]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_PICTURE + 3]->m_Flag |= cIDWork::HIDE;
    }
    m_IdBase.move();
}

void cSubScrBonus::trans() {
    m_IdBase.trans();
}

void cSubScrBonus::control() {
    if (Sys.m_Key.m_Onon & KEY_MENU_UP) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        m_MovieNo--;
    } else if (Sys.m_Key.m_Onon & KEY_MENU_DOWN) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        m_MovieNo++;
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_BONUS_MOVIE)) {
        m_MovieNo = LOOP_NO(m_MovieNo, 0, MOVIE_NUM - 1);
    } else {
        m_MovieNo = LOOP_NO(m_MovieNo, 0, 0);
    }
    if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        m_NextId = SUB_SCR_BONUS_MOVIE;
    } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        back();
    }
}

void cSubScrBonus::back() {
    switch (m_Mode) {
    case MODE_HISTORY:
        m_NextId = SUB_SCR_BACK;
        break;
    case MODE_ALONE:
        m_NextId = SUB_SCR_NONE;
        break;
    }
}
