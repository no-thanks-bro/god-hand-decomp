#include <new>
#include <stl_algobase.h>

#include "cCockpit.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "setScrollFlagScrollLayer.h"
#include "Slot1.h"
#include "Slot2.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* layers of the scenery */
enum {
    LAYER_SLOT1 = 2, /* what belongs to the one or the other machine */
    LAYER_SLOT2 = 220
};

/* the texts of the room */
enum {
    MESS_KEEPER = 0x1002
};

/* two slot machines of the casino, one of them is played: which one depends on the language of the game */
class cR006 {
public:
    Slot1 m_Slot1;           /* 0x0000 */
    Slot2 m_Slot2;           /* 0x0B60 */
    cSceAtUnit m_KeeperMess; /* 0x15F0 on the enemy 0, who stands beside the first machine */
    u8 field_0x168c[0x4];    /* 0x168C no function uses it */
    /* size 0x1690 */
};

static cR006 *pRoom;
inline cR006 *&Room() { return pRoom; }

static void initSlot1();
static void initSlot2();
static void hideLayers();

void R006Init() {
    Room() = new cR006;
    getCockpit()->m_Item.LoadTicket();
    getCockpit()->m_Item.setTicketNum(0);
    getCockpit()->m_Item.setTicketNum(CoreSave.getCasinoTicketNum());
    hideLayers();
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        displayScrollLayer(LAYER_SLOT2, false);
        cEmWrap em(0);
        g_EmSet.setEm(0);
        em.SetVitalMax(10000);
        em.SetVital(10000);
        g_CollSolidManage.SetPriority(g_EmManage.GetEm(em.m_No), cCollisionSolidManageUnit::PRIORITY_FIXED);
        cVec pos = em.getPos();
        Room()->m_KeeperMess.AtInit(SCE_AT_MESS, AREA_HIT_FRONT, AREA_TRG_ACT_BTN, ACT_TYPE_TALK);
        Room()->m_KeeperMess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        Room()->m_KeeperMess.m_Mess.m_MessNo = MESS_KEEPER;
        g_SceAt.addUnitData(&Room()->m_KeeperMess, SCE_PRIORITY_1, 0, -1);
        initSlot1();
    } else {
        displayScrollLayer(LAYER_SLOT1, false);
        g_SceAt.SetDisable(2);
        initSlot2();
    }
}

void R006Move() {
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        cEmWrap em(0);
        em.setMutekiTimer(100.0f);
        cVec pos = em.getPos();
        Room()->m_KeeperMess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_QUAD);
        if ((u8)g_SceAt.isHit(Room()->m_Slot1.m_AtNo, SCE_HIT_IN)) {
            Room()->m_Slot1.SetActBtn();
        }
    } else {
        if ((u8)g_SceAt.isHit(Room()->m_Slot2.m_AtNo, SCE_HIT_IN)) {
            Room()->m_Slot2.SetActBtn();
        }
    }
}

static void initSlot1() {
    SlotReelBase::ePattId pattL[] = {
        SlotReelBase::PATT_CHANCE_END, SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_BAR, SlotReelBase::PATT_ZAKO,
        SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_CHANCE_END, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_CHANCE_END, SlotReelBase::PATT_CHANCE,
        SlotReelBase::PATT_BAR, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_777, SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_777, SlotReelBase::PATT_BELZE
    };
    SlotReelBase::ePattId pattS[] = {
        SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_777, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_BAR, SlotReelBase::PATT_ELVIS,
        SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_BAR, SlotReelBase::PATT_CHANCE_END, SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_CHANCE,
        SlotReelBase::PATT_CHANCE_END, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_777, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_CHANCE_END
    };
    SlotReelBase::ePattId pattR[] = {
        SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_BAR, SlotReelBase::PATT_777, SlotReelBase::PATT_CHANCE,
        SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_CHANCE_END, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_777,
        SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_CHANCE_END, SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_BAR, SlotReelBase::PATT_CHANCE_END
    };
    int layer[Slot1::LAYER_NUM] = {1, 2, 9, 10, 11, 6, 7, 8, 3, 4, 5, 12, 13, 14, 15, 34, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 35, 33};

    Room()->m_Slot1.SetSlotLayer(layer);
    objScroll *reelL = (objScroll *)scrArray.SearchScroll("drum_l");
    objScroll *reelS = (objScroll *)scrArray.SearchScroll("drum_s");
    objScroll *reelR = (objScroll *)scrArray.SearchScroll("drum_r");
    objScroll *stick = (objScroll *)scrArray.SearchScroll("stick");
    Room()->m_Slot1.Initialize(0, reelL, pattL, reelS, pattS, reelR, pattR, sizeof(pattL) / sizeof(pattL[0]), stick);
    objScroll *zfiver = (objScroll *)scrArray.SearchScroll("zfiver");
    objScroll *zfiverL = (objScroll *)scrArray.SearchScroll("zfiver_l");
    objScroll *wfiver = (objScroll *)scrArray.SearchScroll("wfiver");
    objScroll *wfiverL = (objScroll *)scrArray.SearchScroll("wfiver_l");
    Slot1 *pSlot = &Room()->m_Slot1;
    pSlot->m_pZfiver = zfiver;
    pSlot->m_pZfiverL = zfiverL;
    pSlot->m_pWfiver = wfiver;
    pSlot->m_pWfiverL = wfiverL;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_PRICE] = 300;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_777] = 50000;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_BAR] = 10000;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_BELZE] = 3000;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_SHANNON] = 3000;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_ELVIS] = 3000;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_ZAKO] = 3000;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_RATE_777] = 370;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_RATE_TREASURE] = 120;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_RATE_BAR] = 200;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_RATE_OTHER] = 8;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_RATE_OTHER + 1] = 8;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_RATE_OTHER + 2] = 8;
    Room()->m_Slot1.m_Payout[SlotMachine::PAYOUT_RATE_OTHER + 3] = 8;
}

static void initSlot2() {
    SlotReelBase::ePattId pattL[] = {
        SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_BAR, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_BAR, SlotReelBase::PATT_ZAKO,
        SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_777, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_ZAKO,
        SlotReelBase::PATT_BAR, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_777, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_777, SlotReelBase::PATT_BELZE
    };
    SlotReelBase::ePattId pattS[] = {
        SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_BAR, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_777, SlotReelBase::PATT_ELVIS,
        SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_BAR, SlotReelBase::PATT_777, SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_ELVIS,
        SlotReelBase::PATT_BAR, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_777, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_SHANNON
    };
    SlotReelBase::ePattId pattR[] = {
        SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_BAR, SlotReelBase::PATT_BELZE,
        SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_777, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_777,
        SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_BAR, SlotReelBase::PATT_777, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_BAR, SlotReelBase::PATT_ZAKO
    };
    int layer[Slot2::LAYER_NUM] = {100, 220, 50, 51, 52, 120, 121, 122, 123, 124, 126, 128};

    Room()->m_Slot2.SetSlotLayer(layer);
    objScroll *reelL = (objScroll *)scrArray.SearchScroll("drum2_l");
    objScroll *reelS = (objScroll *)scrArray.SearchScroll("drum2_s");
    objScroll *reelR = (objScroll *)scrArray.SearchScroll("drum2_r");
    objScroll *stick = (objScroll *)scrArray.SearchScroll("stick2");
    Room()->m_Slot2.Initialize(0, reelL, pattL, reelS, pattS, reelR, pattR, sizeof(pattL) / sizeof(pattL[0]), stick);
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_PRICE] = 300;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_777] = 30000;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_BAR] = 15000;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_BELZE] = 2100;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_SHANNON] = 2100;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_ELVIS] = 2100;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_ZAKO] = 2100;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_RATE_777] = 60;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_RATE_TREASURE] = 80;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_RATE_BAR] = 80;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_RATE_OTHER] = 4;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_RATE_OTHER + 1] = 4;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_RATE_OTHER + 2] = 4;
    Room()->m_Slot2.m_Payout[SlotMachine::PAYOUT_RATE_OTHER + 3] = 4;
}

static void hideLayers() {
    {
        int layer[] = {1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35};

        for (u32 i = 0; i < sizeof(layer) / sizeof(layer[0]); i++) {
            displayScrollLayer(layer[i], false);
        }
    }
    {
        int layer[] = {50, 51, 52, 100, 110, 111, 112, 113, 114, 115, 116, 117, 118, 120, 121, 122, 123, 124, 125, 126, 127, 128};

        for (u32 i = 0; i < sizeof(layer) / sizeof(layer[0]); i++) {
            displayScrollLayer(layer[i], false);
        }
    }
}
