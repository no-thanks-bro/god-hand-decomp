#include <new>
#include <stl_algobase.h>

#include "cCockpit.h"
#include "cCoreSave.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "setScrollFlagScrollLayer.h"
#include "Slot2.h"
#include "types.h"

/* the areas of the room */
enum {
    AT_SLOT = 0
};

/* a slot machine of the casino */
class cR005 : public Slot2 {
};

static Slot2 *pRoom;
inline Slot2 *&Room() { return pRoom; }

static void initSlot();
static void hideLayers();

void R005Init() {
    Room() = new cR005;
    getCockpit()->m_Item.LoadTicket();
    getCockpit()->m_Item.setTicketNum(0);
    getCockpit()->m_Item.setTicketNum(CoreSave.getCasinoTicketNum());
    g_SceAt.SetEnable(AT_SLOT);
    hideLayers();
    initSlot();
}

void R005Move() {
    if (!(u8)g_SceAt.isHit(Room()->m_AtNo, SCE_HIT_IN)) {
        return;
    }
    Room()->SetActBtn();
}

static void initSlot() {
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
    int layer[Slot2::LAYER_NUM] = {1, 2, 1, 1, 1, 14, 15, 16, 20, 17, 13, 18};

    Room()->SetSlotLayer(layer);
    objScroll *reelL = (objScroll *)scrArray.SearchScroll("drum_l");
    objScroll *reelS = (objScroll *)scrArray.SearchScroll("drum_s");
    objScroll *reelR = (objScroll *)scrArray.SearchScroll("drum_r");
    objScroll *stick = (objScroll *)scrArray.SearchScroll("stick");
    Room()->Initialize(0, reelL, pattL, reelS, pattS, reelR, pattR, sizeof(pattL) / sizeof(pattL[0]), stick);
    Room()->m_Payout[SlotMachine::PAYOUT_PRICE] = 100;
    Room()->m_Payout[SlotMachine::PAYOUT_777] = 10000;
    Room()->m_Payout[SlotMachine::PAYOUT_BAR] = 5000;
    Room()->m_Payout[SlotMachine::PAYOUT_BELZE] = 700;
    Room()->m_Payout[SlotMachine::PAYOUT_SHANNON] = 700;
    Room()->m_Payout[SlotMachine::PAYOUT_ELVIS] = 700;
    Room()->m_Payout[SlotMachine::PAYOUT_ZAKO] = 700;
    Room()->m_Payout[SlotMachine::PAYOUT_RATE_777] = 60;
    Room()->m_Payout[SlotMachine::PAYOUT_RATE_TREASURE] = 80;
    Room()->m_Payout[SlotMachine::PAYOUT_RATE_BAR] = 80;
    Room()->m_Payout[SlotMachine::PAYOUT_RATE_OTHER] = 4;
    Room()->m_Payout[SlotMachine::PAYOUT_RATE_OTHER + 1] = 4;
    Room()->m_Payout[SlotMachine::PAYOUT_RATE_OTHER + 2] = 4;
    Room()->m_Payout[SlotMachine::PAYOUT_RATE_OTHER + 3] = 4;
}

static void hideLayers() {
    int layer[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 12};

    for (u32 i = 0; i < sizeof(layer) / sizeof(layer[0]); i++) {
        displayScrollLayer(layer[i], false);
    }
}
