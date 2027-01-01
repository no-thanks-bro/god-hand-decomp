#include <new>
#include "cSubScrOptionT.h"
#include "cCoreSave.h"
#include "cIDManager.h"
#include "classFADE.h"
#include "cSnd.h"
#include "pad.h"
#include "range.h"
#include "sde_system.h"
#include "Sys.h"

/* the way to the picture of the buttons and back */
static u8 KeyStep = 0;

void cSubScrOptionT::init() {
    cSubScrBase::init();
}

void cSubScrOptionT::open() {
    cSubScrBase::open();
    if (load("idsubscroptionT")) {
        IDSys->pManager->setIDData(ID_DATA_OPTION_T, (u32 *)m_pData);
        m_IdBase.initialize(ID_DATA_OPTION_T, ID_NO_NONE);
        m_IdBase.resetAnim();
        m_IdBase.setPackedMessData(ID_DATA_OPTION_T, ID_NO_OPTION_MESS);
        m_Key.initialize(ID_DATA_OPTION_T, (eIdNo)1);
        m_Key.resetAnim();
        m_NextId = SUB_SCR_OPTION_T;
        m_Cursor = 0;
        m_Cursor2 = 0;
        m_Cursor3 = 0;
        m_Unknown5D = 0;
    }
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    m_ItemNo = 0;
    field_0x111 = 0;
}

void cSubScrOptionT::close() {
    cSubScrBase::close();
    m_Key.release();
    m_IdBase.release();
    IDSys->pManager->releaseIDData(ID_DATA_OPTION);
    release();
}

void cSubScrOptionT::move() {
    hideAll();
    m_pWork[WORK_ITEM + m_ItemNo]->m_Flag &= ~cIDWork::HIDE;
    if (CoreSave.isBossBar()) {
        m_pWork[WORK_BOSS_BAR_ON]->m_Flag &= ~cIDWork::HIDE;
    } else {
        m_pWork[WORK_BOSS_BAR_OFF]->m_Flag &= ~cIDWork::HIDE;
    }
    switch (SdeSystemOutModeGet()) {
    case SDE_SYSTEM_WORK::OUT_MONO:
        m_pWork[WORK_SOUND_MONO]->m_Flag &= ~cIDWork::HIDE;
        break;
    case SDE_SYSTEM_WORK::OUT_STEREO:
        m_pWork[WORK_SOUND_STEREO]->m_Flag &= ~cIDWork::HIDE;
        break;
    case SDE_SYSTEM_WORK::OUT_SURROUND:
        m_pWork[WORK_SOUND_SURROUND]->m_Flag &= ~cIDWork::HIDE;
        break;
    }
    if (g_ps2.m_ActOn) {
        m_pWork[WORK_VIB_ON]->m_Flag &= ~cIDWork::HIDE;
    } else {
        m_pWork[WORK_VIB_OFF]->m_Flag &= ~cIDWork::HIDE;
    }
    m_pWork[WORK_CURSOR]->m_Flag &= ~cIDWork::HIDE;
    m_pWork[WORK_CURSOR]->m_X = m_pWork[WORK_ITEM + m_ItemNo]->m_X - 11.0f;
    m_pWork[WORK_CURSOR]->m_Y = m_pWork[WORK_ITEM + m_ItemNo]->m_Y + 13.0f;
    switch (m_Cursor) {
    case STATE_SELECT:
        break;
    case STATE_KEY_IN:
        switch (KeyStep) {
        case 0:
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            KeyStep++;
            break;
        case 1:
            if (Fade.isEnd()) {
                KeyStep = 2;
            }
            break;
        case 2:
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            KeyStep++;
            break;
        case 3:
            if (Fade.m_Status) {
                m_Cursor = STATE_KEY;
                KeyStep = 0;
            }
            break;
        }
        break;
    case STATE_KEY:
        break;
    case STATE_KEY_OUT:
        switch (KeyStep) {
        case 0:
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            KeyStep++;
            break;
        case 1:
            if (Fade.isEnd()) {
                KeyStep = 2;
            }
            break;
        case 2:
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            KeyStep++;
            break;
        case 3:
            if (Fade.m_Status) {
                m_Cursor = STATE_SELECT;
                KeyStep = 0;
            }
            break;
        }
        break;
    }
    m_pWork[WORK_HELP]->m_Flag &= ~cIDWork::HIDE;
    m_pWork[WORK_HELP + 1]->m_Flag &= ~cIDWork::HIDE;
    switch (m_ItemNo) {
    case ITEM_KEY:
        m_pWork[WORK_HELP]->m_MessageNo = 0x2000;
        m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2000;
        break;
    case ITEM_BOSS_BAR:
        m_pWork[WORK_HELP]->m_MessageNo = 0x2001;
        m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2001;
        break;
    case ITEM_SOUND:
        m_pWork[WORK_HELP]->m_MessageNo = 0x2002;
        m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2002;
        break;
    case ITEM_VIB:
        m_pWork[WORK_HELP]->m_MessageNo = 0x2003;
        m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2003;
        break;
    case ITEM_DEFAULT:
        m_pWork[WORK_HELP]->m_MessageNo = 0x2006;
        m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2006;
        break;
    case ITEM_BACK:
        m_pWork[WORK_HELP]->m_MessageNo = 0x2007;
        m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2007;
        break;
    }
    m_Key.move();
    m_IdBase.move();
}

void cSubScrOptionT::trans() {
    switch (m_Cursor) {
    case STATE_SELECT:
    case STATE_KEY_IN:
        break;
    case STATE_KEY:
    case STATE_KEY_OUT:
        m_Key.trans();
        break;
    }
    m_IdBase.trans();
}

void cSubScrOptionT::control() {
    switch (m_Cursor) {
    case STATE_SELECT:
        switch (m_ItemNo) {
        case ITEM_KEY:
            if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
                Snd.SeCall(SE_BLK_0, SE_NO_DECIDE, -1, -1, 0, 0);
                m_Cursor = STATE_KEY_IN;
            }
            break;
        case ITEM_BOSS_BAR:
            if (Sys.m_Key.m_Onon & (KEY_MENU_LEFT | KEY_MENU_RIGHT)) {
                Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
                if (CoreSave.isBossBar()) {
                    CoreSave.offBossBar();
                } else {
                    CoreSave.onBossBar();
                }
            }
            break;
        case ITEM_SOUND:
            if (Sys.m_Key.m_Onon & KEY_MENU_LEFT) {
                Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
                switch (SdeSystemOutModeGet()) {
                case SDE_SYSTEM_WORK::OUT_STEREO:
                    SdeSystemOutModeSet(SDE_SYSTEM_WORK::OUT_MONO);
                    break;
                case SDE_SYSTEM_WORK::OUT_MONO:
                    SdeSystemOutModeSet(SDE_SYSTEM_WORK::OUT_SURROUND);
                    break;
                case SDE_SYSTEM_WORK::OUT_SURROUND:
                    SdeSystemOutModeSet(SDE_SYSTEM_WORK::OUT_STEREO);
                    break;
                }
            }
            if (Sys.m_Key.m_Onon & KEY_MENU_RIGHT) {
                Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
                switch (SdeSystemOutModeGet()) {
                case SDE_SYSTEM_WORK::OUT_STEREO:
                    SdeSystemOutModeSet(SDE_SYSTEM_WORK::OUT_SURROUND);
                    break;
                case SDE_SYSTEM_WORK::OUT_MONO:
                    SdeSystemOutModeSet(SDE_SYSTEM_WORK::OUT_STEREO);
                    break;
                case SDE_SYSTEM_WORK::OUT_SURROUND:
                    SdeSystemOutModeSet(SDE_SYSTEM_WORK::OUT_MONO);
                    break;
                }
            }
            break;
        case ITEM_VIB:
            if (Sys.m_Key.m_Onon & (KEY_MENU_LEFT | KEY_MENU_RIGHT)) {
                Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
                if (g_ps2.m_ActOn) {
                    g_ps2.m_ActOn = 0;
                } else {
                    g_ps2.m_ActOn = 1;
                }
            }
            break;
        case ITEM_DEFAULT:
            if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
                Snd.SeCall(SE_BLK_0, SE_NO_DECIDE, -1, -1, 0, 0);
                setDefault();
            }
            break;
        case ITEM_BACK:
            if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
                Snd.SeCall(SE_BLK_0, SE_NO_DECIDE, -1, -1, 0, 0);
                m_NextId = SUB_SCR_BACK;
            }
            break;
        }
        if ((Sys.m_Key.m_Onon & KEY_MENU_UP) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
            m_ItemNo--;
        } else if ((Sys.m_Key.m_Onon & KEY_MENU_DOWN) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
            m_ItemNo++;
        }
        m_ItemNo = LOOP_NO(m_ItemNo, 0, ITEM_NUM - 1);
        if ((Sys.m_Key.m_Push & KEY_MENU_CANCEL) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
            m_NextId = SUB_SCR_BACK;
        }
        if ((Sys.m_Key.m_Push & KEY_MENU_START) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
            m_NextId = SUB_SCR_NONE;
        }
        break;
    case STATE_KEY_IN:
        break;
    case STATE_KEY:
        if (Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) {
            Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor = STATE_KEY_OUT;
        } else if (Sys.m_Key.m_Push & KEY_MENU_START) {
            Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
            m_NextId = SUB_SCR_NONE;
        }
        break;
    case STATE_KEY_OUT:
        break;
    }
}

void cSubScrOptionT::setDefault() {
    CoreSave.offBossBar();
    SdeSystemOutModeSet(SDE_SYSTEM_WORK::OUT_STEREO);
    g_ps2.m_ActOn = 1;
}

void cSubScrOptionT::hideAll() {
    for (u32 i = 0; i < WORK_NUM; i++) {
        m_pWork[i]->m_Flag |= cIDWork::HIDE;
    }
}
