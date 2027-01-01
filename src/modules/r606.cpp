#include <new>

#include "cCoreSave.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "r6xx.h"
#include "types.h"
#include "vec.h"

/* the texts of the room */
enum {
    MESS_LOCKED = 0x1000,
    MESS_UNLOCKED = 0x1001,
    MESS_GOD_HAND = 0x1002,
    MESS_BIG_GUYS = 0x1003,
    MESS_TOO_SMALL = 0x1004,
    MESS_ELVIS = 0x1005,
    MESS_ZIGZAG = 0x1006
};

/* enemies wait in several places; one of them has the key of the gate. Behind the gate the way back is guarded by two others */
class cR606 {
public:
    enum {
        MESS_NUM = 4
    };

    _R600_MESS_HIT m_EmMess[MESS_NUM]; /* 0x000 messages at the enemies 14, 10, 11, 12 */
    cSceAtUnit m_Mess;                 /* 0x290 where the enemy 13 died */
};

enum {
    ROOM_FLAG_GATE = 0x80000000 /* the gate was opened with the key */
};

/* the numbers of the places */
enum {
    AT_AMBUSH = 0,    /* the enemy 13 comes */
    AT_GATE = 1,
    AT_ESCAPE = 4,    /* the enemies 7 to 9 go on */
    AT_BACK = 5,      /* the way back, when the gate is open */
    AT_BATTLE_END = 6,
    AT_EM3 = 7,       /* the enemy 3 wakes up */
    AT_AMBUSH_CAM = 8 /* the enemy 13 is shown */
};

static cR606 *pRoom;
inline cR606 *&Room() { return pRoom; }

static void setEnemies();
static void taskEm3();
static void taskEscape();
static void taskRunaway();
static void taskAmbush();
static void taskBack();
static void taskGate();
static void taskBattleEnd();

void R606End();

void R606Init() {
    Room() = new cR606;
    setEnemies();
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE)) {
        Sce()->taskExec(taskRunaway, -1);
        Sce()->taskExec(taskEscape, -1);
        Sce()->taskExec(taskEm3, -1);
        Sce()->taskExec(taskAmbush, -1);
        g_SceAt.AtDataSet_exec(AT_GATE, -1, (void *)taskGate, 0, AREA_TRG_NONE);
        g_SceAt.AtDataSet_exec(AT_BATTLE_END, -1, (void *)taskBattleEnd, 0, AREA_TRG_NONE);
    } else {
        Sce()->taskExec(taskBack, -1);
    }
    Sce()->SetRoomExitFunc((void *)R606End, 0);
}

void R606Move() {
}

void R606End() {
}

/* after the gate was opened the first enemies are gone */
static void setEnemies() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE) {
        cEmWrap em(0);
        for (int i = 0; i < 14; i++) {
            em.m_No = i;
            em.release();
        }
    } else {
        {
            cEmWrap em(6);
            em.setDropItem(OBJ_ID_ITEM_KEY);
            em.SetRaderType(4);
        }
        cEmWrap em(14);
        em.setDropItem(OBJ_ID_ITEM_LIFE_3D0);
        if (!em.isDead()) {
            Room()->m_EmMess[0].m_MessNo = MESS_GOD_HAND;
            Room()->m_EmMess[0].m_EmNo = 14;
            setHmMess(&Room()->m_EmMess[0]);
        }
    }
}

static void taskEm3() {
    while (!g_SceAt.isHit(AT_EM3, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    cEmWrap em(3);
    if (em.isDead()) {
        Sce()->exit();
    }
    em.StartAction();
    g_SceAt.SetDisable(AT_EM3);
    Sce()->exit();
}

/* the enemies 10 to 12 run away when the enemies 5 to 9 are dead */
static void taskEscape() {
    cEmWrap em[3] = {10, 11, 12};
    eObjId item[3] = {OBJ_ID_ITEM_GOLD_3D6, OBJ_ID_ITEM_LIFE_3D0, OBJ_ID_ITEM_GOLD_1000_3D7};
    for (u32 i = 0; i < ARRAY_NUM(em); i++) {
        em[i].SetEscPos(em[i].getPos());
        em[i].setDropItem(item[i]);
    }
    do {
        cEmWrap guard[5] = {5, 6, 7, 8, 9};
        u32 dead = 0;
        for (u32 i = 0; i < ARRAY_NUM(guard); i++) {
            if (guard[i].isDead()) {
                dead++;
            }
        }
        if (dead >= 5) {
            break;
        }
        Sce()->sleep(1);
    } while (1);
    for (u32 i = 0; i < ARRAY_NUM(em); i++) {
        em[i].StartEscape();
    }
    if (!em[0].isDead()) {
        Room()->m_EmMess[1].m_MessNo = MESS_ELVIS;
        Room()->m_EmMess[1].m_EmNo = 10;
        setHmMess(&Room()->m_EmMess[1]);
    }
    if (!em[1].isDead()) {
        Room()->m_EmMess[2].m_MessNo = MESS_TOO_SMALL;
        Room()->m_EmMess[2].m_EmNo = 11;
        setHmMess(&Room()->m_EmMess[2]);
    }
    if (!em[2].isDead()) {
        Room()->m_EmMess[3].m_MessNo = MESS_BIG_GUYS;
        Room()->m_EmMess[3].m_EmNo = 12;
        setHmMess(&Room()->m_EmMess[3]);
    }
    Sce()->exit();
}

/* the enemies 7 to 9 cannot be hurt until they are shown */
static void taskRunaway() {
    cEmWrap em[3] = {7, 8, 9};
    while (!g_SceAt.isHit(AT_ESCAPE, SCE_HIT_IN)) {
        for (u32 i = 0; i < ARRAY_NUM(em); i++) {
            em[i].setMutekiTimer(60.0f);
            em[i].setLockOff(true);
        }
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_ESCAPE);
    Sce()->sleep(60);
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    for (u32 i = 0; i < ARRAY_NUM(em); i++) {
        em[i].setSuspend(false);
        em[i].setGoto(cVec(-111.63f, -52.57f, -54.05f), EM00_GOTO_3, 0, EM00_GOTO_NO_LIMIT);
        em[i].setLockOff(false);
    }
    Sce()->setCam("A00");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    Sce()->exit();
}

static void taskAmbush() {
    while (!g_SceAt.isHit(AT_AMBUSH, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    cEmWrap em(13);
    g_EmSet.setEm(13);
    em.setSuspend(false);
    em.clearNoMove();
    g_EmManage.GetEm(em.m_No)->setNoLost();
    em.setDropItem((eObjId)(OBJ_ID_ITEM_SKILL + PL_SKILL_LEFT_TWISTER));
    while (!g_SceAt.isHit(AT_AMBUSH_CAM, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_AMBUSH_CAM);
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SetBgmState(BGM_STATE_1);
    Snd.SeCall(SE_BLK_ROOM, 50, -1, -1, 0, 0);
    {
        cEmWrap em(13);
        em.setSuspend(false);
    }
    Sce()->setCam("A01");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    while (!em.isDead()) {
        Sce()->sleep(1);
    }
    cVec pos = em.getPos();
    Room()->m_Mess.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_CHECK);
    Room()->m_Mess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
    Room()->m_Mess.m_Mess.m_MessNo = MESS_ZIGZAG;
    g_SceAt.addUnitData(&Room()->m_Mess, SCE_PRIORITY_1, 0, -1);
    Snd.SetBgmState(BGM_STATE_0);
    Sce()->exit();
}

/* the enemies 16 and 17 come to the player */
static void taskBack() {
    while (!g_SceAt.isHit(AT_BACK, SCE_HIT_IN)) {
        Sce()->sleep(1);
    }
    Sce()->sleep(30);
    for (int i = 0; i < 2; i++) {
        cEmWrap em(i + 16);
        em.StartAction();
        em.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    }
    do {
        int dead = 0;
        for (int i = 0; i < 2; i++) {
            cEmWrap em(i + 16);
            if (em.isDead()) {
                dead++;
            }
        }
        if (!g_SceAt.isHit(AT_BACK, SCE_HIT_IN)) {
            Sce()->exit();
        }
        if (dead > 0) {
            break;
        }
        Sce()->sleep(1);
    } while (1);
    Sce()->exit();
}

static void taskGate() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_GATE) {
        Sce()->exit();
        return;
    }
    if (CoreSave.getKeyNum() <= 0) {
        Sce()->execUpCut(MESS_LOCKED, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED, (const char *)0, false, 0, 1);
    CoreSave.setKeyNum(CoreSave.getKeyNum() - 1);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_GATE;
    g_SceAt.AtDataReset(AT_GATE);
    Sce()->exit();
}

static void taskBattleEnd() {
    Snd.SetBgmState(BGM_STATE_0);
    setEnemies();
    SaveManager()->setCheckPoint(false, 0, 0);
    g_SceAt.SetDisable(AT_BATTLE_END);
    Sce()->taskExec(taskBack, -1);
    g_SceAt.delUnitData(&Room()->m_Mess);
    Sce()->exit();
}
