#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCoreSave.h"
#include "cEma2.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cMessage.h"
#include "cObjBaseArray.h"
#include "cOmItem.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSnd.h"
#include "dbObj.h"
#include "objScroll.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"
#include "vec.h"

/* layers of the scenery */
enum {
    LAYER_OUT_0 = 0,
    LAYER_IN_0 = 1,
    LAYER_OUT_1 = 2,
    LAYER_IN_1 = 3
};

/* and of the objects */
enum {
    OM_LAYER_IN = 1,
    OM_LAYER_OUT = 2
};

/* sounds of SE_BLK_ROOM. GUESS: the names */
enum {
    SE_DOOR = 3
};

/* Two parts, outside and inside of a house. A door opens with three key cards; inside several groups of enemies come one
   after the other. */
class cR101 {
public:
    int m_EmNum; /* 0x0 how many enemies the room has had so far */
};

/* the numbers of some of the bits in the flags of the room */
enum {
    ROOM_BIT_CARD_3 = 27,
    ROOM_BIT_CARD_2 = 26,
    ROOM_BIT_CARD_1 = 25
};
enum {
    ROOM_FLAG_EM_ADD = 0x80000000,  /* the enemies for the dead ones came */
    ROOM_FLAG_IN = 0x40000000,      /* the player is inside */
    ROOM_FLAG_BATTLE = 0x20000000,  /* the battle inside has begun */
    ROOM_FLAG_OPEN = 0x10000000,    /* the door for the key cards is open */
    ROOM_FLAG_CARD_3 = 1 << ROOM_BIT_CARD_3,  /* so many key cards were used */
    ROOM_FLAG_CARD_2 = 1 << ROOM_BIT_CARD_2,
    ROOM_FLAG_CARD_1 = 1 << ROOM_BIT_CARD_1,
    ROOM_FLAG_EM_SET = 0x01000000   /* the enemies at AT_EM_SET came */
};

/* the free words of the room */
enum {
    FREE_DEAD_NUM = 0, /* how many enemies are dead */
    FREE_CARD_NUM = 1  /* how many key cards were used */
};

enum {
    AT_EM_SET = 0,
    AT_EM_ADD = 2
};

/* the ways out of the room */
enum {
    JUMP_CARD_DOOR = 1,
    JUMP_IN = 2,
    JUMP_OUT = 3
};

/* the layers of the scenery */
enum {
    LAYER_FENCE = 4,      /* closes the ways out during the battle */
    LAYER_LOCK = 30,      /* the lock of the door */
    LAYER_LAMP_3 = 31,    /* its three lamps */
    LAYER_LAMP_2 = 32,
    LAYER_LAMP_1 = 33
};

enum {
    CARD_NUM = 3,
    EM_ADD_MAX = 4 /* so many enemies come at most for the dead ones */
};

static cR101 *pRoom;
inline cR101 *&Room() { return pRoom; }

static void taskEmSet();
static void setEscPos();
static void setKeyCard();
static void taskCardDoor();
static void taskBattle();
static void onDoor(int no);
static void setPlace();
static void taskEmAdd();
static int getEmNum();
static void taskCountDead();

void R101Init() {
    Room() = new cR101;
    g_SceAt.SetDoorFunc(g_SceAt.getJumpPointAt(JUMP_IN), (void *)onDoor, (void *)JUMP_IN);
    g_SceAt.SetDoorFunc(g_SceAt.getJumpPointAt(JUMP_OUT), (void *)onDoor, (void *)JUMP_OUT);
    setPlace();
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EM_ADD)) {
        Sce()->taskExec(taskEmAdd, -1);
    }
    Sce()->taskExec(taskCountDead, -1);
    setKeyCard();
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EM_SET)) {
        g_SceAt.AtDataSet_exec(AT_EM_SET, -1, (void *)taskEmSet, 0, AREA_TRG_NONE);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPEN)) {
        g_SceAt.AtDataSet_exec(g_SceAt.getJumpPointAt(JUMP_CARD_DOOR), -1, (void *)taskCardDoor, 0, AREA_TRG_NONE);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_3) {
        displayScrollLayer(LAYER_LAMP_3, false);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_2) {
        displayScrollLayer(LAYER_LAMP_2, false);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_1) {
        displayScrollLayer(LAYER_LAMP_1, false);
    }
    if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_3) && bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_2) &&
        bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_1)) {
        displayScrollLayer(LAYER_LOCK, false);
    }
    setEscPos();
    if (!Sce()->isOmBreak("ne")) {
        cOmItem *pItem = (cOmItem *)objbaseArray.SearchOM("ne");
        if (pItem) {
            pItem->setBlockObj("om043");
        }
    }
    if (!Sce()->isOmBreak("br")) {
        cOmItem *pItem = (cOmItem *)objbaseArray.SearchOM("br");
        if (pItem) {
            pItem->setBlockObj("om044");
        }
    }
    if (!Sce()->isOmBreak("me")) {
        cOmItem *pItem = (cOmItem *)objbaseArray.SearchOM("me");
        if (pItem) {
            pItem->setBlockObj("om042");
        }
    }
}

void R101Move() {
}

static void taskEmSet() {
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EM_SET;
    g_SceAt.AtDataReset(AT_EM_SET);
    int emNo[] = {7, 10, 11, 16, 17};
    for (u32 i = 0; i < sizeof(emNo) / sizeof(emNo[0]); i++) {
        cEmWrap em(emNo[i]);
        g_EmSet.setEm(em.m_No);
    }
    setEscPos();
    setKeyCard();
    Sce()->exit();
}

/* where the two that run away go to */
static void setEscPos() {
    cVec pos(-0.53f, 0.0f, -49.22f);
    cEma2 *pRunner;
    {
        cEmWrap em(16);
        pRunner = (cEma2 *)g_EmManage.GetEm(em.m_No);
        if (pRunner) {
            pRunner->SetEscPos(pos);
        }
    }
    {
        cEmWrap em(17);
        pRunner = (cEma2 *)g_EmManage.GetEm(em.m_No);
        if (pRunner) {
            pRunner->SetEscPos(pos);
        }
    }
}

/* which enemies have the key cards */
static void setKeyCard() {
    cEmWrap em0(9);
    cEmWrap em1(7);
    em0.setDropItem(OBJ_ID_ITEM_KEY_CARD);
    em1.setDropItem(OBJ_ID_ITEM_KEY_CARD);
}

/* the player uses his key cards at the door: a lamp goes out for each */
static void taskCardDoor() {
    Sce()->startSoftEvent(SOFT_EVENT_0);
    if (CoreSave.getKeyCardNum() == 0) {
        Sce()->execUpCut(cMessage::TEXT_SEALED, "A01", false, 0, 1);
        Sce()->endSoftEvent();
        Sce()->exit();
    }
    Sce()->setCam("A01");
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_3)) {
        setScrollFlagScrollLayer(LAYER_LAMP_3, objScroll::FLAG_1, true);
        setAlphaScrollLayer(LAYER_LAMP_3, 1.0f);
        setColorScrollLayer(LAYER_LAMP_3, 1.0f, 1.0f, 1.0f);
    } else {
        displayScrollLayer(LAYER_LAMP_3, false);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_2)) {
        setScrollFlagScrollLayer(LAYER_LAMP_2, objScroll::FLAG_1, true);
        setAlphaScrollLayer(LAYER_LAMP_2, 1.0f);
        setColorScrollLayer(LAYER_LAMP_2, 1.0f, 1.0f, 1.0f);
    } else {
        displayScrollLayer(LAYER_LAMP_2, false);
    }
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_1)) {
        setScrollFlagScrollLayer(LAYER_LAMP_1, objScroll::FLAG_1, true);
        setAlphaScrollLayer(LAYER_LAMP_1, 1.0f);
        setColorScrollLayer(LAYER_LAMP_1, 1.0f, 1.0f, 1.0f);
    } else {
        displayScrollLayer(LAYER_LAMP_1, false);
    }
    Sce()->execUpCut(cMessage::TEXT_ROSARY, (const char *)0, false, 0, 1);
    g_RoomSave.getFree(FREE_CARD_NUM) += CoreSave.getKeyCardNum();
    CoreSave.setKeyCardNum(0);
    Sce()->sleep(15);
    switch ((u32)g_RoomSave.getFree(FREE_CARD_NUM)) {
    case 0:
        break;
    case 3:
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_3)) {
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CARD_3;
            if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_3) && bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_2) &&
                bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_1)) {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CARD_LAST, -1, -1, 0, 0);
            } else {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CARD, -1, -1, 0, 0);
            }
            f32 alpha = 1.0f;
            do {
                alpha -= 0.03f;
                setAlphaScrollLayer(LAYER_LAMP_3, alpha);
                Sce()->sleep(1);
            } while (alpha > 0.1f);
        }
        displayScrollLayer(LAYER_LAMP_3, false);
        /* and the lamps before it */
    case 2:
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_2)) {
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CARD_2;
            if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_3) && bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_2) &&
                bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_1)) {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CARD_LAST, -1, -1, 0, 0);
            } else {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CARD, -1, -1, 0, 0);
            }
            f32 alpha = 1.0f;
            do {
                alpha -= 0.03f;
                setAlphaScrollLayer(LAYER_LAMP_2, alpha);
                Sce()->sleep(1);
            } while (alpha > 0.1f);
        }
        displayScrollLayer(LAYER_LAMP_2, false);
    case 1:
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_1)) {
            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_CARD_1;
            if (bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_3) && bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_2) &&
                bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_CARD_1)) {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CARD_LAST, -1, -1, 0, 0);
            } else {
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_CARD, -1, -1, 0, 0);
            }
            f32 alpha = 1.0f;
            do {
                alpha -= 0.03f;
                setAlphaScrollLayer(LAYER_LAMP_1, alpha);
                Sce()->sleep(1);
            } while (alpha > 0.1f);
        }
        displayScrollLayer(LAYER_LAMP_1, false);
        break;
    }
    if ((u32)g_RoomSave.getFree(FREE_CARD_NUM) >= CARD_NUM) {
        f32 alpha = 1.0f;
        do {
            alpha -= 0.02f;
            setAlphaScrollLayer(LAYER_LOCK, alpha);
            Sce()->sleep(1);
        } while (alpha > 0.1f);
        displayScrollLayer(LAYER_LOCK, false);
    }
    Sce()->sleep(15);
    Sce()->waitCam();
    setScrollFlagScrollLayer(LAYER_LAMP_3, objScroll::FLAG_1, false);
    setScrollFlagScrollLayer(LAYER_LAMP_2, objScroll::FLAG_1, false);
    setScrollFlagScrollLayer(LAYER_LAMP_1, objScroll::FLAG_1, false);
    if ((u32)g_RoomSave.getFree(FREE_CARD_NUM) >= CARD_NUM) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPEN;
        g_SceAt.AtDataReset(g_SceAt.getJumpPointAt(JUMP_CARD_DOOR));
    }
    Sce()->endSoftEvent();
    Sce()->exit();
}

/* four groups of enemies, the next one a second after the last enemy; a higher level brings more of them */
static void taskBattle() {
    Sce()->sleep(1);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_BATTLE;
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_IN));
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_OUT));
    displayScrollLayer(LAYER_FENCE, true);
    {
        cEmWrap em0(22);
        cEmWrap em1(32);
        cEmWrap em2(23);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        g_EmSet.setEm(em1.m_No);
        Room()->m_EmNum++;
        em0.StartAction();
        em1.StartAction();
        if (CoreSave.getGameLevel() >= GAME_LEVEL_MAX) {
            g_EmSet.setEm(em2.m_No);
            Room()->m_EmNum++;
            em2.StartAction();
        }
        while (getEmNum()) {
            Sce()->sleep(1);
        }
        Sce()->sleep(60);
        while (getEmNum()) {
            Sce()->sleep(1);
        }
        em0.m_No = 24;
        cEmWrap em3(39);
        cEmWrap em4(40);
        cEmWrap em5(25);
        cEmWrap em6(33);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        em0.StartAction();
        if (CoreSave.getGameLevel() >= GAME_LEVEL_MAX) {
            g_EmSet.setEm(em5.m_No);
            Room()->m_EmNum++;
            g_EmSet.setEm(em6.m_No);
            Room()->m_EmNum++;
            em5.StartAction();
            em6.StartAction();
        } else {
            g_EmSet.setEm(em3.m_No);
            Room()->m_EmNum++;
            g_EmSet.setEm(em4.m_No);
            Room()->m_EmNum++;
            em3.StartAction();
            em4.StartAction();
        }
        while (getEmNum()) {
            Sce()->sleep(1);
        }
        Sce()->sleep(60);
        while (getEmNum()) {
            Sce()->sleep(1);
        }
        em0.m_No = 26;
        em1.m_No = 27;
        em2.m_No = 34;
        cEmWrap em7(35);
        cEmWrap em8(28);
        cEmWrap em9(29);
        cEmWrap em10(36);
        cEmWrap em11(37);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        g_EmSet.setEm(em1.m_No);
        Room()->m_EmNum++;
        g_EmSet.setEm(em2.m_No);
        Room()->m_EmNum++;
        g_EmSet.setEm(em7.m_No);
        Room()->m_EmNum++;
        em0.StartAction();
        em1.StartAction();
        em2.StartAction();
        em7.StartAction();
        if (CoreSave.getGameLevel() >= GAME_LEVEL_MAX) {
            g_EmSet.setEm(em8.m_No);
            Room()->m_EmNum++;
            g_EmSet.setEm(em9.m_No);
            Room()->m_EmNum++;
            g_EmSet.setEm(em10.m_No);
            Room()->m_EmNum++;
            g_EmSet.setEm(em11.m_No);
            Room()->m_EmNum++;
            em8.StartAction();
            em9.StartAction();
            em10.StartAction();
            em11.StartAction();
        }
        while (getEmNum()) {
            Sce()->sleep(1);
        }
        Sce()->sleep(60);
        while (getEmNum()) {
            Sce()->sleep(1);
        }
        em0.m_No = 30;
        em1.m_No = 38;
        em2.m_No = 31;
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        g_EmSet.setEm(em1.m_No);
        Room()->m_EmNum++;
        em0.StartAction();
        em1.StartAction();
        if (CoreSave.getGameLevel() >= GAME_LEVEL_MAX) {
            g_EmSet.setEm(em2.m_No);
            Room()->m_EmNum++;
            em2.StartAction();
        }
        while (getEmNum()) {
            Sce()->sleep(1);
        }
        Sce()->sleep(60);
        while (getEmNum()) {
            Sce()->sleep(1);
        }
    }
    cOmItem *pItem = (cOmItem *)CreateObj(OBJ_ID_ITEM_KEY_CARD, OBJ_ID_NONE);
    if (pItem) {
        pItem->Initialize();
        pItem->setPos(cVec(-9.6f, 0.0f, -32.14f));
    }
    Sce()->sleep(30);
    f32 alpha = 1.0f;
    do {
        alpha -= 0.02f;
        setAlphaScrollLayer(LAYER_FENCE, alpha);
        Sce()->sleep(1);
    } while (alpha > 0.1f);
    displayScrollLayer(LAYER_FENCE, false);
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_IN));
    g_SceAt.SetEnable(g_SceAt.getJumpPointAt(JUMP_OUT));
    Sce()->exit();
}

/* the player goes in or out */
static void onDoor(int no) {
    Snd.SeCall(SE_BLK_ROOM, SE_DOOR, -1, -1, 0, 0);
    switch (no) {
    case JUMP_IN:
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_IN;
        SaveManager()->setCheckPoint(false, 0, 0);
        break;
    case JUMP_OUT:
        g_RoomSave.m_pSave->m_Flag &= ~ROOM_FLAG_IN;
        g_EmSet.setEmAll();
        setKeyCard();
        setEscPos();
        SaveManager()->setCheckPoint(false, 0, 0);
        break;
    }
    setPlace();
}

/* shows the part of the room where the player is */
static void setPlace() {
    if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_IN)) {
        displayScrollLayer(LAYER_OUT_0, true);
        displayScrollLayer(LAYER_IN_0, false);
        displayScrollLayer(LAYER_OUT_1, true);
        displayScrollLayer(LAYER_IN_1, false);
        displayOmLayer(OM_LAYER_OUT, true);
        displayOmLayer(OM_LAYER_IN, false);
    } else {
        g_EmManage.ReleaseEmAll();
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BATTLE)) {
            Sce()->taskExec(taskBattle, -1);
        }
        displayScrollLayer(LAYER_OUT_0, false);
        displayScrollLayer(LAYER_IN_0, true);
        displayScrollLayer(LAYER_OUT_1, false);
        displayScrollLayer(LAYER_IN_1, true);
        displayOmLayer(OM_LAYER_OUT, false);
        displayOmLayer(OM_LAYER_IN, true);
    }
    displayScrollLayer(LAYER_FENCE, false);
}

/* as many enemies come as are dead, four at most */
static void taskEmAdd() {
    Sce()->sleep(1);
    while (g_SceAt.isHit(AT_EM_ADD, SCE_HIT_IN) != 1) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EM_ADD;
    cEmWrap em0(18);
    cEmWrap em1(20);
    cEmWrap em2(19);
    cEmWrap em3(21);
    cEmWrap *pEms[] = {&em0, &em1, &em2, &em3};
    u32 num = g_RoomSave.getFree(FREE_DEAD_NUM);
    if (num >= EM_ADD_MAX) {
        num = EM_ADD_MAX;
    }
    for (u32 i = 0; i < num; i++) {
        g_EmSet.setEm(pEms[i]->getNo());
        Room()->m_EmNum++;
    }
    Sce()->exit();
}

static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *pEm = p->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pEm->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) && pEm->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

/* keeps the number of the dead enemies in the saved words of the room */
static void taskCountDead() {
    Sce()->sleep(1);
    Room()->m_EmNum = getEmNum() + g_RoomSave.getFree(FREE_DEAD_NUM);
    while (1) {
        g_RoomSave.getFree(FREE_DEAD_NUM) = Room()->m_EmNum - getEmNum();
        Sce()->sleep(1);
    }
}
