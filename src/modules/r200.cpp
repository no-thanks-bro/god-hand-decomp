#include <new>

#include "bit.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEma2.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "memory.h"
#include "cOmbd.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_DOOR_1 = 1,
    JUMP_DOOR_2 = 2,
    JUMP_DOOR_3 = 3
};

/* the texts of the room */
enum {
    MESS_LOCKED_3 = 0x1000, /* the door 3 */
    MESS_UNLOCKED_3 = 0x1001,
    MESS_LOCKED_2 = 0x1002,
    MESS_UNLOCKED_2 = 0x1003
};

/* where a catapult shoots at, and what switches it */
struct CATAPULT_DATA {
    cVec m_Pos;     /* 0x00 */
    int m_OnFlag;   /* 0x10 the numbers of flags of the room, WORK_FLAG_... */
    int m_OffFlag;  /* 0x14 */
    int m_Time;     /* 0x18 GUESS: the name; nothing of the room reads it */
};

/* bits of Sys.m_RoomWorkFlag, counted from the highest one */
enum {
    WORK_FLAG_CATAPULT0_ON = 1,
    WORK_FLAG_CATAPULT1_ON = 2,
    WORK_FLAG_CATAPULT0_OFF = 3,
    WORK_FLAG_CATAPULT1_OFF = 4
};

/* GUESS: the names of these four */
inline bool roomFlagCk(int no) {
    if (no < cSceAtManager::FLAG_NUM) {
        return bitCkTop(&Sys.m_RoomWorkFlag, no);
    }
    return false;
}

inline void roomFlagOff(int no) {
    if (no < cSceAtManager::FLAG_NUM) {
        bitOffTop(&Sys.m_RoomWorkFlag, no);
    }
}

/* A stone that falls on a place again and again, as long as the player is near. */
class cR200catapult {
public:
    cR200catapult() { m_pObj = 0; }

    /* GUESS: the names of these inline functions */
    void init(const CATAPULT_DATA &data) {
        m_pObj = (cOmbd *)CreateObj(OBJ_ID_OMBD, OBJ_ID_NONE);
        if (m_pObj) {
            m_pObj->Initialize();
            *m_pObj->m_pPos = data.m_Pos;
            m_pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
        }
        m_OnFlag = data.m_OnFlag;
        m_OffFlag = data.m_OffFlag;
        m_Time = data.m_Time;
    }

    void move() {
        if (isActive() == true) {
            if (!flagTest(m_pObj->m_OmFlag, cOmBase::OM_FLAG_ACTIVE)) {
                if (roomFlagCk(m_OnFlag)) {
                    bitOn(m_pObj->m_OmFlag, cOmBase::OM_FLAG_ACTIVE);
                    roomFlagOff(m_OnFlag);
                }
            } else if (roomFlagCk(m_OffFlag) && m_pObj->m_Rno1 < cOmbd::MOVE_FLY) {
                bitOff(m_pObj->m_OmFlag, cOmBase::OM_FLAG_ACTIVE);
                roomFlagOff(m_OffFlag);
                setRno(m_pObj, 3, 0, 0, 0);
                m_pObj = 0;
            }
        }
    }
    int isActive() { return m_pObj != 0; }

    cOmbd *m_pObj; /* 0x0 */
    int m_Time;    /* 0x4 */
    int m_OnFlag;  /* 0x8 */
    int m_OffFlag; /* 0xC */
};

/* Two parts, outside and inside: at the border the enemies of the one are taken away and those of the other set. */
class cR200 {
public:
    enum { CATAPULT_NUM = 2 };
    enum {
        PLACE_OUT = 0,
        PLACE_IN = 1
    };

    cR200catapult m_Catapult[CATAPULT_NUM]; /* 0x00 */
    int m_Place;                            /* 0x20 */
};

enum {
    ROOM_FLAG_OUT_EM3 = 0x80000000,     /* the enemy 3 came */
    ROOM_FLAG_40000000 = 0x40000000,    /* nothing in the room sets it */
    ROOM_FLAG_IN_SECOND = 0x20000000,   /* the two enemies at AT_IN_SECOND came */
    ROOM_FLAG_OUT_ROW = 0x10000000,     /* taskOutRow was started */
    ROOM_FLAG_CATAPULT = 0x08000000,    /* the scene with the catapult was shown */
    ROOM_FLAG_UNLOCK_3 = 0x04000000,    /* the door 3 is open */
    ROOM_FLAG_UNLOCK_2 = 0x02000000
};

/* the free words of the room */
enum {
    FREE_KEY_NUM_3 = 1, /* the keys used at the door 3 */
    FREE_KEY_NUM_2 = 2
};

enum {
    AT_OUT = 0,
    AT_IN = 1,
    AT_OUT_BACK = 2, /* he comes from inside */
    AT_IN_BACK = 3,
    AT_OUT_EM3 = 4,
    AT_OUT_ROW = 6,
    AT_IN_SECOND = 7,
    AT_IN_EM18 = 8,
    AT_ESCAPE = 11
};

CATAPULT_DATA catapult_data[cR200::CATAPULT_NUM] = {
    {cVec(4.7f, -15.3f, 109.4f), WORK_FLAG_CATAPULT0_ON, WORK_FLAG_CATAPULT0_OFF, 10},
    {cVec(-13.5f, -4.0f, 22.8f), WORK_FLAG_CATAPULT1_ON, WORK_FLAG_CATAPULT1_OFF, 10}
};

static cR200 *pRoom;
inline cR200 *&Room() { return pRoom; }

static void taskOut(int isBack);
static void taskIn(int isBack);
static void taskOutEm3();
static void taskOutRowStart();
static void taskOutRow();
static void taskInEm18();
static void taskInSecond();
static void taskCatapult();
static void taskLockedDoor3();
static void taskLockedDoor2();
static int getDeadNumRow0();
static int getDeadNumRow1();
static void setKeyItem();

void R200Init() {
    Room() = new cR200;
    g_DataManager.loadWait(OBJ_ID_OMBD, RoomHeap, true);
    g_SceAt.AtDataSet_exec(AT_OUT, -1, (void *)taskOut, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_OUT_BACK, -1, (void *)taskOut, (void *)1, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_IN, -1, (void *)taskIn, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_IN_BACK, -1, (void *)taskIn, (void *)1, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_OUT_EM3, -1, (void *)taskOutEm3, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_OUT_ROW, -1, (void *)taskOutRowStart, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_IN_SECOND, -1, (void *)taskInSecond, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_IN_EM18, -1, (void *)taskInEm18, 0, AREA_TRG_NONE);
    g_SceAt.SetDisable(AT_OUT_EM3);
}

void R200Move() {
    for (int i = 0; i < cR200::CATAPULT_NUM; i++) {
        Room()->m_Catapult[i].move();
    }
}

/* the player is outside */
static void taskOut(int isBack) {
    if (!isBack) {
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    Room()->m_Place = cR200::PLACE_OUT;
    g_EmManage.ReleaseEmAll();
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    cEmWrap em4(4);
    g_EmSet.setEm(em4.m_No);
    cEmWrap em11(11);
    g_EmSet.setEm(em11.m_No);
    cEmWrap em6(6);
    cEmWrap em7(7);
    g_EmSet.setEm(em6.m_No);
    g_EmSet.setEm(em7.m_No);
    cEmWrap em8(8);
    cEmWrap em9(9);
    g_EmSet.setEm(em8.m_No);
    g_EmSet.setEm(em9.m_No);
    cEmWrap em12(12);
    cEmWrap em13(13);
    g_EmSet.setEm(em12.m_No);
    g_EmSet.setEm(em13.m_No);
    g_SceAt.SetDisable(AT_OUT);
    g_SceAt.SetDisable(AT_OUT_BACK);
    g_SceAt.SetEnable(AT_IN);
    g_SceAt.SetEnable(AT_IN_BACK);
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OUT_ROW) {
        g_SceAt.SetDisable(AT_OUT_ROW);
    }
    g_SceAt.SetDisable(AT_IN_SECOND);
    g_SceAt.SetDisable(AT_IN_EM18);
    bitOffTop(&Sys.m_RoomWorkFlag, WORK_FLAG_CATAPULT0_OFF);
    bitOnTop(&Sys.m_RoomWorkFlag, WORK_FLAG_CATAPULT1_OFF);
    if (!isBack) {
        bitOnTop(&Sys.m_RoomWorkFlag, WORK_FLAG_CATAPULT0_ON);
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CATAPULT) {
            Room()->m_Catapult[0].init(catapult_data[0]);
        } else {
            Sce()->taskExec(taskCatapult, -1);
        }
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_UNLOCK_3)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR_3), -1, (void *)taskLockedDoor3, 0, AREA_TRG_NONE);
    }
    setKeyItem();
    Sce()->exit();
}

/* the player is inside */
static void taskIn(int isBack) {
    if (!isBack) {
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    cVec escPos;
    g_SceAt.getCenterPos(AT_ESCAPE, escPos);
    Room()->m_Place = cR200::PLACE_IN;
    g_EmManage.ReleaseEmAll();
    cEmWrap em14(14);
    cEmWrap em15(15);
    cEmWrap em16(16);
    g_EmSet.setEm(em14.m_No);
    g_EmSet.setEm(em15.m_No);
    g_EmSet.setEm(em16.m_No);
    cEmWrap em17(17);
    cEmWrap em18(18);
    cEmWrap em19(19);
    g_EmSet.setEm(em17.m_No);
    g_EmSet.setEm(em18.m_No);
    g_EmSet.setEm(em19.m_No);
    cEmWrap em25(25);
    cEmWrap em26(26);
    g_EmSet.setEm(em25.m_No);
    g_EmSet.setEm(em26.m_No);
    cEma2 *pRunner = (cEma2 *)g_EmManage.GetEm(em25.m_No);
    if (pRunner) {
        pRunner->SetEscPos(escPos);
    }
    pRunner = (cEma2 *)g_EmManage.GetEm(em26.m_No);
    if (pRunner) {
        pRunner->SetEscPos(escPos);
    }
    if (!em17.isDead()) {
        g_SceAt.SetEnable(AT_IN_EM18);
    } else {
        g_SceAt.SetDisable(AT_IN_EM18);
    }
    cEmWrap em20(20);
    g_EmSet.setEm(em20.m_No);
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_IN_SECOND) {
        cEmWrap em21(21);
        cEmWrap em22(22);
        g_EmSet.setEm(em21.m_No);
        g_EmSet.setEm(em22.m_No);
        g_SceAt.SetDisable(AT_IN_SECOND);
    } else {
        g_SceAt.SetEnable(AT_IN_SECOND);
    }
    g_SceAt.SetDisable(AT_IN);
    g_SceAt.SetDisable(AT_IN_BACK);
    g_SceAt.SetDisable(AT_OUT_EM3);
    g_SceAt.SetDisable(AT_OUT_ROW);
    bitOnTop(&Sys.m_RoomWorkFlag, WORK_FLAG_CATAPULT0_OFF);
    bitOffTop(&Sys.m_RoomWorkFlag, WORK_FLAG_CATAPULT1_OFF);
    if (!isBack) {
        Room()->m_Catapult[1].init(catapult_data[1]);
        bitOnTop(&Sys.m_RoomWorkFlag, WORK_FLAG_CATAPULT1_ON);
    }
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_DOOR_1));
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_UNLOCK_2)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR_2), -1, (void *)taskLockedDoor2, 0, AREA_TRG_NONE);
    }
    setKeyItem();
    Sce()->exit();
}

static void taskOutEm3() {
    cEmWrap em(3);
    g_EmSet.setEm(em.m_No);
    if (!em.CkActive()) {
        em.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    }
    g_SceAt.SetDisable(AT_OUT_EM3);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OUT_EM3;
    Sce()->exit();
}

static void taskOutRowStart() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OUT_ROW;
    g_SceAt.SetDisable(AT_OUT_ROW);
    Sce()->taskExec(taskOutRow, -1);
    Sce()->exit();
}

/* one group after the other attacks: the next one when two of the last are dead */
static void taskOutRow() {
    int step = 0;
    while (1) {
        switch (step) {
        case 0: {
            cEmWrap em0(5);
            cEmWrap em1(6);
            cEmWrap em2(7);
            em0.StartAction();
            em1.StartAction();
            em2.StartAction();
            Sce()->sleep(5);
            step++;
            break;
        }
        case 1:
            if (getDeadNumRow0() >= 2) {
                step++;
            }
            break;
        case 2: {
            cEmWrap em0(8);
            cEmWrap em1(9);
            cEmWrap em2(10);
            if (!em0.CkActive()) {
                em0.StartAction();
            }
            if (!em1.CkActive()) {
                em1.StartAction();
            }
            if (!em2.CkActive()) {
                em2.StartAction();
            }
            Sce()->sleep(5);
            step++;
            break;
        }
        case 3:
            if (getDeadNumRow1() >= 2) {
                step++;
            }
            break;
        case 4: {
            cEmWrap em(11);
            if (!em.CkActive()) {
                em.StartAction();
            }
            step++;
            break;
        }
        }
        if (step >= 5) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

static void taskInEm18() {
    cEmWrap em(18);
    em.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    g_SceAt.SetDisable(AT_IN_EM18);
    Sce()->exit();
}

static void taskInSecond() {
    cEmWrap em0(21);
    cEmWrap em1(22);
    g_EmSet.setEm(em0.m_No);
    em0.setDropItem(OBJ_ID_ITEM_KEY);
    g_EmSet.setEm(em1.m_No);
    em0.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->getPos(), EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    g_SceAt.SetDisable(AT_IN_SECOND);
    g_SceAt.SetDisable(AT_IN_EM18);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_IN_SECOND;
    Sce()->exit();
}

/* shows the catapult and the two enemies beside it */
static void taskCatapult() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Room()->m_Catapult[0].init(catapult_data[0]);
    Sce()->setCam("A00");
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    cEmWrap em0(12);
    cEmWrap em1(13);
    em0.setAlphaMode(false);
    em1.setAlphaMode(false);
    em0.setSuspend(false);
    em1.setSuspend(false);
    em0.StartAction();
    em1.StartAction();
    Sce()->waitCam();
    em0.setAlphaMode(true);
    em1.setAlphaMode(true);
    Sce()->endSoftEvent();
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CATAPULT;
    Sce()->exit();
}

static void taskLockedDoor3() {
    if (CoreSave.getKeyNum() < 2) {
        Sce()->execUpCut(MESS_LOCKED_3, (const char *)0, false, 0, 1);
        Sce()->exit();
        return;
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED_3, (const char *)0, false, 0, 1);
    g_RoomSave.getFree(FREE_KEY_NUM_3) += CoreSave.getKeyNum();
    CoreSave.setKeyNum(0);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_UNLOCK_3;
    g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_DOOR_3));
    Sce()->exit();
}

static void taskLockedDoor2() {
    if (CoreSave.getKeyNum() < 3) {
        Sce()->execUpCut(MESS_LOCKED_2, (const char *)0, false, 0, 1);
        Sce()->exit();
        return;
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED_2, (const char *)0, false, 0, 1);
    g_RoomSave.getFree(FREE_KEY_NUM_2) += CoreSave.getKeyNum();
    CoreSave.setKeyNum(0);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_UNLOCK_2;
    g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_DOOR_2));
    Sce()->exit();
}

/* how many of the first group in taskOutRow are dead */
static int getDeadNumRow0() {
    int num = 0;
    cEmWrap em0(6);
    cEmWrap em1(7);
    if (em0.isDead()) {
        num++;
    }
    if (em1.isDead()) {
        num++;
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_40000000) {
        cEmWrap em2(5);
        if (em2.isDead()) {
            num++;
        }
    }
    return num;
}

static int getDeadNumRow1() {
    int num = 0;
    cEmWrap em0(8);
    cEmWrap em1(9);
    if (em0.isDead()) {
        num++;
    }
    if (em1.isDead()) {
        num++;
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_40000000) {
        cEmWrap em2(10);
        if (em2.isDead()) {
            num++;
        }
    }
    return num;
}

/* which enemies have the keys */
static void setKeyItem() {
    if (Room()->m_Place == cR200::PLACE_OUT) {
        cEmWrap em0(0);
        em0.setDropItem(OBJ_ID_ITEM_KEY);
        cEmWrap em1(11);
        em1.setDropItem(OBJ_ID_ITEM_KEY);
        cEmWrap em2(12);
        em2.setDropItem((eObjId)(OBJ_ID_ITEM_SKILL + PL_SKILL_FIST_OF_JUSTICE));
        return;
    }
    cEmWrap em0(16);
    em0.setDropItem(OBJ_ID_ITEM_KEY);
    cEmWrap em1(17);
    em1.setDropItem(OBJ_ID_ITEM_KEY);
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_IN_SECOND) {
        cEmWrap em2(21);
        em2.setDropItem(OBJ_ID_ITEM_KEY);
    }
}
