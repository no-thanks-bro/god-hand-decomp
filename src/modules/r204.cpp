#include <new>
#include <stdio.h>
#include <string.h>
#include <stl_algobase.h>

#include "bit.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOmItem.h"
#include "cOmbb.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "classFADE.h"
#include "dbObj.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"
#include "vec.h"

/* layers of the scenery */
enum {
    LAYER_DUMMY = 1,
    LAYER_BOX = 2
};

/* the free words of the room */
enum { FREE_FIRST_NUM = 3 }; /* how many of the first enemies fight already */

/* the texts of the room */
enum {
    MESS_LOCKED = 0x1000,
    MESS_UNLOCKED = 0x1001
};

/* A room with two parts; the enemies of a part are there only while the player is in it. In the first part he has to beat
   them before their two bombs go off. */
class cR204 {
public:
    enum { BOMB_NUM = 2 };

    int m_Part;               /* 0x0 PART_... */
    cOmbb *m_pBomb[BOMB_NUM]; /* 0x4 */
};

/* cR204::m_Part */
enum {
    PART_BOMB,
    PART_BOX
};

/* the flags of the room */
enum {
    ROOM_FLAG_BATTLE = 0x80000000, /* the battle at the bombs has begun */
    ROOM_FLAG_DOOR = 0x40000000,   /* the door is unlocked */
    ROOM_FLAG_EM = 0x20000000      /* two more enemies are in the second part */
};
/* the bits of Sys.m_RoomWorkFlag */
enum {
    BIT_BATTLE_START = 31, /* the first scene is over */
    BIT_BATTLE_END = 30
};

enum {
    AT_TO_BOMB,
    AT_TO_BOMB_BACK,
    AT_TO_BOX,
    AT_TO_BOX_BACK,
    AT_BOMB,
    AT_BOX_EM,
    AT_KEY = 14, /* where the key lies at the end */
    AT_TO_BOX_BACK2 = 15
};

enum { JUMP_DOOR = 2 };

static cR204 *pRoom;
inline cR204 *&Room() { return pRoom; }

static void taskPartBomb(void *arg);
static void taskPartBox(void *arg);
static void taskBattle();
static void taskBoxEm();
static void taskStartEvent();
static void taskWonEvent();
static void taskLostEvent();
static void taskDoor();
static void startAllEm();
static int getFirstEmNum();
static int getDeadEmNum();
static int getBoxDeadNum();
static void startPart(); /* GUESS: the name; it does nothing */

void R204Init() {
    Room() = new cR204;
    cOmBase *pPole = objbaseArray.SearchOM("poll_31");
    if (pPole) {
        pPole->m_ModelFlag |= cModel::MODEL_CLIP_OFF;
    }
    g_DataManager.loadWait(OBJ_ID_OMBB, RoomHeap, true);
    displayScrollLayer(LAYER_DUMMY, true);
    g_SceAt.AtDataSet_exec(AT_TO_BOMB, -1, (void *)taskPartBomb, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_TO_BOMB_BACK, -1, (void *)taskPartBomb, (void *)1, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_TO_BOX, -1, (void *)taskPartBox, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_TO_BOX_BACK, -1, (void *)taskPartBox, (void *)1, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_TO_BOX_BACK2, -1, (void *)taskPartBox, (void *)1, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_BOX_EM, -1, (void *)taskBoxEm, 0, AREA_TRG_NONE);
}

void R204Move() {
}

/* the player comes into the part with the bombs. arg 0: with a check point */
static void taskPartBomb(void *arg) {
    int mode = (int)arg;
    Room()->m_Part = PART_BOMB;
    g_EmManage.ReleaseEmAll();
    {
        cEmWrap em(7);
        g_EmSet.setEm(em.m_No);
    }
    cOmBase *pBody = objbaseArray.SearchOM("dy_30");
    if (mode == 0 && !(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BATTLE)) {
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 0);
        Sce()->taskExec(taskBattle, -1);
        if (pBody) {
            pBody->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
        displayScrollLayer(LAYER_DUMMY, true);
    } else {
        if (pBody) {
            pBody->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
        displayScrollLayer(LAYER_DUMMY, false);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BATTLE) {
        g_SceAt.SetDisable(AT_BOMB);
    }
    g_SceAt.SetDisable(AT_BOX_EM);
    g_SceAt.SetDisable(AT_TO_BOMB);
    g_SceAt.SetDisable(AT_TO_BOMB_BACK);
    g_SceAt.SetEnable(AT_TO_BOX);
    g_SceAt.SetEnable(AT_TO_BOX_BACK);
    g_SceAt.SetEnable(AT_TO_BOX_BACK2);
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOOR)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_DOOR), -1, (void *)taskDoor, 0, AREA_TRG_NONE);
    }
    startPart();
    char name[10];
    memset(name, 0, sizeof(name));
    for (int i = 15; i < 29; i++) {
        sprintf(name, "box_%02d", i);
        cOmBase *pBox = objbaseArray.SearchOM(name);
        if (pBox) {
            pBox->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
    }
    displayScrollLayer(LAYER_BOX, false);
    if (mode == 0) {
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    Sce()->exit();
}

/* the player comes into the part with the boxes. arg as above */
static void taskPartBox(void *arg) {
    int mode = (int)arg;
    Room()->m_Part = PART_BOX;
    cOmBase *pBody = objbaseArray.SearchOM("dy_30");
    if (pBody) {
        pBody->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    cOmBase *pPole = objbaseArray.SearchOM("poll_31");
    if (pPole) {
        pPole->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    g_EmManage.ReleaseEmAll();
    {
        cEmWrap em(63);
        g_EmSet.setEm(em.m_No);
        cEmWrap em0(10);
        cEmWrap em1(11);
        cEmWrap em2(12);
        g_EmSet.setEm(em0.m_No);
        g_EmSet.setEm(em1.m_No);
        g_EmSet.setEm(em2.m_No);
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EM) {
            cEmWrap em3(8);
            cEmWrap em4(9);
            g_EmSet.setEm(em3.m_No);
            g_EmSet.setEm(em4.m_No);
            g_SceAt.SetDisable(AT_BOX_EM);
        } else {
            g_SceAt.SetEnable(AT_BOX_EM);
            if (!em0.isDead() && !em1.isDead()) {
                g_SceAt.SetEnable(AT_BOX_EM);
            }
        }
    }
    g_SceAt.SetDisable(AT_BOMB);
    g_SceAt.SetDisable(AT_TO_BOX);
    g_SceAt.SetDisable(AT_TO_BOX_BACK);
    g_SceAt.SetDisable(AT_TO_BOX_BACK2);
    g_SceAt.SetEnable(AT_TO_BOMB);
    g_SceAt.SetEnable(AT_TO_BOMB_BACK);
    startPart();
    char name[10];
    memset(name, 0, sizeof(name));
    for (int i = 15; i < 29; i++) {
        sprintf(name, "box_%02d", i);
        cOmBase *pBox = objbaseArray.SearchOM(name);
        if (pBox) {
            pBox->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        }
    }
    displayScrollLayer(LAYER_BOX, true);
    if (mode == 0) {
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    Sce()->exit();
}

inline bool ckWorkFlag(int no) { return bitCk(&Sys.m_RoomWorkFlag, no); }

/* the states of taskBattle */
enum {
    BATTLE_INIT,
    BATTLE_START,
    BATTLE_WAIT, /* until the second enemy starts */
    BATTLE_MAIN,
    BATTLE_END
};

/* The free word 3 counts the enemies that have started. */
static void taskBattle() {
    int state = BATTLE_INIT;
    int timer = 300;
    int isGoto = 0;
    int isStart = 0;
    cVec center; /* not used */
    g_SceAt.getCenterPos(AT_BOMB, center);
    cEmWrap em0(0);
    cEmWrap em1(3);
    cEmWrap em2(4);
    cEmWrap em3(1);
    cEmWrap em4(5);
    cEmWrap em5(6);
    cEmWrap em6(7);
    cEmWrap *pFirst[] = {&em0, &em1, &em2};
    cEmWrap *pSecond[] = {&em4, &em5, &em6};
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BATTLE;
    while (1) {
        if (Room()->m_Part != PART_BOMB || ckWorkFlag(BIT_BATTLE_END)) {
            Snd.SetBgmState(BGM_STATE_0);
            break;
        }
        switch (state) {
        case BATTLE_INIT:
            Room()->m_pBomb[0] = (cOmbb *)CreateObj(OBJ_ID_OMBB, OBJ_ID_NONE);
            Room()->m_pBomb[0]->Initialize();
            Room()->m_pBomb[0]->setPos(cVec(-9.37f, -4.65f, -29.38f));
            Room()->m_pBomb[1] = (cOmbb *)CreateObj(OBJ_ID_OMBB, OBJ_ID_NONE);
            Room()->m_pBomb[1]->Initialize();
            Room()->m_pBomb[1]->setPos(cVec(-9.37f, -4.65f, -29.38f));
            Room()->m_pBomb[1]->setRot(cVec(0.0f, PI, 0.0f));
            Sce()->taskExec(taskStartEvent, -1);
            Snd.SetBgmState(BGM_STATE_2);
            state = BATTLE_START;
            break;
        case BATTLE_START:
            if (ckWorkFlag(BIT_BATTLE_START)) {
                for (u32 i = 0; i < ARRAY_NUM(pFirst); i++) {
                    g_EmSet.setEm(pFirst[i]->m_No);
                    pFirst[i]->SetRaderType(4);
                    if (i == g_RoomSave.getFree(FREE_FIRST_NUM)) {
                        pFirst[i]->StartAction();
                    }
                }
                for (u32 i = 0; i < ARRAY_NUM(pSecond); i++) {
                    g_EmSet.setEm(pSecond[i]->m_No);
                }
                g_RoomSave.getFree(FREE_FIRST_NUM)++;
                Room()->m_pBomb[0]->setFire();
                state++;
                timer = 450;
            }
            break;
        case BATTLE_WAIT:
            if (timer > 0) {
                timer--;
            }
            if (pFirst[g_RoomSave.getFree(FREE_FIRST_NUM)]->CkActive()) {
                timer = 0;
            }
            if (timer == 0) {
                if (!pFirst[g_RoomSave.getFree(FREE_FIRST_NUM)]->CkActive()) {
                    pFirst[g_RoomSave.getFree(FREE_FIRST_NUM)]->StartAction();
                }
                g_RoomSave.getFree(FREE_FIRST_NUM)++;
                state = BATTLE_MAIN;
            }
            break;
        case BATTLE_MAIN: {
            if (Room()->m_pBomb[0]->ckBomb() || Room()->m_pBomb[1]->ckBomb()) {
                Sce()->taskExec(taskLostEvent, -1);
                state = BATTLE_END;
            }
            int num = getDeadEmNum();
            if (num >= 7) {
                Sce()->taskExec(taskWonEvent, -1);
                state++;
            } else {
                if ((u32)g_RoomSave.getFree(FREE_FIRST_NUM) < 3 && getFirstEmNum() < 2) {
                    pFirst[g_RoomSave.getFree(FREE_FIRST_NUM)++]->StartAction();
                }
                if (num >= 4 && !isGoto) {
                    if (!em3.CkActive()) {
                        em3.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
                    }
                    isGoto = 1;
                }
                if (num >= 6 && !isStart) {
                    if (!em6.CkActive()) {
                        em6.StartAction();
                    }
                    isStart = 1;
                }
            }
            break;
        }
        }
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_BOMB);
    Sce()->exit();
}

/* the enemies at the boxes: the last one comes when the other two are dead */
static void taskBoxEm() {
    int step = 0;
    cEmWrap em0(10);
    cEmWrap em1(11);
    cEmWrap em2(12);
    if (em2.isDead()) {
        Sce()->exit();
        return;
    }
    while (1) {
        if (step == 0) {
            step = 1;
            em0.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            em1.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
            g_SceAt.SetDisable(AT_BOX_EM);
        }
        if (em2.isDead()) {
            Sce()->exit();
            return;
        }
        if (getBoxDeadNum() >= 2) {
            break;
        }
        Sce()->sleep(1);
    }
    em2.setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, EM00_GOTO_NO_LIMIT);
    Sce()->exit();
}

static void taskStartEvent() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0, 0);
    Event.playStartWait(0x2C);
    cEmWrap em(13);
    g_EmSet.setEm(em.m_No);
    cOmBase *pBody = objbaseArray.SearchOM("dy_30");
    if (pBody) {
        pBody->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    bitOn(Sys.m_RoomWorkFlag, BIT_BATTLE_START);
    Sce()->exit();
}

/* all enemies are dead: a chest and the key are left */
static void taskWonEvent() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    cEmWrap em(13);
    Room()->m_pBomb[0]->clearFire();
    Room()->m_pBomb[1]->clearFire();
    cVec pos; /* not used */
    cVec itemPos;
    pos.set(-2.2f, -5.03f, -5.17f);
    g_SceAt.getCenterPos(AT_BOMB, itemPos);
    Room()->m_pBomb[0]->clearFire();
    Room()->m_pBomb[1]->clearFire();
    objbaseArray.SearchOM("poll_31")->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    Event.playStartWait(0x2D);
    em.release();
    startAllEm();
    cOmItem *pItem = (cOmItem *)CreateObj(OBJ_ID_ITEM_3DA, OBJ_ID_NONE);
    if (pItem) {
        pItem->Initialize();
        itemPos.y = -3.0f;
        pItem->setFixPos(itemPos);
        pItem->setScrCheck(false);
        pItem->setGetRangeLong(true);
        pItem->m_DropItem = 0x904;
    }
    bitOn(Sys.m_RoomWorkFlag, BIT_BATTLE_END);
    cVec keyPos;
    g_SceAt.getCenterPos(AT_KEY, keyPos);
    cOmItem *pKey = (cOmItem *)CreateObj(OBJ_ID_ITEM_KEY, OBJ_ID_NONE);
    if (pKey) {
        pKey->Initialize();
        pKey->setPos(keyPos);
    }
    Sce()->exit();
}

/* a bomb went off: only the key is left */
static void taskLostEvent() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    cEmWrap em(13);
    Room()->m_pBomb[0]->clearFire();
    Room()->m_pBomb[1]->clearFire();
    cOmBase *pBody = objbaseArray.SearchOM("dy_30");
    cOmBase *pPole = objbaseArray.SearchOM("poll_31");
    pBody->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    pPole->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    cR204 *pRoom = Room();
    for (int i = 0; i < cR204::BOMB_NUM; i++) {
        if (pRoom->m_pBomb[i]) {
            setRno(pRoom->m_pBomb[i], 3, 0, 0, 0);
        }
    }
    Event.playStartWait(0x2E);
    bitOn(Sys.m_RoomWorkFlag, BIT_BATTLE_END);
    em.release();
    startAllEm();
    cVec keyPos;
    g_SceAt.getCenterPos(AT_KEY, keyPos);
    cOmItem *pKey = (cOmItem *)CreateObj(OBJ_ID_ITEM_KEY, OBJ_ID_NONE);
    if (pKey) {
        pKey->Initialize();
        pKey->setPos(keyPos);
    }
    Sce()->exit();
}

/* the door to the next room needs a key */
static void taskDoor() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOOR) {
        Sce()->exit();
        return;
    }
    if (CoreSave.getKeyNum() <= 0) {
        Sce()->execUpCut(MESS_LOCKED, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_UNLOCK, -1, -1, 0, 0);
    Sce()->execUpCut(MESS_UNLOCKED, (const char *)0, false, 0, 1);
    CoreSave.setKeyNum(0);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOOR;
    g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_DOOR));
    Sce()->exit();
}

/* the enemies that did not start yet do it now */
static void startAllEm() {
    cEmWrap em0(0);
    cEmWrap em1(3);
    cEmWrap em2(4);
    cEmWrap *pEms[] = {&em0, &em1, &em2};
    for (u32 i = 0; i < ARRAY_NUM(pEms); i++) {
        if (!pEms[i]->CkActive()) {
            pEms[i]->StartAction();
        }
        pEms[i]->SetRaderType(3);
    }
    cEmWrap em3(7);
    if (!em3.CkActive()) {
        em3.StartAction();
    }
}

/* how many of the first three live */
static int getFirstEmNum() {
    cEmWrap em0(0);
    cEmWrap em1(3);
    cEmWrap em2(4);
    cEmWrap *pEms[] = {&em0, &em1, &em2};
    int num = 0;
    for (u32 i = 0; i < ARRAY_NUM(pEms); i++) {
        if (!pEms[i]->isDead()) {
            num++;
        }
    }
    return num;
}

static int getDeadEmNum() {
    int firstNum = 0;
    int secondNum = 0;
    cEmWrap em0(0);
    cEmWrap em1(3);
    cEmWrap em2(4);
    cEmWrap em3(1);
    cEmWrap em4(5);
    cEmWrap em5(6);
    cEmWrap em6(7);
    cEmWrap *pFirst[] = {&em0, &em1, &em2};
    cEmWrap *pSecond[] = {&em3, &em4, &em5, &em6};
    for (u32 i = 0; i < ARRAY_NUM(pFirst); i++) {
        if (pFirst[i]->isDead()) {
            firstNum++;
        }
    }
    for (u32 i = 0; i < ARRAY_NUM(pSecond); i++) {
        if (pSecond[i]->isDead()) {
            secondNum++;
        }
    }
    return firstNum + secondNum;
}

/* of the first two at the boxes */
static int getBoxDeadNum() {
    cEmWrap em0(10);
    cEmWrap em1(11);
    int num = 0;
    if (em0.isDead()) {
        num++;
    }
    if (em1.isDead()) {
        num++;
    }
    return num;
}

static void startPart() {
}
