#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cObjBaseArray.h"
#include "cOm59.h"
#include "cOm5a.h"
#include "cOm5c.h"
#include "cOmDoor.h"
#include "cOmItem.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "objId.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_LOCKED_FIRST = 0x1000,
    MESS_UNLOCKED_FIRST = 0x1001,
    MESS_LOCKED_MACHINE = 0x1002,
    MESS_UNLOCKED_MACHINE = 0x1003
};

/* A room with two parts. In the second one stands a machine with two arms; the door behind it opens when both are broken. */
class cR201 {
public:
    enum { ARM_NUM = 2 };

    int m_Part;             /* 0x00 PART_... */
    cOm59 *m_pArm[ARM_NUM]; /* 0x04 */
    cOm5c *m_pMachine;      /* 0x0C */
    cOm5a *m_pFaceDoor;     /* 0x10 behind the player when he is in the second part */
    cOmDoor *m_pDoorLeft;   /* 0x14 the two wings of the door behind the machine */
    cOmDoor *m_pDoorRight;  /* 0x18 */
};

/* cR201::m_Part */
enum {
    PART_FIRST,
    PART_MACHINE
};

/* the flags of the room */
enum {
    ROOM_FLAG_LOCK_FIRST = 0,   /* the door of the first part is unlocked */
    ROOM_FLAG_LOCK_MACHINE = 1, /* that of the second part */
    ROOM_FLAG_EM_FIRST = 2,     /* the enemies of the first part have started */
    ROOM_FLAG_MACHINE = 3,      /* the machine has started */
    ROOM_FLAG_BROKEN = 4,       /* both arms are broken */
    ROOM_FLAG_EM_ADD = 5,       /* more enemies come */
    ROOM_FLAG_FACE_DOOR = 7     /* the door with the face is closed */
};

/* the bits of Sys.m_RoomWorkFlag */
enum {
    BIT_KEY = 31, /* the last enemy has the key */
    BIT_AT = 30
};

/* cRoomSave::getFree */
enum {
    FREE_ADD_NUM,  /* how many of the five have come and are dead */
    FREE_PAIR_NUM, /* how many of the six that come in pairs are there */
    FREE_ADD_FLAG  /* one bit for each of the five: it has come */
};

enum {
    AT_TO_FIRST,
    AT_TO_MACHINE,
    AT_TO_FIRST_BACK,
    AT_TO_MACHINE_BACK,
    AT_BOSS_POS,
    AT_MACHINE,
    AT_BIT_ON,
    AT_FACE_DOOR,
    AT_KEY_POS,
    AT_9,
    AT_BIT_OFF,
    AT_PAIR_POS
};

enum {
    JUMP_LOCK_MACHINE = 1,
    JUMP_2,
    JUMP_LOCK_FIRST
};

enum { ADD_WAIT_TIME = 450 };

static cR201 *pRoom;
inline cR201 *&Room() { return pRoom; }

/* frames from the last arm to the scene in which the door opens */
static int s_EndTimer = 120;

static void taskPartFirst(void *arg);
static void taskPartMachine(void *arg);
static void taskFirst();
static void taskMachine();
static void taskFirstStart();
static void taskMachineStart();
static void taskAddPair();
static void taskFaceDoor();
static void taskDoorOpen();
static void taskLockFirst();
static void taskLockMachine();
static int getEmNum();
static void setBossKey();
static void taskBitOn();
static void taskBitOff();
static void setCheckPointAt(cVec pos, cVec ang);

/* GUESS: the names of these two */
inline void setArmEffect(cOm59 *pArm, eEffDataType type, eEffId id) {
    pArm->m_EffType = type;
    pArm->m_EffId = id;
}

inline void setArmEffect2(cOm59 *pArm, eEffDataType type, eEffId id) {
    pArm->m_EffType2 = type;
    pArm->m_EffId2 = id;
}

void R201Init() {
    Room() = new cR201;
    getCockpit()->m_MiddleBoss.roomInit();
    cOm5a *pFaceDoor = (cOm5a *)objbaseArray.SearchOM("door_55");
    Room()->m_pFaceDoor = pFaceDoor;
    if (Room()->m_pFaceDoor) {
        Room()->m_pFaceDoor->setOpenFix();
        Room()->m_pFaceDoor->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    cOmDoor *pLeft = (cOmDoor *)objbaseArray.SearchOM("dr_01");
    Room()->m_pDoorLeft = pLeft;
    cOmDoor *pRight = (cOmDoor *)objbaseArray.SearchOM("dr_02");
    Room()->m_pDoorRight = pRight;
    if (Room()->m_pDoorLeft) {
        Room()->m_pDoorLeft->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    if (Room()->m_pDoorRight) {
        Room()->m_pDoorRight->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    g_DataManager.loadWait(OBJ_ID_OM59, RoomHeap, true);
    g_DataManager.loadWait(OBJ_ID_OM5C, RoomHeap, true);
    Room()->m_pMachine = 0;
    Room()->m_pArm[0] = 0;
    Room()->m_pArm[1] = 0;
    Room()->m_pMachine = (cOm5c *)CreateObj(OBJ_ID_OM5C, OBJ_ID_NONE);
    Room()->m_pArm[0] = (cOm59 *)CreateObj(OBJ_ID_OM59, OBJ_ID_NONE);
    Room()->m_pArm[1] = (cOm59 *)CreateObj(OBJ_ID_OM59, OBJ_ID_NONE);
    cVec pos(0.0361f, 2.1484f, 32.7528f);
    cVec zero(0.0f, 0.0f, 0.0f);
    if (Room()->m_pArm[0]) {
        setArmEffect(Room()->m_pArm[0], eEffDataType_Room, eEffId_3);
        setArmEffect2(Room()->m_pArm[0], eEffDataType_Room, eEffId_0B);
        Room()->m_pArm[0]->Initialize();
    }
    if (Room()->m_pArm[1]) {
        setArmEffect(Room()->m_pArm[1], eEffDataType_Room, eEffId_3);
        setArmEffect2(Room()->m_pArm[1], eEffDataType_Room, eEffId_0B);
        Room()->m_pArm[1]->Initialize();
    }
    if (Room()->m_pMachine) {
        Room()->m_pMachine->Initialize();
        Room()->m_pMachine->setPos(pos);
        Room()->m_pMachine->setRot(cVec(0.0f, PI / 2.0f, 0.0f));
        if (Room()->m_pArm[0]) {
            Room()->m_pMachine->setArm(0, Room()->m_pArm[0], zero, zero);
        }
        if (Room()->m_pArm[1]) {
            Room()->m_pMachine->setArm(1, Room()->m_pArm[1], zero, cVec(0.0f, PI, 0.0f));
        }
        Room()->m_pMachine->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    getCockpit()->m_MiddleBoss.m_Flag &= ~cCockMiddleBoss::FLAG_SHOW;
    g_SceAt.AtDataSet_exec(AT_TO_FIRST, -1, (void *)taskPartFirst, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_TO_FIRST_BACK, -1, (void *)taskPartFirst, (void *)1, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_TO_MACHINE, -1, (void *)taskPartMachine, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_TO_MACHINE_BACK, -1, (void *)taskPartMachine, (void *)1, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_MACHINE, -1, (void *)taskMachine, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_FACE_DOOR, -1, (void *)taskFaceDoor, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_BIT_ON, -1, (void *)taskBitOn, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_BIT_OFF, -1, (void *)taskBitOff, 0, AREA_TRG_NONE);
    g_SceAt.SetDisable(AT_9);
}

void R201Move() {
    if (Room()->m_Part == PART_MACHINE && !g_RoomSave.ckFlag(ROOM_FLAG_BROKEN)) {
        int num = 0;
        if (Room()->m_pArm[0]) {
            if (bitCk(&Room()->m_pArm[0]->m_ArmFlag, 31)) {
                num++;
            }
        } else {
            num++;
        }
        if (Room()->m_pArm[1]) {
            if (bitCk(&Room()->m_pArm[1]->m_ArmFlag, 31)) {
                num++;
            }
        } else {
            num++;
        }
        if (num == cR201::ARM_NUM) {
            if (s_EndTimer-- < 0) {
                g_RoomSave.onFlag(ROOM_FLAG_BROKEN);
                Sce()->taskExec(taskDoorOpen, -1);
            }
        }
    }
}

/* the player comes into the first part. arg 0: with a check point */
static void taskPartFirst(void *arg) {
    int mode = (int)arg;
    if (Room()->m_pFaceDoor) {
        Room()->m_pFaceDoor->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    if (Room()->m_pDoorLeft) {
        Room()->m_pDoorLeft->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    if (Room()->m_pDoorRight) {
        Room()->m_pDoorRight->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    if (Room()->m_pMachine) {
        Room()->m_pMachine->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    if (Room()->m_pArm[0]) {
        Room()->m_pArm[0]->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    if (Room()->m_pArm[1]) {
        Room()->m_pArm[1]->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    Room()->m_Part = PART_FIRST;
    g_EmManage.ReleaseEmAll();
    cEmWrap em0(2);
    cEmWrap em1(3);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    em0.setAlphaMode(false);
    em1.setAlphaMode(false);
    g_SceAt.SetDisable(AT_TO_FIRST);
    g_SceAt.SetDisable(AT_TO_FIRST_BACK);
    g_SceAt.SetEnable(AT_TO_MACHINE);
    g_SceAt.SetEnable(AT_TO_MACHINE_BACK);
    g_SceAt.SetDisable(AT_MACHINE);
    g_SceAt.SetDisable(AT_BIT_ON);
    g_SceAt.SetDisable(AT_BIT_OFF);
    g_SceAt.SetDisable(AT_FACE_DOOR);
    g_SceAt.SetDisable(AT_PAIR_POS);
    if (!g_RoomSave.ckFlag(ROOM_FLAG_LOCK_FIRST)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_LOCK_FIRST), -1, (void *)taskLockFirst, 0, AREA_TRG_NONE);
        g_SceAt.SetEnable(AT_KEY_POS);
    } else {
        g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_LOCK_FIRST));
        g_SceAt.SetDisable(AT_KEY_POS);
    }
    setBossKey();
    if (mode == 0) {
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    Sce()->taskExec(taskFirst, -1);
    Sce()->exit();
}

/* an arm that waits in the ground comes up. GUESS: the name */
inline void appearArm(cOm59 *pArm) {
    if (pArm->m_Rno0 == cOm59::R0_WAIT && pArm->m_Rno1 == cOm59::R1_APPEAR) {
        setRno(pArm, cOm59::R0_WAIT, cOm59::R1_APPEAR, 2, 0);
    }
}

/* the player comes into the part with the machine. arg 0: with a check point */
static void taskPartMachine(void *arg) {
    int mode = (int)arg;
    cVec pos;
    g_SceAt.getCenterPos(AT_BOSS_POS, pos);
    if (Room()->m_pFaceDoor) {
        if (!g_RoomSave.ckFlag(ROOM_FLAG_FACE_DOOR)) {
            g_SceAt.SetEnable(AT_FACE_DOOR);
            Room()->m_pFaceDoor->setOpenFix();
        } else {
            g_SceAt.SetDisable(AT_FACE_DOOR);
            Room()->m_pFaceDoor->setCloseFix();
        }
        Room()->m_pFaceDoor->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    if (Room()->m_pDoorLeft) {
        if (g_RoomSave.ckFlag(ROOM_FLAG_BROKEN)) {
            Room()->m_pDoorLeft->setLock(false);
            Room()->m_pDoorLeft->setOpen(DOOR_OPEN_MINUS, true);
            Room()->m_pDoorLeft->setLock(true);
        } else {
            Room()->m_pDoorLeft->setLock(false);
            Room()->m_pDoorLeft->setClose(true);
            Room()->m_pDoorLeft->setLock(true);
        }
        Room()->m_pDoorLeft->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    if (Room()->m_pDoorRight) {
        if (g_RoomSave.ckFlag(ROOM_FLAG_BROKEN)) {
            Room()->m_pDoorRight->setLock(false);
            Room()->m_pDoorRight->setOpen(DOOR_OPEN_PLUS, true);
            Room()->m_pDoorRight->setLock(true);
        } else {
            Room()->m_pDoorRight->setLock(false);
            Room()->m_pDoorRight->setClose(true);
            Room()->m_pDoorRight->setLock(true);
        }
        Room()->m_pDoorRight->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    if (Room()->m_pMachine) {
        Room()->m_pMachine->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        if (g_RoomSave.ckFlag(ROOM_FLAG_BROKEN)) {
            if (Room()->m_pArm[0]) {
                Room()->m_pArm[0]->setBreak();
            }
            if (Room()->m_pArm[1]) {
                Room()->m_pArm[1]->setBreak();
            }
        } else if (g_RoomSave.ckFlag(ROOM_FLAG_MACHINE)) {
            if (Room()->m_pArm[0]) {
                appearArm(Room()->m_pArm[0]);
            }
            if (Room()->m_pArm[1]) {
                appearArm(Room()->m_pArm[1]);
            }
            getCockpit()->m_MiddleBoss.m_Flag |= cCockMiddleBoss::FLAG_SHOW;
        }
    }
    Room()->m_Part = PART_MACHINE;
    g_EmManage.ReleaseEmAll();
    cEmWrap boss(6);
    cEmWrap em0(4);
    cEmWrap em1(5);
    g_EmSet.setEm(boss.m_No);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    if (!g_RoomSave.ckFlag(ROOM_FLAG_MACHINE)) {
        g_EmSet.updateSetDataPos(6, pos);
        g_EmSet.updateSetDataRot(6, -PI / 2.0f);
        boss.setAlphaMode(false);
    }
    g_SceAt.SetDisable(AT_TO_MACHINE);
    g_SceAt.SetDisable(AT_TO_MACHINE_BACK);
    g_SceAt.SetEnable(AT_TO_FIRST);
    g_SceAt.SetEnable(AT_TO_FIRST_BACK);
    g_SceAt.SetDisable(AT_BIT_ON);
    g_SceAt.SetDisable(AT_BIT_OFF);
    if (!g_RoomSave.ckFlag(ROOM_FLAG_BROKEN)) {
        g_SceAt.SetEnable(AT_MACHINE);
        g_SceAt.SetEnable(AT_PAIR_POS);
    } else {
        g_SceAt.SetDisable(AT_PAIR_POS);
        g_SceAt.SetDisable(AT_MACHINE);
    }
    g_SceAt.SetDisable(AT_KEY_POS);
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_2));
    if (!g_RoomSave.ckFlag(ROOM_FLAG_LOCK_MACHINE)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_LOCK_MACHINE), -1, (void *)taskLockMachine, 0, AREA_TRG_NONE);
    } else {
        g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_LOCK_MACHINE));
    }
    setBossKey();
    if (mode == 0) {
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    Sce()->exit();
}

/* the steps of taskFirst */
enum {
    FIRST_START,
    FIRST_BATTLE, /* until one of the two is dead: the other one drops the key */
    FIRST_KEY,    /* both were dead at once: the key is put into the room */
    FIRST_END
};

/* the two enemies of the first part; the key is theirs */
static void taskFirst() {
    cEmWrap em0(2);
    cEmWrap em1(3);
    cEmWrap *pEms[] = {&em0, &em1};
    cVec pos;
    u32 i;
    int step = FIRST_START;
    if (g_RoomSave.ckFlag(ROOM_FLAG_EM_FIRST)) {
        step = FIRST_BATTLE;
    }
    if (g_RoomSave.ckFlag(ROOM_FLAG_LOCK_FIRST)) {
        step = FIRST_END;
    }
    while (Room()->m_Part == PART_FIRST) {
        switch (step) {
        case FIRST_START:
            Sce()->taskExec(taskFirstStart, -1);
            step = FIRST_BATTLE;
            break;
        case FIRST_BATTLE: {
            int last = -1;
            int num = 0;
            for (i = 0; i < ARRAY_NUM(pEms); i++) {
                if (pEms[i]->isDead()) {
                    num++;
                } else {
                    last = i;
                }
            }
            if (num > 0) {
                step++;
                if (last != -1) {
                    step = FIRST_END;
                    pEms[last]->setDropItem(OBJ_ID_ITEM_KEY);
                    bitOn(Sys.m_RoomWorkFlag, BIT_KEY);
                }
            }
            break;
        }
        case FIRST_KEY: {
            int num = 0;
            for (i = 0; i < ARRAY_NUM(pEms); i++) {
                if (pEms[i]->isDead()) {
                    num++;
                }
            }
            if (num == 2 && !bitCk(&Sys.m_RoomWorkFlag, BIT_KEY)) {
                g_SceAt.getCenterPos(AT_KEY_POS, pos);
                cOmItem *pKey = (cOmItem *)CreateObj(OBJ_ID_ITEM_KEY, OBJ_ID_NONE);
                if (pKey) {
                    step++;
                    pKey->Initialize();
                    pKey->setPos(pos);
                }
            }
            break;
        }
        }
        if (step >= FIRST_END) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->exit();
}

/* the steps of taskMachine, the battle at the machine */
enum {
    MACHINE_START,
    MACHINE_SCENE,  /* until the scene is over */
    MACHINE_BATTLE, /* until one of the first two enemies is dead */
    MACHINE_ADD,    /* new enemies come again and again */
    MACHINE_END
};

/* GUESS: that it is a function of its own */
inline void startTask(void (&func)()) { Sce()->taskExec(func, -1); }

static void taskMachine() {
    cEmWrap add0(7);
    cEmWrap add1(8);
    cEmWrap add2(9);
    cEmWrap add3(10);
    cEmWrap add4(11);
    int step = MACHINE_START;
    int addTimer = 0;
    int pairTimer = 0;
    cEmWrap *pAdds[] = {&add0, &add1, &add2, &add3, &add4};
    cEmWrap em0(4);
    cEmWrap em1(5);
    cEmWrap *pEms[] = {&em0, &em1};
    g_SceAt.SetDisable(AT_MACHINE);
    if (g_RoomSave.ckFlag(ROOM_FLAG_MACHINE)) {
        step = MACHINE_BATTLE;
    }
    if (g_RoomSave.ckFlag(ROOM_FLAG_EM_ADD)) {
        step = MACHINE_ADD;
    }
    while (Room()->m_Part == PART_MACHINE) {
        if (g_RoomSave.ckFlag(ROOM_FLAG_BROKEN)) {
            break;
        }
        switch (step) {
        case MACHINE_START:
            startTask(taskMachineStart);
            step = MACHINE_SCENE;
            break;
        case MACHINE_SCENE:
            if (g_RoomSave.ckFlag(ROOM_FLAG_MACHINE)) {
                step = MACHINE_BATTLE;
            }
            break;
        case MACHINE_BATTLE: {
            int num = 0;
            for (u32 i = 0; i < ARRAY_NUM(pEms); i++) {
                if (pEms[i]->isDead()) {
                    num++;
                }
            }
            if (num > 0) {
                addTimer = 2700;
                step++;
                g_RoomSave.onFlag(ROOM_FLAG_EM_ADD);
            }
            break;
        }
        case MACHINE_ADD:
            if ((u32)g_RoomSave.getFree(FREE_ADD_NUM) < 3) {
                if (!bitCkTop((u32 *)&g_RoomSave.getFree(FREE_ADD_FLAG), g_RoomSave.getFree(FREE_ADD_NUM))) {
                    if (addTimer++ > ADD_WAIT_TIME) {
                        addTimer = 0;
                        bitOnTop((u32 *)&g_RoomSave.getFree(FREE_ADD_FLAG), g_RoomSave.getFree(FREE_ADD_NUM));
                        g_EmSet.setEm(pAdds[g_RoomSave.getFree(FREE_ADD_NUM)]->m_No);
                        pAdds[g_RoomSave.getFree(FREE_ADD_NUM)]->setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
                    }
                } else {
                    if (pAdds[g_RoomSave.getFree(FREE_ADD_NUM)]->isDead()) {
                        g_RoomSave.getFree(FREE_ADD_NUM)++;
                    }
                }
            }
            if ((u32)g_RoomSave.getFree(FREE_PAIR_NUM) < 6 && getEmNum() < 2) {
                if (pairTimer++ > ADD_WAIT_TIME) {
                    pairTimer = 0;
                    startTask(taskAddPair);
                }
            }
            break;
        }
        if (step >= MACHINE_END) {
            break;
        }
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_PAIR_POS);
    Sce()->exit();
}

/* the camera shows the two enemies of the first part */
static void taskFirstStart() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    cEmWrap em0(2);
    cEmWrap em1(3);
    cEmWrap *pEms[] = {&em0, &em1};
    Sce()->sleep(60);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    for (u32 i = 0; i < ARRAY_NUM(pEms); i++) {
        pEms[i]->setSuspend(false);
    }
    Snd.SeCall(SE_BLK_ROOM, 150, -1, -1, 0, 0);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_RoomSave.onFlag(ROOM_FLAG_EM_FIRST);
    cVec posOld = *Getplayer()->m_pPos;
    cVec angOld = Getplayer()->m_Rot;
    *Getplayer()->m_pPos = cVec(0.3f, 2.54f, 168.26f);
    Getplayer()->m_Rot = cVec(0.0f, -RAD(177.0f), 0.0f);
    SaveManager()->setCheckPoint(false, 0, 0);
    *Getplayer()->m_pPos = posOld;
    Getplayer()->m_Rot = angOld;
    Sce()->exit();
}

/* the camera shows the arms of the machine and the boss at it */
static void taskMachineStart() {
    cEmWrap boss(6);
    cEmWrap em0(4);
    cEmWrap em1(5);
    cVec pos;
    g_SceAt.getCenterPos(AT_BOSS_POS, pos);
    if (g_RoomSave.ckFlag(ROOM_FLAG_MACHINE)) {
        appearArm(Room()->m_pArm[0]);
        appearArm(Room()->m_pArm[1]);
        getCockpit()->m_MiddleBoss.m_Flag |= cCockMiddleBoss::FLAG_SHOW;
        boss.SetKeepPos(pos);
        boss.setGoto(pos, EM00_GOTO_6, 0, EM00_GOTO_NO_LIMIT);
        g_RoomSave.onFlag(ROOM_FLAG_MACHINE);
        setCheckPointAt(cVec(0.65f, 0.0f, 86.0f), cVec(0.0f, RAD(178.0f), 0.0f));
        Sce()->exit();
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    bitOn(Room()->m_pMachine->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    bitOn(Room()->m_pArm[0]->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    bitOn(Room()->m_pArm[1]->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    em0.setSuspend(false);
    em1.setSuspend(false);
    appearArm(Room()->m_pArm[0]);
    appearArm(Room()->m_pArm[1]);
    Snd.SeCall(SE_BLK_ROOM, 151, -1, -1, 0, 0);
    Sce()->setCam("A01");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A02");
    boss.setSuspend(false);
    boss.SetKeepPos(pos);
    boss.setGoto(pos, EM00_GOTO_6, 0, EM00_GOTO_NO_LIMIT);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    bitOff(Room()->m_pMachine->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    bitOff(Room()->m_pArm[0]->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    bitOff(Room()->m_pArm[1]->m_OmFlag, cOmBase::OM_FLAG_NO_SUSPEND);
    boss.setAlphaMode(true);
    em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    g_RoomSave.onFlag(ROOM_FLAG_MACHINE);
    getCockpit()->m_MiddleBoss.m_Flag |= cCockMiddleBoss::FLAG_SHOW;
    setCheckPointAt(cVec(0.65f, 0.0f, 86.0f), cVec(0.0f, RAD(178.0f), 0.0f));
    Sce()->exit();
}

/* the next two of the six enemies come, the camera shows it */
static void taskAddPair() {
    cVec pos;
    g_SceAt.getCenterPos(AT_PAIR_POS, pos);
    cEmWrap em0(12);
    cEmWrap em1(13);
    cEmWrap em2(14);
    cEmWrap em3(15);
    cEmWrap em4(16);
    cEmWrap em5(17);
    cEmWrap *pEms[] = {&em0, &em1, &em2, &em3, &em4, &em5};
    if (g_RoomSave.ckFlag(ROOM_FLAG_FACE_DOOR)) {
        Sce()->exit();
    }
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A02");
    pEms[g_RoomSave.getFree(FREE_PAIR_NUM)]->setSuspend(false);
    g_EmSet.setEm(pEms[g_RoomSave.getFree(FREE_PAIR_NUM)]->m_No);
    pEms[g_RoomSave.getFree(FREE_PAIR_NUM)]->StartAction();
    pEms[g_RoomSave.getFree(FREE_PAIR_NUM)]->setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    pEms[g_RoomSave.getFree(FREE_PAIR_NUM) + 1]->setSuspend(false);
    g_EmSet.setEm(pEms[g_RoomSave.getFree(FREE_PAIR_NUM) + 1]->m_No);
    pEms[g_RoomSave.getFree(FREE_PAIR_NUM) + 1]->StartAction();
    pEms[g_RoomSave.getFree(FREE_PAIR_NUM) + 1]->setGoto(pos, EM00_GOTO_0, 0, EM00_GOTO_NO_LIMIT);
    g_RoomSave.getFree(FREE_PAIR_NUM) += 2;
    Sce()->waitCam();
    Sce()->endSoftEvent();
    while (1) {
        if (pEms[g_RoomSave.getFree(FREE_PAIR_NUM) - 2]->ckGoto() || pEms[g_RoomSave.getFree(FREE_PAIR_NUM) - 1]->ckGoto()) {
            pEms[g_RoomSave.getFree(FREE_PAIR_NUM) - 2]->setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            pEms[g_RoomSave.getFree(FREE_PAIR_NUM) - 1]->setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            break;
        }
    }
    Sce()->exit();
}

/* the door with the face closes behind the player */
static void taskFaceDoor() {
    g_SceAt.SetDisable(AT_FACE_DOOR);
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    if (g_RoomSave.ckFlag(ROOM_FLAG_FACE_DOOR)) {
        Sce()->exit();
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A03");
    Room()->m_pFaceDoor->setClose();
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_RoomSave.onFlag(ROOM_FLAG_FACE_DOOR);
    Sce()->exit();
}

/* the camera shows the door that opens because the machine is broken */
static void taskDoorOpen() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A04");
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_TURN, -1, -1, 0, 0);
    if (Room()->m_pDoorLeft) {
        Room()->m_pDoorLeft->setLock(false);
        Room()->m_pDoorLeft->setOpen(DOOR_OPEN_MINUS, false);
        Room()->m_pDoorLeft->setLock(true);
    }
    if (Room()->m_pDoorRight) {
        Room()->m_pDoorRight->setLock(false);
        Room()->m_pDoorRight->setOpen(DOOR_OPEN_PLUS, false);
        Room()->m_pDoorRight->setLock(true);
    }
    Sce()->waitCam();
    Sce()->endSoftEvent();
    setCheckPointAt(cVec(-22.5f, 0.0f, 37.0f), cVec(0.0f, PI, 0.0f));
    Sce()->exit();
}

/* the door of the first part needs a key */
static void taskLockFirst() {
    if (CoreSave.getKeyNum() <= 0) {
        Sce()->execUpCut(MESS_LOCKED_FIRST, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED_FIRST, (const char *)0, false, 0, 1);
    CoreSave.setKeyNum(0);
    g_RoomSave.onFlag(ROOM_FLAG_LOCK_FIRST);
    g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_LOCK_FIRST));
    Sce()->exit();
}

/* the same for that of the second part */
static void taskLockMachine() {
    if (CoreSave.getKeyNum() <= 0) {
        Sce()->execUpCut(MESS_LOCKED_MACHINE, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED_MACHINE, (const char *)0, false, 0, 1);
    CoreSave.setKeyNum(0);
    g_RoomSave.onFlag(ROOM_FLAG_LOCK_MACHINE);
    g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_LOCK_MACHINE));
    Sce()->exit();
}

/* how many enemies are at the machine */
static int getEmNum() {
    cEmWrap em0(4);
    cEmWrap em1(5);
    cEmWrap pair0(12);
    cEmWrap pair1(13);
    cEmWrap pair2(14);
    cEmWrap pair3(15);
    cEmWrap pair4(16);
    cEmWrap pair5(17);
    cEmWrap *pPairs[] = {&pair0, &pair1, &pair2, &pair3, &pair4, &pair5};
    int num = 0;
    if (!em0.isDead()) {
        num++;
    }
    if (!em1.isDead()) {
        num++;
    }
    if (num) {
        return num + 1;
    }
    if (g_RoomSave.getFree(FREE_PAIR_NUM)) {
        for (u32 i = 0; i < (u32)g_RoomSave.getFree(FREE_PAIR_NUM); i++) {
            if (!pPairs[i]->isDead()) {
                num++;
            }
        }
    }
    return num;
}

/* the boss of the second part has the key for its door */
static void setBossKey() {
    if (Room()->m_Part != PART_FIRST) {
        cEmWrap boss(6);
        boss.setDropItem(OBJ_ID_ITEM_KEY);
    }
}

static void taskBitOn() {
    bitOn(Sys.m_RoomWorkFlag, BIT_AT);
    g_SceAt.SetDisable(AT_BIT_ON);
    g_SceAt.SetEnable(AT_BIT_OFF);
    Sce()->exit();
}

static void taskBitOff() {
    bitOff(Sys.m_RoomWorkFlag, BIT_AT);
    g_SceAt.SetDisable(AT_BIT_OFF);
    g_SceAt.SetEnable(AT_BIT_ON);
    Sce()->exit();
}

/* a check point where the player goes on at another place than he stands now */
static void setCheckPointAt(cVec pos, cVec ang) {
    cVec posOld = *Getplayer()->m_pPos;
    cVec angOld = Getplayer()->m_Rot;
    *Getplayer()->m_pPos = pos;
    Getplayer()->m_Rot = ang;
    SaveManager()->setCheckPoint(false, 0, 0);
    *Getplayer()->m_pPos = posOld;
    Getplayer()->m_Rot = angOld;
}
