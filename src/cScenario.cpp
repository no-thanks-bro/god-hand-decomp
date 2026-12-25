#include <new>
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
#include "classFADE.h"
#include "include_asm.h"
#include "objId.h"
#include "pad.h"
#include "pl00.h"
#include "stageData.h"
#include "stdio.h"
#include "string.h"

struct cActionButton;
struct cWorldTime;
extern cActionButton g_ActBtn;
extern cWorldTime WorldTime;

extern "C" void func_00126770(pl00 *);
extern "C" int func_0012BAF0(pl00 *);
extern "C" void func_001F7360(cActionButton *);
extern "C" void func_001FFE60(cDoor *, u8, u8, u32, u8);
extern "C" void func_001FFEB8(cDoor *, u16, const cVec &, f32, u8, u32, u8);
extern "C" void func_002BFC80(cSaveManager *);
extern "C" void func_002C0038(cSaveManager *);
extern "C" void func_002C02E8(cSaveManager *);
extern "C" void func_002C14F8(cSceAtManager *);
extern "C" void func_002C1540(cSceAtManager *);
extern "C" void func_002CA6B0(cSnd *);
extern "C" void func_002D9BD0(cWorldTime *);
extern "C" void func_002D9BD8(cWorldTime *);
extern "C" void func_002FA470(bool); /* stops the effects or lets them go on */
extern "C" void func_00306140();

enum {
    ROOM_NONE = 0xFFFF,
    TASK_NUM = 16,
    /* the numbers of the bits of cTaskManager::m_StopFlag */
    STOP_SOFT_EVENT = 0,
    STOP_PLAYER_DEAD = 1
};

void upCutTask();
static void skipTask();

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
    bitOff(Sys.m_Flag5e4[0], 30);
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
    if (flagTest(Sys.m_Flag584, 6) || bitCk(&Sys.m_Flag584, 9)) {
        m_IsExtraGame = 0;
    }
}

void cScenario::roomInit() {
    m_MessNo = cMessage::MESS_NONE;
    field_0x104 = 0;
    m_pExitFunc = 0;
    m_pExitArg = 0;
    m_pDoorExitFunc = 0;
    m_pDoorExitArg = 0;
    m_pSkipFunc = 0;
    m_pSkipArg = 0;
    m_SkipOk = false;
    m_SoftEventNum = 0;
    Sys.m_Unknown610 = 0xFFFF;
    bitOff(m_Task.m_StopFlag, STOP_SOFT_EVENT);
    bitOff(m_Task.m_StopFlag, STOP_PLAYER_DEAD);
    if (!bitCk(Sys.m_Flag58c, 32)) {
        func_002D9BD0(&WorldTime);
        if (m_pRoom->pInitFunc) {
            m_pRoom->pInitFunc();
        }
        func_002D9BD8(&WorldTime);
    }
}

/* the tasks of the room stand still while the player is dead */
inline void checkPlayerDead(cScenario *sce) {
    if (Sys.m_RoomNo != 0x20 && Getplayer()) {
        if (!bitTest(sce->m_Task.m_StopFlag, STOP_PLAYER_DEAD)) {
            if (Getplayer()->m_Hp <= 0) {
                bitOn(sce->m_Task.m_StopFlag, STOP_PLAYER_DEAD);
                Sce()->endMess();
                bitOn(Sys.m_StopFlag2, 20);
            }
        } else if (Getplayer()->m_Hp > 0) {
            bitOff(sce->m_Task.m_StopFlag, STOP_PLAYER_DEAD);
            bitOff(Sys.m_StopFlag2, 20);
        }
    }
}

void cScenario::moveBegin() {
    checkPlayerDead(this);
    if (bitCk(Sys.m_Flag58c, 31) || bitCk(Sys.m_Flag5e4, 27) || flagTest(Sys.m_Flag584, 3) || bitCk(Sys.m_StopFlag, 16) ||
        bitCk(Sys.m_Flag58c, 32)) {
        return;
    }
    Sys.m_Unknown610 = 0xFFFF;
    if (!bitTest(m_Task.m_StopFlag, STOP_PLAYER_DEAD)) {
        func_002C1540(&g_SceAt);
    }
    if (field_0x104) {
        field_0x104();
    }
    func_001F7360(&g_ActBtn);
}

INCLUDE_ASM(move__9cScenario);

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

INCLUDE_ASM(startSoftEvent__9cScenario14eSoftEventType);

INCLUDE_ASM(endSoftEvent__9cScenario);

int cScenario::isEventStartOk() {
    if (bitCk(Sys.m_Flag5e4, 30)) {
        return 0;
    }
    return func_0012BAF0((pl00 *)Getplayer()) != 0;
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
    bitOn(Sys.m_StopFlag[0], 21);
    CamManager.setMotCamera(0);
    cMotCamera *cam = &CamManager.m_MotCamera;
    cam->setMotion((u32)data, 0, 0, 0.0f, 0, false);
    cam->field_0x3a8 = 0.0f;
    cam->move();
    m_CamSet = 1;
    return 1;
}

void cScenario::resetCam() {
    bitOff(Sys.m_StopFlag[0], 21);
    cPlCamera *cam = &CamManager.m_PlCamera;
    if (cam) {
        cam->setCamUpdate(0);
    }
    CamManager.setPlCamera(0);
    ((pl00 *)Getplayer())->clearMotionCam(0, 1);
    m_CamSet = 0;
}

int cScenario::isCamEnd() {
    if (!m_CamSet) {
        return 1;
    }
    if (CamManager.m_MotCamera.m_Flag & (1 << cMotCamera::FLAG_END)) {
        m_CamSet = 0;
        return 1;
    }
    return 0;
}

void cScenario::waitCam() {
    while (!isCamEnd()) {
        Sce()->sleep(1);
    }
}

void cScenario::execUpCut(u16 mess, const char *cam, bool asTask, u8 noWait, int no) {
    execUpCut(mess, cam ? SearchCameraData(cam) : 0, asTask, noWait, no);
}

INCLUDE_ASM(execUpCut__9cScenarioUsPUibUci);

INCLUDE_ASM(upCutTask__Fv);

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

void cScenario::moveObjPos(cGameObj *obj, f32 x, f32 y, f32 z, f32 angY) {
    bool isPlayer = obj->m_Id == OBJ_ID_PL;
    if (!isPlayer) {
        obj->setPosAng(cVec(x, y, z), angY);
    } else {
        setPlayerPos(cVec(x, y, z), angY);
    }
}

void cScenario::beginRoomJump(u8 a, u8 b, u32 c, u8 d) {
    func_001FFE60(&Door, a, b, c, d);
}

void cScenario::beginRoomJump(u16 room, const cVec &pos, f32 angY, u8 a, u32 b, u8 c) {
    func_001FFEB8(&Door, room, pos, angY, a, b, c);
}

void cScenario::beginRoomJumpForce(u16 room, const cVec &pos, f32 angY, u8 a, u32 b, u8 c) {
    Door.setJump(room, pos, angY, a, b, c);
}

INCLUDE_ASM(beginExtraGame__9cScenarioUsRC4cVecf);

void cScenario::endExtraGame() {
    if (m_IsExtraGame == 1) {
        m_IsExtraGame = 0;
        u16 room = m_BackRoomNo;
        cVec pos(m_BackPos);
        f32 angY = m_BackAngY;
        bool isDead = Getplayer()->m_Hp == 0;
        func_002BFC80(SaveManager());
        if (!isDead) {
            Sce()->beginRoomJump(room, pos, angY, 0, 2, 1);
        } else {
            Sce()->beginRoomJump(room, pos, angY, 0, 0, 1);
        }
        bitOn(Sys.m_Flag584, 24);
        bitOff(Sys.m_Flag584, 27);
    }
}

void cScenario::beginCasinoBattle() {
    bitOn(CoreSave.m_pSave->m_Flag, 26);
    cVec pos(*Getplayer()->getPos());
    cVec rot(*Getplayer()->getRot());
    Sce()->m_BackRoomNo = 0;
    Sce()->m_BackPos = pos;
    Sce()->m_BackAngY = rot.y;
    SaveManager()->setCheckPoint(false, 0, 0);
    bitOn(Sys.m_Flag584, 27);
}

void cScenario::endCasinoBattle() {
    func_002C0038(SaveManager());
    bitOff(Sys.m_Flag584, 27);
    bitOff(CoreSave.m_pSave->m_Flag, 26);
}

void cScenario::beginKurohukuBattle() {
    bitOn(g_CasinoWork.m_Flag, 3);
    cVec pos(4.2f, 0.0f, -44.2f);
    Sce()->m_BackRoomNo = 0;
    Sce()->m_BackPos = pos;
    Sce()->m_BackAngY = -1.5707964f;
    SaveManager()->setCheckPoint(false, 0, 0);
    bitOn(Sys.m_Flag584, 27);
    Sce()->beginRoomJump(0x4F, cVec(0.0f, 0.0f, 0.0f), 0.0f, 0, 0x80000000, 1);
}

void cScenario::endKurohukuBattle() {
    u16 room = m_BackRoomNo;
    cVec pos(m_BackPos);
    f32 angY = m_BackAngY;
    func_002C02E8(SaveManager());
    if (bitTest(g_CasinoWork.m_Flag, 4)) {
        Sce()->beginRoomJump(room, pos, angY, 0, 2, 1);
    } else {
        Sce()->beginRoomJump(room, pos, angY, 0, 0, 1);
    }
    bitOff(Sys.m_Flag584, 27);
    bitOff(g_CasinoWork.m_Flag, 3);
    bitOff(g_CasinoWork.m_Flag, 4);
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
    {"pl", OBJ_ID_PL}, {"em", OBJ_ID_EM}, {"om", OBJ_ID_OM}, {"ol", OBJ_ID_OL}, {"el", OBJ_ID_EL},
};

void cScenario::getStrFromObjId(char *name, eObjId id) {
    for (u32 i = 0; i < 5; i++) {
        if ((id & 0xFF00) == ObjIdGroup[i].id) {
            sprintf(name, "%s%02x", ObjIdGroup[i].name, id & 0xFF);
            return;
        }
    }
    sprintf(name, "????");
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
    if (bitCk(Sys.m_Flag5e4, 29)) {
        return 0;
    }
    if (flagTest(Sys.m_Flag5e4[0], 4)) {
        return 1;
    }
    if (!m_SkipOk) {
        return 0;
    }
    if (!(Sys.m_Key.m_Push & 0x800000)) {
        return 0;
    }
    bitOn(Sys.m_Flag5e4[0], 4);
    Fade.start(0, 8, 0, 0, 0xFF000000, 15);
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
        bitOnTop(&Sys.m_Flag5ec, Sce()->m_SkipFlagNo);
    }
    Message->deleteAll();
    func_002CA6B0(&Snd);
    func_00306140();
    if (Sce()->m_pSkipFunc) {
        Sce()->taskExec(Sce()->m_pSkipFunc, Sce()->m_pSkipArg, Sce()->m_SkipTaskNo);
    }
    if (Sce()->m_SkipFadeIn) {
        Fade.start(0, 8, 0, 0xFF000000, 0, 15);
    }
    bitOff(Sys.m_Flag5e4[0], 4);
    Sce()->exit();
}

SCE_ROOM_DATA *cScenario::getRoomData(u16 room) {
    for (SCE_ROOM_DATA *data = SceRoomTable; data->room != ROOM_NONE; data++) {
        if (data->room == room) {
            return data;
        }
    }
    return 0;
}

void cScenario::setOmSuspend(bool on) {
    for (cObjBase **p = objbaseArray.m_pList->m_pBegin; p < objbaseArray.m_pList->m_pEnd; p++) {
        cOmBase *om = (cOmBase *)*p;
        if (isIdInRange(om->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            if (on == true) {
                if (!bitTest(om->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND)) {
                    om->m_ModelFlag |= 0x8000;
                }
            } else {
                om->m_ModelFlag &= ~0x8000;
            }
        }
    }
}

int cScenario::isOmBreak(cOmBase *om) {
    if (!om) {
        return 1;
    }
    if (g_RoomSave.isOmBreak(om->m_SaveName) == 1) {
        return 1;
    }
    if (bitTest(om->m_OmStat, cOmBase::OM_STAT_NO_BREAK)) {
        return 1;
    }
    return 0;
}

int cScenario::isOmBreak(const char *name) {
    return isOmBreak(objbaseArray.SearchOM(name));
}

int cScenario::isOmBreak(u64 name) {
    return isOmBreak(objbaseArray.SearchOM(name));
}

int cScenario::isOmBreak(u16 room, const char *name) {
    return g_RoomSave.isOmBreak(room, nameToU64(name));
}

int cScenario::isOmBreak(u16 room, u64 name) {
    return g_RoomSave.isOmBreak(room, name);
}

void cScenario::setOmBreak(const char *name) {
    g_RoomSave.setOmBreak(nameToU64(name));
}

void cScenario::setOmBreak(u64 name) {
    g_RoomSave.setOmBreak(name);
}
