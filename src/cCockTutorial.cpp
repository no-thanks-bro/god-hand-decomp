#include <new>
#include "cCockTutorial.h"
#include "memory.h"

void cCockTutorial::systemInit() {
    m_pIDData = NULL;
    m_MessNo = MESS_NONE;
}

void cCockTutorial::roomInit() {
    if (!m_pIDData) {
        char path[64];
        IDManager->getLocalFileName(path, "idTutorial", -1);
        m_DvdId = Dvd.ReadAlloc(path, &m_pIDData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
        Dvd.CheckWait(m_DvdId);
        IDSys->pManager->setIDData(ID_DATA_TUTORIAL, (unsigned int *)m_pIDData);
        m_ID.initialize(ID_DATA_TUTORIAL, (eIdNo)0);
        m_ID.setPackedMessData(ID_DATA_TUTORIAL, ID_NO_TUTORIAL_MESS);
    }
    m_ID.startAnim();
    for (u32 i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_ID.getIDWork(i);
    }
    m_pWork[WORK_WINDOW]->m_ScaleX = 0.0f;
    m_pWork[WORK_WINDOW]->m_ScaleY = 0.0f;
    m_pWork[WORK_TEXT0]->hide();
    m_pWork[WORK_TEXT1]->hide();
    m_pWork[WORK_BUTTON_TEXT0]->m_MessageNo = MESS_EMPTY;
    m_pWork[WORK_BUTTON_TEXT1]->m_MessageNo = MESS_EMPTY;
    m_MessNo = MESS_NONE;
    m_Step = STEP_OFF;
}

void cCockTutorial::roomExit() {
    if (m_pIDData) {
        m_Step = STEP_OFF;
        m_pIDData = NULL;
        m_MessNo = MESS_NONE;
    }
}

void cCockTutorial::TutorialON(u16 mess) {
    if (m_pIDData) {
        m_MessNo = mess;
        m_Step = STEP_START;
        m_pWork[WORK_BUTTON0]->hide();
        m_pWork[WORK_BUTTON1]->hide();
    }
}

void cCockTutorial::move() {
    if (!m_pIDData) {
        return;
    }
    switch (m_Step) {
    case STEP_START:
        m_ID.startAnim();
        m_Step = STEP_GROW;
        /* fall through */
    case STEP_GROW:
        m_pWork[WORK_WINDOW]->m_ScaleX += 0.1f;
        m_pWork[WORK_WINDOW]->m_ScaleY += 0.1f;
        if (m_pWork[WORK_WINDOW]->m_ScaleX > m_pWork[WORK_WINDOW]->m_pParam->m_ScaleX) {
            m_pWork[WORK_WINDOW]->m_ScaleX = m_pWork[WORK_WINDOW]->m_pParam->m_ScaleX;
            m_pWork[WORK_WINDOW]->m_ScaleY = m_pWork[WORK_WINDOW]->m_pParam->m_ScaleY;
            m_pWork[WORK_TEXT0]->m_MessageNo = m_MessNo;
            m_pWork[WORK_TEXT1]->m_MessageNo = m_MessNo;
            m_Step = STEP_ON;
        }
        break;
    case STEP_ON:
        m_pWork[WORK_TEXT0]->show();
        m_pWork[WORK_TEXT1]->show();
        switch (m_MessNo) {
        case MESS_MOVE0:
            m_pWork[WORK_BUTTON_TEXT0]->m_MessageNo = MESS_BUTTON0;
            m_pWork[WORK_BUTTON_TEXT1]->m_MessageNo = MESS_BUTTON0;
            m_pWork[WORK_BUTTON0]->show();
            break;
        case MESS_MOVE1:
            m_pWork[WORK_BUTTON_TEXT0]->m_MessageNo = MESS_BUTTON1;
            m_pWork[WORK_BUTTON_TEXT1]->m_MessageNo = MESS_BUTTON1;
            break;
        case MESS_MOVE2:
            m_pWork[WORK_BUTTON_TEXT0]->m_MessageNo = MESS_BUTTON2;
            m_pWork[WORK_BUTTON_TEXT1]->m_MessageNo = MESS_BUTTON2;
            break;
        case MESS_MOVE3:
            m_pWork[WORK_BUTTON_TEXT0]->m_MessageNo = MESS_BUTTON3;
            m_pWork[WORK_BUTTON_TEXT1]->m_MessageNo = MESS_BUTTON3;
            break;
        case MESS_MOVE4:
            m_pWork[WORK_BUTTON_TEXT0]->m_MessageNo = MESS_BUTTON4;
            m_pWork[WORK_BUTTON_TEXT1]->m_MessageNo = MESS_BUTTON4;
            m_pWork[WORK_BUTTON1]->show();
            break;
        case MESS_MOVE5:
            m_pWork[WORK_BUTTON_TEXT0]->m_MessageNo = MESS_BUTTON5;
            m_pWork[WORK_BUTTON_TEXT1]->m_MessageNo = MESS_BUTTON5;
            break;
        }
        break;
    case STEP_END:
        m_pWork[WORK_TEXT0]->hide();
        m_pWork[WORK_TEXT1]->hide();
        m_pWork[WORK_WINDOW]->m_ScaleX -= 0.1f;
        m_pWork[WORK_WINDOW]->m_ScaleY -= 0.1f;
        if (m_pWork[WORK_WINDOW]->m_ScaleX < 0.0f) {
            m_pWork[WORK_WINDOW]->m_ScaleX = 0.0f;
            m_pWork[WORK_WINDOW]->m_ScaleY = 0.0f;
            m_Step = STEP_CLOSE;
        }
        break;
    case STEP_CLOSE:
        m_Step = STEP_OFF;
        m_MessNo = MESS_NONE;
        break;
    }
    m_ID.move();
}

void cCockTutorial::trans() {
    if (!m_pIDData) {
        return;
    }
    if (m_Step >= STEP_CLOSE) {
        return;
    }
    if (m_Step <= STEP_OFF) {
        return;
    }
    m_ID.trans();
}
