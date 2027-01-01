#include "cActionButton.h"
#include "cScenario.h"
#include "CasinoWork.h"
#include "HideModelMgr.h"
#include "Sys.h"
#include "bit.h"
#include "cCamManager.h"
#include "cCoreSave.h"
#include "cDoor.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cMessage.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "cWorldTime.h"
#include "classFADE.h"
#include "effEvent.h"
#include "espSys.h"
#include "objId.h"
#include "pad.h"
#include "pl00.h"
#include "stageData.h"
#include "stdio.h"
#include "string.h"

enum {
    ROOM_NONE = 0xFFFF,
    ROOM_NO_SAVE = 0xFFFF,
    TASK_NUM = 16,
    /* the numbers of the bits of cTaskManager::m_StopFlag */
    STOP_SOFT_EVENT = 0,
    STOP_PLAYER_DEAD = 1
};

void upCutTask();
static void skipTask();

/* The modules of the rooms write their functions into it when they are loaded. */
SCE_ROOM_DATA SceRoomTable[] = {
    {0x000, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x001, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x002, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x003, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x004, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x005, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x006, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x007, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x008, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x020, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x021, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x022, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x023, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x040, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x041, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x042, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x043, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x044, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x045, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x046, ROOM_NO_SAVE, 0, 0, 0, 0},
    {0x047, ROOM_NO_SAVE, 0, 0, 0, 0}, {0x048, ROOM_NO_SAVE, 0, 0, 0, 0},
    {0x049, ROOM_NO_SAVE, 0, 0, 0, 0}, {0x04A, ROOM_NO_SAVE, 0, 0, 0, 0},
    {0x04B, ROOM_NO_SAVE, 0, 0, 0, 0}, {0x04C, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x04D, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x04E, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0x04F, ROOM_NO_SAVE, 0, 0, 0, 1}, {0x050, ROOM_NO_SAVE, 0, 0, 0, 0},
    {0x051, ROOM_NO_SAVE, 0, 0, 0, 0}, {0x052, ROOM_NO_SAVE, 0, 0, 0, 0},
    {0x053, ROOM_NO_SAVE, 0, 0, 0, 0}, {0x100, 0, 0, 0, 0, 1}, {0x101, 0, 0, 0, 0, 1},
    {0x102, 1, 0, 0, 0, 1}, {0x103, 0, 0, 0, 0, 1}, {0x104, 0, 0, 0, 0, 1}, {0x105, 2, 0, 0, 0, 1},
    {0x110, 0, 0, 0, 0, 1}, {0x200, 0, 0, 0, 0, 1}, {0x201, 0, 0, 0, 0, 1}, {0x202, 0, 0, 0, 0, 1},
    {0x203, 0, 0, 0, 0, 1}, {0x204, 1, 0, 0, 0, 1}, {0x205, 0, 0, 0, 0, 1}, {0x206, 0, 0, 0, 0, 1},
    {0x207, 0, 0, 0, 0, 1}, {0x300, 1, 0, 0, 0, 1}, {0x301, 0, 0, 0, 0, 1}, {0x302, 0, 0, 0, 0, 1},
    {0x303, 0, 0, 0, 0, 1}, {0x304, 2, 0, 0, 0, 1}, {0x305, 0, 0, 0, 0, 1}, {0x400, 0, 0, 0, 0, 1},
    {0x401, 0, 0, 0, 0, 1}, {0x402, 0, 0, 0, 0, 1}, {0x403, 0, 0, 0, 0, 1}, {0x404, 1, 0, 0, 0, 1},
    {0x405, 0, 0, 0, 0, 1}, {0x406, 0, 0, 0, 0, 1}, {0x407, 0, 0, 0, 0, 1}, {0x408, 0, 0, 0, 0, 1},
    {0x409, 0, 0, 0, 0, 1}, {0x500, 0, 0, 0, 0, 1}, {0x501, 1, 0, 0, 0, 1}, {0x503, 2, 0, 0, 0, 1},
    {0x504, 0, 0, 0, 0, 1}, {0x505, 0, 0, 0, 0, 1}, {0x506, 0, 0, 0, 0, 1}, {0x507, 0, 0, 0, 0, 1},
    {0x508, 0, 0, 0, 0, 1}, {0x509, 3, 0, 0, 0, 1}, {0x600, 0, 0, 0, 0, 1}, {0x601, 0, 0, 0, 0, 1},
    {0x602, 0, 0, 0, 0, 1}, {0x603, 0, 0, 0, 0, 1}, {0x604, 0, 0, 0, 0, 1}, {0x605, 0, 0, 0, 0, 1},
    {0x606, 0, 0, 0, 0, 1}, {0x607, 2, 0, 0, 0, 1}, {0x608, 0, 0, 0, 0, 1}, {0x700, 0, 0, 0, 0, 1},
    {0x701, 1, 0, 0, 0, 1}, {0x702, 0, 0, 0, 0, 1}, {0x703, 0, 0, 0, 0, 1}, {0x704, 0, 0, 0, 0, 1},
    {0x800, 1, 0, 0, 0, 1}, {0x801, 0, 0, 0, 0, 1}, {0x802, 3, 0, 0, 0, 1}, {0x803, 0, 0, 0, 0, 1},
    {0x804, 0, 0, 0, 0, 1}, {0x805, 0, 0, 0, 0, 1}, {0x806, 2, 0, 0, 0, 1},
    {0xF00, ROOM_NO_SAVE, 0, 0, 0, 1}, {0xF01, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0xF02, ROOM_NO_SAVE, 0, 0, 0, 1}, {0xF03, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0xF04, ROOM_NO_SAVE, 0, 0, 0, 1}, {0xF05, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0xF06, ROOM_NO_SAVE, 0, 0, 0, 1}, {0xF07, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0xF08, ROOM_NO_SAVE, 0, 0, 0, 1}, {0xF09, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0xF0A, ROOM_NO_SAVE, 0, 0, 0, 1}, {0xF0B, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0xF0C, ROOM_NO_SAVE, 0, 0, 0, 1}, {0xF0D, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0xF0E, ROOM_NO_SAVE, 0, 0, 0, 1}, {0xF0F, ROOM_NO_SAVE, 0, 0, 0, 1},
    {0xF10, ROOM_NO_SAVE, 0, 0, 0, 1}, {ROOM_NONE, ROOM_NO_SAVE, 0, 0, 0, 0}
};
/* GUESS: the name; nothing reads it */
int SceRoomNum = ARRAY_NUM(SceRoomTable);

static cScenario Scenario;
cScenario *g_Sce = &Scenario;

void cScenario::systemInit() {
    m_Task.init(TASK_NUM, 0x1800, 0x30);
    m_Task.allocStack();
}

void cScenario::init() {
    m_Task.killAll();
    m_IsExtraGame = 0;
}

void cScenario::setRoom() {
    m_Task.killAll();
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_UNPLAYABLE);
    for (u32 i = 0; i < TASK_NUM; i++) {
        m_Task.offStopMask(i, STOP_SOFT_EVENT);
    }
    m_pRoom = SceRoomTable;
    while (m_pRoom->room != ROOM_NONE) {
        if (m_pRoom->room == Sys.m_RoomNo) {
            break;
        }
        m_pRoom++;
    }
    g_RoomSave.setRoom(Sys.m_RoomNo);
}

void cScenario::roomLoad() {
    g_EmSet.m_Stop1Time = 0;
    if (m_pRoom->pLoadFunc) {
        m_pRoom->pLoadFunc();
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_LOADED) || bitCk(&Sys.m_Flag584, cSys::FLAG584_FROM_TITLE)) {
        m_IsExtraGame = 0;
    }
}

void cScenario::roomInit() {
    m_MessNo = cMessage::MESS_NONE;
    m_pMoveFunc = 0;
    m_pExitFunc = 0;
    m_pExitArg = 0;
    m_pDoorExitFunc = 0;
    m_pDoorExitArg = 0;
    m_pSkipFunc = 0;
    m_pSkipArg = 0;
    m_SkipOk = false;
    m_SoftEventNum = 0;
    Sys.m_PickUpId = OBJ_ID_NONE;
    bitOff(m_Task.m_StopFlag, STOP_SOFT_EVENT);
    bitOff(m_Task.m_StopFlag, STOP_PLAYER_DEAD);
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_FUNC)) {
        WorldTime.roomInitBegin();
        if (m_pRoom->pInitFunc) {
            m_pRoom->pInitFunc();
        }
        WorldTime.roomInitEnd();
    }
}

/* the tasks of the room stand still while the player is dead */
inline void checkPlayerDead(cScenario *pSce) {
    if (Sys.m_RoomNo != ROOM_TITLE && Getplayer()) {
        if (!bitTest(pSce->m_Task.m_StopFlag, STOP_PLAYER_DEAD)) {
            if (Getplayer()->m_Hp <= 0) {
                bitOn(pSce->m_Task.m_StopFlag, STOP_PLAYER_DEAD);
                Sce()->endMess();
                bitOn(Sys.m_StopFlag2, cSys::STOP2_ACT_BTN);
            }
        } else if (Getplayer()->m_Hp > 0) {
            bitOff(pSce->m_Task.m_StopFlag, STOP_PLAYER_DEAD);
            bitOff(Sys.m_StopFlag2, cSys::STOP2_ACT_BTN);
        }
    }
}

void cScenario::moveBegin() {
    checkPlayerDead(this);
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME) || bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR) || flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER) || bitCk(Sys.m_StopFlag, cSys::STOP_SCENARIO) ||
        bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_FUNC)) {
        return;
    }
    Sys.m_PickUpId = OBJ_ID_NONE;
    if (!bitTest(m_Task.m_StopFlag, STOP_PLAYER_DEAD)) {
        g_SceAt.moveBegin();
    }
    if (m_pMoveFunc) {
        m_pMoveFunc();
    }
    g_ActBtn.move();
}

void cScenario::move() {
    checkPlayerDead(this);
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME) || bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR) || flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER) || bitCk(Sys.m_StopFlag, cSys::STOP_SCENARIO) ||
        bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_ROOM_FUNC)) {
        return;
    }
    cSceTaskManager *pTask = &m_Task;
    if (!bitTest(m_Task.m_StopFlag, STOP_PLAYER_DEAD)) {
        g_SceAt.move();
        if (m_pRoom->pMoveFunc) {
            m_pRoom->pMoveFunc();
        }
        pTask->move();
        checkSkip();
    } else {
        if (m_pRoom->pMoveFunc) {
            m_pRoom->pMoveFunc();
        }
        pTask->move();
    }
}

void cScenario::trans() {}

void cScenario::execRoomExitFunc() {
    if (m_pExitFunc) {
        ((void (*)(void *))m_pExitFunc)(m_pExitArg);
        m_pExitFunc = 0;
    }
}

void cScenario::roomExit() {
    execDoorExitFunc();
    execRoomExitFunc();
    m_Task.killAll();
}

int cScenario::taskExec(void (&func)(), int no) {
    no = m_Task.execute(func, no);
    clearTaskWork(no);
    return no;
}

int cScenario::taskExec(void (&func)(void *), void *arg, int no) {
    no = m_Task.execute(func, arg, no);
    clearTaskWork(no);
    return no;
}

int cScenario::taskExec(void *func, void *arg, int no) {
    no = m_Task.execute(func, arg, no);
    clearTaskWork(no);
    return no;
}

void cScenario::clearTaskWork(int no) {
    if (no >= 0) {
        memset(m_TaskWork[no], 0, sizeof(m_TaskWork[no]));
    }
}

void cScenario::startSoftEvent(eSoftEventType type) {
    if (++m_SoftEventNum > 1) {
        return;
    }
    m_SoftEventType = type;
    if (type == SOFT_EVENT_5) {
        HideModelMgr::g_Singleton.ResetHiddenModels();
        HideModelMgr::g_Singleton.ClearHiddenModelList();
    } else {
        bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_UNPLAYABLE);
        bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT);
        KeyStop();
        bitOn(Sys.m_StopFlag[0], cSys::STOP_ACT_BTN);
        bitOn(Sys.m_StopFlag[0], cSys::STOP_SCE_AT);
        bitOn(Sys.m_StopFlag2, cSys::STOP2_ACT_BTN);
        bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
        ((pl00 *)Getplayer())->clearActionButton();
        switch (m_SoftEventType) {
        case SOFT_EVENT_0:
        case SOFT_EVENT_1:
        case SOFT_EVENT_3:
            bitOn(Sys.m_StopFlag[0], cSys::STOP_COCKPIT);
            bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_EFFECT_STOP);
            bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_EFFECT_MOVE);
            HideModelMgr::g_Singleton.ResetHiddenModels();
            HideModelMgr::g_Singleton.ClearHiddenModelList();
            g_EmManage.setSuspend(true);
            setOmSuspend(true);
            SuspendEffObj(true);
            Getplayer()->setSuspend(true);
            bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_SUSPEND);
            break;
        case SOFT_EVENT_2:
            bitOn(Sys.m_StopFlag[0], cSys::STOP_COCKPIT);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_OM);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_SCROLL);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_VIB);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_CAMERA);
            break;
        case SOFT_EVENT_PLAY:
            bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT_PLAY);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_OM);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_VIB);
            break;
        case SOFT_EVENT_5:
            break;
        }
    }
    m_Task.onStopMask(m_Task.m_TaskNo, STOP_SOFT_EVENT);
    bitOn(m_Task.m_StopFlag, STOP_SOFT_EVENT);
}

void cScenario::endSoftEvent() {
    if (m_SoftEventNum <= 0 || --m_SoftEventNum > 0) {
        return;
    }
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_UNPLAYABLE);
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_KEY);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_ACT_BTN);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_SCE_AT);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_COCKPIT);
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_EFFECT_STOP);
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_EFFECT_MOVE);
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_SUSPEND);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_ACT_BTN);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_PL);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_EM);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_OM);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_SCROLL);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_VIB);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_CAMERA);
    switch (m_SoftEventType) {
    case SOFT_EVENT_0:
    case SOFT_EVENT_1:
    case SOFT_EVENT_3:
        bitOff(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
        SuspendEffObj(false);
        resetCam();
        break;
    case SOFT_EVENT_2:
        bitOff(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
        SuspendEffObj(false);
        break;
    case SOFT_EVENT_PLAY:
        bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT_PLAY);
        ((pl00 *)Getplayer())->reset();
        resetCam();
        break;
    case SOFT_EVENT_5:
        resetCam();
        break;
    }
    g_EmManage.setSuspend(false);
    setOmSuspend(false);
    Getplayer()->setSuspend(false);
    m_Task.offStopMask(m_Task.m_TaskNo, STOP_SOFT_EVENT);
    bitOff(m_Task.m_StopFlag, STOP_SOFT_EVENT);
}

bool cScenario::isEventStartOk() {
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_UNPLAYABLE)) {
        return false;
    }
    if (!((pl00 *)Getplayer())->isEventStartOk()) {
        return false;
    }
    return true;
}

void cScenario::waitEventStartOk() {
    while (!isEventStartOk()) {
        m_Task.sleep(1);
    }
}

int cScenario::setCam(const char *name) {
    return setCam(SearchCameraData(name));
}

int cScenario::setCam(u32 *data) {
    if (!data) {
        return 0;
    }
    bitOn(Sys.m_StopFlag[0], cSys::STOP_HIDE_MODEL);
    CamManager.setMotCamera(0);
    cMotCamera *pCam = &CamManager.m_MotCamera;
    pCam->setMotion((u32)data, 0, 0, 0.0f, 0, false);
    pCam->m_Frame = 0.0f;
    pCam->move();
    m_CamSet = 1;
    return 1;
}

void cScenario::resetCam() {
    bitOff(Sys.m_StopFlag[0], cSys::STOP_HIDE_MODEL);
    cPlCamera *pCam = &CamManager.m_PlCamera;
    if (pCam) {
        pCam->setCamUpdate(0);
    }
    CamManager.setPlCamera(0);
    ((pl00 *)Getplayer())->clearMotionCam(0, 1);
    m_CamSet = 0;
}

bool cScenario::isCamEnd() {
    if (!m_CamSet) {
        return true;
    }
    if (CamManager.m_MotCamera.m_Flag & (1 << cMotCamera::FLAG_END)) {
        m_CamSet = 0;
        return true;
    }
    return false;
}

void cScenario::waitCam() {
    while (!isCamEnd()) {
        Sce()->sleep(1);
    }
}

void cScenario::execUpCut(u16 mess, const char *cam, bool asTask, u8 noWait, int no) {
    execUpCut(mess, cam ? SearchCameraData(cam) : 0, asTask, noWait, no);
}

void cScenario::execUpCut(u16 mess, u32 *cam, bool asTask, u8 noWait, int no) {
    m_UpCutMess = mess;
    m_pUpCutCam = cam;
    m_UpCutTask = asTask;
    m_UpCutNoWait = noWait;
    if (asTask == true) {
        do { /* FAKE: the loop that runs once; the number stays in the variable of the parameter */
            no = taskExec(upCutTask, no);
        } while (0);
        m_Task.onStopMask(no, STOP_SOFT_EVENT);
    } else {
        upCutTask();
    }
}

void upCutTask() {
    bool isCam = false;
    if (Sce()->m_pUpCutCam) {
        isCam = true;
        Sce()->setCam(Sce()->m_pUpCutCam);
    }
    bool isMess = false;
    if (Sce()->m_UpCutMess != cMessage::MESS_NONE) {
        isMess = true;
        Sce()->setMess(Sce()->m_UpCutMess);
    }
    eSoftEventType type = SOFT_EVENT_1;
    if (!isCam && isMess == true) {
        type = SOFT_EVENT_2;
    } else if (isCam == true && !isMess) {
        type = SOFT_EVENT_3;
    }
    Sce()->startSoftEvent(type);
    if (isMess == true) {
        if (Sce()->isUpCutWait()) {
            Sce()->waitMess();
        }
    } else if (isCam) {
        if (Sce()->isUpCutWait()) {
            Sce()->waitCam();
        }
    }
    Sce()->endSoftEvent();
    if (Sce()->m_UpCutTask == true) {
        Sce()->exit();
    }
}

void cScenario::setMess(u32 no) {
    if (m_MessNo != cMessage::MESS_NONE) {
        endMess();
    }
    if (Message->create(no, 0, 0, 0) != cMessage::MESS_NONE) {
        m_MessNo = no;
    }
}

bool cScenario::isMess() {
    if (m_MessNo == cMessage::MESS_NONE) {
        return false;
    }
    return Message->ckMessage(m_MessNo);
}

void cScenario::endMess() {
    if (m_MessNo != cMessage::MESS_NONE) {
        Message->deleteMessNo(m_MessNo);
        m_MessNo = cMessage::MESS_NONE;
    }
}

void cScenario::waitMess() {
    while (isMess() == true) {
        Sce()->sleep(1);
    }
    endMess();
}

void cScenario::moveObjPos(cGameObj *pObj, f32 x, f32 y, f32 z, f32 angY) {
    bool isPlayer = pObj->m_Id == OBJ_ID_PL;
    if (!isPlayer) {
        pObj->setPosAng(cVec(x, y, z), angY);
    } else {
        setPlayerPos(cVec(x, y, z), angY);
    }
}

void cScenario::beginRoomJump(u8 no, u8 kind, u32 flag, u8 isNoMap) {
    Door.setDoorJump(no, kind, flag, isNoMap);
}

void cScenario::beginRoomJump(u16 room, const cVec &pos, f32 angY, u8 kind, u32 flag, u8 isNoMap) {
    Door.setRoomJump(room, pos, angY, kind, flag, isNoMap);
}

void cScenario::beginRoomJumpForce(u16 room, const cVec &pos, f32 angY, u8 kind, u32 flag, u8 isNoMap) {
    Door.setJump(room, pos, angY, kind, flag, isNoMap);
}

void cScenario::beginExtraGame(u16 room, const cVec &pos, f32 angY) {
    if (m_IsExtraGame) {
        return;
    }
    g_EmManage.ReleaseEmAll();
    m_IsExtraGame = 1;
    m_BackRoomNo = Sys.m_RoomNo;
    m_BackPos = *Getplayer()->getPos();
    m_BackAngY = Getplayer()->getRot()->y;
    execRoomExitFunc();
    SaveManager()->setCheckPoint(false, 0, 0);
    bitOn(Sys.m_Flag584, cSys::FLAG584_BATTLE_GAME);
    cVec jumpPos(pos);
    switch (Sys.m_RoomNo) {
    case 0x105:
        jumpPos.set(0.0f, 1.05f, 5.5f);
        room = 0x42;
        angY = PI;
        break;
    case 0x102:
        jumpPos.set(4.8f, 1.6f, 0.0f);
        room = 0x44;
        angY = -PI / 2.0f;
        break;
    case 0x300:
        jumpPos.set(0.0f, 0.0f, 2.0f);
        room = 0x41;
        angY = PI;
        break;
    case 0x404:
        jumpPos.set(4.8f, 1.6f, 0.0f);
        room = 0x4C;
        angY = -PI / 2.0f;
        break;
    case 0x503:
        jumpPos.set(0.0f, 1.6f, 5.5f);
        room = 0x43;
        angY = PI;
        break;
    case 0x607:
        jumpPos.set(0.0f, 1.05f, 5.5f);
        room = 0x40;
        angY = PI;
        break;
    case 0x701:
        jumpPos.set(4.8f, 1.6f, 0.0f);
        room = 0x4D;
        angY = -PI / 2.0f;
        break;
    case 0x204:
        jumpPos.set(0.0f, 41.66f, 5.0f);
        room = 0x45;
        angY = PI;
        break;
    case 0x802:
        jumpPos.set(0.0f, 41.66f, 5.0f);
        room = 0x45;
        angY = PI;
        break;
    }
    beginRoomJump(room, jumpPos, angY, 0, 0, 1);
}

void cScenario::endExtraGame() {
    if (m_IsExtraGame == 1) {
        m_IsExtraGame = 0;
        u16 room = m_BackRoomNo;
        cVec pos(m_BackPos);
        f32 angY = m_BackAngY;
        bool isDead = Getplayer()->m_Hp == 0;
        SaveManager()->endExtraGame();
        if (!isDead) {
            Sce()->beginRoomJump(room, pos, angY, 0, 2, 1);
        } else {
            Sce()->beginRoomJump(room, pos, angY, 0, 0, 1);
        }
        bitOn(Sys.m_Flag584, cSys::FLAG584_EXTRA_GAME_END);
        bitOff(Sys.m_Flag584, cSys::FLAG584_BATTLE_GAME);
    }
}

void cScenario::beginCasinoBattle() {
    bitOn(CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_COLISEUM);
    cVec pos(*Getplayer()->getPos());
    cVec rot(*Getplayer()->getRot());
    Sce()->m_BackRoomNo = 0;
    Sce()->m_BackPos = pos;
    Sce()->m_BackAngY = rot.y;
    SaveManager()->setCheckPoint(false, 0, 0);
    bitOn(Sys.m_Flag584, cSys::FLAG584_BATTLE_GAME);
}

void cScenario::endCasinoBattle() {
    SaveManager()->endCasinoBattle();
    bitOff(Sys.m_Flag584, cSys::FLAG584_BATTLE_GAME);
    bitOff(CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_COLISEUM);
}

void cScenario::beginKurohukuBattle() {
    bitOn(g_CasinoWork.m_Flag, CasinoWork::BIT_KUROHUKU);
    cVec pos(4.2f, 0.0f, -44.2f);
    Sce()->m_BackRoomNo = 0;
    Sce()->m_BackPos = pos;
    Sce()->m_BackAngY = -PI / 2.0f;
    SaveManager()->setCheckPoint(false, 0, 0);
    bitOn(Sys.m_Flag584, cSys::FLAG584_BATTLE_GAME);
    Sce()->beginRoomJump(0x4F, cVec(0.0f, 0.0f, 0.0f), 0.0f, 0, 0x80000000, 1);
}

void cScenario::endKurohukuBattle() {
    u16 room = m_BackRoomNo;
    cVec pos(m_BackPos);
    f32 angY = m_BackAngY;
    SaveManager()->endKurohukuBattle();
    if (bitTest(g_CasinoWork.m_Flag, CasinoWork::BIT_KUROHUKU_WIN)) {
        Sce()->beginRoomJump(room, pos, angY, 0, 2, 1);
    } else {
        Sce()->beginRoomJump(room, pos, angY, 0, 0, 1);
    }
    bitOff(Sys.m_Flag584, cSys::FLAG584_BATTLE_GAME);
    bitOff(g_CasinoWork.m_Flag, CasinoWork::BIT_KUROHUKU);
    bitOff(g_CasinoWork.m_Flag, CasinoWork::BIT_KUROHUKU_WIN);
}

int cScenario::getObjIdFromStr(const char *name) {
    int id;
    if (name[0] == 'p' && name[1] == 'l') {
        id = OBJ_ID_PL;
    } else if (name[0] == 'e' && name[1] == 'm') {
        id = OBJ_ID_EM;
    } else if (name[0] == 'o' && name[1] == 'm') {
        id = OBJ_ID_OM;
    } else if (name[0] == 'o' && name[1] == 'l') {
        id = OBJ_ID_OL;
    } else if (name[0] == 'e' && name[1] == 'f') {
        id = OBJ_ID_EF;
    } else if (name[0] == 'e' && name[1] == 'l') {
        id = OBJ_ID_EL;
    } else {
        return OBJ_ID_NONE;
    }
    id += (name[2] >= 'a' ? name[2] - 'a' + 10 : name[2] - '0') << 4;
    id += name[3] >= 'a' ? name[3] - 'a' + 10 : name[3] - '0';
    return id;
}

/* the groups of the objects */
struct OBJ_ID_GROUP {
    char name[4];
    int id;
};

static OBJ_ID_GROUP ObjIdGroup[] = {
    {"pl", OBJ_ID_PL}, {"em", OBJ_ID_EM}, {"om", OBJ_ID_OM}, {"ol", OBJ_ID_OL}, {"el", OBJ_ID_EL}
};

int cScenario::getStrFromObjId(char *name, eObjId id) {
    for (u32 i = 0; i < ARRAY_NUM(ObjIdGroup); i++) {
        if ((id & 0xFF00) == ObjIdGroup[i].id) {
            return sprintf(name, "%s%02x", ObjIdGroup[i].name, id & 0xFF);
        }
    }
    return sprintf(name, "????");
}

void cScenario::SetRoomExitFunc(void *func, void *arg) {
    m_pExitFunc = func;
    m_pExitArg = arg;
}

void cScenario::SetDoorExitFunc(void *func, void *arg) {
    m_pDoorExitFunc = func;
    m_pDoorExitArg = arg;
}

void cScenario::execDoorExitFunc() {
    if (m_pDoorExitFunc) {
        ((void (*)(void *))m_pDoorExitFunc)(m_pDoorExitArg);
        m_pDoorExitFunc = 0;
    }
}

int cScenario::checkSkip() {
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT)) {
        return 0;
    }
    if (flagTest(Sys.m_Flag5e4[0], cSys::FLAG5E4_SKIP)) {
        return 1;
    }
    if (!m_SkipOk) {
        return 0;
    }
    if (!(Sys.m_Key.m_Push & KEY_EVENT_SKIP)) {
        return 0;
    }
    bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_SKIP);
    Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    taskExec(skipTask, 0);
    Sce()->m_Task.m_pWork[Sce()->m_SkipTaskNo].kill();
    m_SkipOk = false;
    return 1;
}

static void skipTask() {
    while (Fade.m_Status) {
        Sce()->sleep(1);
    }
    if (Sce()->m_SkipFlagNo >= 0 && Sce()->m_SkipFlagNo < 64) {
        bitOnTop(&Sys.m_RoomWorkFlag, Sce()->m_SkipFlagNo);
    }
    Message->deleteAll();
    Snd.SeFadeOutScene();
    KillScenarioEffect();
    if (Sce()->m_pSkipFunc) {
        Sce()->taskExec(Sce()->m_pSkipFunc, Sce()->m_pSkipArg, Sce()->m_SkipTaskNo);
    }
    if (Sce()->m_SkipFadeIn) {
        Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    }
    bitOff(Sys.m_Flag5e4[0], cSys::FLAG5E4_SKIP);
    Sce()->exit();
}

SCE_ROOM_DATA *cScenario::getRoomData(u16 room) {
    for (SCE_ROOM_DATA *pData = SceRoomTable; pData->room != ROOM_NONE; pData++) {
        if (pData->room == room) {
            return pData;
        }
    }
    return 0;
}

void cScenario::setOmSuspend(bool on) {
    for (cObjBase **p = objbaseArray.begin(); p < objbaseArray.end(); p++) {
        cOmBase *pOm = (cOmBase *)*p;
        if (isIdInRange(pOm->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            if (on == true) {
                if (!bitTest(pOm->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND)) {
                    pOm->m_ModelFlag |= cObj::MODEL_SUSPEND;
                }
            } else {
                pOm->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
            }
        }
    }
}

bool cScenario::isOmBreak(cOmBase *pOm) {
    if (!pOm) {
        return true;
    }
    if (g_RoomSave.isOmBreak(pOm->m_SaveName) == true) {
        return true;
    }
    if (bitTest(pOm->m_OmStat, cOmBase::OM_STAT_NO_BREAK)) {
        return true;
    }
    return false;
}

bool cScenario::isOmBreak(const char *name) {
    return isOmBreak(objbaseArray.SearchOM(name));
}

bool cScenario::isOmBreak(u64 name) {
    return isOmBreak(objbaseArray.SearchOM(name));
}

bool cScenario::isOmBreak(u16 room, const char *name) {
    return g_RoomSave.isOmBreak(room, nameToU64(name));
}

bool cScenario::isOmBreak(u16 room, u64 name) {
    return g_RoomSave.isOmBreak(room, name);
}

void cScenario::setOmBreak(const char *name) {
    g_RoomSave.setOmBreak(nameToU64(name));
}

void cScenario::setOmBreak(u64 name) {
    g_RoomSave.setOmBreak(name);
}
