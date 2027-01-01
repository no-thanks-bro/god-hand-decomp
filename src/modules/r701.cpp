#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cCoreSave.h"
#include "cEma2.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cMessage.h"
#include "cObjBaseArray.h"
#include "cOm5a.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "capVu0.h"
#include "espSys.h"
#include "objScroll.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* A door opens with three key cards. From time to time two or three new enemies come near the player. */
class cR701 {
};

/* the numbers of the bits in the flags of the room */
enum {
    ROOM_BIT_OPEN = 31,   /* the door for the key cards is open */
    ROOM_BIT_CARD_3 = 30, /* so many key cards were used */
    ROOM_BIT_CARD_2 = 29,
    ROOM_BIT_CARD_1 = 28,
    ROOM_BIT_DOOR = 27    /* the player opened the door om5a */
};
enum {
    ROOM_FLAG_OPEN = 1 << ROOM_BIT_OPEN,
    ROOM_FLAG_CARD_3 = 1 << ROOM_BIT_CARD_3,
    ROOM_FLAG_CARD_2 = 1 << ROOM_BIT_CARD_2,
    ROOM_FLAG_CARD_1 = 1 << ROOM_BIT_CARD_1,
    ROOM_FLAG_DOOR = 1 << ROOM_BIT_DOOR
};

/* the bits of Sys.m_RoomWorkFlag */
enum {
    WORK_FLAG_ADD_STOP = 31 /* no more new enemies come */
};

/* the free words of the room */
enum {
    FREE_ADD_NUM = 0,  /* how many new enemies came */
    FREE_ADD_FLAG = 1, /* one bit for each number of an enemy that came, from the highest one */
    FREE_ADD_POS = 2,  /* where the last ones came, a number in AddPos */
    FREE_ADD_ON = 3,   /* taskAddEm runs */
    FREE_CARD_NUM = 4, /* how many key cards were used */
    FREE_ADD_COUNT = 5 /* how often new enemies came */
};

enum {
    AT_RUNNER = 1, /* the enemy that runs away goes there */
    AT_EM = 2,
    AT_CARD_DOOR = 3
};

/* the layers of the scenery */
enum {
    LAYER_LAMP_1 = 10, /* the three lamps at the door */
    LAYER_LAMP_2 = 11,
    LAYER_LAMP_3 = 12,
    LAYER_LOCK = 13    /* the lock of the door */
};

enum {
    CARD_NUM = 3,
    ADD_COUNT_MAX = 6,
    ADD_EM_TOP = 10, /* the numbers of the new enemies */
    ADD_EM_END = 23,
    ADD_POS_NUM = 21
};

/* the steps of taskAddEm */
enum {
    ADD_STEP_WAIT, /* until there are none of the last ones left */
    ADD_STEP_TIMER,
    ADD_STEP_SET
};

/* where new enemies can come */
static cVec AddPos[ADD_POS_NUM] = {
    cVec(-24.0f, 0.0f, 49.0f),
    cVec(24.0f, 0.0f, 48.0f),
    cVec(-12.0f, 0.0f, 63.0f),
    cVec(9.0f, 0.0f, 63.0f),
    cVec(25.0f, 0.0f, 63.0f),
    cVec(-7.0f, 0.0f, 74.0f),
    cVec(9.0f, 0.0f, 74.0f),
    cVec(25.0f, 0.0f, 74.0f),
    cVec(17.1f, 0.0f, 103.0f),
    cVec(-7.0f, 0.0f, 107.0f),
    cVec(7.0f, 0.0f, 107.0f),
    cVec(26.1f, 0.0f, 112.0f),
    cVec(-24.9f, 0.0f, 121.0f),
    cVec(-6.9f, 0.0f, 118.0f),
    cVec(7.1f, 0.0f, 118.0f),
    cVec(17.1f, 0.0f, 120.0f),
    cVec(-23.0f, 0.0f, 132.0f),
    cVec(-6.9f, 0.0f, 131.0f),
    cVec(7.1f, 0.0f, 131.0f),
    cVec(26.1f, 0.0f, 125.0f),
    cVec(20.0f, 0.0f, 134.0f)
};

static cR701 *pRoom;
inline cR701 *&Room() { return pRoom; }

static void taskAddEm();
static int addEm(const cVec &pos);
static void setAddedEm();
static int getAddedEmNum();
static void taskEm();
static void taskDoor();
static void taskCardDoor();
static void taskNextRoom();

void R701Init() {
    Room() = new cR701;
    g_RoomSave.getFree(FREE_ADD_ON) = 0;
    cOm5a *pDoor = (cOm5a *)objbaseArray.SearchOM("om5a");
    if (pDoor) {
        pDoor->setOpenType(cOm5a::OPEN_TYPE_1);
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOOR) {
            pDoor->setOpenFix();
        }
    }
    cEmWrap em0(1);
    cEmWrap em1(6);
    em0.setDropItem(OBJ_ID_ITEM_KEY_CARD);
    em1.setDropItem(OBJ_ID_ITEM_KEY_CARD);
    cVec escPos;
    g_SceAt.getCenterPos(AT_RUNNER, escPos);
    cEmWrap em2(0);
    cEma2 *pRunner = (cEma2 *)g_EmManage.GetEm(em2.m_No);
    if (pRunner) {
        pRunner->SetEscPos(escPos);
    }
    g_SceAt.AtDataSet_exec(AT_EM, -1, (void *)taskEm, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_CARD_DOOR, -1, (void *)taskCardDoor, 0, AREA_TRG_NONE);
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_1) {
        displayScrollLayer(LAYER_LAMP_1, false);
        setScrollFlagScrollLayer(LAYER_LAMP_1, objScroll::FLAG_1, false);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_2) {
        displayScrollLayer(LAYER_LAMP_2, false);
        setScrollFlagScrollLayer(LAYER_LAMP_2, objScroll::FLAG_1, false);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CARD_3) {
        displayScrollLayer(LAYER_LAMP_3, false);
        setScrollFlagScrollLayer(LAYER_LAMP_3, objScroll::FLAG_1, false);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPEN) {
        displayScrollLayer(LAYER_LOCK, false);
        g_SceAt.AtDataSet_exec(AT_CARD_DOOR, -1, (void *)taskNextRoom, 0, AREA_TRG_NONE);
    }
    if (g_RoomSave.getFree(FREE_ADD_NUM)) {
        setAddedEm();
    }
    const char *name[] = {"_p00", "_p01", "_p02", "_p03"};
    cObj *pObj[4];
    for (u32 i = 0; i < ARRAY_NUM(name); i++) {
        pObj[i] = scrArray.SearchScroll(name[i]);
        if (pObj[i]) {
            pObj[i]->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
    }
    Sce()->taskExec(taskAddEm, -1);
    Sce()->taskExec(taskDoor, -1);
}

void R701Move() {
}

/* some time after the last of the new enemies is dead the next ones come at the place nearest to the player */
static void taskAddEm() {
    if (g_RoomSave.getFree(FREE_ADD_ON)) {
        Sce()->exit();
        return;
    }
    int step = ADD_STEP_WAIT;
    int timer = 0;
    g_RoomSave.getFree(FREE_ADD_ON) = 1;
    g_RoomSave.getFree(FREE_ADD_POS) = 0;
    while ((u32)g_RoomSave.getFree(FREE_ADD_COUNT) < ADD_COUNT_MAX) {
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_EVENT) || bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_ADD_STOP)) {
            break;
        }
        int num = getAddedEmNum();
        if (step != ADD_STEP_WAIT && num) {
            step = ADD_STEP_WAIT;
        }
        switch (step) {
        case ADD_STEP_WAIT:
            if (!num) {
                timer = 450;
                step = ADD_STEP_TIMER;
            }
            break;
        case ADD_STEP_TIMER:
            if (timer-- < 0) {
                timer = 0;
                step = ADD_STEP_SET;
            }
            break;
        case ADD_STEP_SET: {
            f32 min = 65535.0f;
            int no = -1;
            for (u32 i = 0; i < ADD_POS_NUM; i++) {
                f32 dist = capVu0MagnitudeSqXZ(&Getplayer()->m_pPos->x, &AddPos[i].x);
                if (dist < min && i != g_RoomSave.getFree(FREE_ADD_POS)) {
                    min = dist;
                    no = i;
                }
            }
            if (no != -1 && min <= 1000.0f) {
                cVec pos(AddPos[no]);
                step = ADD_STEP_WAIT;
                addEm(pos);
                g_RoomSave.getFree(FREE_ADD_POS) = no;
            }
            break;
        }
        }
        Sce()->sleep(1);
    }
    g_RoomSave.getFree(FREE_ADD_ON) = 0;
    Sce()->exit();
}

/* the next new enemies; 0: all of them were there */
static int addEm(const cVec &pos) {
    cVec ofs[] = {
        cVec(-0.5f, 0.0f, 0.5f),
        cVec(0.5f, 0.0f, 0.5f),
        cVec(0.0f, 0.0f, -0.5f)
    };
    if ((u32)g_RoomSave.getFree(FREE_ADD_COUNT) >= ADD_COUNT_MAX) {
        return 0;
    }
    u32 flag = g_RoomSave.getFree(FREE_ADD_FLAG);
    u32 num;
    u32 i;
    switch ((u32)g_RoomSave.getFree(FREE_ADD_COUNT)) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        num = 2;
        break;
    case 5:
        num = 3;
        break;
    default:
        return 0;
    }
    for (i = 0; i < num; i++) {
        SetEffectPos(eEffDataType_Room, eEffId_1, 0, pos + ofs[i], 1.0f, -1);
    }
    f32 timer = 0.0f;
    while (1) {
        timer += g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
        if (timer >= 30.0f) {
            break;
        }
        Sce()->sleep(1);
    }
    Snd.SeCall(SE_BLK_ROOM, SE_ROOM_GROUP, -1, -1, 0, 0);
    for (i = 0; i < num; i++) {
        u32 top = g_RoomSave.getFree(FREE_ADD_NUM) + ADD_EM_TOP;
        u32 no = i + top;
        g_EmSet.updateSetDataPos(no, pos + ofs[i]);
        cEmWrap em(no);
        g_EmSet.setEm(em.m_No);
        em.StartAction();
        bitOnTop(&flag, no);
    }
    g_RoomSave.getFree(FREE_ADD_NUM) += num;
    g_RoomSave.getFree(FREE_ADD_FLAG) = flag;
    g_RoomSave.getFree(FREE_ADD_COUNT)++;
    return 1;
}

/* the new enemies that came when the player was here before */
static void setAddedEm() {
    u32 flag = g_RoomSave.getFree(FREE_ADD_FLAG);
    for (int no = ADD_EM_TOP; no < ADD_EM_END; no++) {
        if (bitCkTop(&flag, no)) {
            cEmWrap em(no);
            g_EmSet.setEm(em.m_No);
            em.StartAction();
        }
    }
}

/* how many of the new enemies live */
static int getAddedEmNum() {
    int num = 0;
    u32 flag = g_RoomSave.getFree(FREE_ADD_FLAG);
    for (int no = ADD_EM_TOP; no < ADD_EM_END; no++) {
        if (bitCkTop(&flag, no)) {
            cEmWrap em(no);
            if (!em.isDead()) {
                num++;
            }
        }
    }
    return num;
}

static void taskEm() {
    cEmWrap em0(4);
    cEmWrap em1(5);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    em1.setDropItem(OBJ_ID_ITEM_KEY_CARD);
    g_SceAt.SetDisable(AT_EM);
    Sce()->exit();
}

/* the enemies behind the door om5a come when it opens */
static void taskDoor() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_DOOR) {
        Sce()->exit();
        return;
    }
    cEmWrap em0(3);
    cEmWrap em1(7);
    cEmWrap em2(8);
    cOm5a *pDoor = (cOm5a *)objbaseArray.SearchOM("om5a");
    if (!pDoor) {
        g_EmSet.setEm(em0.m_No);
        g_EmSet.setEm(em1.m_No);
        g_EmSet.setEm(em2.m_No);
        Sce()->exit();
        return;
    }
    while (!pDoor->isActive()) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOOR;
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    Sce()->exit();
}

/* the player uses his key cards at the door: a lamp goes out for each */
static void taskCardDoor() {
    Sce()->startSoftEvent(SOFT_EVENT_0);
    if (CoreSave.getKeyCardNum() == 0) {
        Sce()->execUpCut(cMessage::TEXT_SEALED, "A00", false, 0, 1);
        Sce()->endSoftEvent();
        Sce()->exit();
    }
    setScrollFlagScrollLayer(LAYER_LAMP_1, objScroll::FLAG_1, true);
    setScrollFlagScrollLayer(LAYER_LAMP_2, objScroll::FLAG_1, true);
    setScrollFlagScrollLayer(LAYER_LAMP_3, objScroll::FLAG_1, true);
    setAlphaScrollLayer(LAYER_LAMP_1, 1.0f);
    setAlphaScrollLayer(LAYER_LAMP_2, 1.0f);
    setAlphaScrollLayer(LAYER_LAMP_3, 1.0f);
    setColorScrollLayer(LAYER_LAMP_1, 1.0f, 1.0f, 1.0f);
    setColorScrollLayer(LAYER_LAMP_2, 1.0f, 1.0f, 1.0f);
    setColorScrollLayer(LAYER_LAMP_3, 1.0f, 1.0f, 1.0f);
    Sce()->execUpCut(cMessage::TEXT_ROSARY, "A00", false, 0, 1);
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
    setScrollFlagScrollLayer(LAYER_LAMP_1, objScroll::FLAG_1, false);
    setScrollFlagScrollLayer(LAYER_LAMP_2, objScroll::FLAG_1, false);
    setScrollFlagScrollLayer(LAYER_LAMP_3, objScroll::FLAG_1, false);
    Sce()->sleep(15);
    if ((u32)g_RoomSave.getFree(FREE_CARD_NUM) >= CARD_NUM) {
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPEN;
        g_SceAt.AtDataSet_exec(AT_CARD_DOOR, -1, (void *)taskNextRoom, 0, AREA_TRG_NONE);
    }
    Sce()->endSoftEvent();
    Sce()->exit();
}

static void taskNextRoom() {
    Sce()->beginRoomJump(0x704, cVec(0.0f, 0.02f, 17.0f), PI, 0, 2, 0);
    Sce()->exit();
}
