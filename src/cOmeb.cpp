#include <new>
#include "cOmeb.h"
#include "bit.h"
#include "cActionButton.h"
#include "cCockpit.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "capVu0.h"
#include "pad.h"
#include "string.h"
#include "turn.h"

static void (cOmeb::*R0_func[])() = {
    &cOmeb::R0_wait,
    &cOmeb::R0_die
};

cOmeb::cOmeb() {
    m_TutorialNo = -1;
}

cOmeb::~cOmeb() {
}

int cOmeb::Initialize() {
    cOmBase::Initialize();
    bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    return 1;
}

void cOmeb::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOmeb::R0_wait() {
    cVec rot = *getRot();
    rot.y += 6.0f * (PI / 180.0f);
    rot.y = Adjust_theta(rot.y);
    setRot(rot);

    switch (m_Rno1) {
    case WAIT_READY: {
        cVec d = *Getplayer()->getPos() - *getPos();
        if (d.magnitudeSq() < 2.5f * 2.5f) {
            if (Dest_ck(*Getplayer()->getPos(), Getplayer()->getRot()->y, *getPos(), 80.0f * (PI / 180.0f))) {
                g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_TUTORIAL, ACT_BTN_TYPE_0, (void *)startTutorial, this, ACT_FUNC_CALL);
            }
        }
        break;
    }
    case WAIT_READ:
        break;
    case WAIT_PAUSE:
        if (m_Timer <= 0) {
            m_Rno1 = WAIT_READY;
        }
        m_Timer--;
        break;
    }
}

void cOmeb::startTutorial(void *arg) {
    cOmeb *om = (cOmeb *)arg;
    om->m_Rno1++;
    bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_OM);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_SCROLL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_VIB);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_CAMERA);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_ACT_BTN);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_ACT_BTN);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_SCE_AT);
    KeyStop();
    int no = Sce()->taskExec((void *)taskTutorial, om, 1);
    Sce()->setTaskNoStop(no);
    bitOn(Sce()->m_Task.m_StopFlag, 0);
}

void cOmeb::taskTutorial(void *arg) {
    cOmeb *om = (cOmeb *)arg;
    getCockpit()->m_Tutorial.TutorialON(0x2000 + om->m_TutorialNo);
    Sce()->sleep(10);
    while (!(Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL))) {
        Sce()->sleep(1);
    }
    getCockpit()->m_Tutorial.TutorialOFF();
    do {
        Sce()->sleep(1);
    } while (getCockpit()->m_Tutorial.isOn());
    memset(Sys.m_StopFlag, 0, sizeof(Sys.m_StopFlag));
    memset(&Sys.m_StopFlag2, 0, sizeof(Sys.m_StopFlag2));
    Sce()->m_Task.offStopMask(Sce()->m_Task.m_TaskNo, 0);
    bitOff(Sce()->m_Task.m_StopFlag, 0);
    om->m_Timer = 10;
    om->m_Rno1++;
    Sce()->exit();
}

void cOmeb::R0_die() {
    dieCommon();
}
