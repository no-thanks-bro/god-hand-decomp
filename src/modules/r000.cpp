#include <new>

#include "bit.h"
#include "CasinoWork.h"
#include "cActionButton.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cDoor.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "memory.h"
#include "cHeatSys.h"
#include "classFADE.h"
#include "cMessage.h"
#include "cOmeb.h"
#include "cOmItem.h"
#include "ColiseumEmSelect.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cSkillListManager.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "dbObj.h"
#include "DogRace.h"
#include "JukeBox.h"
#include "pl00.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* The casino: the dog race, the list of the battles of the arena, the jukebox, the shop, and a door to the room where the
   player tries his blows. */
class cR000 : public DogRace {
public:
    ColiseumEmSelect m_EmSelect; /* 0x2A10 */
    JukeBox m_JukeBox;           /* 0x61F0 */
};

enum {
    AT_EM_1 = 0, /* where the enemy 1 stands after stage 2 */
    AT_SHOP = 3,
    AT_TICKET_0 = 4,
    AT_COLISEUM = 5,
    AT_TICKET_1 = 6,
    AT_WARM_UP = 1,
    AT_WARM_UP_EXIT = 8,
    AT_TALK = 9,
    AT_BONUS = 10,
    AT_JUKEBOX = 11,
    AT_COSTUME = 12,
    AT_WARM_UP_END = 13
};

/* the bits from Sys.m_Flag584 on. GUESS: the names */
enum {
    BIT_ITEM_3CD = 56, /* it was taken; each of the four opens the jukebox */
    BIT_ITEM_3CC = 57,
    BIT_ITEM_58 = 58,
    BIT_ITEM_3CA = 59,
    BIT_BONUS_2 = 60, /* its item lies in the casino */
    BIT_BONUS_1 = 61,
    BIT_BONUS_0 = 63 /* the bonus room is open */
};

/* the bit of Sys.m_Flag5ec */
enum {
    BIT_WARM_UP = 31 /* the player tries his blows */
};

/* a talk that a button ends; the texts change with the voice */
#define KEY_SKIP (KEY_MENU_DECIDE | KEY_MENU_CANCEL)

static cR000 *pRoom;
inline cR000 *&Room() { return pRoom; }

static void checkShop();
static void taskTicketDoor();
static void taskColiseumClosed();
static void taskColiseum();
static void taskTalk();
static void taskEmSelect();
static void taskWarmUp();
static void taskLeaveWarmUp();
static void taskAskWarmUpEnd();
static void taskBonus();
static void taskJukeBox();
static void taskCostume();
static void createSign();

void R000Init() {
    g_DataManager.loadWait(OBJ_ID_OM71, RoomHeap, true);
    getCockpit()->m_Item.LoadTicket();
    getCockpit()->m_Item.setTicketNum(0);
    getCockpit()->m_Item.setTicketNum(CoreSave.getCasinoTicketNum());
    Room() = new cR000;
    Room()->Initialize();
    Room()->m_AtNo = 0;
    if (CoreSave.getClearNum() || CoreSave.ckClearStage(2)) {
        cEmWrap em(1);
        g_EmSet.setEm(em.getNo());
        g_SceAt.SetEnable(AT_EM_1);
    } else {
        g_SceAt.SetDisable(AT_EM_1);
    }
    g_SceAt.SetEnable(AT_COLISEUM);
    if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) {
        Getplayer()->setPos(cVec(SaveManager()->m_CheckPoint.m_Pos[0], SaveManager()->m_CheckPoint.m_Pos[1],
                                 SaveManager()->m_CheckPoint.m_Pos[2]));
        Getplayer()->setRot(cVec(0.0f, SaveManager()->m_CheckPoint.m_Ang[1], 0.0f));
        ((pl00 *)Getplayer())->reset();
        Sce()->taskExec(taskEmSelect, -1);
        g_SceAt.AtDataSet_exec(AT_COLISEUM, -1, (void *)taskColiseum, 0, AREA_TRG_NONE);
    } else {
        g_CasinoWork.setEntryNo(0);
        g_CasinoWork.setEntryTop(0);
        if (CoreSave.getClearNum() == 0) {
            if (!CoreSave.ckClearStage(1) && !bitCk(Sys.m_Flag58c, cSys::FLAG58C_TEST)) {
                g_SceAt.AtDataSet_exec(AT_COLISEUM, -1, (void *)taskColiseumClosed, 0, AREA_TRG_NONE);
            } else {
                g_SceAt.AtDataSet_exec(AT_COLISEUM, -1, (void *)taskColiseum, 0, AREA_TRG_NONE);
            }
        } else {
            g_SceAt.AtDataSet_exec(AT_COLISEUM, -1, (void *)taskColiseum, 0, AREA_TRG_NONE);
        }
    }
    if (CoreSave.getCasinoTicketNum()) {
        g_SceAt.AtDataSet_exec(g_SceAt.getUnit(AT_TICKET_0), -1, (void *)taskTicketDoor, 0, AREA_TRG_NONE);
        g_SceAt.AtDataSet_exec(g_SceAt.getUnit(AT_TICKET_1), -1, (void *)taskTicketDoor, 0, AREA_TRG_NONE);
    }
    g_SceAt.AtDataSet_exec(AT_TALK, -1, (void *)taskTalk, 0, AREA_TRG_NONE);
    g_SceAt.SetDisable(AT_WARM_UP_END);
    g_SceAt.SetEnable(AT_WARM_UP);
    g_SceAt.AtDataSet_exec(AT_WARM_UP, -1, (void *)taskWarmUp, 0, AREA_TRG_NONE);
    if (!bitCk(&Sys.m_Flag584, BIT_BONUS_0)) {
        displayScrollLayer(12, true);
        displayScrollLayer(13, false);
    } else {
        displayScrollLayer(12, false);
        displayScrollLayer(13, true);
    }
    g_SceAt.SetEnable(AT_BONUS);
    g_SceAt.AtDataSet_exec(AT_BONUS, -1, (void *)taskBonus, 0, AREA_TRG_NONE);
    displayScrollLayer(10, true);
    displayScrollLayer(11, false);
    g_SceAt.SetEnable(AT_JUKEBOX);
    g_SceAt.AtDataSet_exec(AT_JUKEBOX, -1, (void *)taskJukeBox, 0, AREA_TRG_NONE);
    if (bitCk(&Sys.m_Flag584, BIT_BONUS_0) && !bitCk(&Sys.m_Flag584, BIT_ITEM_3CA)) {
        g_DataManager.loadWait(OBJ_ID_OMCA, RoomHeap, true);
        cOmItem *item = (cOmItem *)CreateObj(OBJ_ID_ITEM_3DC, OBJ_ID_NONE);
        if (item) {
            item->Initialize();
            item->m_DropItem = OBJ_ID_OMCA;
            item->setFixPos(cVec(-45.09f, 0.25f, -55.41f));
            item->m_Rot.y = 2.84f;
            item->m_Scale = cVec(3.0f, 3.0f, 3.0f);
        }
    }
    if (bitCk(&Sys.m_Flag584, BIT_BONUS_1) && !bitCk(&Sys.m_Flag584, BIT_ITEM_3CC)) {
        g_DataManager.loadWait(OBJ_ID_OMCC, RoomHeap, true);
        cOmItem *item = (cOmItem *)CreateObj(OBJ_ID_ITEM_3DA, OBJ_ID_NONE);
        if (item) {
            item->Initialize();
            item->m_DropItem = OBJ_ID_OMCC;
            item->setFixPos(cVec(-47.68f, 0.25f, -56.22f));
            item->m_Rot.y = 2.84f;
            item->m_Scale = cVec(3.0f, 3.0f, 3.0f);
        }
    }
    if (bitCk(&Sys.m_Flag584, BIT_BONUS_2) && !bitCk(&Sys.m_Flag584, BIT_ITEM_3CD)) {
        g_DataManager.loadWait(OBJ_ID_OMCD, RoomHeap, true);
        cOmItem *item = (cOmItem *)CreateObj(OBJ_ID_OMDD, OBJ_ID_NONE);
        if (item) {
            item->Initialize();
            item->m_DropItem = OBJ_ID_OMCD;
            item->setFixPos(cVec(-50.51f, 0.25f, -57.1f));
            item->m_Rot.y = 2.84f;
            item->m_Scale = cVec(3.0f, 3.0f, 3.0f);
        }
    }
    if (bitCk(&Sys.m_Flag584, BIT_BONUS_0)) {
        cEmWrap em(5);
        g_EmSet.setEm(em.getNo());
        g_SceAt.SetEnable(AT_COSTUME);
        g_SceAt.AtDataSet_exec(AT_COSTUME, -1, (void *)taskCostume, 0, AREA_TRG_NONE);
    } else {
        g_SceAt.SetDisable(AT_COSTUME);
    }
    if (CoreSave.getClearNum() == 0 && CoreSave.getGameDifficulty() != 2) {
        createSign();
    }
}

void R000Move() {
    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM)) {
        if (flagTest(g_CasinoWork.m_Flag, 0)) {
            for (int i = 0; i < CoreSave.getReelItem(); i++) {
                CoreSave.addGodItem(1);
            }
        }
    }
    u8 isHit = g_SceAt.isHit(Room()->m_AtNo, SCE_HIT_IN);
    if (isHit) {
        Room()->SetActBtn();
    }
    checkShop();
}

static void checkShop() {
    if (!bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_NO_SUB_SCR) && ((pl00 *)Getplayer())->CkSubScreen() && g_SceAt.isHit(AT_SHOP, SCE_HIT_IN)) {
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_SHOP, ACT_BTN_TYPE_0, 0, 0, ACT_FUNC_CALL);
        if (Sys.m_Pad[0].m_Push & 0x20) {
            getSubScr()->SubScrOn(SUB_SCR_SHOP_ENTRANCE, 0, 51);
        }
    }
}

/* the tickets are given back at the door */
static void taskTicketDoor() {
    Sce()->execUpCut(0x101C, (const char *)0, false, 0, 1);
    switch (getMessage()->m_Answer) {
    case 0: {
        CoreSave.setCasinoTicketNum(0);
        s16 num = CoreSave.getCasinoTicketNum();
        getCockpit()->m_Item.setTicketNum(num);
        g_SceAt.AtDataReset(g_SceAt.getUnit(AT_TICKET_0));
        g_SceAt.AtDataReset(g_SceAt.getUnit(AT_TICKET_1));
        Door.getJumpData(2, 0, 2, false, 0);
        Door.setDoorJump();
        Sce()->exit();
        break;
    }
    case 1:
        break;
    }
    Sce()->exit();
}

static void taskColiseumClosed() {
    Sce()->execUpCut(0x101D, (const char *)0, false, 0, 1);
    Sce()->exit();
}

static void taskColiseum() {
    Sce()->startSoftEvent(SOFT_EVENT_2);
    Sce()->execUpCut(0x101E, (const char *)0, false, 0, 1);
    if (getMessage()->m_Answer == 0) {
        if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM_MESS)) {
            Sce()->execUpCut(0x101F, (const char *)0, false, 0, 1);
            CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_COLISEUM_MESS;
        }
        g_SceAt.SetDisable(AT_COLISEUM);
        Sce()->taskExec(taskEmSelect, -1);
        Sce()->exit();
    }
    Sce()->endSoftEvent();
    Sce()->exit();
}

/* the text no for so many frames, or until the player presses a button */
static inline void waitTalk(int se, u16 no, int time) {
    getCockpit()->m_Mess.SetMessNo(no, 256.0f, 380.0f, 0);
    int timer = time;
    while (timer) {
        if (Sys.m_Key.m_Push & KEY_SKIP) {
            Snd.SeStop((eSndId)se);
            getCockpit()->m_Mess.m_MessNo = 0xFFFF;
            Sce()->endSoftEvent();
            Sce()->exit();
        }
        timer--;
        Sce()->sleep(1);
    }
    getCockpit()->m_Mess.m_MessNo = 0xFFFF;
}

static void taskTalk() {
    Sce()->startSoftEvent(SOFT_EVENT_0);
    int se = Snd.SeCall(SE_BLK_2, 50, -1, -1, 0, 0);
    Sce()->sleep(5);
    waitTalk(se, 0x1022, 53);
    waitTalk(se, 0x1023, 212);
    waitTalk(se, 0x1024, 244);
    waitTalk(se, 0x1025, 260);
    waitTalk(se, 0x1026, 223);
    waitTalk(se, 0x1027, 326);
    waitTalk(se, 0x1028, 46);
    getCockpit()->m_Mess.SetMessNo(0x1029, 256.0f, 380.0f, 0);
    while (!Snd.SeEndCk((eSndId)se)) {
        if (Sys.m_Key.m_Push & KEY_SKIP) {
            Snd.SeStop((eSndId)se);
            break;
        }
        Sce()->sleep(1);
    }
    getCockpit()->m_Mess.m_MessNo = 0xFFFF;
    Sce()->endSoftEvent();
    Sce()->exit();
}

static inline void endWarmUp() {
    g_SkillList.SetData();
    g_SkillList.RenewList(cSkillListManager::LIST_COMBO_SET);
    g_SceAt.AtDataReset(AT_WARM_UP_EXIT);
    g_SceAt.SetEnable(AT_WARM_UP);
    g_SceAt.SetDisable(AT_WARM_UP_END);
    g_CasinoWork.ResetWarmUpRoom();
    getCockpit()->m_PlBar.initData();
    cEmWrap em(2);
    em.release();
    bitOff(Sys.m_Flag5ec, BIT_WARM_UP);
}

/* the list of the battles */
static void taskEmSelect() {
    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM)) {
        Sce()->endSoftEvent();
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    if (bitCk(&Sys.m_Flag5ec, BIT_WARM_UP)) {
        endWarmUp();
    }
    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM)) {
        Sce()->beginCasinoBattle();
        Fade.start(0, 8, 0, 0, 0xFF000000, 15);
        Sce()->sleep(15);
    }
    Room()->m_EmSelect.Initialize();
    while (!flagTest(Room()->m_EmSelect.m_Flag, 0)) {
        Room()->m_EmSelect.Main();
        Sce()->sleep(1);
    }
    Sce()->endCasinoBattle();
    Sce()->endSoftEvent();
    g_SceAt.SetEnable(AT_COLISEUM);
    Sce()->exit();
}

/* the player tries his blows with an enemy; what he uses is given back at the end */
static void taskWarmUp() {
    bitOn(Sys.m_Flag5ec, BIT_WARM_UP);
    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_WARM_UP_MESS)) {
        Sce()->startSoftEvent(SOFT_EVENT_2);
        Sce()->execUpCut(0x102A, (const char *)0, false, 0, 1);
        CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_WARM_UP_MESS;
        Sce()->endSoftEvent();
    }
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Fade.start(0, 10, 0, 0, 0xFF000000, 20);
    Sce()->sleep(15);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_CAMERA);
    pl00 *pl = (pl00 *)Getplayer();
    g_CasinoWork.SetWarmUpRoom(pl->m_Hp, g_HeatSys.getHeatGage(), CoreSave.getGameLevelPoint(), CoreSave.getGodItemNum());
    cVec pos(27.46f, 0.0f, -46.51f);
    pl->setPosAng(pos, 0.0f);
    pl->reset();
    g_RoomSave.clearEmDeadFlag(2);
    cEmWrap em(2);
    g_EmSet.setEm(em.getNo());
    em.StartAction();
    Sce()->endSoftEvent();
    g_SkillList.SetData();
    g_SkillList.RenewList(cSkillListManager::LIST_COMBO_GET);
    getSubScr()->SubScrOn(SUB_SCR_WAZA, 0, 1);
    g_SceAt.AtDataSet_exec(AT_WARM_UP_EXIT, -1, (void *)taskLeaveWarmUp, 0, AREA_TRG_NONE);
    g_SceAt.SetEnable(AT_WARM_UP_END);
    g_SceAt.AtDataSet_exec(AT_WARM_UP_END, -1, (void *)taskAskWarmUpEnd, 0, AREA_TRG_NONE);
    g_SceAt.SetDisable(AT_WARM_UP);
    Sce()->exit();
}

static void taskLeaveWarmUp() {
    if (bitCk(&Sys.m_Flag5ec, BIT_WARM_UP)) {
        g_SkillList.SetData();
        g_SkillList.RenewList(cSkillListManager::LIST_COMBO_SET);
        g_CasinoWork.ResetWarmUpRoom();
        getCockpit()->m_PlBar.initData();
        Sce()->beginRoomJump(4, 1, 2, 0);
        cEmWrap em(2);
        bitOff(Sys.m_Flag5ec, BIT_WARM_UP);
        em.release();
        g_SceAt.AtDataReset(AT_WARM_UP_EXIT);
        g_SceAt.SetEnable(AT_WARM_UP);
        g_SceAt.SetDisable(AT_WARM_UP_END);
    }
    Sce()->exit();
}

static void taskAskWarmUpEnd() {
    if (bitCk(&Sys.m_Flag5ec, BIT_WARM_UP)) {
        Sce()->execUpCut(0x1030, (const char *)0, false, 0, 1);
        switch (getMessage()->m_Answer) {
        case 0:
        default:
            Sce()->execUpCut(0x1031, (const char *)0, false, 0, 1);
            endWarmUp();
            Sce()->exit();
            break;
        case 1:
            Sce()->exit();
            break;
        }
    }
    Sce()->exit();
}

static void taskBonus() {
    if (!bitCk(&Sys.m_Flag584, BIT_BONUS_0)) {
        Sce()->execUpCut(0x102C, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    g_SceAt.SetDisable(AT_BONUS);
    getSubScr()->SubScrOn(SUB_SCR_BONUS, 0, 0);
    while (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
        Sce()->sleep(1);
    }
    g_SceAt.SetEnable(AT_BONUS);
    Sce()->exit();
}

static void taskJukeBox() {
    if (!bitCk(&Sys.m_Flag584, BIT_ITEM_3CA) && !bitCk(&Sys.m_Flag584, BIT_ITEM_58)
        && !bitCk(&Sys.m_Flag584, BIT_ITEM_3CC) && !bitCk(&Sys.m_Flag584, BIT_ITEM_3CD)) {
        Sce()->execUpCut(0x102D, (const char *)0, false, 0, 1);
        Sce()->exit();
    }
    g_SceAt.SetDisable(AT_JUKEBOX);
    Room()->m_JukeBox.Execute();
    g_SceAt.SetEnable(AT_JUKEBOX);
    Sce()->exit();
}

/* the player chooses his clothes and those of the woman */
static void taskCostume() {
    int costume;
    int olivia;
    Sce()->startSoftEvent(SOFT_EVENT_2);
    Sce()->execUpCut(0x102E, (const char *)0, false, 0, 1);
    switch (getMessage()->m_Answer) {
    case 0:
    default:
        costume = 0;
        break;
    case 1:
        costume = 4;
        break;
    case 2:
        costume = 6;
        break;
    case 3:
        costume = 2;
        break;
    }
    Sce()->execUpCut(0x102F, (const char *)0, false, 0, 1);
    switch (getMessage()->m_Answer) {
    case 0:
    default:
        olivia = 0;
        break;
    case 1:
        olivia = 1;
        break;
    }
    Sce()->endSoftEvent();
    if (costume != CoreSave.getCostumeNo()) {
        CoreSave.setCostumeNo(costume);
        Sce()->beginRoomJumpForce(0, cVec(-49.65f, 0.25f, -55.5f), -0.57595867f, 1, 2, 0);
        g_SceAt.SetDisable(AT_COSTUME);
    }
    CoreSave.SetOliviaCostumeNo(olivia);
    Sce()->exit();
}

/* a sign with a text for the first game */
static void createSign() {
    getCockpit()->m_Tutorial.roomInit();
    g_DataManager.loadWait(OBJ_ID_OMEB, RoomHeap, true);
    cOmeb *sign = (cOmeb *)CreateObj(OBJ_ID_OMEB, OBJ_ID_NONE);
    if (sign) {
        sign->Initialize();
        sign->setPos(cVec(5.25f, 1.4f, -41.1f));
        sign->m_TutorialNo = 5;
    }
}
