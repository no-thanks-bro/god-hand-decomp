#include <new>
#include "Poker.h"
#include "bit.h"
#include "capVu0.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cOmTrump.h"
#include "cSnd.h"
#include "cWorldTime.h"
#include "dbObj.h"
#include "pad.h"
#include "rnd.h"
#include "Sys.h"

static cVec CardStartPos(0.0f, 0.0f, 0.0f);
static cVec PackPos(0.238f, 0.184f, 0.0f);
static cVec CardPos[HAND_CARD_NUM] = {
    cVec(-0.278f, 0.024f, 0.0f),
    cVec(-0.139f, 0.024f, 0.0f),
    cVec(0.0f, 0.024f, 0.0f),
    cVec(0.139f, 0.024f, 0.0f),
    cVec(0.278f, 0.024f, 0.0f)
};
static cVec DoubleCardPos[2] = {
    cVec(-0.1112f, 0.024f, 0.0f),
    cVec(0.1112f, 0.024f, 0.0f)
};

static void (Poker::*StepTbl[])() = {
    &Poker::StepStart,
    &Poker::StepBet,
    &Poker::StepMaxBet,
    &Poker::StepDeal,
    &Poker::StepExit,
    &Poker::StepDealCard,
    &Poker::StepHold,
    &Poker::StepChangeCard,
    &Poker::StepJudge,
    &Poker::StepWin,
    &Poker::StepLose,
    &Poker::StepClearCard,
    &Poker::StepDoubleStart,
    &Poker::StepDoubleCard,
    &Poker::StepDoubleSelect,
    &Poker::StepDoubleOpen,
    &Poker::StepDoubleJudge,
    &Poker::StepDoubleWin,
    &Poker::StepDoubleLose,
    &Poker::StepDoubleDraw,
    &Poker::StepDoubleEnd,
    &Poker::StepEnd
};

PokerCard::PokerCard() : m_pObj(0), m_Flag(1 << FLAG_OPEN) {
}

void PokerCard::Open(bool isMove) {
    if (!bitTest(m_Flag, FLAG_OPEN) && !bitTest(m_Flag, FLAG_MOVE)) {
        if (isMove) {
            bitOn(m_Flag, FLAG_MOVE);
        } else {
            m_pObj->m_Rot.y = 0.0f;
            bitOn(m_Flag, FLAG_OPEN);
        }
    }
}

void PokerCard::OpenMove() {
    if (!bitTest(m_Flag, FLAG_OPEN) && bitTest(m_Flag, FLAG_MOVE)) {
        m_pObj->m_Rot.y += PI / 15.0f;
        m_pObj->m_Rot.y = Adjust_theta(m_pObj->m_Rot.y);
        if (m_pObj->m_Rot.y >= 0.0f) {
            m_pObj->m_Rot.y = 0.0f;
            bitOn(m_Flag, FLAG_OPEN);
            bitOff(m_Flag, FLAG_MOVE);
        }
    }
}

void PokerCard::Close(bool isMove) {
    if (bitTest(m_Flag, FLAG_OPEN) && !bitTest(m_Flag, FLAG_MOVE)) {
        if (isMove) {
            bitOn(m_Flag, FLAG_MOVE);
        } else {
            m_pObj->m_Rot.y = PI;
            bitOff(m_Flag, FLAG_OPEN);
        }
    }
}

void PokerCard::CloseMove() {
    if (bitTest(m_Flag, FLAG_OPEN) && bitTest(m_Flag, FLAG_MOVE)) {
        m_pObj->m_Rot.y += PI / 15.0f;
        if (m_pObj->m_Rot.y >= PI) {
            m_pObj->m_Rot.y = PI;
            bitOff(m_Flag, FLAG_OPEN);
            bitOff(m_Flag, FLAG_MOVE);
        }
        m_pObj->m_Rot.y = Adjust_theta(m_pObj->m_Rot.y);
    }
}

Poker::Poker() {
    m_Flag = 0;
    m_Step = STEP_START;
    m_SubStep = 0;
    m_pCamera = 0;
    m_Bet = 0;
    m_Prize = 0;
    m_Hand = HAND_NONE;
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        m_pCard[i] = 0;
    }
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        m_TestCard[i] = TEST_CARD_NONE;
    }
    field_0x3050 = 0;
}

void Poker::Initialize(ePokerType type) {
    m_Type = type;
    switch (type) {
    case POKER_TYPE_0:
        m_MaxBet = 100;
        break;
    case POKER_TYPE_1:
        m_MaxBet = 300;
        break;
    case POKER_TYPE_2:
        m_MaxBet = 500;
        break;
    case POKER_TYPE_3:
        m_MaxBet = 1000;
        break;
    }
    eObjId id[PACK_SUIT_NUM] = {OBJ_ID_OME5, OBJ_ID_OME6, OBJ_ID_OME7, OBJ_ID_OME8};
    u16 no = 0;
    for (int i = 0; i < PACK_SUIT_NUM; i++) {
        for (int j = 0; j < PACK_NUMBER_NUM; j++) {
            cOmTrump *pObj = (cOmTrump *)CreateObj(id[i], OBJ_ID_NONE);
            if (pObj) {
                cVec pos(CardStartPos);
                m_Card[no].m_pObj = pObj;
                pObj->Initialize((cOmTrump::eNumberId)j);
                m_Card[no].m_pObj->setPos(pos);
                m_Card[no].m_pObj->m_Scale.x = 1.39f;
                m_Card[no].m_pObj->m_Scale.y = 1.39f;
                m_Card[no].m_pObj->m_Scale.z = 1.39f;
                m_Card[no].m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                bitOn(m_Card[no].m_Flag, PokerCard::FLAG_IN_PACK);
                no++;
            }
        }
    }
    PokerId::Initialize();
}

void Poker::Release() {
    PokerId::Release();
}

void Poker::SetDefaultDisp() {
    m_Game.SetDefaultDisp();
    ResetPrizeTable();
}

void Poker::Main() {
    (this->*StepTbl[m_Step])();
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        if (m_pCard[i]) {
            m_pCard[i]->OpenMove();
        }
    }
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        if (m_pCard[i]) {
            m_pCard[i]->CloseMove();
        }
    }
    m_Game.SetGold(CoreSave.getGold());
    Move();
    Trans();
}

void Poker::StepStart() {
    m_Bet = 0;
    m_Prize = 0;
    ResetCard();
    m_Game.SetDefaultDisp();
    m_Game.SetBet(m_Bet);
    m_Game.SetGold(CoreSave.getGold());
    ResetPrizeTable();
    m_Double.SetDisp(PokerDoubleId::WORK_ALL, false);
    if (bitTest(m_Flag, FLAG_MAX_BET)) {
        SetStep(STEP_MAX_BET);
    } else {
        SetStep(STEP_BET);
    }
    m_Flag = 0;
}

void Poker::StepBet() {
    switch (m_SubStep) {
    case SUB_BUTTON_INIT:
        m_Game.SetBetState(POKER_STATE_LIGHT);
        m_Game.SetBetBlink(true);
        m_SubStep++;
        /* fallthrough */
    case SUB_BUTTON_SELECT:
        if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_TEST)) {
            if (Sys.m_Key.m_Push & KEY_CARD_GAME_TEST) {
                if (bitTest(m_Flag, FLAG_TEST)) {
                    bitOff(m_Flag, FLAG_TEST);
                } else {
                    bitOn(m_Flag, FLAG_TEST);
                }
            }
        }
        if (bitTest(m_Flag, FLAG_TEST)) {
            TestMain();
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            m_Game.SetBetState(POKER_STATE_ON);
            m_Game.SetBetBlink(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            if (m_Bet != 0) {
                SetStep(STEP_DEAL);
            } else {
                SetStep(STEP_EXIT);
            }
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            m_Game.SetBetState(POKER_STATE_ON);
            m_Game.SetBetBlink(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_MAX_BET);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_Bet < m_MaxBet && CoreSave.getGold() >= BET_UNIT) {
                CoreSave.subGold(BET_UNIT);
                m_Bet += BET_UNIT;
                m_Game.SetBet(m_Bet);
                m_Game.SetDealState(POKER_STATE_ON);
                m_Game.SetPrizeOffDisp(false);
                if (m_Bet >= m_MaxBet) {
                    m_Game.SetBetState(POKER_STATE_OFF);
                    m_Game.SetBetBlink(false);
                    m_Game.SetMaxBetState(POKER_STATE_OFF);
                    SetStep(STEP_DEAL);
                }
                bitOff(m_Flag, FLAG_MAX_BET);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            if (m_Bet > 0) {
                CoreSave.addGold(BET_UNIT, false);
                m_Bet -= BET_UNIT;
                m_Game.SetBet(m_Bet);
                if (m_Bet == 0) {
                    m_Game.SetDealState(POKER_STATE_OFF);
                    m_Game.SetPrizeOffDisp(true);
                }
            } else {
                m_Game.SetBetState(POKER_STATE_ON);
                m_Game.SetBetBlink(false);
                SetStep(STEP_EXIT);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        }
        break;
    }
    SetPrizeTable();
}

void Poker::StepMaxBet() {
    switch (m_SubStep) {
    case SUB_BUTTON_INIT:
        m_Game.SetMaxBetState(POKER_STATE_LIGHT);
        m_Game.SetMaxBetBlink(true);
        m_SubStep++;
        /* fallthrough */
    case SUB_BUTTON_SELECT:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            m_Game.SetMaxBetState(POKER_STATE_ON);
            m_Game.SetMaxBetBlink(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_EXIT);
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            m_Game.SetMaxBetState(POKER_STATE_ON);
            m_Game.SetMaxBetBlink(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_BET);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            while (m_Bet < m_MaxBet && CoreSave.getGold() >= BET_UNIT) {
                CoreSave.subGold(BET_UNIT);
                m_Bet += BET_UNIT;
                bitOn(m_Flag, FLAG_MAX_BET);
            }
            if (m_Bet != 0) {
                m_Game.SetBet(m_Bet);
                m_Game.SetMaxBetState(POKER_STATE_OFF);
                m_Game.SetMaxBetBlink(false);
                m_Game.SetBetState(POKER_STATE_OFF);
                m_Game.SetPrizeOffDisp(false);
                SetStep(STEP_DEAL);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            if (m_Bet > 0) {
                CoreSave.addGold(BET_UNIT, false);
                m_Bet -= BET_UNIT;
                m_Game.SetBet(m_Bet);
                if (m_Bet == 0) {
                    m_Game.SetDealState(POKER_STATE_OFF);
                    m_Game.SetPrizeOffDisp(true);
                }
            } else {
                m_Game.SetMaxBetState(POKER_STATE_ON);
                m_Game.SetMaxBetBlink(false);
                SetStep(STEP_EXIT);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        }
        break;
    }
    SetPrizeTable();
}

void Poker::StepDeal() {
    switch (m_SubStep) {
    case SUB_BUTTON_INIT:
        m_Game.SetDealState(POKER_STATE_LIGHT);
        m_Game.SetDealBlink(true);
        m_SubStep++;
        /* fallthrough */
    case SUB_BUTTON_SELECT:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            if (m_Bet < m_MaxBet) {
                m_Game.SetDealState(POKER_STATE_ON);
                m_Game.SetDealBlink(false);
                SetStep(STEP_BET);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            m_Game.SetDealState(POKER_STATE_ON);
            m_Game.SetDealBlink(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_EXIT);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            m_Game.SetDealBlink(false);
            m_Game.SetBetState(POKER_STATE_OFF);
            m_Game.SetMaxBetState(POKER_STATE_OFF);
            m_Game.SetExitState(POKER_STATE_OFF);
            SetStep(STEP_DEAL_CARD);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            CoreSave.addGold(BET_UNIT, false);
            m_Bet -= BET_UNIT;
            m_Game.SetBet(m_Bet);
            m_Game.SetBetState(POKER_STATE_ON);
            m_Game.SetMaxBetState(POKER_STATE_ON);
            if (m_Bet == 0) {
                m_Game.SetDealState(POKER_STATE_OFF);
                m_Game.SetPrizeOffDisp(true);
                SetStep(STEP_BET);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        }
        break;
    }
    SetPrizeTable();
}

void Poker::StepExit() {
    switch (m_SubStep) {
    case SUB_BUTTON_INIT:
        m_Game.SetExitState(POKER_STATE_LIGHT);
        m_Game.SetExitBlink(true);
        m_SubStep++;
        /* fallthrough */
    case SUB_BUTTON_SELECT:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            if (m_Bet < m_MaxBet) {
                m_Game.SetExitState(POKER_STATE_ON);
                m_Game.SetExitBlink(false);
                SetStep(STEP_MAX_BET);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            m_Game.SetExitState(POKER_STATE_ON);
            m_Game.SetExitBlink(false);
            if (m_Bet != 0) {
                SetStep(STEP_DEAL);
            } else {
                SetStep(STEP_BET);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            CoreSave.addGold(m_Bet, false);
            m_Bet = 0;
            m_Game.SetBet(0);
            SetStep(STEP_END);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            if (m_Bet > 0) {
                CoreSave.addGold(BET_UNIT, false);
                m_Bet -= BET_UNIT;
                m_Game.SetBet(m_Bet);
                m_Game.SetBetState(POKER_STATE_ON);
                m_Game.SetMaxBetState(POKER_STATE_ON);
                if (m_Bet == 0) {
                    m_Game.SetDealState(POKER_STATE_OFF);
                    m_Game.SetPrizeOffDisp(true);
                }
            } else {
                SetStep(STEP_END);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        }
        break;
    }
    SetPrizeTable();
}

void Poker::StepDealCard() {
    switch (m_SubStep) {
    case SUB_DEAL_INIT:
        ResetCard();
        DrawCard(&m_pCard[0]);
        DrawCard(&m_pCard[1]);
        DrawCard(&m_pCard[2]);
        DrawCard(&m_pCard[3]);
        DrawCard(&m_pCard[4]);
        if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_TEST)) {
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                if (m_TestCard[i] != TEST_CARD_NONE) {
                    m_pCard[i] = &m_Card[m_TestCard[i]];
                }
            }
        }
        m_pCard[0]->Close(false);
        m_pCard[1]->Close(false);
        m_pCard[2]->Close(false);
        m_pCard[3]->Close(false);
        m_pCard[4]->Close(false);
        m_pCard[0]->m_pObj->setPos(PackPos);
        m_pCard[1]->m_pObj->setPos(PackPos);
        m_pCard[2]->m_pObj->setPos(PackPos);
        m_pCard[3]->m_pObj->setPos(PackPos);
        m_pCard[4]->m_pObj->setPos(PackPos);
        m_Game.SetOtType(OT_TYPE_BEHIND);
        m_SubStep++;
        break;
    case SUB_DEAL_START:
        m_pCard[0]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        m_Timer = HAND_MOVE_FRAMES;
        Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[0]->m_pObj, 0, 0, 0, 0);
        m_SubStep++;
        break;
    case SUB_DEAL_MOVE_0: {
        f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
        f32 x = rate * (CardPos[0].x - PackPos.x) + PackPos.x;
        f32 y = rate * (CardPos[0].y - PackPos.y) + PackPos.y;
        m_pCard[0]->m_pObj->m_pPos->x = x;
        m_pCard[0]->m_pObj->m_pPos->y = y;
        if (m_Timer == 0) {
            m_pCard[1]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            m_Timer = HAND_MOVE_FRAMES;
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[1]->m_pObj, 0, 0, 0, 0);
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DEAL_MOVE_1: {
        f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
        f32 x = rate * (CardPos[1].x - PackPos.x) + PackPos.x;
        f32 y = rate * (CardPos[1].y - PackPos.y) + PackPos.y;
        m_pCard[1]->m_pObj->m_pPos->x = x;
        m_pCard[1]->m_pObj->m_pPos->y = y;
        if (m_Timer == 0) {
            m_pCard[2]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[2]->m_pObj, 0, 0, 0, 0);
            m_Timer = HAND_MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DEAL_MOVE_2: {
        f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
        f32 x = rate * (CardPos[2].x - PackPos.x) + PackPos.x;
        f32 y = rate * (CardPos[2].y - PackPos.y) + PackPos.y;
        m_pCard[2]->m_pObj->m_pPos->x = x;
        m_pCard[2]->m_pObj->m_pPos->y = y;
        if (m_Timer == 0) {
            m_pCard[3]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[3]->m_pObj, 0, 0, 0, 0);
            m_Timer = HAND_MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DEAL_MOVE_3: {
        f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
        f32 x = rate * (CardPos[3].x - PackPos.x) + PackPos.x;
        f32 y = rate * (CardPos[3].y - PackPos.y) + PackPos.y;
        m_pCard[3]->m_pObj->m_pPos->x = x;
        m_pCard[3]->m_pObj->m_pPos->y = y;
        if (m_Timer == 0) {
            m_pCard[4]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[4]->m_pObj, 0, 0, 0, 0);
            m_Timer = HAND_MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DEAL_MOVE_4: {
        f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
        f32 x = rate * (CardPos[4].x - PackPos.x) + PackPos.x;
        f32 y = rate * (CardPos[4].y - PackPos.y) + PackPos.y;
        m_pCard[4]->m_pObj->m_pPos->x = x;
        m_pCard[4]->m_pObj->m_pPos->y = y;
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DEAL_OPEN:
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_OPEN, *m_pCard[i]->m_pObj, 0, 0, 0, 0);
            m_pCard[i]->Open(true);
        }
        m_SubStep++;
        break;
    case SUB_DEAL_OPEN_WAIT:
        if (bitTest(m_pCard[0]->m_Flag, PokerCard::FLAG_OPEN)
            && bitTest(m_pCard[1]->m_Flag, PokerCard::FLAG_OPEN)
            && bitTest(m_pCard[2]->m_Flag, PokerCard::FLAG_OPEN)
            && bitTest(m_pCard[3]->m_Flag, PokerCard::FLAG_OPEN)
            && bitTest(m_pCard[4]->m_Flag, PokerCard::FLAG_OPEN)) {
            m_SubStep++;
        }
        break;
    case SUB_DEAL_END:
        m_Game.SetOtType(OT_TYPE_FRONT);
        SetStep(STEP_HOLD);
        break;
    }
}

void Poker::StepHold() {
    switch (m_SubStep) {
    case SUB_HOLD_INIT:
        m_Cursor = 0;
        m_Game.SetDealState(POKER_STATE_ON);
        m_Game.SetDealBlink(false);
        m_Hand = GetHand();
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            if (bitTest(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND)) {
                m_Game.SetMarkDisp(i, true);
                m_Game.SetMarkScale(i, true);
                m_Game.SetMarkBlink(i, true);
            }
        }
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            m_Game.SetHoldState(i, PokerGameId::HOLD_OFF);
        }
        m_Game.SetCursorDisp(m_Cursor, true);
        m_Game.SetCursorMove(true);
        m_Game.SetMarkOffset(m_Cursor, 0, -8);
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            m_pCard[i]->m_pObj->m_pPos->y = CardPos[m_Cursor].y;
        }
        m_pCard[m_Cursor]->m_pObj->m_pPos->y = CardPos[m_Cursor].y + 0.01f;
        if (m_Hand < HAND_ONE_PAIR) {
            m_Game.SetHandLight(m_Hand);
        }
        m_SubStep++;
        break;
    case SUB_HOLD_SELECT:
        if (Sys.m_Key.m_Onon & KEY_LIST_RIGHT) {
            m_Cursor++;
            if (m_Cursor >= HAND_CARD_NUM) {
                m_Cursor = 0;
            }
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                if (bitTest(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND)) {
                    m_Game.SetMarkOffset(i, 0, 0);
                }
            }
            m_Game.SetMarkOffset(m_Cursor, 0, -8);
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                m_pCard[i]->m_pObj->m_pPos->y = CardPos[m_Cursor].y;
            }
            m_pCard[m_Cursor]->m_pObj->m_pPos->y = CardPos[m_Cursor].y + 0.01f;
            m_Game.SetCursorDisp(m_Cursor, true);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & KEY_LIST_LEFT) {
            m_Cursor--;
            if (m_Cursor < 0) {
                m_Cursor = HAND_CARD_NUM - 1;
            }
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                if (bitTest(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND)) {
                    m_Game.SetMarkOffset(i, 0, 0);
                }
            }
            m_Game.SetMarkOffset(m_Cursor, 0, -8);
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                m_pCard[i]->m_pObj->m_pPos->y = CardPos[m_Cursor].y;
            }
            m_pCard[m_Cursor]->m_pObj->m_pPos->y = CardPos[m_Cursor].y + 0.01f;
            m_Game.SetCursorDisp(m_Cursor, true);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        }
        if (Sys.m_Key.m_Onon & KEY_LIST_DOWN) {
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                if (bitTest(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND)) {
                    m_Game.SetMarkOffset(i, 0, 0);
                }
            }
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                m_pCard[i]->m_pObj->m_pPos->y = CardPos[m_Cursor].y;
            }
            m_Game.SetCursorDisp(m_Cursor, false);
            m_Game.SetDealState(POKER_STATE_LIGHT);
            m_Game.SetDealBlink(true);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_SubStep++;
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (bitTest(m_pCard[m_Cursor]->m_Flag, PokerCard::FLAG_HOLD)) {
                bitOff(m_pCard[m_Cursor]->m_Flag, PokerCard::FLAG_HOLD);
                m_Game.SetHoldState(m_Cursor, PokerGameId::HOLD_OFF);
            } else {
                bitOn(m_pCard[m_Cursor]->m_Flag, PokerCard::FLAG_HOLD);
                m_Game.SetHoldState(m_Cursor, PokerGameId::HOLD_ON);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        }
        break;
    case SUB_HOLD_DEAL:
        if (Sys.m_Key.m_Onon & KEY_LIST_UP) {
            m_Game.SetCursorDisp(m_Cursor, true);
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                if (bitTest(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND)) {
                    m_Game.SetMarkOffset(i, 0, 0);
                }
            }
            m_Game.SetMarkOffset(m_Cursor, 0, -8);
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                m_pCard[i]->m_pObj->m_pPos->y = CardPos[m_Cursor].y;
            }
            m_pCard[m_Cursor]->m_pObj->m_pPos->y = CardPos[m_Cursor].y + 0.01f;
            m_Game.SetDealState(POKER_STATE_ON);
            m_Game.SetDealBlink(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            m_SubStep--;
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                m_Game.SetMarkDisp(i, false);
                m_Game.SetMarkScale(i, false);
                m_Game.SetMarkBlink(i, false);
                m_Game.SetMarkOffset(i, 0, 0);
                m_pCard[i]->m_pObj->m_pPos->y = CardPos[i].y;
            }
            m_Game.SetHandLight(PokerGameId::HAND_LIGHT_NONE);
            m_Game.SetDealBlink(false);
            m_Cursor = 0;
            m_Game.SetCursorDisp(m_Cursor, false);
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                m_Game.SetHoldState(i, PokerGameId::HOLD_NONE);
            }
            if (bitTest(m_pCard[0]->m_Flag, PokerCard::FLAG_HOLD)
                && bitTest(m_pCard[1]->m_Flag, PokerCard::FLAG_HOLD)
                && bitTest(m_pCard[2]->m_Flag, PokerCard::FLAG_HOLD)
                && bitTest(m_pCard[3]->m_Flag, PokerCard::FLAG_HOLD)
                && bitTest(m_pCard[4]->m_Flag, PokerCard::FLAG_HOLD)) {
                SetStep(STEP_JUDGE);
            } else {
                SetStep(STEP_CHANGE_CARD);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        }
        break;
    }
}

void Poker::StepChangeCard() {
    switch (m_SubStep) {
    case SUB_CHANGE_INIT:
        Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[0]->m_pObj, 0, 0, 0, 0);
        m_Timer = CARD_AWAY_FRAMES;
        m_SubStep++;
        break;
    case SUB_CHANGE_AWAY:
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            if (!bitTest(m_pCard[i]->m_Flag, PokerCard::FLAG_HOLD)) {
                f32 rate = ((f32)CARD_AWAY_FRAMES - m_Timer) / CARD_AWAY_FRAMES;
                m_pCard[i]->m_pObj->m_pPos->x = rate * -1.0f + CardPos[i].x;
            }
        }
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case SUB_CHANGE_DRAW:
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            if (!bitTest(m_pCard[i]->m_Flag, PokerCard::FLAG_HOLD)) {
                DrawCard(&m_pCard[i]);
                m_pCard[i]->Close(false);
                m_pCard[i]->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                m_pCard[i]->m_pObj->setPos(PackPos);
            }
        }
        m_Game.SetOtType(OT_TYPE_BEHIND);
        m_SubStep++;
        break;
    case SUB_CHANGE_START_0:
        if (!bitTest(m_pCard[0]->m_Flag, PokerCard::FLAG_HOLD)) {
            m_pCard[0]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[0]->m_pObj, 0, 0, 0, 0);
        }
        m_Timer = HAND_MOVE_FRAMES;
        m_SubStep++;
        break;
    case SUB_CHANGE_MOVE_0:
        if (!bitTest(m_pCard[0]->m_Flag, PokerCard::FLAG_HOLD)) {
            f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
            f32 x = rate * (CardPos[0].x - PackPos.x) + PackPos.x;
            f32 y = rate * (CardPos[0].y - PackPos.y) + PackPos.y;
            m_pCard[0]->m_pObj->m_pPos->x = x;
            m_pCard[0]->m_pObj->m_pPos->y = y;
            if (m_Timer == 0) {
                m_SubStep++;
            } else {
                m_Timer--;
            }
        } else {
            m_SubStep++;
        }
        break;
    case SUB_CHANGE_START_1:
        if (!bitTest(m_pCard[1]->m_Flag, PokerCard::FLAG_HOLD)) {
            m_pCard[1]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[1]->m_pObj, 0, 0, 0, 0);
            m_Timer = HAND_MOVE_FRAMES;
        }
        m_SubStep++;
        break;
    case SUB_CHANGE_MOVE_1:
        if (!bitTest(m_pCard[1]->m_Flag, PokerCard::FLAG_HOLD)) {
            f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
            f32 x = rate * (CardPos[1].x - PackPos.x) + PackPos.x;
            f32 y = rate * (CardPos[1].y - PackPos.y) + PackPos.y;
            m_pCard[1]->m_pObj->m_pPos->x = x;
            m_pCard[1]->m_pObj->m_pPos->y = y;
            if (m_Timer == 0) {
                m_SubStep++;
            } else {
                m_Timer--;
            }
        } else {
            m_SubStep++;
        }
        break;
    case SUB_CHANGE_START_2:
        if (!bitTest(m_pCard[2]->m_Flag, PokerCard::FLAG_HOLD)) {
            m_pCard[2]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[2]->m_pObj, 0, 0, 0, 0);
            m_Timer = HAND_MOVE_FRAMES;
        }
        m_SubStep++;
        break;
    case SUB_CHANGE_MOVE_2:
        if (!bitTest(m_pCard[2]->m_Flag, PokerCard::FLAG_HOLD)) {
            f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
            f32 x = rate * (CardPos[2].x - PackPos.x) + PackPos.x;
            f32 y = rate * (CardPos[2].y - PackPos.y) + PackPos.y;
            m_pCard[2]->m_pObj->m_pPos->x = x;
            m_pCard[2]->m_pObj->m_pPos->y = y;
            if (m_Timer == 0) {
                m_SubStep++;
            } else {
                m_Timer--;
            }
        } else {
            m_SubStep++;
        }
        break;
    case SUB_CHANGE_START_3:
        if (!bitTest(m_pCard[3]->m_Flag, PokerCard::FLAG_HOLD)) {
            m_pCard[3]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[3]->m_pObj, 0, 0, 0, 0);
            m_Timer = HAND_MOVE_FRAMES;
        }
        m_SubStep++;
        break;
    case SUB_CHANGE_MOVE_3:
        if (!bitTest(m_pCard[3]->m_Flag, PokerCard::FLAG_HOLD)) {
            f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
            f32 x = rate * (CardPos[3].x - PackPos.x) + PackPos.x;
            f32 y = rate * (CardPos[3].y - PackPos.y) + PackPos.y;
            m_pCard[3]->m_pObj->m_pPos->x = x;
            m_pCard[3]->m_pObj->m_pPos->y = y;
            if (m_Timer == 0) {
                m_SubStep++;
            } else {
                m_Timer--;
            }
        } else {
            m_SubStep++;
        }
        break;
    case SUB_CHANGE_START_4:
        if (!bitTest(m_pCard[4]->m_Flag, PokerCard::FLAG_HOLD)) {
            m_pCard[4]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[4]->m_pObj, 0, 0, 0, 0);
            m_Timer = HAND_MOVE_FRAMES;
        }
        m_SubStep++;
        break;
    case SUB_CHANGE_MOVE_4:
        if (!bitTest(m_pCard[4]->m_Flag, PokerCard::FLAG_HOLD)) {
            f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
            f32 x = rate * (CardPos[4].x - PackPos.x) + PackPos.x;
            f32 y = rate * (CardPos[4].y - PackPos.y) + PackPos.y;
            m_pCard[4]->m_pObj->m_pPos->x = x;
            m_pCard[4]->m_pObj->m_pPos->y = y;
            if (m_Timer == 0) {
                m_Timer = HAND_MOVE_FRAMES;
                m_SubStep++;
            } else {
                m_Timer--;
            }
        } else {
            m_SubStep++;
        }
        break;
    case SUB_CHANGE_OPEN:
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            if (!bitTest(m_pCard[i]->m_Flag, PokerCard::FLAG_HOLD)) {
                m_pCard[i]->Open(true);
            }
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_OPEN, *m_pCard[i]->m_pObj, 0, 0, 0, 0);
        }
        m_SubStep++;
        break;
    case SUB_CHANGE_OPEN_WAIT:
        if (bitTest(m_pCard[0]->m_Flag, PokerCard::FLAG_OPEN)
            && bitTest(m_pCard[1]->m_Flag, PokerCard::FLAG_OPEN)
            && bitTest(m_pCard[2]->m_Flag, PokerCard::FLAG_OPEN)
            && bitTest(m_pCard[3]->m_Flag, PokerCard::FLAG_OPEN)
            && bitTest(m_pCard[4]->m_Flag, PokerCard::FLAG_OPEN)) {
            m_Game.SetOtType(OT_TYPE_FRONT);
            SetStep(STEP_JUDGE);
        }
        break;
    }
}

void Poker::StepJudge() {
    m_Hand = GetHand();
    if (m_Hand < HAND_ONE_PAIR) {
        m_Game.SetHandLight(m_Hand);
    }
    if (m_Hand < HAND_ONE_PAIR) {
        Snd.SetBgmState(BGM_STATE_2);
        SetStep(STEP_WIN);
    } else {
        Snd.BgmEventStart(BGM_REQ_CARD_LOSE, 0, 0);
        SetStep(STEP_LOSE);
    }
}

void Poker::StepWin() {
    switch (m_SubStep) {
    case SUB_WIN_INIT: {
        int rate[HAND_ONE_PAIR] = {
            RATE_ROYAL_STRAIGHT_FLUSH,
            RATE_STRAIGHT_FLUSH,
            RATE_FOUR_CARD,
            RATE_FULL_HOUSE,
            RATE_FLUSH,
            RATE_STRAIGHT,
            RATE_THREE_CARD,
            RATE_TWO_PAIR
        };
        m_Prize = rate[m_Hand] * m_Bet;
        m_Wait = 60;
        m_SubStep++;
        break;
    }
    case SUB_WIN_RESULT:
        if (IsWaitEnd()) {
            m_Game.SetResultPrize(m_Prize);
            m_Game.SetResultMove(m_Hand, POKER_MOVE_IN);
            m_Wait = 20;
            m_SubStep++;
        }
        break;
    case SUB_WIN_RESULT_WAIT:
        if (IsWaitEnd()) {
            m_SubStep++;
        }
        break;
    case SUB_WIN_ASK_INIT:
        m_Wait = 30;
        m_SubStep++;
        /* fallthrough */
    case SUB_WIN_ASK:
        if (IsWaitEnd()) {
            m_Select = SELECT_YES;
            m_Double.SetAskDisp(true);
            m_Double.SetAskCursor(true);
            m_Double.SetAskCursorMove(true);
            m_SubStep++;
        }
        break;
    case SUB_WIN_SELECT:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            if (m_Select == SELECT_YES) {
                m_Select = SELECT_NO;
                m_Double.SetAskCursor(false);
            } else {
                m_Select = SELECT_YES;
                m_Double.SetAskCursor(true);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            m_Select = SELECT_NO;
            m_Double.SetAskCursor(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            m_Game.SetDealState(POKER_STATE_ON);
            m_Double.SetAskDisp(false);
            m_Double.SetAskCursor(false);
            m_Double.SetAskCursorMove(false);
            m_Game.SetResultMove(m_Hand, POKER_MOVE_AWAY);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_Wait = 20;
            m_SubStep++;
        }
        break;
    case SUB_WIN_RESULT_AWAY:
        if (IsWaitEnd()) {
            if (m_Select == SELECT_YES) {
                m_SubStep++;
            } else {
                m_SubStep += SUB_WIN_PAY_INIT - SUB_WIN_RESULT_AWAY;
            }
        }
        break;
    case SUB_WIN_DOUBLE:
        bitOn(m_Flag, FLAG_DOUBLE);
        SetStep(STEP_CLEAR_CARD);
        break;
    case SUB_WIN_PAY_INIT:
        bitOff(m_Flag, FLAG_DOUBLE);
        m_Timer = m_Prize / PAY_UNIT;
        m_SubStep++;
        /* fallthrough */
    case SUB_WIN_PAY:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            CoreSave.addGold(m_Timer * PAY_UNIT, false);
            m_Bet = 0;
            m_Game.SetBet(0);
            Snd.SetBgmState(BGM_STATE_0);
            SetStep(STEP_CLEAR_CARD);
        } else {
            m_Timer--;
            CoreSave.addGold(PAY_UNIT, false);
        }
        break;
    }
}

void Poker::StepLose() {
    switch (m_SubStep) {
    case SUB_LOSE_INIT:
        m_Wait = 60;
        m_SubStep++;
        break;
    case SUB_LOSE_RESULT:
        if (IsWaitEnd()) {
            m_Double.SetResultMove(PokerDoubleId::RESULT_LOSE, POKER_MOVE_FADE);
            m_Wait = 120;
            m_SubStep++;
        }
        break;
    case SUB_LOSE_RESULT_AWAY:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || IsWaitEnd()) {
            m_Double.SetResultMove(PokerDoubleId::RESULT_LOSE, POKER_MOVE_AWAY);
            m_Wait = 30;
            m_SubStep++;
        }
        break;
    case SUB_LOSE_END:
        if (IsWaitEnd()) {
            Snd.SetBgmState(BGM_STATE_0);
            SetStep(STEP_CLEAR_CARD);
        }
        break;
    }
}

void Poker::StepClearCard() {
    switch (m_SubStep) {
    case SUB_CLEAR_INIT:
        m_Game.SetHandLight(PokerGameId::HAND_LIGHT_NONE);
        m_Wait = 1;
        m_SubStep++;
        break;
    case SUB_CLEAR_START:
        if (IsWaitEnd()) {
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                Snd.SeCall(SE_BLK_ROOM, SE_CARD_OPEN, *m_pCard[i]->m_pObj, 0, 0, 0, 0);
            }
            m_Timer = CARD_AWAY_FRAMES;
            m_SubStep++;
        }
        break;
    case SUB_CLEAR_AWAY:
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            f32 rate = ((f32)CARD_AWAY_FRAMES - m_Timer) / CARD_AWAY_FRAMES;
            m_pCard[i]->m_pObj->m_pPos->x = rate * -1.0f + CardPos[i].x;
        }
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case SUB_CLEAR_HIDE:
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            m_pCard[i]->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        }
        if (bitTest(m_Flag, FLAG_DOUBLE)) {
            bitOff(m_Flag, FLAG_DOUBLE);
            SetStep(STEP_DOUBLE_START);
        } else {
            m_Game.SetBetState(POKER_STATE_OFF);
            m_Game.SetMaxBetState(POKER_STATE_OFF);
            m_Game.SetDealState(POKER_STATE_OFF);
            m_Game.SetExitState(POKER_STATE_OFF);
            m_Wait = 30;
            m_SubStep++;
        }
        break;
    case SUB_CLEAR_END:
        if (IsWaitEnd()) {
            m_Step = STEP_START;
            m_SubStep = 0;
        }
        break;
    }
}

void Poker::StepDoubleStart() {
    switch (m_SubStep) {
    case SUB_DOUBLE_START_INIT:
        m_DoubleNum = 0;
        m_Wait = 30;
        m_SubStep++;
        break;
    case SUB_DOUBLE_START_AWAY:
        if (IsWaitEnd()) {
            m_Game.SetTableMove(POKER_MOVE_AWAY);
            m_Game.SetBetMove(POKER_MOVE_AWAY);
            m_Game.SetMaxBetMove(POKER_MOVE_AWAY);
            m_Game.SetDealMove(POKER_MOVE_AWAY);
            m_Game.SetExitMove(POKER_MOVE_AWAY);
            m_Game.SetTitleMove(POKER_MOVE_AWAY);
            m_Game.SetBetNoMove(POKER_MOVE_AWAY);
            m_Wait = 30;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_START_IN:
        if (IsWaitEnd()) {
            m_Double.SetTitleMove(POKER_MOVE_IN);
            m_Double.SetHighMove(POKER_MOVE_IN);
            m_Double.SetLowMove(POKER_MOVE_IN);
            m_Bet = m_Prize;
            m_Double.SetPrize(m_Bet);
            m_Double.SetPrizeMove(POKER_MOVE_IN);
            SetStep(STEP_DOUBLE_CARD);
        }
        break;
    }
}

void Poker::StepDoubleCard() {
    switch (m_SubStep) {
    case SUB_DOUBLE_CARD_INIT:
        m_Prize *= 2;
        ResetCard();
        m_Wait = 30;
        m_SubStep++;
        break;
    case SUB_DOUBLE_CARD_DRAW:
        if (IsWaitEnd()) {
            bitOff(m_Flag, FLAG_CHEAT);
            DrawCard(&m_pCard[0]);
            m_pCard[0]->Close(false);
            m_pCard[0]->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
            m_pCard[0]->m_pObj->setPos(PackPos);
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_CARD_START:
        m_pCard[0]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[0]->m_pObj, 0, 0, 0, 0);
        m_Game.SetOtType(OT_TYPE_BEHIND);
        m_Timer = HAND_MOVE_FRAMES;
        m_SubStep++;
        break;
    case SUB_DOUBLE_CARD_MOVE: {
        f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
        f32 x = rate * (DoubleCardPos[0].x - PackPos.x) + PackPos.x;
        f32 y = rate * (DoubleCardPos[0].y - PackPos.y) + PackPos.y;
        m_pCard[0]->m_pObj->m_pPos->x = x;
        m_pCard[0]->m_pObj->m_pPos->y = y;
        if (m_Timer == 0) {
            m_Wait = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DOUBLE_CARD_OPEN:
        if (IsWaitEnd()) {
            m_pCard[0]->Open(true);
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_OPEN, *m_pCard[0]->m_pObj, 0, 0, 0, 0);
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_CARD_OPEN_WAIT:
        if (bitTest(m_pCard[0]->m_Flag, PokerCard::FLAG_OPEN)) {
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_CARD_END:
        SetStep(STEP_DOUBLE_SELECT);
        break;
    }
}

void Poker::StepDoubleSelect() {
    switch (m_SubStep) {
    case SUB_DOUBLE_SELECT_INIT:
        Snd.SetBgmState(BGM_STATE_3);
        m_IsHigh = true;
        m_Select = SELECT_HIGH;
        m_Double.SetHighState(PokerDoubleId::STATE_LIGHT);
        m_Double.SetHighBlink(true);
        m_Double.SetLowState(PokerDoubleId::STATE_ON);
        m_Double.SetLowBlink(false);
        m_SubStep++;
        break;
    case SUB_DOUBLE_SELECT_KEY:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            if (m_Select == SELECT_HIGH) {
                m_Select = SELECT_LOW;
                m_IsHigh = false;
                m_Double.SetHighState(PokerDoubleId::STATE_ON);
                m_Double.SetHighBlink(false);
                m_Double.SetLowState(PokerDoubleId::STATE_LIGHT);
                m_Double.SetLowBlink(true);
            } else {
                m_Select = SELECT_HIGH;
                m_IsHigh = true;
                m_Double.SetHighState(PokerDoubleId::STATE_LIGHT);
                m_Double.SetHighBlink(true);
                m_Double.SetLowState(PokerDoubleId::STATE_ON);
                m_Double.SetLowBlink(false);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_Double.SetHighBlink(false);
            m_Double.SetLowBlink(false);
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_SELECT_END:
        SetStep(STEP_DOUBLE_OPEN);
        break;
    }
}

void Poker::StepDoubleOpen() {
    switch (m_SubStep) {
    case SUB_DOUBLE_CARD_INIT:
        m_Wait = 30;
        m_SubStep++;
        break;
    case SUB_DOUBLE_CARD_DRAW:
        if (IsWaitEnd()) {
            if (bitTest(m_Flag, FLAG_CHEAT)) {
                u16 number = m_pCard[0]->m_pObj->m_NumberId;
                u16 no;
                if (m_IsHigh) {
                    no = (u16)GetRandom(0, PACK_SUIT_NUM - 1) * PACK_NUMBER_NUM + GetRandom(1, number - 1);
                } else {
                    no = (u16)GetRandom(0, PACK_SUIT_NUM - 1) * PACK_NUMBER_NUM + GetRandom(number + 1, PACK_NUMBER_NUM - 1);
                }
                m_pCard[1] = &m_Card[no];
                bitOff(m_pCard[1]->m_Flag, PokerCard::FLAG_IN_PACK);
            } else {
                DrawCard(&m_pCard[1]);
            }
            m_pCard[1]->Close(false);
            m_pCard[1]->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
            m_pCard[1]->m_pObj->setPos(PackPos);
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_CARD_START:
        m_pCard[1]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[1]->m_pObj, 0, 0, 0, 0);
        m_Timer = HAND_MOVE_FRAMES;
        m_SubStep++;
        break;
    case SUB_DOUBLE_CARD_MOVE: {
        f32 rate = ((f32)HAND_MOVE_FRAMES - m_Timer) / HAND_MOVE_FRAMES;
        f32 x = rate * (DoubleCardPos[1].x - PackPos.x) + PackPos.x;
        f32 y = rate * (DoubleCardPos[1].y - PackPos.y) + PackPos.y;
        m_pCard[1]->m_pObj->m_pPos->x = x;
        m_pCard[1]->m_pObj->m_pPos->y = y;
        if (m_Timer == 0) {
            m_Wait = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DOUBLE_CARD_OPEN:
        if (IsWaitEnd()) {
            m_pCard[1]->Open(true);
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_OPEN, *m_pCard[1]->m_pObj, 0, 0, 0, 0);
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_CARD_OPEN_WAIT:
        if (bitTest(m_pCard[1]->m_Flag, PokerCard::FLAG_OPEN)) {
            m_Game.SetOtType(OT_TYPE_FRONT);
            SetStep(STEP_DOUBLE_JUDGE);
        }
        break;
    }
}

void Poker::StepDoubleJudge() {
    m_Double.SetHighState(PokerDoubleId::STATE_ON);
    m_Double.SetLowState(PokerDoubleId::STATE_ON);
    int no0 = m_pCard[0]->m_pObj->m_NumberId;
    int no1 = m_pCard[1]->m_pObj->m_NumberId;
    if (no0 == cOmTrump::NUMBER_ACE) {
        no0 = PACK_NUMBER_NUM; /* more than the king */
    }
    if (no1 == cOmTrump::NUMBER_ACE) {
        no1 = PACK_NUMBER_NUM;
    }
    if (no0 < no1) {
        if (m_IsHigh) {
            SetStep(STEP_DOUBLE_WIN);
        } else {
            SetStep(STEP_DOUBLE_LOSE);
        }
    } else if (no0 > no1) {
        if (m_IsHigh) {
            SetStep(STEP_DOUBLE_LOSE);
        } else {
            SetStep(STEP_DOUBLE_WIN);
        }
    } else {
        SetStep(STEP_DOUBLE_DRAW);
    }
}

void Poker::StepDoubleWin() {
    switch (m_SubStep) {
    case SUB_DOUBLE_WIN_INIT:
        m_DoubleNum++;
        m_Wait = 30;
        m_SubStep++;
        break;
    case SUB_DOUBLE_WIN_RESULT:
        if (IsWaitEnd()) {
            Snd.SetBgmState(BGM_STATE_2);
            m_Double.SetResultMove(PokerDoubleId::RESULT_WIN, POKER_MOVE_FADE);
            m_Wait = 30;
            m_Timer = m_Bet / PAY_UNIT;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_WIN_COUNT:
        if (IsWaitEnd()) {
            if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
                m_Bet += m_Timer * PAY_UNIT;
                m_Double.SetPrize(m_Bet);
                if (m_DoubleNum < DOUBLE_MAX) {
                    m_Wait = 30;
                    m_SubStep++;
                } else {
                    m_Prize = m_Bet;
                    m_Timer = m_Bet / PAY_UNIT;
                    m_SubStep += SUB_DOUBLE_WIN_PAY - SUB_DOUBLE_WIN_COUNT;
                }
            } else {
                m_Timer--;
                m_Bet += PAY_UNIT;
                m_Double.SetPrize(m_Bet);
            }
        }
        break;
    case SUB_DOUBLE_WIN_ASK:
        if (IsWaitEnd()) {
            m_Select = SELECT_YES;
            m_Double.SetAskDisp(true);
            m_Double.SetAskCursor(true);
            m_Double.SetAskCursorMove(true);
            m_Wait = 5;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_WIN_ASK_WAIT:
        if (IsWaitEnd()) {
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_WIN_SELECT:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            if (m_Select == SELECT_YES) {
                m_Select = SELECT_NO;
                m_Double.SetAskCursor(false);
            } else {
                m_Select = SELECT_YES;
                m_Double.SetAskCursor(true);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            m_Select = SELECT_NO;
            m_Double.SetAskCursor(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_Select == SELECT_YES) {
                m_Double.SetResultMove(PokerDoubleId::RESULT_WIN, POKER_MOVE_AWAY);
                m_Wait = 30;
                m_SubStep++;
            } else {
                m_Prize = m_Bet;
                m_Timer = m_Bet / PAY_UNIT;
                m_SubStep += SUB_DOUBLE_WIN_PAY - SUB_DOUBLE_WIN_SELECT;
            }
            m_Double.SetAskDisp(false);
            m_Double.SetAskCursorMove(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        }
        break;
    case SUB_DOUBLE_WIN_CARD_START:
        if (IsWaitEnd()) {
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[0]->m_pObj, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[1]->m_pObj, 0, 0, 0, 0);
            m_Timer = CARD_AWAY_FRAMES;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_WIN_CARD_AWAY: {
        f32 rate = ((f32)CARD_AWAY_FRAMES - m_Timer) / CARD_AWAY_FRAMES;
        m_pCard[0]->m_pObj->m_pPos->x = rate * -1.0f + DoubleCardPos[0].x;
        m_pCard[1]->m_pObj->m_pPos->x = rate * -1.0f + DoubleCardPos[1].x;
        if (m_Timer == 0) {
            SetStep(STEP_DOUBLE_CARD);
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DOUBLE_WIN_PAY:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            CoreSave.addGold(m_Timer * PAY_UNIT, false);
            m_Bet = 0;
            m_Double.SetPrize(0);
            m_Double.SetResultMove(PokerDoubleId::RESULT_WIN, POKER_MOVE_AWAY);
            m_Wait = 30;
            m_SubStep++;
        } else {
            m_Timer--;
            CoreSave.addGold(PAY_UNIT, false);
            m_Bet -= PAY_UNIT;
            m_Double.SetPrize(m_Bet);
        }
        break;
    case SUB_DOUBLE_WIN_END:
        if (IsWaitEnd()) {
            SetStep(STEP_DOUBLE_END);
        }
        break;
    }
}

void Poker::StepDoubleLose() {
    switch (m_SubStep) {
    case SUB_DOUBLE_LOSE_INIT:
        m_Wait = 30;
        m_SubStep++;
        break;
    case SUB_DOUBLE_LOSE_RESULT:
        if (IsWaitEnd()) {
            Snd.BgmEventStart(BGM_REQ_CARD_LOSE, 0, 0);
            m_Double.SetResultMove(PokerDoubleId::RESULT_LOSE, POKER_MOVE_FADE);
            m_Wait = 30;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_LOSE_END:
        if (IsWaitEnd()) {
            m_Bet = 0;
            m_Double.SetPrize(0);
            m_Double.SetResultMove(PokerDoubleId::RESULT_LOSE, POKER_MOVE_AWAY);
            SetStep(STEP_DOUBLE_END);
        }
        break;
    }
}

void Poker::StepDoubleDraw() {
    switch (m_SubStep) {
    case SUB_DOUBLE_DRAW_INIT:
        m_Wait = 30;
        m_SubStep++;
        break;
    case SUB_DOUBLE_DRAW_RESULT:
        if (IsWaitEnd()) {
            m_Double.SetResultMove(PokerDoubleId::RESULT_DRAW, POKER_MOVE_FADE);
            m_Wait = 30;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_DRAW_ASK:
        if (IsWaitEnd()) {
            m_Select = SELECT_YES;
            m_Double.SetAskDisp(true);
            m_Double.SetAskCursor(true);
            m_Double.SetAskCursorMove(true);
            m_Wait = 20;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_DRAW_ASK_WAIT:
        if (IsWaitEnd()) {
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_DRAW_SELECT:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            if (m_Select == SELECT_YES) {
                m_Select = SELECT_NO;
                m_Double.SetAskCursor(false);
            } else {
                m_Select = SELECT_YES;
                m_Double.SetAskCursor(true);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            m_Select = SELECT_NO;
            m_Double.SetAskCursor(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_Select == SELECT_YES) {
                m_Double.SetResultMove(PokerDoubleId::RESULT_DRAW, POKER_MOVE_AWAY);
                m_Wait = 30;
                m_SubStep++;
            } else {
                m_Prize = m_Bet;
                m_Timer = m_Bet / PAY_UNIT;
                m_SubStep += SUB_DOUBLE_DRAW_PAY - SUB_DOUBLE_DRAW_SELECT;
            }
            m_Double.SetAskDisp(false);
            m_Double.SetAskCursorMove(false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
        }
        break;
    case SUB_DOUBLE_DRAW_CARD_START:
        if (IsWaitEnd()) {
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[0]->m_pObj, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[1]->m_pObj, 0, 0, 0, 0);
            m_Timer = CARD_AWAY_FRAMES;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_DRAW_CARD_AWAY: {
        f32 rate = ((f32)CARD_AWAY_FRAMES - m_Timer) / CARD_AWAY_FRAMES;
        m_pCard[0]->m_pObj->m_pPos->x = rate * -1.0f + DoubleCardPos[0].x;
        m_pCard[1]->m_pObj->m_pPos->x = rate * -1.0f + DoubleCardPos[1].x;
        if (m_Timer == 0) {
            SetStep(STEP_DOUBLE_CARD);
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DOUBLE_DRAW_PAY:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            CoreSave.addGold(m_Timer * PAY_UNIT, false);
            m_Bet = 0;
            m_Double.SetPrize(0);
            m_Double.SetResultMove(PokerDoubleId::RESULT_DRAW, POKER_MOVE_AWAY);
            m_Wait = 30;
            m_SubStep++;
        } else {
            m_Timer--;
            CoreSave.addGold(PAY_UNIT, false);
            m_Bet -= PAY_UNIT;
            m_Double.SetPrize(m_Bet);
        }
        break;
    case SUB_DOUBLE_DRAW_END:
        if (IsWaitEnd()) {
            SetStep(STEP_DOUBLE_END);
        }
        break;
    }
}

void Poker::StepDoubleEnd() {
    switch (m_SubStep) {
    case SUB_DOUBLE_END_INIT:
        Snd.SetBgmState(BGM_STATE_0);
        m_Wait = 30;
        m_SubStep++;
        break;
    case SUB_DOUBLE_END_CARD_START:
        if (IsWaitEnd()) {
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[0]->m_pObj, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_ROOM, SE_CARD_MOVE, *m_pCard[1]->m_pObj, 0, 0, 0, 0);
            m_Timer = CARD_AWAY_FRAMES;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_END_CARD_AWAY: {
        f32 rate = ((f32)CARD_AWAY_FRAMES - m_Timer) / CARD_AWAY_FRAMES;
        m_pCard[0]->m_pObj->m_pPos->x = rate * -1.0f + DoubleCardPos[0].x;
        m_pCard[1]->m_pObj->m_pPos->x = rate * -1.0f + DoubleCardPos[1].x;
        if (m_Timer == 0) {
            m_Double.SetTitleMove(POKER_MOVE_AWAY);
            m_Double.SetHighMove(POKER_MOVE_AWAY);
            m_Double.SetLowMove(POKER_MOVE_AWAY);
            m_Double.SetPrizeMove(POKER_MOVE_AWAY);
            m_Wait = 20;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case SUB_DOUBLE_END_IN:
        if (IsWaitEnd()) {
            m_Bet = 0;
            ResetPrizeTable();
            m_Game.SetPrizeOffDisp(true);
            m_Game.SetBetMove(POKER_MOVE_IN);
            m_Game.SetMaxBetMove(POKER_MOVE_IN);
            m_Game.SetDealMove(POKER_MOVE_IN);
            m_Game.SetExitMove(POKER_MOVE_IN);
            m_Game.SetTitleMove(POKER_MOVE_IN);
            m_Game.SetBetNoMove(POKER_MOVE_IN);
            m_Game.SetTableMove(POKER_MOVE_IN);
            m_Bet = 0;
            m_Game.SetBet(0);
            m_Game.SetBetState(POKER_STATE_OFF);
            m_Game.SetMaxBetState(POKER_STATE_OFF);
            m_Game.SetDealState(POKER_STATE_OFF);
            m_Game.SetExitState(POKER_STATE_OFF);
            m_Wait = 30;
            m_SubStep++;
        }
        break;
    case SUB_DOUBLE_END_END:
        if (IsWaitEnd()) {
            m_Step = STEP_START;
            m_SubStep = 0;
        }
        break;
    }
}

void Poker::StepEnd() {
    if (m_SubStep == 0) {
        getCockpit()->m_PrintData.resetGold();
        bitOn(m_Flag, FLAG_END);
        m_SubStep++;
    }
}

void Poker::SetPokerCamera(cVec pos, cVec at) {
    CamManager.setSubScrCamera(0);
    m_pCamera = &CamManager.m_SubScrCamera;
    m_pCamera->m_Pos = pos;
    m_pCamera->m_Target = at;
}

void Poker::ClearPokerCamera() {
    CamManager.setPlCamera(0);
}

void Poker::DrawCard(PokerCard **ppCard) {
    PokerCard *pCard[PACK_CARD_NUM];
    u32 num = 0;
    for (int i = 0; i < PACK_CARD_NUM; i++) {
        if (flagTest(m_Card[i].m_Flag, PokerCard::FLAG_IN_PACK)) {
            pCard[num] = &m_Card[i];
            num++;
        }
    }
    if (num != 0) {
        *ppCard = pCard[GetRandom(0, num - 1)];
        bitOff((*ppCard)->m_Flag, PokerCard::FLAG_IN_PACK);
    }
}

void Poker::ResetCard() {
    for (int i = 0; i < PACK_CARD_NUM; i++) {
        m_Card[i].m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        m_Card[i].m_Flag = 0;
        bitOn(m_Card[i].m_Flag, PokerCard::FLAG_IN_PACK);
        bitOn(m_Card[i].m_Flag, PokerCard::FLAG_OPEN);
        m_Card[i].m_pObj->m_Rot.y = 0.0f;
    }
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        m_pCard[i] = 0;
    }
}

void Poker::GetSuitNum(u16 *pNum0, u16 *pNum1, u16 *pNum2, u16 *pNum3) {
    *pNum0 = 0;
    *pNum1 = 0;
    *pNum2 = 0;
    *pNum3 = 0;
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        switch (m_pCard[i]->m_pObj->m_SuitId) {
        case cOmTrump::SUIT_0:
        default:
            (*pNum0)++;
            break;
        case cOmTrump::SUIT_1:
            (*pNum1)++;
            break;
        case cOmTrump::SUIT_2:
            (*pNum2)++;
            break;
        case cOmTrump::SUIT_3:
            (*pNum3)++;
            break;
        }
    }
}

void Poker::GetNumberNum(u16 *pNo0, u16 *pNum0, u16 *pNo1, u16 *pNum1, u16 *pNo2, u16 *pNum2,
                         u16 *pNo3, u16 *pNum3, u16 *pNo4, u16 *pNum4) {
    u16 no[HAND_CARD_NUM];
    u16 num[HAND_CARD_NUM];
    no[0] = m_pCard[0]->GetNumber();
    no[1] = m_pCard[1]->GetNumber();
    no[2] = m_pCard[2]->GetNumber();
    no[3] = m_pCard[3]->GetNumber();
    no[4] = m_pCard[4]->GetNumber();
    num[0] = 1;
    num[1] = 1;
    num[2] = 1;
    num[3] = 1;
    num[4] = 1;
    for (int i = 0; i < HAND_CARD_NUM - 1; i++) {
        for (int j = i + 1; j < HAND_CARD_NUM; j++) {
            if (no[i] != cOmTrump::NUMBER_NONE && no[i] == no[j]) {
                num[i]++;
                no[j] = cOmTrump::NUMBER_NONE;
                num[j]--;
            }
        }
    }
    for (int i = 0; i < HAND_CARD_NUM - 1; i++) {
        for (int j = i + 1; j < HAND_CARD_NUM; j++) {
            if (no[i] > no[j]) {
                u16 temp[2];
                temp[0] = no[j];
                no[j] = no[i];
                no[i] = temp[0];
                temp[1] = num[j];
                num[j] = num[i];
                num[i] = temp[1];
            }
        }
    }
    *pNo0 = no[0];
    *pNo1 = no[1];
    *pNo2 = no[2];
    *pNo3 = no[3];
    *pNo4 = no[4];
    *pNum0 = num[0];
    *pNum1 = num[1];
    *pNum2 = num[2];
    *pNum3 = num[3];
    *pNum4 = num[4];
}

bool Poker::IsRoyalStraightFlush() {
    u16 suitNum[PACK_SUIT_NUM];
    GetSuitNum(&suitNum[0], &suitNum[1], &suitNum[2], &suitNum[3]);
    if (suitNum[0] == HAND_CARD_NUM || suitNum[1] == HAND_CARD_NUM
        || suitNum[2] == HAND_CARD_NUM || suitNum[3] == HAND_CARD_NUM) {
        u16 no[HAND_CARD_NUM];
        u16 num[HAND_CARD_NUM];
        GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
        if (no[0] == cOmTrump::NUMBER_ACE && no[1] == cOmTrump::NUMBER_10 && no[2] == cOmTrump::NUMBER_JACK
            && no[3] == cOmTrump::NUMBER_QUEEN && no[4] == cOmTrump::NUMBER_KING) {
            for (int i = 0; i < HAND_CARD_NUM; i++) {
                bitOn(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND);
            }
            return true;
        }
    }
    return false;
}

bool Poker::IsStraightFlush() {
    u16 no[HAND_CARD_NUM];
    u16 num[HAND_CARD_NUM];
    GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
    u16 suitNum[PACK_SUIT_NUM];
    GetSuitNum(&suitNum[0], &suitNum[1], &suitNum[2], &suitNum[3]);
    if (suitNum[0] == HAND_CARD_NUM || suitNum[1] == HAND_CARD_NUM
        || suitNum[2] == HAND_CARD_NUM || suitNum[3] == HAND_CARD_NUM) {
        int table[STRAIGHT_NUM - 1][HAND_CARD_NUM] = {
            {0, 1, 2, 3, 4},
            {1, 2, 3, 4, 5},
            {2, 3, 4, 5, 6},
            {3, 4, 5, 6, 7},
            {4, 5, 6, 7, 8},
            {5, 6, 7, 8, 9},
            {6, 7, 8, 9, 10},
            {7, 8, 9, 10, 11},
            {8, 9, 10, 11, 12}
        };
        for (int i = 0; i < STRAIGHT_NUM - 1; i++) {
            if (no[0] == table[i][0]
                && no[1] == table[i][1]
                && no[2] == table[i][2]
                && no[3] == table[i][3]
                && no[4] == table[i][4]) {
                for (int j = 0; j < HAND_CARD_NUM; j++) {
                    bitOn(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
                }
                return true;
            }
        }
    }
    return false;
}

bool Poker::IsFourCard() {
    u16 no[HAND_CARD_NUM];
    u16 num[HAND_CARD_NUM];
    GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
    if (num[0] == 4 || num[1] == 4) {
        for (int i = 0; i < HAND_CARD_NUM - 1; i++) {
            for (int j = 0; j < HAND_CARD_NUM; j++) {
                bitOff(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
            }
            u16 same = 0;
            for (int j = i + 1; j < HAND_CARD_NUM; j++) {
                if (m_pCard[i]->m_pObj->m_NumberId == m_pCard[j]->m_pObj->m_NumberId) {
                    same++;
                    bitOn(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND);
                    bitOn(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
                }
            }
            if (same == 3) {
                break;
            }
        }
        return true;
    }
    return false;
}

bool Poker::IsFullHouse() {
    u16 no[HAND_CARD_NUM];
    u16 num[HAND_CARD_NUM];
    GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
    u16 count = 0;
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        if (num[i] == 3) {
            count++;
            break;
        }
    }
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        if (num[i] == 2) {
            count++;
            break;
        }
    }
    if (count == 2) {
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            bitOn(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND);
        }
        return true;
    }
    return false;
}

bool Poker::IsFlush() {
    u16 suitNum[PACK_SUIT_NUM];
    GetSuitNum(&suitNum[0], &suitNum[1], &suitNum[2], &suitNum[3]);
    if (suitNum[0] == HAND_CARD_NUM || suitNum[1] == HAND_CARD_NUM
        || suitNum[2] == HAND_CARD_NUM || suitNum[3] == HAND_CARD_NUM) {
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            bitOn(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND);
        }
        return true;
    }
    return false;
}

bool Poker::IsStraight() {
    u16 no[HAND_CARD_NUM];
    u16 num[HAND_CARD_NUM];
    GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
    u16 suitNum[PACK_SUIT_NUM];
    GetSuitNum(&suitNum[0], &suitNum[1], &suitNum[2], &suitNum[3]);
    if (suitNum[0] == HAND_CARD_NUM || suitNum[1] == HAND_CARD_NUM
        || suitNum[2] == HAND_CARD_NUM || suitNum[3] == HAND_CARD_NUM) {
        return false;
    }
    int table[STRAIGHT_NUM][HAND_CARD_NUM] = {
        {0, 1, 2, 3, 4},
        {1, 2, 3, 4, 5},
        {2, 3, 4, 5, 6},
        {3, 4, 5, 6, 7},
        {4, 5, 6, 7, 8},
        {5, 6, 7, 8, 9},
        {6, 7, 8, 9, 10},
        {7, 8, 9, 10, 11},
        {8, 9, 10, 11, 12},
        {0, 9, 10, 11, 12}
    };
    for (int i = 0; i < STRAIGHT_NUM; i++) {
        if (no[0] == table[i][0]
            && no[1] == table[i][1]
            && no[2] == table[i][2]
            && no[3] == table[i][3]
            && no[4] == table[i][4]) {
            for (int j = 0; j < HAND_CARD_NUM; j++) {
                bitOn(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
            }
            return true;
        }
    }
    return false;
}

bool Poker::IsThreeCard() {
    u16 no[HAND_CARD_NUM];
    u16 num[HAND_CARD_NUM];
    GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
    for (int k = 0; k < HAND_CARD_NUM; k++) {
        if (num[k] == 3) {
            for (int i = 0; i < HAND_CARD_NUM - 1; i++) {
                for (int j = 0; j < HAND_CARD_NUM; j++) {
                    bitOff(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
                }
                u16 same = 0;
                for (int j = i + 1; j < HAND_CARD_NUM; j++) {
                    if (m_pCard[i]->m_pObj->m_NumberId == m_pCard[j]->m_pObj->m_NumberId) {
                        same++;
                        bitOn(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND);
                        bitOn(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
                    }
                }
                if (same == 2) {
                    break;
                }
            }
            return true;
        }
    }
    return false;
}

bool Poker::IsTwoPair() {
    u16 no[HAND_CARD_NUM];
    u16 num[HAND_CARD_NUM];
    GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
    u16 count = 0;
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        if (num[i] == 2) {
            count++;
        }
    }
    if (count == 2) {
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            s8 single = i;
            int j = 0;
            do {
                if (i != j && m_pCard[i]->GetNumber() == m_pCard[j]->GetNumber()) {
                    single = -1;
                    break;
                }
                j++;
            } while (j < HAND_CARD_NUM);
            if (single != -1) {
                for (int j = 0; j < HAND_CARD_NUM; j++) {
                    if (single == j) {
                        bitOff(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
                    } else {
                        bitOn(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
                    }
                }
            }
        }
        return true;
    }
    return false;
}

bool Poker::IsOnePair() {
    u16 no[HAND_CARD_NUM];
    u16 num[HAND_CARD_NUM];
    GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
    u16 count = 0;
    for (int i = 0; i < HAND_CARD_NUM; i++) {
        if (num[i] == 2) {
            count++;
        }
    }
    if (count == 1) {
        u16 pair[2];
        for (int i = 0; i < HAND_CARD_NUM - 1; i++) {
            int j = i + 1;
            if (j < HAND_CARD_NUM) {
                do {
                    if (m_pCard[i]->GetNumber() == m_pCard[j]->GetNumber()) {
                        pair[0] = i;
                        pair[1] = j;
                        break;
                    }
                    j++;
                } while (j < HAND_CARD_NUM);
            }
        }
        for (int i = 0; i < HAND_CARD_NUM; i++) {
            bitOff(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND);
        }
        bitOn(m_pCard[pair[0]]->m_Flag, PokerCard::FLAG_HAND);
        bitOn(m_pCard[pair[1]]->m_Flag, PokerCard::FLAG_HAND);
        return true;
    }
    return false;
}

int Poker::GetHand() {
    if (IsRoyalStraightFlush()) {
        return HAND_ROYAL_STRAIGHT_FLUSH;
    }
    if (IsStraightFlush()) {
        return HAND_STRAIGHT_FLUSH;
    }
    if (IsFourCard()) {
        return HAND_FOUR_CARD;
    }
    if (IsFullHouse()) {
        return HAND_FULL_HOUSE;
    }
    if (IsFlush()) {
        return HAND_FLUSH;
    }
    if (IsStraight()) {
        return HAND_STRAIGHT;
    }
    if (IsThreeCard()) {
        return HAND_THREE_CARD;
    }
    if (IsTwoPair()) {
        return HAND_TWO_PAIR;
    }
    if (IsOnePair()) {
        return HAND_ONE_PAIR;
    }
    return HAND_NONE;
}

void Poker::TestMain() {
}

int Poker::GetRandom(int min, int max) {
    u32 seed = WorldTime.m_GlobalTime;
    int gold = CoreSave.getGold();
    u32 random = irand();
    int low = min - 1;
    seed += gold / 100;
    seed += random;
    return seed % (max - low) + min;
}
