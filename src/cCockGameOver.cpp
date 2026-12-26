#include <new>
#include "cCockGameOver.h"
#include "cCoreSave.h"
#include "cGame.h"
#include "cSnd.h"
#include "include_asm.h"
#include "Sys.h"

/* bits of KEY_INFO; the first two take a direction button or the stick */
#define KEY_SELECT_NO 0x0008000004000000UL
#define KEY_SELECT_YES 0x0004000008000000UL
#define KEY_DECIDE 0x10000000

void cCockGameOver::systemInit() {
    m_ID.initialize(ID_DATA_COMMON, ID_NO_GAME_OVER);
    m_ColiseumID.initialize(ID_DATA_COMMON, ID_NO_GAME_OVER_COLISEUM);
    m_Step = STEP_TITLE;
}

void cCockGameOver::roomInit() {
    m_Step = STEP_TITLE;
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_ID.resetWork(i);
        m_pWork[i] = m_ID.getIDWork(i);
        m_ID.restartWorkAnim(m_pWork[i], 0);
    }
    m_ID.restartAnim();
    m_IsYes = 1;
    m_pWork[WORK_TITLE]->m_U1 = 0.0f;
    m_pWork[WORK_TITLE]->m_ScaleX = 0.0f;
    m_ID.move();
    m_ColiseumID.restartAnim();
    for (int i = 0; i < COLISEUM_WORK_NUM; i++) {
        m_ColiseumWork[i].Initialize(m_ColiseumID.getIDWork(i));
        m_ColiseumWork[i].SetDisp(false);
    }
    for (int i = 0; i < COLISEUM_WORK_NUM; i++) {
        m_ColiseumWork[i].Main();
    }
    m_ColiseumID.move();
    m_ColiseumStep = 0;
}

void cCockGameOver::move() {
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    switch (m_Step) {
    case STEP_TITLE:
        moveTitle();
        break;
    case STEP_SELECT:
        moveSelect();
        break;
    case STEP_FADE:
        moveFade();
        break;
    }
    if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) {
        m_pWork[WORK_BACK]->hide();
        m_pWork[WORK_TITLE]->hide();
        m_pWork[WORK_ALL]->hide();
        moveColiseum();
    }
    for (int i = 0; i < COLISEUM_WORK_NUM; i++) {
        m_ColiseumWork[i].Main();
    }
    m_ColiseumID.move();
    m_ID.move();
}

void cCockGameOver::moveTitle() {
    m_pWork[WORK_TITLE]->m_ScaleX += 0.03f;
    m_pWork[WORK_TITLE]->m_U1 += 0.0207f;
    if (m_pWork[WORK_TITLE]->m_ScaleX >= 1.0f) {
        m_pWork[WORK_TITLE]->m_ScaleX = m_pWork[WORK_TITLE]->m_pParam->m_ScaleX;
        m_pWork[WORK_TITLE]->m_U1 = m_pWork[WORK_TITLE]->m_pParam->m_U1;
        m_ID.m_IsAnim = 1;
        m_pWork[WORK_QUESTION]->show();
        m_ID.restartWorkAnim(m_pWork[WORK_QUESTION], 0);
        m_pWork[WORK_BACK]->show();
        m_ID.restartWorkAnim(m_pWork[WORK_BACK], 0);
        m_pWork[WORK_YES]->show();
        m_ID.restartWorkAnim(m_pWork[WORK_YES], 0);
        m_Step++;
        m_ID.move();
    }
}

void cCockGameOver::moveSelect() {
    if ((Sys.m_Key.m_Push & KEY_SELECT_NO) && m_IsYes == 1) {
        m_pWork[WORK_NO]->show();
        m_ID.restartWorkAnim(m_pWork[WORK_NO], 0);
        m_pWork[WORK_YES]->hide();
        m_IsYes = 0;
        Snd.SeCall(SE_BLK_0, 0x15F, -1, -1, 0, 0);
    } else if ((Sys.m_Key.m_Push & KEY_SELECT_YES) && m_IsYes == 0) {
        m_pWork[WORK_YES]->show();
        m_ID.restartWorkAnim(m_pWork[WORK_YES], 0);
        m_pWork[WORK_NO]->hide();
        m_IsYes = 1;
        Snd.SeCall(SE_BLK_0, 0x15F, -1, -1, 0, 0);
    }
    if (Sys.m_Key.m_Push & KEY_DECIDE) {
        m_ID.m_IsAnim = 1;
        Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
        if (m_IsYes == 1) {
            CoreSave.addContinueNum();
            Game.m_ContinueNum++;
            m_pWork[WORK_YES_DECIDE]->show();
            m_ID.restartWorkAnim(m_pWork[WORK_YES_DECIDE], 0);
            m_pWork[WORK_YES]->hide();
        } else {
            m_pWork[WORK_NO_DECIDE]->show();
            m_ID.restartWorkAnim(m_pWork[WORK_NO_DECIDE], 0);
            m_pWork[WORK_NO]->hide();
        }
        m_pWork[WORK_ALL]->show();
        m_pWork[WORK_END]->m_Flag &= ~0x10000000;
        m_ID.restartWorkAnim(m_pWork[WORK_END], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_ALL], 0);
        m_ID.move();
        m_Step++;
    }
    if (m_pWork[WORK_BACK]->m_ColorCount >= 16 && !m_pWork[WORK_BACK]->isHide()) {
        m_pWork[WORK_BUTTON]->show();
        m_ID.move();
    }
}

void cCockGameOver::moveFade() {
    if (m_pWork[WORK_ALL]->m_Flag & cIDWork::FLAG_COLOR_END) {
        m_ID.move();
        m_Step++;
    }
}

void cCockGameOver::trans() {
    if (Sys.m_Flag5e4[0] & 0x8000000) {
        return;
    }
    if (Sys.m_Flag5e4[0] & 0x2000000) {
        return;
    }
    if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) {
        m_ColiseumID.trans();
    }
    m_ID.trans();
}

INCLUDE_ASM(moveColiseum__13cCockGameOver);
