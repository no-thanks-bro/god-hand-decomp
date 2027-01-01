#include <new>

#include "bit.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cObjBaseArray.h"
#include "cOl29.h"
#include "cOm53.h"
#include "cOmDoor.h"
#include "cOmDoor2.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "pl00.h"
#include "r6xx.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_ENEMIES_COME = 0x1000,
    MESS_TOLD_YOU = 0x1001,
    MESS_THANKS = 0x1002,
    MESS_DOOR_OPENED = 0x1003,
    MESS_PUNISHED = 0x1004,
    MESS_LOOK_ALIKE = 0x1005
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_GATE = 185
};

/* The first room of stage 6: two fights, a gate that the last enemy opens, and a third fight with a lift for the one who
   goes to the sliding door. */
class cR600 {
public:
    _R600_MESS_HIT m_Mess[2]; /* 0x000 what the two that run away say */
    cOmDoor2 *m_pDoor;        /* 0x148 opens in the first fight */
    cOm53 *m_pLift;           /* 0x14C */
};

/* the flags of the room, see cRoomSave::ckFlag */
enum {
    ROOM_FLAG_BATTLE_2 = 0, /* the second fight has begun */
    ROOM_FLAG_END = 1,      /* the player is behind the gate */
    ROOM_FLAG_DOOR = 2,     /* the door is open */
    ROOM_FLAG_REEL = 3      /* the player has got the technique */
};
/* the bits of Sys.m_RoomWorkFlag */
enum {
    BIT_BATTLE_2_END = 31,
    BIT_LIFT_BEGIN = 30, /* the fight with the lift */
    BIT_LIFT_END = 29
};

enum {
    AT_BATTLE_1 = 0,
    AT_BATTLE_2 = 2,
    AT_LEADER = 3,
    AT_BATTLE_2_EM = 4, /* where an enemy of the first fight stays for the second */
    AT_DOOR = 5,
    AT_START_0 = 6,
    AT_START_1 = 7,
    AT_END = 8,
    AT_SLIDE = 9,
    AT_CLIFF = 11
};

/* setGate */
enum {
    GATE_OPEN,
    GATE_CLOSE_FIX,
    GATE_OPEN_FIX /* does nothing here */
};

/* setSlide */
enum {
    SLIDE_OPEN,
    SLIDE_CLOSE,
    SLIDE_OPEN_FIX, /* ..._FIX: at once */
    SLIDE_CLOSE_FIX
};

static cR600 *pRoom;
inline cR600 *&Room() { return pRoom; }

static void initRoom();
static void taskStartEm();
static void taskBattle1(); /* the first fight */
static void taskCheckBattle2();
static void taskBattle2();
static void taskStartLeader();
static void taskLastEm();
static void taskCheckEnd();
static void taskLiftBattle();
static void taskSlide();
static void setGate(int mode);
static int isSlideOpen();
static void setSlide(int mode);
static void taskLookCliff();
static void taskCliffButton();

void R600End();

void R600Init() {
    Room() = new cR600;
    initRoom();
    Sce()->SetRoomExitFunc((void *)R600End, 0);
}

static void initRoom() {
    if (!g_RoomSave.ckFlag(ROOM_FLAG_REEL) && !CoreSave.ckGodReel(COMMAND_LA_BOMBA_2)) {
        getCockpit()->m_Scroll.OnScroll(COMMAND_LA_BOMBA_2, 0);
        CoreSave.setGodReel(COMMAND_LA_BOMBA_2);
        g_RoomSave.onFlag(ROOM_FLAG_REEL);
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    if (!g_RoomSave.ckFlag(ROOM_FLAG_BATTLE_2)) {
        Sce()->taskExec(taskStartEm, -1);
        Sce()->taskExec(taskBattle1, -1);
        Sce()->taskExec(taskCheckBattle2, -1);
        Sce()->taskExec(taskCheckEnd, -1);
        setGate(GATE_CLOSE_FIX);
    } else {
        cEmWrap ems[] = {0, 1, 2, 3, 4, 6, 15, 16};
        for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
            ems[i].release();
        }
        if (!g_RoomSave.ckFlag(ROOM_FLAG_END)) {
            Sce()->taskExec(taskBattle2, -1);
            Sce()->taskExec(taskCheckEnd, -1);
            setGate(GATE_CLOSE_FIX);
        } else {
            setGate(GATE_OPEN_FIX);
        }
    }
    bitOff(Sys.m_RoomWorkFlag, BIT_LIFT_BEGIN);
    bitOff(Sys.m_RoomWorkFlag, BIT_LIFT_END);
    g_SceAt.AtDataSet_exec(AT_SLIDE, -1, (void *)taskSlide, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_CLIFF, -1, (void *)taskLookCliff, 0, AREA_TRG_NONE);
    Sce()->taskExec(taskCliffButton, -1);
    cOmBase *pPan = objbaseArray.SearchOM("pan001");
    if (pPan) {
        pPan->m_DropItem = (eObjId)(OBJ_ID_ITEM_SKILL + PL_SKILL_STOMPING_FIST);
    }
    cOmBase *pDoor = objbaseArray.SearchOM("door01");
    Room()->m_pDoor = (cOmDoor2 *)pDoor;
    if (Room()->m_pDoor) {
        if (g_RoomSave.ckFlag(ROOM_FLAG_DOOR)) {
            ReleaseObj(Room()->m_pDoor);
        } else {
            Room()->m_pDoor->setCloseFix();
        }
    }
    cObj *pLift = CreateObj(OBJ_ID_OM53, OBJ_ID_NONE);
    Room()->m_pLift = (cOm53 *)pLift;
    if (Room()->m_pLift) {
        Room()->m_pLift->Initialize();
        Room()->m_pLift->setDownPos(-56.5f);
        Room()->m_pLift->m_pPos->set(5.25f, -45.39f, 70.77f);
        Room()->m_pLift->m_Rot.set(0.0f, -2.47f, 0.0f);
        Room()->m_pLift->setRiseWaitTime(60);
    }
}

void R600Move() {
}

void R600End() {
}

/* the enemies on the way, one after the other */
static void taskStartEm() {
    while (1) {
        if (g_SceAt.isHit(AT_START_0, SCE_HIT_IN)) {
            cEmWrap em(61);
            em.StartAction();
            cEm00 *pObj = EmManage().GetEm(em.getNo());
            Snd.SeCall(SE_BLK_ROOM, 105, *pObj, 0, 0, 0, 0);
            break;
        }
        Sce()->sleep(1);
    }
    while (1) {
        if (g_SceAt.isHit(AT_START_1, SCE_HIT_IN)) {
            cEmWrap ems[] = {59, 60, 62, 63};
            for (int i = 0; i < ARRAY_NUM(ems); i++) {
                ems[i].StartAction();
            }
            cEm00 *pObj = EmManage().GetEm(ems[1].getNo());
            Snd.SeCall(SE_BLK_ROOM, 106, *pObj, 0, 0, 0, 0);
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

static void taskBattle1() {
    while (!g_SceAt.isHit(AT_BATTLE_1, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_BATTLE_1);
    cEmWrap first[] = {0, 1};
    cEmWrap second[] = {2, 3};
    cEmWrap others[] = {4, 6, 15, 16};
    for (int i = 0; i < ARRAY_NUM(first); i++) {
        if (!first[i].CkActive()) {
            first[i].StartAction();
            first[i].setGoto(first[i].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        }
    }
    while (1) {
        int num = 0;
        for (int i = 0; i < ARRAY_NUM(first); i++) {
            if (first[i].isDead()) {
                num++;
            }
        }
        if (num >= 2 || g_SceAt.isHit(AT_DOOR, SCE_HIT_IN)) {
            break;
        }
        Sce()->sleep(1);
    }
    if (g_RoomSave.ckFlag(ROOM_FLAG_BATTLE_2)) {
        Sce()->exit();
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    Room()->m_pDoor->setOpen();
    g_RoomSave.onFlag(ROOM_FLAG_DOOR);
    for (u32 i = 0; i < ARRAY_NUM(second); i++) {
        second[i].setSuspend(false);
        g_EmSet.setEm(second[i].getNo());
        second[i].setGoto(second[i].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    }
    for (u32 i = 0; i < ARRAY_NUM(others); i++) {
        others[i].setSuspend(false);
    }
    Sce()->setCam("A01");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    ReleaseObj(Room()->m_pDoor);
    cEmWrap ems[] = {0, 1, 2, 3, 4, 6};
    while (1) {
        u32 num = 0;
        for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
            if (ems[i].isDead() || g_SceAt.AtHitCheckNo(ems[i].getPos(), AT_BATTLE_2_EM)) {
                num++;
            }
        }
        if (num >= 6) {
            break;
        }
        Sce()->sleep(1);
    }
    cEmWrap human0(15);
    cEmWrap human1(16);
    if (!human0.isDead()) {
        human0.SetEscPos(human0.getPos());
        human0.StartEscape();
        Room()->m_Mess[0].m_MessNo = MESS_PUNISHED;
        Room()->m_Mess[0].m_EmNo = 15;
        setHmMess(&Room()->m_Mess[0]);
    }
    if (!human1.isDead()) {
        human1.SetEscPos(human1.getPos());
        human1.StartEscape();
        if (!human0.isDead()) {
            Room()->m_Mess[1].m_MessNo = MESS_LOOK_ALIKE;
        } else {
            Room()->m_Mess[1].m_MessNo = MESS_PUNISHED;
        }
        Room()->m_Mess[1].m_EmNo = 16;
        setHmMess(&Room()->m_Mess[1]);
    }
    Sce()->exit();
}

static void taskCheckBattle2() {
    while (!g_SceAt.isHit(AT_BATTLE_2, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_BATTLE_2);
    g_RoomSave.onFlag(ROOM_FLAG_BATTLE_2);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->taskExec(taskBattle2, -1);
    Sce()->exit();
}

static void taskBattle2() {
    cEmWrap old[] = {0, 1, 2, 3, 4, 6, 15, 16};
    for (u32 i = 0; i < ARRAY_NUM(old); i++) {
        if (!g_SceAt.AtHitCheckNo(old[i].getPos(), AT_BATTLE_2_EM)) {
            old[i].release();
        }
    }
    cEmWrap ems[] = {7, 8, 11, 12, 17};
    for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
        g_EmSet.setEm(ems[i].getNo());
        ems[i].setSuspend(false);
        if (i != 4) {
            ems[i].setLockOff(true);
        }
    }
    bitOff(Sys.m_RoomWorkFlag, BIT_BATTLE_2_END);
    Sce()->taskExec(taskStartLeader, -1);
    Sce()->taskExec(taskLastEm, -1);
    Sce()->sleep(60);
    /* they come one by one, as soon as less than two fight */
    int timer = 0;
    int i = 0;
    while (1) {
        while (1) {
            u32 num = 0;
            for (int j = 0; j < 4; j++) {
                if (ems[j].CkActive()) {
                    num++;
                }
            }
            timer--;
            if ((num == 0 && timer < 300) || (num < 2 && timer < 0)) {
                break;
            }
            Sce()->sleep(1);
        }
        if (!ems[i].CkActive() && !ems[i].isDead()) {
            ems[i].setGoto(ems[i].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            ems[i].setLockOff(false);
        }
        switch (CoreSave.getGameLevel()) {
        case GAME_LEVEL_1:
            timer = 390;
            break;
        case GAME_LEVEL_2:
            timer = 390;
            break;
        case GAME_LEVEL_3:
            timer = 390;
            break;
        case GAME_LEVEL_4:
            timer = 390;
            break;
        case GAME_LEVEL_MAX:
            timer = 390;
            break;
        default:
            timer = 390;
            break;
        }
        i++;
        if (i >= 4) {
            break;
        }
        Sce()->sleep(1);
    }
    while (1) {
        u32 num = 0;
        for (int i = 0; i < 4; i++) {
            if (ems[i].isDead()) {
                num++;
            }
        }
        if (num >= 4) {
            break;
        }
        Sce()->sleep(1);
    }
    bitOn(Sys.m_RoomWorkFlag, BIT_BATTLE_2_END);
    Sce()->exit();
}

static void taskStartLeader() {
    Sce()->sleep(1);
    cEmWrap em(17);
    while (1) {
        if (em.CkActive() || bitCk(&Sys.m_RoomWorkFlag, BIT_BATTLE_2_END) || g_SceAt.isHit(AT_LEADER, SCE_HIT_IN)) {
            if (!em.CkActive()) {
                em.StartAction();
                em.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            }
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

/* when the second fight is over, one more enemy comes; after it the gate opens */
static void taskLastEm() {
    cEmWrap ems[] = {7, 8, 11, 12, 17};
    waitEmDead(ems, 5);
    int se = Snd.SeCall(SE_BLK_ROOM, SE_ROOM_LAST_EM_CALL, -1, -1, 0, 0);
    while (!Snd.SeEndCk((eSndId)se)) {
        Sce()->sleep(1);
    }
    cEmWrap last(18);
    g_EmSet.setEm(last.getNo());
    last.setDropItem(OBJ_ID_ITEM_GOLD_1000);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_LAST_EM_1, -1, -1, 0, 0);
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_LAST_EM_2, -1, -1, 0, 0);
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    last.setSuspend(false);
    Sce()->setCam("A00");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    while (!last.isDead()) {
        Sce()->sleep(1);
    }
    setGate(GATE_OPEN);
    Sce()->exit();
}

static void taskCheckEnd() {
    while (!g_SceAt.isHit(AT_END, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_END);
    g_RoomSave.onFlag(ROOM_FLAG_END);
    SaveManager()->setCheckPoint(false, 0, 0);
    Sce()->exit();
}

static void taskLiftBattle() {
    {
        cEmWrap ems[] = {20, 21, 22, 23, 24, 25};
        Sce()->waitEventStartOk();
        Sce()->startSoftEvent(SOFT_EVENT_0);
        Snd.SeCall(SE_BLK_ROOM, 52, -1, -1, 0, 0);
        for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
            g_EmSet.setEm(ems[i].getNo());
            ems[i].setSuspend(false);
            ems[i].setGoto(ems[i].getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
        }
        Sce()->setCam("A02");
        Sce()->waitCam();
        Sce()->endSoftEvent();
        while (1) {
            int num = 0;
            for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
                if (ems[i].isDead()) {
                    num++;
                }
            }
            if (num >= 4) {
                break;
            }
            Sce()->sleep(1);
        }
    }
    {
        cEmWrap ems[] = {27, 28, 29, 30};
        Sce()->waitEventStartOk();
        Sce()->startSoftEvent(SOFT_EVENT_0);
        for (u32 i = 0; i < 4; i++) {
            Room()->m_pLift->setGetOnEm(27);
            Room()->m_pLift->setGetOnEm(28);
            Room()->m_pLift->setGetOnEm(29);
            Room()->m_pLift->setGetOnEm(30);
            Room()->m_pLift->setGetOffEm(4);
        }
        Sce()->setCam("A03");
        Sce()->waitCam();
        Sce()->endSoftEvent();
    }
    cEmWrap all[] = {20, 21, 22, 23, 24, 25, 27, 28, 29, 30};
    waitEmDead(all, 10);
    bitOn(Sys.m_RoomWorkFlag, BIT_LIFT_END);
    Sce()->exit();
}

/* the player is at the sliding door: the first time the fight with the lift begins, after it he gets something */
static void taskSlide() {
    setSlide(SLIDE_OPEN);
    g_SceAt.SetDisable(AT_SLIDE);
    while (!isSlideOpen()) {
        Sce()->sleep(1);
    }
    if (!bitCk(&Sys.m_RoomWorkFlag, BIT_LIFT_END)) {
        if (!bitCk(&Sys.m_RoomWorkFlag, BIT_LIFT_BEGIN)) {
            Sce()->execUpCut(MESS_ENEMIES_COME, (const char *)0, false, 0, 1);
            Sce()->taskExec(taskLiftBattle, -1);
            bitOn(Sys.m_RoomWorkFlag, BIT_LIFT_BEGIN);
        } else {
            Sce()->execUpCut(MESS_TOLD_YOU, (const char *)0, false, 0, 1);
        }
        setSlide(SLIDE_CLOSE);
        while (isSlideOpen()) {
            Sce()->sleep(1);
        }
    } else {
        Sce()->execUpCut(MESS_THANKS, (const char *)0, false, 0, 1);
        setSlide(SLIDE_CLOSE);
        while (isSlideOpen()) {
            Sce()->sleep(1);
        }
    }
    g_SceAt.SetEnable(AT_SLIDE);
    if (!bitCk(&Sys.m_RoomWorkFlag, BIT_LIFT_END)) {
        Sce()->exit();
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_DOOR_OPENED, (const char *)0, false, 0, 1);
    g_SceAt.AtDataReset(AT_SLIDE);
    Sce()->exit();
}

static void setGate(int mode) {
    cOmDoor *pDoorL = (cOmDoor *)objbaseArray.SearchOM("gate02");
    cOmDoor *pDoorR = (cOmDoor *)objbaseArray.SearchOM("gate01");
    if (pDoorL && pDoorR) {
        switch (mode) {
        case GATE_OPEN:
            Snd.SeCall(SE_BLK_ROOM, SE_GATE, -1, -1, 0, 0);
            pDoorL->setLock(false);
            pDoorR->setLock(false);
            pDoorL->setOpen(DOOR_OPEN_PLUS, false);
            pDoorR->setOpen(DOOR_OPEN_MINUS, false);
            pDoorL->setLock(true);
            pDoorR->setLock(true);
            break;
        case GATE_CLOSE_FIX:
            pDoorL->setClose(true);
            pDoorR->setClose(true);
            pDoorL->setLock(true);
            pDoorR->setLock(true);
            break;
        case GATE_OPEN_FIX:
            break;
        }
    }
}

static int isSlideOpen() {
    cOl29 *pSlide = (cOl29 *)objbaseArray.SearchOM("slide01");
    if (!pSlide) {
        return 1;
    }
    return pSlide->isOpen();
}

static void setSlide(int mode) {
    cOl29 *pSlide = (cOl29 *)objbaseArray.SearchOM("slide01");
    if (pSlide) {
        switch (mode) {
        case SLIDE_OPEN:
            pSlide->setOpen();
            break;
        case SLIDE_OPEN_FIX:
            pSlide->setOpenFix();
            break;
        case SLIDE_CLOSE:
            pSlide->setClose();
            break;
        case SLIDE_CLOSE_FIX:
            pSlide->setCloseFix();
            break;
        }
    }
}

static void taskLookCliff() {
    cVec pos(4.59f, -56.53f, 39.73f);
    ((pl00 *)Getplayer())->lookCliff(pos, -3.06f);
    Sce()->exit();
}

/* the player can look down the cliff only when the action button is free */
static void taskCliffButton() {
    while (1) {
        if (((pl00 *)Getplayer())->ckAtkActBtnEnable()) {
            g_SceAt.SetEnable(AT_CLIFF);
        } else {
            g_SceAt.SetDisable(AT_CLIFF);
        }
        Sce()->sleep(1);
    }
}
