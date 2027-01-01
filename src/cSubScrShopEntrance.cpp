#include <new>
#include "cSubScrShopEntrance.h"
#include "cSubScr.h"
#include "cIDManager.h"
#include "cSnd.h"
#include "Sys.h"

void cSubScrShopEntrance::init() {
    cSubScrBase::init();
    m_Cursor = 0;
    m_Cursor2 = 0;
    m_Cursor3 = 0;
    m_Unknown5D = 0;
    m_Alpha = 0;
}

void cSubScrShopEntrance::open() {
    cSubScrBase::open();
    if (load("idskillshopIn")) {
        IDSys->pManager->setIDData(ID_DATA_SHOP_ENTRANCE, (u32 *)m_pData);
        m_IdBase.initialize(ID_DATA_SHOP_ENTRANCE, ID_NO_NONE);
        m_IdBase.restartAnim();
        m_NextId = SUB_SCR_SHOP_ENTRANCE;
    }
    for (int i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    if (m_Mode == MODE_RETURN) {
        m_Cursor = STATE_SELECT;
        m_pWork[WORK_3]->m_Flag &= ~cIDWork::HIDE;
    }
    m_Select = SELECT_LEFT;
}

void cSubScrShopEntrance::close() {
    cSubScrBase::close();
    if (m_Mode == MODE_RETURN) {
        m_Alpha = 0;
    }
    m_IdBase.release();
    IDSys->pManager->releaseIDData(ID_DATA_SHOP_ENTRANCE);
    release();
}

void cSubScrShopEntrance::move() {
    switch (m_Cursor) {
    case STATE_IN:
        m_Alpha += 0x10;
        if (m_Alpha > ALPHA_MAX) {
            m_Alpha = ALPHA_MAX;
            m_Cursor = STATE_SELECT;
        }
        break;
    case STATE_SELECT:
        m_Alpha = ALPHA_MAX;
        break;
    case STATE_OUT:
        if (m_Mode == MODE_RETURN) {
            m_Alpha = ALPHA_MAX;
            m_NextId = SUB_SCR_BACK;
            m_Cursor = STATE_IN;
        }
        if (m_Alpha - 0x10 < 0) {
            m_Alpha = 0;
            m_NextId = SUB_SCR_NONE;
            m_Cursor = STATE_IN;
        } else {
            m_Alpha -= 0x10;
        }
        break;
    }
    m_pWork[WORK_BACK]->m_Color.c.a = m_Alpha;
    switch (m_Select) {
    case SELECT_EXIT:
        m_pWork[WORK_EXIT]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_SELECT]->m_Flag |= cIDWork::HIDE;
        getSubScr()->m_ShopNo = 0;
        break;
    case SELECT_LEFT:
        m_pWork[WORK_EXIT]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_SELECT]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_SELECT]->m_X = -184.0f;
        getSubScr()->m_ShopNo = 0;
        break;
    case SELECT_RIGHT:
        m_pWork[WORK_EXIT]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_SELECT]->m_Flag &= ~cIDWork::HIDE;
        m_pWork[WORK_SELECT]->m_X = 44.0f;
        getSubScr()->m_ShopNo = 1;
        break;
    }
    m_IdBase.move();
}

void cSubScrShopEntrance::trans() {
    m_IdBase.trans();
}

void cSubScrShopEntrance::control() {
    if (m_Cursor == STATE_SELECT) {
        if ((Sys.m_Key.m_Push & KEY_MENU_RIGHT) && m_Select != SELECT_EXIT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Select = SELECT_RIGHT;
        } else if ((Sys.m_Key.m_Push & KEY_MENU_LEFT) && m_Select != SELECT_EXIT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Select = SELECT_LEFT;
        } else if ((Sys.m_Key.m_Push & KEY_MENU_UP) && m_Select == SELECT_EXIT) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Select = SELECT_LEFT;
        } else if (Sys.m_Key.m_Push & KEY_MENU_DOWN) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_Select = SELECT_EXIT;
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            switch (m_Select) {
            case SELECT_EXIT:
                m_Cursor = STATE_OUT;
                break;
            case SELECT_LEFT:
            case SELECT_RIGHT:
                m_NextId = SUB_SCR_SHOP_MAIN;
                break;
            }
        } else if (Sys.m_Key.m_Push & (KEY_MENU_CANCEL | KEY_MENU_START)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor = STATE_OUT;
        }
    }
}
