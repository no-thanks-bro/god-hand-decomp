#include <new>
#include <stdio.h>
#include <stl_algobase.h>

#include "bit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cObjBaseArray.h"
#include "cOmDoor.h"
#include "cOmWeapon.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "espSys.h"
#include "libvu0.h"
#include "pl00.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_SEALED = 0x1000,
    MESS_IMPORTANT = 0x1001,
    MESS_BRAZIER = 0x1002,
    MESS_BRAZIER_LIT = 0x1004
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_IGNITE = 33,
    SE_FIRE = 34,
    SE_FLAME = 42
};

/* The room with three braziers: the player lights them with a torch, and each goes out again after a while. When all three
   burn, a double door opens and the last enemies come. */
class cR607 {
public:
    enum { FIRE_NUM = 3 };

    cEmBase *m_pTorchEm;       /* 0x00 the last enemy that brought a torch */
    int field_0x04;            /* 0x04 */
    int m_NoTorchNum;          /* 0x08 how often the player tried it without a torch */
    int field_0x0c;            /* 0x0C */
    f32 m_AddTimer;            /* 0x10 until the next enemy with a torch comes */
    f32 field_0x14;            /* 0x14 */
    int m_FireNum;             /* 0x18 how many braziers burn */
    f32 m_FireTime[FIRE_NUM];  /* 0x1C how long each of them still burns */
    u8 field_0x28[FIRE_NUM];   /* 0x28 0: its scene was shown */
    eSndId m_FireSe[FIRE_NUM]; /* 0x2C */
};

/* the flags of the room; the three highest ones: the braziers that burn */
enum {
    ROOM_BIT_OPEN = 28,
    ROOM_FLAG_OPEN = 1 << ROOM_BIT_OPEN, /* the door is open */
    ROOM_FLAG_HARD = 0x08000000          /* the enemy 9 came in place of 8 */
};

enum {
    AT_FIRE = 2, /* the three braziers */
    AT_DOOR = 5,
    AT_ADD_EM = 7,       /* two places where the enemies with a torch come */
    AT_EM = 9,           /* three places that wake enemies */
    AT_ADD_EM_GOAL = 13
};

/* the layers of the scenery */
enum {
    LAYER_10 = 10,
    LAYER_11 = 11,
    LAYER_FLAME_0 = 21,
    LAYER_FLAME_2 = 22,
    LAYER_FLAME_1 = 23
};

/* setDoor */
enum {
    DOOR_MODE_OPEN,
    DOOR_MODE_CLOSE_FIX, /* at once */
    DOOR_MODE_OPEN_FIX
};

enum {
    LAST_EM_NUM = 6
};

static cVec FirePos[cR607::FIRE_NUM] = {
    cVec(34.31f, -37.96f, -4.69f),
    cVec(48.92f, -37.96f, 25.35f),
    cVec(54.1f, -34.1f, 1.5f)
};

static cR607 *pRoom;
inline cR607 *&Room() { return pRoom; }

/* GUESS: the names; the flags of the room counted from the highest one */
inline bool ckRoomFlag(int no) {
    if (no < 32) {
        return bitCkTop(&g_RoomSave.m_pSave->m_Flag, no);
    } else {
        return false;
    }
}

inline void onRoomFlag(int no) {
    if (no < 32) {
        bitOnTop(&g_RoomSave.m_pSave->m_Flag, no);
    }
}

inline void offRoomFlag(int no) {
    if (no < 32) {
        bitOffTop(&g_RoomSave.m_pSave->m_Flag, no);
    }
}

static void checkEmStart();
static void checkAddEm();
static void addEm();
static void taskFire();
static void initFire();
static void taskIgnite(void *arg);
static void setDoor(int mode);
static void taskDoor();
static int hasTorch();
static int isTorchLeft();
static void setBrazier(int no, int isOn);
static void setFlame(int no, int isOn, int isSlow);
static int getEmNum();

void R607End();

void R607Init() {
    Room() = new cR607;
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPEN)) {
        initFire();
        Sce()->taskExec(taskFire, -1);
    } else {
        cEmWrap ems[] = {0, 2, 4, 6, 7, 8, 10, 11, 12};
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_HARD) {
            ems[5].m_No = 9;
        }
        for (u32 i = 0; i < ARRAY_NUM(ems); i++) {
            g_EmSet.setEm(ems[i].m_No);
            ems[i].StartAction();
        }
        setDoor(DOOR_MODE_OPEN_FIX);
        g_SceAt.SetDisable(AT_FIRE);
        g_SceAt.SetDisable(AT_FIRE + 1);
        g_SceAt.SetDisable(AT_FIRE + 2);
        g_SceAt.SetDisable(AT_DOOR);
    }
    Sce()->SetRoomExitFunc((void *)R607End, 0);
}

void R607Move() {
}

void R607End() {
}

static void checkEmStart() {
    for (int i = 0; i < 3; i++) {
        if (g_SceAt.isHit(i + AT_EM, SCE_HIT_IN)) {
            for (int j = 0; j < 1; j++) { /* one enemy for each place; the loop is in the game */
                cEmWrap em(i * 2 + j);
                if (!em.CkActive()) {
                    em.StartAction();
                    em.setGoto(*Getplayer()->m_pPos, EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
                }
            }
            g_SceAt.SetDisable(i + AT_EM);
        }
    }
}

/* a new enemy brings a torch when none is left in the room */
static void checkAddEm() {
    f32 rate = g_EmManage.GetSpeedRate();
    if (!isTorchLeft() && getEmNum() < 2 && getItemNumInRoom() < 20) {
        Room()->m_AddTimer -= rate;
        if (Room()->m_AddTimer <= 0.0f) {
            addEm();
        }
    }
}

static void addEm() {
    cVec pos;
    int no = Rnd() & 1;
    g_SceAt.getCenterPos(no + AT_ADD_EM, pos);
    SET_EM_DATA data;
    data.m_Id = OBJ_ID_EM42;
    data.m_Pos = pos;
    data.m_AngY = -RAD(70.0f);
    data.m_AngY = Adjust_theta(data.m_AngY);
    data.m_Flag = cEm00::SET_FLAG_OMB7 | cEm00::SET_FLAG_NO_DEVIL | cEm00::SET_FLAG_NO_KEEP_POS;
    data.m_Kind = OBJ_ID_EM01;
    data.m_KindFlag = 0;
    data.m_AppPattern = cEm00::APP_WAIT;
    data.m_No = 0xFF;
    Room()->m_pTorchEm = g_EmManage.EntryEm(&data, 0, 0);
    cEm00 *pEm = (cEm00 *)Room()->m_pTorchEm;
    if (pEm) {
        g_SceAt.getCenterPos(no + AT_ADD_EM_GOAL, pos);
        pEm->StartAction();
        pEm->setGoto(pos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    }
    Room()->m_AddTimer = 450.0f;
    Room()->field_0x14 = 900.0f;
}

/* until all three braziers burn */
static void taskFire() {
    eEffId eff[] = {eEffId_4, eEffId_5, eEffId_6};
    while (1) {
        if (ckRoomFlag(3)) {
            break;
        }
        checkEmStart();
        checkAddEm();
        for (int i = 0; i < cR607::FIRE_NUM; i++) {
            cSceAtUnit *pUnit = g_SceAt.getUnit(i + AT_FIRE);
            if (hasTorch()) {
                pUnit->ActTypeSet(ACT_TYPE_IGNITE, ACT_TYPE_NONE);
            } else {
                pUnit->ActTypeSet(ACT_TYPE_CHECK, ACT_TYPE_NONE);
            }
            if (ckRoomFlag(i)) {
                if (Room()->m_FireTime[i] == 2700.0f) {
                    Sce()->waitEventStartOk();
                    Sce()->startSoftEvent(SOFT_EVENT_0);
                    cEmWrap ems[] = {6, 7, 8, 10, 11, 12};
                    if (Room()->m_FireNum >= cR607::FIRE_NUM) {
                        if (CoreSave.getGameLevel() >= GAME_LEVEL_3) {
                            ems[2].m_No = 9;
                            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_HARD;
                        }
                        for (u32 j = 0; j < LAST_EM_NUM; j++) {
                            g_EmSet.setEm(ems[j].getNo());
                            ems[j].setSuspend(false);
                        }
                    }
                    Sce()->setCam("A00");
                    setFlame(i, 1, 1);
                    Snd.SeCall(SE_BLK_ROOM, SE_FLAME, -1, -1, 0, 0);
                    if (Room()->m_FireNum >= cR607::FIRE_NUM) {
                        Sce()->sleep(10);
                        setDoor(DOOR_MODE_OPEN);
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPEN;
                        for (u32 j = 0; j < LAST_EM_NUM; j++) {
                            cVec goal(0.0f, 0.0f, 5.0f);
                            sceVu0ApplyMatrix(&goal.x, g_EmManage.GetEm(ems[j].getNo())->m_Mtx.m, &goal.x);
                            ems[j].setGoto(goal, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
                        }
                    }
                    Sce()->waitCam();
                    Sce()->endSoftEvent();
                    Room()->field_0x28[i] = 0;
                } else if (Room()->m_FireTime[i] < 0.0f) {
                    offRoomFlag(i);
                    Snd.SeFadeOut(Room()->m_FireSe[i], 10);
                    SetEffect(eEffDataType_Room, eff[i], 0, 0, -1, EFF_OWNER_SAME);
                    KillEffect(eEffDataType_Room, (eEffId)(eff[i] - 3), eEspEraseMode_Both);
                    setBrazier(i, 0);
                    setFlame(i, 0, 1);
                    Room()->m_FireNum--;
                }
                Room()->m_FireTime[i] -= g_EmManage.GetSpeedRate();
            }
        }
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_FIRE);
    g_SceAt.SetDisable(AT_FIRE + 1);
    g_SceAt.SetDisable(AT_FIRE + 2);
    g_SceAt.SetDisable(AT_DOOR);
    Sce()->exit();
}

static void initFire() {
    Room()->m_NoTorchNum = 0;
    Room()->m_FireNum = 0;
    Room()->m_AddTimer = 450.0f;
    Room()->m_pTorchEm = 0;
    Room()->field_0x0c = 13;
    addEm();
    g_SceAt.AtDataSet_exec(AT_FIRE, -1, (void *)taskIgnite, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_FIRE + 1, -1, (void *)taskIgnite, (void *)2, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_FIRE + 2, -1, (void *)taskIgnite, (void *)1, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_DOOR, -1, (void *)taskDoor, 0, AREA_TRG_NONE);
    for (int i = 0; i < cR607::FIRE_NUM; i++) {
        Room()->m_FireTime[i] = 0.0f;
        Room()->field_0x28[i] = 1;
        offRoomFlag(i);
        setBrazier(i, 0);
    }
    displayScrollLayer(LAYER_10, true);
    displayScrollLayer(LAYER_11, true);
    displayScrollLayer(LAYER_FLAME_0, false);
    displayScrollLayer(LAYER_FLAME_2, false);
    displayScrollLayer(LAYER_FLAME_1, false);
    setDoor(DOOR_MODE_CLOSE_FIX);
}

/* arg: the number of the brazier */
static void taskIgnite(void *arg) {
    int no = (int)arg;
    eEffId eff[] = {eEffId_1, eEffId_2, eEffId_3};
    static cVec pos[] = {
        cVec(36.26f, -39.84f, -3.6f),
        cVec(48.9f, -39.84f, 23.14f),
        cVec(54.91f, -36.02f, 3.43f)
    };
    static f32 angY[] = {-2.01f, 0.08f, -2.74f};
    if (!ckRoomFlag(no)) {
        if (hasTorch()) {
            ((pl00 *)Getplayer())->setIgnition(pos[no], angY[no]);
            Sce()->sleep(25);
            Snd.SeCall(SE_BLK_ROOM, SE_IGNITE, &FirePos[no].x, 0, 0);
            Room()->m_FireSe[no] = (eSndId)Snd.SeCall(SE_BLK_ROOM, SE_FIRE, &FirePos[no].x, 0, 0);
            setBrazier(no, 1);
            SetEffect(eEffDataType_Room, eff[no], 0, 0, -1, EFF_OWNER_SAME);
            Sce()->sleep(35);
            Room()->m_FireNum++;
            Room()->m_FireTime[no] = 2700.0f;
            onRoomFlag(no);
        } else {
            if (Room()->m_NoTorchNum < 5) {
                Sce()->execUpCut(MESS_BRAZIER, (const char *)0, false, 0, 1);
                Room()->m_NoTorchNum++;
            } else {
                Sce()->execUpCut(MESS_IMPORTANT, (const char *)0, false, 0, 1);
            }
        }
    } else {
        Sce()->execUpCut(MESS_BRAZIER_LIT, (const char *)0, false, 0, 1);
    }
    Sce()->exit();
}

static void setDoor(int mode) {
    cOmDoor *pDoorL = (cOmDoor *)objbaseArray.SearchOM("DoorL");
    cOmDoor *pDoorR = (cOmDoor *)objbaseArray.SearchOM("DoorR");
    if (pDoorL && pDoorR) {
        switch (mode) {
        case DOOR_MODE_OPEN:
            Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GATE_TURN, -1, -1, 0, 0);
            pDoorL->setLock(false);
            pDoorR->setLock(false);
            pDoorL->setOpen(DOOR_OPEN_PLUS, false);
            pDoorR->setOpen(DOOR_OPEN_MINUS, false);
            pDoorL->setLock(true);
            pDoorR->setLock(true);
            g_CollScr.SetCollEnable("EX_DOOR", false);
            break;
        case DOOR_MODE_CLOSE_FIX:
            pDoorL->setClose(true);
            pDoorR->setClose(true);
            pDoorL->setLock(true);
            pDoorR->setLock(true);
            g_CollScr.SetCollEnable("EX_DOOR", true);
            break;
        case DOOR_MODE_OPEN_FIX:
            pDoorL->setOpen(DOOR_OPEN_PLUS, true);
            pDoorR->setOpen(DOOR_OPEN_MINUS, true);
            pDoorL->setLock(true);
            pDoorR->setLock(true);
            g_CollScr.SetCollEnable("EX_DOOR", false);
            break;
        }
    }
}

/* a message: the door is shut */
static void taskDoor() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPEN) {
        Sce()->exit();
        return;
    }
    Sce()->execUpCut(MESS_SEALED, (const char *)0, false, 0, 1);
    Sce()->exit();
}

/* the player has a torch in his hand */
static int hasTorch() {
    cOmWeapon *pWeapon = ((pl00 *)Getplayer())->m_pWeapon;
    if (!pWeapon) {
        return 0;
    }
    return pWeapon->m_Id == OBJ_ID_OMB7;
}

/* two or more torches are in the room */
static int isTorchLeft() {
    int num = 0;
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end(); p++) {
        if ((*p)->m_Id == OBJ_ID_OMB7) {
            num++;
        }
    }
    if (num > 1) {
        return 1;
    }
    return 0;
}

/* shows the picture of the brazier that burns, or of the one that does not */
static void setBrazier(int no, int isOn) {
    char name[32];
    cObj *pObj;
    if (isOn) {
        sprintf(name, "Off_0%d", no + 1);
        pObj = scrArray.SearchScroll(name);
        if (pObj) {
            pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
            pObj->getMeshPtr(0)->m_Flag |= MESH::NO_DISP;
        }
        sprintf(name, "On_0%d", no + 1);
        pObj = scrArray.SearchScroll(name);
        if (pObj) {
            pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            pObj->getMeshPtr(0)->m_Flag &= ~MESH::NO_DISP;
        }
        sprintf(name, "Blk_0%d", no + 1);
        pObj = scrArray.SearchScroll(name);
        if (pObj) {
            pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            pObj->getMeshPtr(0)->m_Flag &= ~MESH::NO_DISP;
        }
    } else {
        sprintf(name, "Off_0%d", no + 1);
        pObj = scrArray.SearchScroll(name);
        if (pObj) {
            pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            pObj->getMeshPtr(0)->m_Flag &= ~MESH::NO_DISP;
        }
        sprintf(name, "On_0%d", no + 1);
        pObj = scrArray.SearchScroll(name);
        if (pObj) {
            pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
            pObj->getMeshPtr(0)->m_Flag |= MESH::NO_DISP;
        }
        sprintf(name, "Blk_0%d", no + 1);
        pObj = scrArray.SearchScroll(name);
        if (pObj) {
            pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
            pObj->getMeshPtr(0)->m_Flag |= MESH::NO_DISP;
        }
    }
}

/* the light and the flame over the door for a brazier */
static void setFlame(int no, int isOn, int isSlow) {
    u32 layer[] = {LAYER_FLAME_0, LAYER_FLAME_1, LAYER_FLAME_2};
    eEffId effOn[] = {eEffId_7, eEffId_0B, eEffId_9};
    eEffId effOff[] = {eEffId_8, eEffId_0C, eEffId_0A};
    if (isOn) {
        displayScrollLayer(layer[no], true);
        if (isSlow) {
            f32 alpha = 0.0f;
            setAlphaScrollLayer(layer[no], alpha);
            while (alpha < 1.0f) {
                alpha += 0.05f;
                setAlphaScrollLayer(layer[no], alpha);
                Sce()->sleep(1);
            }
        }
        setAlphaScrollLayer(layer[no], 1.0f);
        SetEffect(eEffDataType_Room, effOn[no], 0, 0, -1, EFF_OWNER_SAME);
    } else {
        KillEffect(eEffDataType_Room, effOn[no], eEspEraseMode_Both);
        SetEffect(eEffDataType_Room, effOff[no], 0, 0, -1, EFF_OWNER_SAME);
        if (isSlow) {
            f32 alpha = 1.0f;
            setAlphaScrollLayer(layer[no], alpha);
            while (alpha > 0.0f) {
                alpha -= 0.05f;
                setAlphaScrollLayer(layer[no], alpha);
                Sce()->sleep(1);
            }
        }
        setAlphaScrollLayer(layer[no], 0.0f);
    }
}

/* how many enemies of the kind that brings a torch are there */
static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) &&
            isSame(pEm->m_EmKind, OBJ_ID_EM01)) {
            num++;
        }
    }
    return num;
}
