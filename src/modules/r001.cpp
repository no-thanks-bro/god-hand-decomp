#include <new>
#include <stl_algobase.h>

#include "bit.h"
#include "cActionButton.h"
#include "cCockpit.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cDoor.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "classFADE.h"
#include "cObjBaseArray.h"
#include "cOmea.h"
#include "cOmItem.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* the ways out of the room */
enum {
    JUMP_HIGH_ROLLER = 2
};

/* the texts of the room */
enum {
    MESS_TICKET = 0x1002, /* what a ticket is for */
    MESS_BIG_MISTAKE = 0x1003,
    MESS_HIGH_ROLLER = 0x1004, /* only for a player with enough gold */
    MESS_PRIZE = 0x1005, /* what the slot machines give */
    MESS_SOLD_OUT_WAIT = 0x1006,
    MESS_SOLD_OUT = 0x1007,
    MESS_NEW_DISC = 0x1008,
    MESS_NEW_ROULETTE = 0x1009,
    MESS_NEW_TECHNIQUE = 0x100A,
    MESS_DRUNKEN_FIST = 0x100B,
    MESS_KICK_ME = 0x100C,
    MESS_BLACK_JACK = 0x100D,
    MESS_NO_BLACK_JACK = 0x100E,
    MESS_POKER = 0x100F,
    MESS_SHOP_TECHNIQUE = 0x1010,
    MESS_HIGH_LOW = 0x1011,
    MESS_TV = 0x1012,
    MESS_COLISEUM = 0x1013,
    MESS_NEW_MISSION = 0x1014,
    MESS_DOG_RACE = 0x1015,
    MESS_DISC = 0x1016,
    MESS_POISON_DOG = 0x1017,
    MESS_FOUR_DISCS = 0x1018,
    MESS_MENU = 0x1019,
    MESS_CLOTHES = 0x101A
};

/* The casino: the tables for poker and black jack, for which more open as the game goes on, and the people to talk to.
   One who hits a guest has to fight. */
class cR001 {
public:
    /* the people who have a message */
    enum {
        TALK_HELP = 0, /* what he says depends on the skills and god reels of the player */
        TALK_EM_3,
        TALK_EM_2,
        TALK_EM_9,
        TALK_EM_11,
        TALK_EM_0,
        TALK_EM_7,
        TALK_EM_8,
        TALK_EM_10,
        TALK_DOOR, /* the one at the door to the next room */
        TALK_NUM
    };

    u8 m_PokerType;              /* 0x000 Poker::ePokerType of the table where the player stands */
    u8 m_BlackJackType;          /* 0x001 BlackJack::eBlackJackType */
    cOmBase *m_pItem0;           /* 0x004 things that can be picked up from further away */
    cOmBase *m_pItem1;           /* 0x008 */
    cOmBase *m_pItem2;           /* 0x00C */
    cSceAtUnit m_Talk[TALK_NUM]; /* 0x010 */
};

enum {
    ROOM_GAME = 7 /* the room with the two games */
};

enum {
    AT_POKER_0 = 0,
    AT_BLACK_JACK_1 = 1,
    AT_DOOR = 3,
    AT_POKER_1 = 6,
    AT_POKER_2 = 7,
    AT_POKER_3 = 8,
    AT_BLACK_JACK_0 = 9,
    AT_BLACK_JACK_2 = 10,
    AT_BLACK_JACK_3 = 11
};

/* the layers of the scenery */
enum {
    LAYER_POKER_1 = 190, /* the open tables */
    LAYER_POKER_2 = 191,
    LAYER_POKER_3 = 192,
    LAYER_POKER_1_CLOSED = 200,
    LAYER_POKER_2_CLOSED = 201,
    LAYER_POKER_3_CLOSED = 202,
    LAYER_BLACK_JACK_1 = 210,
    LAYER_BLACK_JACK_2 = 211,
    LAYER_BLACK_JACK_3 = 212
};

enum {
    EM_NUM = 15,
    EM_DOOR = 12,  /* stands at the door */
    EM_FIGHT = 13, /* takes his place when the player hit somebody */
    EM_HELP = 14,
    DOOR_GOLD = 100000 /* so much the player must have to get through the door */
};

/* numbers of the bits of Sys.m_RoomWorkFlag */
enum {
    WORK_FLAG_FIGHT = 31
};

static cR001 *pRoom;
inline cR001 *&Room() { return pRoom; }

static void startPoker();
static void startBlackJack();
static void setBackPos();
static void taskFight();
static void taskDoor();
static void taskHelp();
static void taskTalk();

void R001Init() {
    g_DataManager.loadWait(OBJ_ID_OME9, RoomHeap, true);
    g_DataManager.loadWait(OBJ_ID_OMCB, RoomHeap, true);
    Room() = new cR001;
    Room()->m_PokerType = 0;
    Room()->m_BlackJackType = 0;
    getCockpit()->m_Item.LoadTicket();
    getCockpit()->m_Item.setTicketNum(0);
    getCockpit()->m_Item.setTicketNum(CoreSave.getCasinoTicketNum());
    cOmBase *pItem = objbaseArray.SearchOM("om01");
    Room()->m_pItem0 = pItem;
    if (Room()->m_pItem0) {
        ((cOmItem *)Room()->m_pItem0)->setGetRangeLong(true);
    }
    pItem = objbaseArray.SearchOM("om2");
    Room()->m_pItem1 = pItem;
    if (Room()->m_pItem1) {
        ((cOmItem *)Room()->m_pItem1)->setGetRangeLong(true);
    }
    pItem = objbaseArray.SearchOM("om3");
    Room()->m_pItem2 = pItem;
    if (Room()->m_pItem2) {
        ((cOmItem *)Room()->m_pItem2)->setGetRangeLong(true);
    }
    cEmWrap em0(11);
    g_EmSet.setEm(em0.m_No);
    displayScrollLayer(LAYER_POKER_1, true);
    displayScrollLayer(LAYER_POKER_1_CLOSED, false);
    g_SceAt.SetEnable(AT_POKER_1);
    if (CoreSave.getClearNum() || CoreSave.ckClearStage(2)) {
        displayScrollLayer(LAYER_POKER_2, true);
        displayScrollLayer(LAYER_POKER_2_CLOSED, false);
        g_SceAt.SetEnable(AT_POKER_2);
    } else {
        displayScrollLayer(LAYER_POKER_2, false);
        displayScrollLayer(LAYER_POKER_2_CLOSED, true);
        g_SceAt.SetDisable(AT_POKER_2);
    }
    if (CoreSave.getClearNum() || CoreSave.ckClearStage(4)) {
        cEmWrap em(10);
        g_EmSet.setEm(em.m_No);
        displayScrollLayer(LAYER_POKER_3, true);
        displayScrollLayer(LAYER_POKER_3_CLOSED, false);
        g_SceAt.SetEnable(AT_POKER_3);
    } else {
        displayScrollLayer(LAYER_POKER_3, false);
        displayScrollLayer(LAYER_POKER_3_CLOSED, true);
        g_SceAt.SetDisable(AT_POKER_3);
    }
    cEmWrap em1(4);
    g_EmSet.setEm(em1.m_No);
    displayScrollLayer(LAYER_BLACK_JACK_1, true);
    g_SceAt.SetEnable(AT_BLACK_JACK_1);
    if (CoreSave.getClearNum() || CoreSave.ckClearStage(2)) {
        cEmWrap em(5);
        g_EmSet.setEm(em.m_No);
        displayScrollLayer(LAYER_BLACK_JACK_2, true);
        g_SceAt.SetEnable(AT_BLACK_JACK_2);
    } else {
        displayScrollLayer(LAYER_BLACK_JACK_2, false);
        g_SceAt.SetDisable(AT_BLACK_JACK_2);
    }
    if (CoreSave.getClearNum() || CoreSave.ckClearStage(4)) {
        cEmWrap em(6);
        g_EmSet.setEm(em.m_No);
        displayScrollLayer(LAYER_BLACK_JACK_3, true);
        g_SceAt.SetEnable(AT_BLACK_JACK_3);
    } else {
        displayScrollLayer(LAYER_BLACK_JACK_3, false);
        g_SceAt.SetDisable(AT_BLACK_JACK_3);
    }
    Sce()->taskExec(taskFight, -1);
    g_SceAt.AtDataSet_exec(g_SceAt.getUnit(AT_DOOR), -1, (void *)taskDoor, 0, AREA_TRG_NONE);
    cEmWrap door(EM_DOOR);
    if (g_EmManage.GetEm(door.m_No)) {
        g_CollSolidManage.SetPriority(g_EmManage.GetEm(door.m_No), cCollisionSolidManageUnit::PRIORITY_FIXED);
    }
    if (CoreSave.getClearNum() || CoreSave.ckClearStage(1)) {
        cEmWrap em2(7);
        g_EmSet.setEm(em2.m_No);
        cEmWrap em3(8);
        g_EmSet.setEm(em3.m_No);
    }
    Sce()->taskExec(taskHelp, -1);
    Sce()->taskExec(taskTalk, -1);
}

void R001Move() {
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_TEST)) { /* GUESS: tickets for the developers */
        CoreSave.addCasinoTicket(9);
        s16 num = CoreSave.getCasinoTicketNum();
        getCockpit()->m_Item.setTicketNum(num);
    }
    if (g_SceAt.isHit(AT_POKER_0, SCE_HIT_IN)) {
        Room()->m_PokerType = 0;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_POKER, ACT_BTN_TYPE_0, (void *)startPoker, 0, ACT_FUNC_CALL);
    }
    if (g_SceAt.isHit(AT_POKER_1, SCE_HIT_IN)) {
        Room()->m_PokerType = 1;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_POKER, ACT_BTN_TYPE_0, (void *)startPoker, 0, ACT_FUNC_CALL);
    }
    if (g_SceAt.isHit(AT_POKER_2, SCE_HIT_IN)) {
        Room()->m_PokerType = 2;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_POKER, ACT_BTN_TYPE_0, (void *)startPoker, 0, ACT_FUNC_CALL);
    }
    if (g_SceAt.isHit(AT_POKER_3, SCE_HIT_IN)) {
        Room()->m_PokerType = 3;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_POKER, ACT_BTN_TYPE_0, (void *)startPoker, 0, ACT_FUNC_CALL);
    }
    if (g_SceAt.isHit(AT_BLACK_JACK_0, SCE_HIT_IN)) {
        Room()->m_BlackJackType = 0;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_BLACKJACK, ACT_BTN_TYPE_0, (void *)startBlackJack, 0, ACT_FUNC_CALL);
    }
    if (g_SceAt.isHit(AT_BLACK_JACK_1, SCE_HIT_IN)) {
        Room()->m_BlackJackType = 1;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_BLACKJACK, ACT_BTN_TYPE_0, (void *)startBlackJack, 0, ACT_FUNC_CALL);
    }
    if (g_SceAt.isHit(AT_BLACK_JACK_2, SCE_HIT_IN)) {
        Room()->m_BlackJackType = 2;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_BLACKJACK, ACT_BTN_TYPE_0, (void *)startBlackJack, 0, ACT_FUNC_CALL);
    }
    if (g_SceAt.isHit(AT_BLACK_JACK_3, SCE_HIT_IN)) {
        Room()->m_BlackJackType = 3;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_BLACKJACK, ACT_BTN_TYPE_0, (void *)startBlackJack, 0, ACT_FUNC_CALL);
    }
    if (Room()->m_pItem0) {
        ((cOmea *)Room()->m_pItem0)->ChkTreasureBox();
    }
    if (Room()->m_pItem1) {
        ((cOmea *)Room()->m_pItem1)->ChkTreasureBox();
    }
    if (Room()->m_pItem2) {
        ((cOmea *)Room()->m_pItem2)->ChkTreasureBox();
    }
}

/* R007Init knows the game and its table by the place of the player */
static void startPoker() {
    setBackPos();
    cVec pos[] = {
        cVec(5.0f, 0.0f, 0.0f),
        cVec(15.0f, 0.0f, 0.0f),
        cVec(25.0f, 0.0f, 0.0f),
        cVec(35.0f, 0.0f, 0.0f)
    };
    Sce()->beginRoomJump(ROOM_GAME, pos[Room()->m_PokerType], 0.0f, 0, DOOR_NO_FADE_IN | DOOR_FADE_BLACK, 1);
}

static void startBlackJack() {
    setBackPos();
    cVec pos[] = {
        cVec(-10.0f, 0.0f, 5.0f),
        cVec(-10.0f, 0.0f, 15.0f),
        cVec(-10.0f, 0.0f, 25.0f),
        cVec(-10.0f, 0.0f, 35.0f)
    };
    Sce()->beginRoomJump(ROOM_GAME, pos[Room()->m_BlackJackType], 0.0f, 0, DOOR_NO_FADE_IN | DOOR_FADE_BLACK, 1);
}

static void setBackPos() {
    cVec pos;
    f32 angY = 0.0f;
    if (Getplayer()) {
        pos = *Getplayer()->m_pPos;
        angY = Getplayer()->m_Rot.y;
    }
    Sce()->m_BackRoomNo = 1;
    Sce()->m_BackPos = pos;
    Sce()->m_BackAngY = angY;
}

/* as soon as one of the people is hurt the man at the door changes and the player must fight against him */
static void taskFight() {
    cEmWrap ems[EM_NUM] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    bitOff(&Sys.m_RoomWorkFlag, WORK_FLAG_FIGHT);
    while (1) {
        for (int i = 0; i < EM_NUM; i++) {
            if (ems[i].GetVital() != ems[i].GetVitalMax()) {
                bitOn(&Sys.m_RoomWorkFlag, WORK_FLAG_FIGHT);
                break;
            }
        }
        if (bitCk(&Sys.m_RoomWorkFlag, WORK_FLAG_FIGHT)) {
            break;
        }
        Sce()->sleep(1);
    }
    cOmBase *pItem = objbaseArray.SearchOM("om01");
    if (pItem) {
        pItem->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    g_EmSet.setEm(ems[EM_FIGHT].m_No);
    cEm00 *pEm = (cEm00 *)g_EmManage.GetEm(ems[EM_FIGHT].m_No);
    if (pEm) {
        pEm->setNeckMoveOff();
        pEm->m_MutekiTime = 1800.0f;
        pEm->setAlphaMode(false);
    }
    ems[EM_DOOR].release();
    Sce()->sleep(1);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    ems[EM_FIGHT].setSuspend(false);
    Sce()->setCam("A00");
    Sce()->execUpCut(MESS_BIG_MISTAKE, (const char *)0, false, 0, 1);
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    Sce()->sleep(15);
    Sce()->beginKurohukuBattle();
    Sce()->endSoftEvent();
    Sce()->exit();
}

/* only a player with enough gold gets through */
static void taskDoor() {
    cEmWrap em(EM_DOOR);
    cEm00 *pDoor = (cEm00 *)g_EmManage.GetEm(em.m_No);
    pDoor->setNeckMoveOff();
    Sce()->sleep(2);
    if (CoreSave.getGold() < DOOR_GOLD) {
        Sce()->startSoftEvent(SOFT_EVENT_0);
        cOmBase *pItem = objbaseArray.SearchOM("om01");
        if (pItem) {
            pItem->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
        em.setSuspend(false);
        Sce()->setCam("A00");
        Sce()->execUpCut(MESS_HIGH_ROLLER, (const char *)0, false, 0, 1);
        if (pItem) {
            pItem->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        }
        pDoor->setNeckMoveOn();
        Sce()->endSoftEvent();
        Sce()->exit();
    }
    Sce()->beginRoomJump(JUMP_HIGH_ROLLER, DOOR_JUMP::KIND_DIRECT, DOOR_FADE_BLACK, 0);
    Sce()->exit();
}

/* he tells what the player still has to get */
static void taskHelp() {
    cEmWrap em(EM_HELP);
    g_CollSolidManage.SetPriority(g_EmManage.GetEm(em.m_No), cCollisionSolidManageUnit::PRIORITY_FIXED);
    cVec pos(em.getPos());
    Room()->m_Talk[cR001::TALK_HELP].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
    Room()->m_Talk[cR001::TALK_HELP].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
    Room()->m_Talk[cR001::TALK_HELP].m_Mess.m_MessNo = MESS_PRIZE;
    g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_HELP], SCE_PRIORITY_1, 0, -1);
    while (1) {
        if (CoreSave.getClearNum() == 0 && CoreSave.getSkill(PL_SKILL_PUNCH_RUSH) < 0) {
            Room()->m_Talk[cR001::TALK_HELP].m_Mess.m_MessNo = MESS_PRIZE;
        } else if (CoreSave.getClearNum() == 0 && CoreSave.ckClearStage(3) && CoreSave.getSkill(PL_SKILL_FLYING_TRIPLE) < 0) {
            Room()->m_Talk[cR001::TALK_HELP].m_Mess.m_MessNo = MESS_NEW_TECHNIQUE;
        } else if ((CoreSave.getClearNum() && !bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_1)) || (CoreSave.ckClearStage(3) && CoreSave.getClearNum() == 0 && !bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_1))) {
            Room()->m_Talk[cR001::TALK_HELP].m_Mess.m_MessNo = MESS_NEW_DISC;
        } else if (CoreSave.getClearNum() == 0 && CoreSave.ckClearStage(3) && !CoreSave.ckGodReel(COMMAND_GOD_CHARGE)) {
            Room()->m_Talk[cR001::TALK_HELP].m_Mess.m_MessNo = MESS_NEW_ROULETTE;
        } else if (CoreSave.getClearNum() == 0 && CoreSave.ckClearStage(3) && !CoreSave.ckGodReel(COMMAND_ENLIGHTENMENT)) {
            Room()->m_Talk[cR001::TALK_HELP].m_Mess.m_MessNo = MESS_NEW_ROULETTE;
        } else if (CoreSave.getClearNum() == 0 && CoreSave.ckClearStage(3) && !CoreSave.ckGodReel(COMMAND_SPIRIT_OF_GOD)) {
            Room()->m_Talk[cR001::TALK_HELP].m_Mess.m_MessNo = MESS_NEW_ROULETTE;
        } else if ((CoreSave.getClearNum() == 0 && CoreSave.ckGodReel(COMMAND_SPIRIT_OF_GOD)) || (CoreSave.getClearNum() && bitCk(&Sys.m_Flag584, cSys::FLAG584_JUKE_BOX_1))) {
            Room()->m_Talk[cR001::TALK_HELP].m_Mess.m_MessNo = MESS_SOLD_OUT;
        } else {
            Room()->m_Talk[cR001::TALK_HELP].m_Mess.m_MessNo = MESS_SOLD_OUT_WAIT;
        }
        Sce()->sleep(1);
    }
}

/* the other people with a message; they say something else after the game was finished once */
static void taskTalk() {
    cEmWrap em3(3);
    if (!em3.isDead()) {
        cVec pos(em3.getPos());
        Room()->m_Talk[cR001::TALK_EM_3].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_Talk[cR001::TALK_EM_3].AreaSet(pos, 5.0f, 2.0f, AREA_TYPE_QUAD);
        g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_EM_3], SCE_PRIORITY_1, 0, -1);
        if (CoreSave.getClearNum()) {
            Room()->m_Talk[cR001::TALK_EM_3].m_Mess.m_MessNo = MESS_KICK_ME;
        } else {
            Room()->m_Talk[cR001::TALK_EM_3].m_Mess.m_MessNo = MESS_DRUNKEN_FIST;
        }
    }
    cEmWrap em2(2);
    if (!em2.isDead()) {
        g_CollSolidManage.SetPriority(g_EmManage.GetEm(em2.m_No), cCollisionSolidManageUnit::PRIORITY_FIXED);
        cVec pos(em2.getPos());
        Room()->m_Talk[cR001::TALK_EM_2].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_Talk[cR001::TALK_EM_2].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_EM_2], SCE_PRIORITY_5, 0, -1);
        if (CoreSave.getClearNum()) {
            Room()->m_Talk[cR001::TALK_EM_2].m_Mess.m_MessNo = MESS_NO_BLACK_JACK;
        } else {
            Room()->m_Talk[cR001::TALK_EM_2].m_Mess.m_MessNo = MESS_BLACK_JACK;
        }
    }
    cEmWrap em9(9);
    if (!em9.isDead()) {
        g_CollSolidManage.SetPriority(g_EmManage.GetEm(em9.m_No), cCollisionSolidManageUnit::PRIORITY_FIXED);
        cVec pos(em9.getPos());
        Room()->m_Talk[cR001::TALK_EM_9].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_Talk[cR001::TALK_EM_9].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_EM_9], SCE_PRIORITY_5, 0, -1);
        if (CoreSave.getClearNum()) {
            Room()->m_Talk[cR001::TALK_EM_9].m_Mess.m_MessNo = MESS_SHOP_TECHNIQUE;
        } else {
            Room()->m_Talk[cR001::TALK_EM_9].m_Mess.m_MessNo = MESS_POKER;
        }
    }
    cEmWrap em11(11);
    if (!em11.isDead()) {
        g_CollSolidManage.SetPriority(g_EmManage.GetEm(em11.m_No), cCollisionSolidManageUnit::PRIORITY_FIXED);
        cVec pos(em11.getPos());
        Room()->m_Talk[cR001::TALK_EM_11].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_Talk[cR001::TALK_EM_11].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_EM_11], SCE_PRIORITY_5, 0, -1);
        if (CoreSave.getClearNum()) {
            Room()->m_Talk[cR001::TALK_EM_11].m_Mess.m_MessNo = MESS_TV;
        } else {
            Room()->m_Talk[cR001::TALK_EM_11].m_Mess.m_MessNo = MESS_HIGH_LOW;
        }
    }
    cEmWrap em0(0);
    if (!em0.isDead()) {
        cVec pos(em0.getPos());
        Room()->m_Talk[cR001::TALK_EM_0].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_Talk[cR001::TALK_EM_0].AreaSet(pos, 4.0f, 2.0f, AREA_TYPE_QUAD);
        g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_EM_0], SCE_PRIORITY_1, 0, -1);
        if (CoreSave.getClearNum()) {
            Room()->m_Talk[cR001::TALK_EM_0].m_Mess.m_MessNo = MESS_NEW_MISSION;
        } else {
            Room()->m_Talk[cR001::TALK_EM_0].m_Mess.m_MessNo = MESS_COLISEUM;
        }
    }
    cEmWrap em7(7);
    if (!em7.isDead()) {
        g_CollSolidManage.SetPriority(g_EmManage.GetEm(em7.m_No), cCollisionSolidManageUnit::PRIORITY_FIXED);
        cVec pos(em7.getPos());
        Room()->m_Talk[cR001::TALK_EM_7].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_Talk[cR001::TALK_EM_7].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_EM_7], SCE_PRIORITY_1, 0, -1);
        if (CoreSave.getClearNum()) {
            Room()->m_Talk[cR001::TALK_EM_7].m_Mess.m_MessNo = MESS_DISC;
        } else {
            Room()->m_Talk[cR001::TALK_EM_7].m_Mess.m_MessNo = MESS_DOG_RACE;
        }
    }
    cEmWrap em8(8);
    if (!em8.isDead()) {
        g_CollSolidManage.SetPriority(g_EmManage.GetEm(em8.m_No), cCollisionSolidManageUnit::PRIORITY_FIXED);
        cVec pos(em8.getPos());
        Room()->m_Talk[cR001::TALK_EM_8].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_Talk[cR001::TALK_EM_8].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_EM_8], SCE_PRIORITY_1, 0, -1);
        if (CoreSave.getClearNum()) {
            Room()->m_Talk[cR001::TALK_EM_8].m_Mess.m_MessNo = MESS_FOUR_DISCS;
        } else {
            Room()->m_Talk[cR001::TALK_EM_8].m_Mess.m_MessNo = MESS_POISON_DOG;
        }
    }
    cEmWrap em10(10);
    if (!em10.isDead()) {
        g_CollSolidManage.SetPriority(g_EmManage.GetEm(em10.m_No), cCollisionSolidManageUnit::PRIORITY_FIXED);
        cVec pos(em10.getPos());
        Room()->m_Talk[cR001::TALK_EM_10].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_Talk[cR001::TALK_EM_10].AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_EM_10], SCE_PRIORITY_5, 0, -1);
        if (CoreSave.getClearNum()) {
            Room()->m_Talk[cR001::TALK_EM_10].m_Mess.m_MessNo = MESS_CLOTHES;
        } else {
            Room()->m_Talk[cR001::TALK_EM_10].m_Mess.m_MessNo = MESS_MENU;
        }
    }
    cEmWrap door(EM_DOOR);
    if (!door.isDead()) {
        cVec pos(door.getPos());
        Room()->m_Talk[cR001::TALK_DOOR].AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_Talk[cR001::TALK_DOOR].AreaSet(pos, 4.5f, 2.0f, AREA_TYPE_QUAD);
        g_SceAt.addUnitData(&Room()->m_Talk[cR001::TALK_DOOR], SCE_PRIORITY_1, 0, -1);
        Room()->m_Talk[cR001::TALK_DOOR].m_Mess.m_MessNo = MESS_TICKET;
    }
}
