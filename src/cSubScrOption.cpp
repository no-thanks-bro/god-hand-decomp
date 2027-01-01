#include <new>
#include "cSubScrOption.h"
#include "cCoreSave.h"
#include "cIDManager.h"
#include "classFADE.h"
#include "cMessage.h"
#include "cSnd.h"
#include "pad.h"
#include "range.h"
#include "sde_system.h"
#include "Sys.h"

/* the way to the picture of the buttons and back */
static u8 KeyStep = cSubScrOption::KEY_STEP_FADE_OUT;

static const f32 CursorY[cSubScrOption::ITEM_NUM] = {107.0f, 142.0f, 176.0f, 209.0f, 241.0f, 276.0f, 312.0f, 347.0f};

void cSubScrOption::init() {
    cSubScrBase::init();
}

void cSubScrOption::open() {
    cSubScrBase::open();
    if (load("idsubscroption")) {
        IDSys->pManager->setIDData(ID_DATA_OPTION, (u32 *)m_pData);
        m_IdBase.initialize(ID_DATA_OPTION, ID_NO_NONE);
        m_IdBase.resetAnim();
        m_IdBase.setPackedMessData(ID_DATA_OPTION, ID_NO_OPTION_MESS);
        m_Key.initialize(ID_DATA_OPTION, (eIdNo)1);
        m_Key.resetAnim();
        m_NextId = SUB_SCR_OPTION;
        m_Cursor = 0;
        m_Cursor2 = 0;
        m_Cursor3 = 0;
        m_Unknown5D = 0;
    }
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    m_ItemNo = 0;
    m_AnswerNo = 0;
}

void cSubScrOption::close() {
    cSubScrBase::close();
    m_Key.release();
    m_IdBase.release();
    IDSys->pManager->releaseIDData(ID_DATA_OPTION);
    release();
}

void cSubScrOption::move() {
    hideAll();
    m_pWork[WORK_ITEM + m_ItemNo]->m_Flag &= ~cIDWork::HIDE;
    if (CoreSave.isBossBar()) {
        m_pWork[WORK_BOSS_BAR_ON]->m_Flag &= ~cIDWork::HIDE;
    } else {
        m_pWork[WORK_BOSS_BAR_OFF]->m_Flag &= ~cIDWork::HIDE;
    }
    switch (SdeSystemOutModeGet()) {
    case SDE_SYSTEM_WORK::OUT_STEREO:
        m_pWork[WORK_SOUND_STEREO]->m_Flag &= ~cIDWork::HIDE;
        break;
    case SDE_SYSTEM_WORK::OUT_MONO:
        m_pWork[WORK_SOUND_MONO]->m_Flag &= ~cIDWork::HIDE;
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
    m_pWork[WORK_CURSOR]->m_Y = CursorY[m_ItemNo];
    switch (m_Cursor) {
    case STATE_SELECT:
        break;
    case STATE_KEY_IN:
        switch (KeyStep) {
        case KEY_STEP_FADE_OUT:
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            KeyStep++;
            break;
        case KEY_STEP_WAIT_OUT:
            if (Fade.isEnd()) {
                KeyStep = KEY_STEP_FADE_IN;
            }
            break;
        case KEY_STEP_FADE_IN:
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            KeyStep++;
            break;
        case KEY_STEP_WAIT_IN:
            if (Fade.m_Status) {
                m_Cursor = STATE_KEY;
                KeyStep = KEY_STEP_FADE_OUT;
            }
            break;
        }
        break;
    case STATE_KEY:
        break;
    case STATE_KEY_OUT:
        switch (KeyStep) {
        case KEY_STEP_FADE_OUT:
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            KeyStep++;
            break;
        case KEY_STEP_WAIT_OUT:
            if (Fade.isEnd()) {
                KeyStep = KEY_STEP_FADE_IN;
            }
            break;
        case KEY_STEP_FADE_IN:
            Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
            KeyStep++;
            break;
        case KEY_STEP_WAIT_IN:
            if (Fade.m_Status) {
                m_Cursor = STATE_SELECT;
                KeyStep = KEY_STEP_FADE_OUT;
            }
            break;
        }
        break;
    case STATE_QUIT:
        m_pWork[WORK_CURSOR]->m_Flag |= cIDWork::HIDE;
        m_pWork[WORK_QUIT]->m_Flag &= ~cIDWork::HIDE;
        switch (m_AnswerNo) {
        case ANSWER_YES:
            m_pWork[WORK_ANSWER_YES]->m_Flag &= ~cIDWork::HIDE;
            break;
        case ANSWER_NO:
            m_pWork[WORK_ANSWER_NO]->m_Flag &= ~cIDWork::HIDE;
            break;
        }
        break;
    }
    m_pWork[WORK_HELP]->m_Flag &= ~cIDWork::HIDE;
    m_pWork[WORK_HELP + 1]->m_Flag &= ~cIDWork::HIDE;
    m_pWork[WORK_QUIT_SHADOW]->m_Flag &= ~cIDWork::HIDE;
    m_pWork[WORK_BACK]->m_Flag &= ~cIDWork::HIDE;
    m_pWork[WORK_BACK + 1]->m_Flag &= ~cIDWork::HIDE;
    if (m_Cursor != STATE_QUIT) {
        m_pWork[WORK_HELP]->m_MessageNo = m_ItemNo + TEXT_HELP;
        m_pWork[WORK_HELP + 1]->m_MessageNo = m_ItemNo + TEXT_HELP;
    } else {
        m_pWork[WORK_HELP]->m_MessageNo = TEXT_HELP_QUIT;
        m_pWork[WORK_HELP + 1]->m_MessageNo = TEXT_HELP_QUIT;
    }
    m_pWork[WORK_QUIT]->m_MessageNo = cMessage::TEXT_YES;
    m_pWork[WORK_QUIT_SHADOW]->m_MessageNo = cMessage::TEXT_YES;
    m_pWork[WORK_BACK]->m_MessageNo = cMessage::TEXT_NO;
    m_pWork[WORK_BACK + 1]->m_MessageNo = cMessage::TEXT_NO;
    m_Key.move();
    m_IdBase.move();
}

void cSubScrOption::trans() {
    switch (m_Cursor) {
    case STATE_SELECT:
    case STATE_KEY_IN:
        break;
    case STATE_KEY:
    case STATE_KEY_OUT:
        m_Key.trans();
        break;
    case STATE_QUIT:
        break;
    }
    m_IdBase.trans();
}

void cSubScrOption::control() {
    switch (m_Cursor) {
    case STATE_SELECT:
        switch (m_ItemNo) {
        case ITEM_KEY:
            if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                m_Cursor = STATE_KEY_IN;
            }
            break;
        case ITEM_BOSS_BAR:
            if (Sys.m_Key.m_Onon & (KEY_MENU_LEFT | KEY_MENU_RIGHT)) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
                if (CoreSave.isBossBar()) {
                    CoreSave.offBossBar();
                } else {
                    CoreSave.onBossBar();
                }
            }
            break;
        case ITEM_SOUND:
            if (Sys.m_Key.m_Onon & KEY_MENU_LEFT) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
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
                Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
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
                Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
                if (g_ps2.m_ActOn) {
                    g_ps2.m_ActOn = 0;
                } else {
                    g_ps2.m_ActOn = 1;
                }
            }
            break;
        case ITEM_LOAD:
            if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                m_NextId = SUB_SCR_LOAD;
            }
            break;
        case ITEM_QUIT:
            if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                m_pWork[WORK_QUIT]->m_MessageNo = TEXT_HELP_QUIT;
                m_AnswerNo = ANSWER_NO;
                m_Cursor = STATE_QUIT;
            }
            break;
        case ITEM_DEFAULT:
            if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                setDefault();
            }
            break;
        case ITEM_BACK:
            if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                m_NextId = SUB_SCR_BACK;
            }
            break;
        }
        if ((Sys.m_Key.m_Onon & KEY_MENU_UP) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_ItemNo--;
        } else if ((Sys.m_Key.m_Onon & KEY_MENU_DOWN) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_ItemNo++;
        }
        m_ItemNo = LOOP_NO(m_ItemNo, 0, ITEM_NUM - 1);
        if ((Sys.m_Key.m_Push & KEY_MENU_CANCEL) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_NextId = SUB_SCR_BACK;
        }
        if ((Sys.m_Key.m_Push & KEY_MENU_START) && !(Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_NextId = SUB_SCR_NONE;
        }
        break;
    case STATE_KEY_IN:
        break;
    case STATE_KEY:
        if (Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor = STATE_KEY_OUT;
        } else if (Sys.m_Key.m_Push & KEY_MENU_START) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_NextId = SUB_SCR_NONE;
        }
        break;
    case STATE_KEY_OUT:
        break;
    case STATE_QUIT:
        if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            switch (m_AnswerNo) {
            case ANSWER_YES:
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                m_NextId = SUB_SCR_TITLE;
                break;
            case ANSWER_NO:
                Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
                m_Cursor = STATE_SELECT;
                break;
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_Cursor = STATE_SELECT;
        }
        if (Sys.m_Key.m_Onon & (KEY_MENU_LEFT | KEY_MENU_RIGHT)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_AnswerNo ^= 1;
        }
        break;
    }
}

void cSubScrOption::setDefault() {
    CoreSave.offBossBar();
    SdeSystemOutModeSet(SDE_SYSTEM_WORK::OUT_STEREO);
    g_ps2.m_ActOn = 1;
}

void cSubScrOption::hideAll() {
    for (u32 i = 0; i < WORK_NUM; i++) {
        m_pWork[i]->m_Flag |= cIDWork::HIDE;
    }
}
