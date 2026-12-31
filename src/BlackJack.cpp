#include <new>
#include "BlackJack.h"
#include "bit.h"
#include "capVu0.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cOmTrump.h"
#include "cSnd.h"
#include "dbObj.h"
#include "include_asm.h"
#include "pad.h"
#include "rnd.h"
#include "Sys.h"

static cVec CardStartPos(0.0f, 0.0f, 0.0f);
static cVec PackPos(0.08f, 0.12f, 0.0f);         /* not used */
static cVec DealerPos(-0.25f, 0.12f, 0.0f);      /* not used */
static cVec DealerCardPos[BlackJack::HAND_NUM + 1] = {
    cVec(-0.25f, 0.12f, 0.0f),
    cVec(-0.25f + 0.128f, 0.12f, 0.0f),
    cVec(-0.25f + 0.128f * 2, 0.12f, 0.0f),
    cVec(-0.25f + 0.128f * 3, 0.12f, 0.0f),
    cVec(-0.25f + 0.128f * 4, 0.12f, 0.0f),
    cVec(-0.25f + 0.128f * 5, 0.12f, 0.0f)
};
static cVec PlayerPos(-0.25f, -0.05f, 0.0f);     /* not used */
static cVec PlayerCardPos[BlackJack::HAND_NUM + 1] = {
    cVec(-0.25f, -0.05f, 0.0f),
    cVec(-0.25f + 0.128f, -0.05f, 0.0f),
    cVec(-0.25f + 0.128f * 2, -0.05f, 0.0f),
    cVec(-0.25f + 0.128f * 3, -0.05f, 0.0f),
    cVec(-0.25f + 0.128f * 4, -0.05f, 0.0f),
    cVec(-0.25f + 0.128f * 5, -0.05f, 0.0f)
};

static void (BlackJack::*StepTbl[])() = {
    &BlackJack::StepStart,
    &BlackJack::StepBet,
    &BlackJack::StepMaxBet,
    &BlackJack::StepDeal,
    &BlackJack::StepExit,
    &BlackJack::StepDealCard,
    &BlackJack::StepHit,
    &BlackJack::StepStand,
    &BlackJack::StepDouble,
    &BlackJack::StepHitCard,
    &BlackJack::StepDealer,
    &BlackJack::StepDoubleCard,
    &BlackJack::StepDealerOpen,
    &BlackJack::StepJudge,
    &BlackJack::StepWin,
    &BlackJack::StepLose,
    &BlackJack::StepDraw,
    &BlackJack::StepBlackJack,
    &BlackJack::StepFiveCard,
    &BlackJack::StepClearCard,
    &BlackJack::StepEnd
};

BlackJackCard::BlackJackCard() : m_pObj(0), m_Flag(1 << FLAG_OPEN) {
}

void BlackJackCard::Open(bool isMove) {
    if (!bitTest(m_Flag, FLAG_OPEN) && !bitTest(m_Flag, FLAG_MOVE)) {
        if (isMove) {
            bitOn(m_Flag, FLAG_MOVE);
        } else {
            m_pObj->m_Rot.y = 0.0f;
            bitOn(m_Flag, FLAG_OPEN);
        }
    }
}

void BlackJackCard::OpenMove() {
    if (!bitTest(m_Flag, FLAG_OPEN) && bitTest(m_Flag, FLAG_MOVE)) {
        m_pObj->m_Rot.y += PI / 20.0f;
        m_pObj->m_Rot.y = Adjust_theta(m_pObj->m_Rot.y);
        if (m_pObj->m_Rot.y >= 0.0f) {
            m_pObj->m_Rot.y = 0.0f;
            bitOn(m_Flag, FLAG_OPEN);
            bitOff(m_Flag, FLAG_MOVE);
        }
    }
}

void BlackJackCard::Close(bool isMove) {
    if (bitTest(m_Flag, FLAG_OPEN) && !bitTest(m_Flag, FLAG_MOVE)) {
        if (isMove) {
            bitOn(m_Flag, FLAG_MOVE);
        } else {
            m_pObj->m_Rot.y = PI;
            bitOff(m_Flag, FLAG_OPEN);
        }
    }
}

void BlackJackCard::CloseMove() {
    if (bitTest(m_Flag, FLAG_OPEN) && bitTest(m_Flag, FLAG_MOVE)) {
        m_pObj->m_Rot.y += PI / 20.0f;
        if (m_pObj->m_Rot.y >= PI) {
            m_pObj->m_Rot.y = PI;
            bitOff(m_Flag, FLAG_OPEN);
            bitOff(m_Flag, FLAG_MOVE);
        }
        m_pObj->m_Rot.y = Adjust_theta(m_pObj->m_Rot.y);
    }
}

BlackJack::BlackJack() {
    m_Flag = 0;
    m_Step = STEP_START;
    m_SubStep = 0;
    m_pCamera = 0;
    m_Bet = 0;
    m_Prize = 0;
    for (int i = 0; i < HAND_NUM; i++) {
        m_pPlayerCard[i] = 0;
    }
    for (int i = 0; i < HAND_NUM; i++) {
        m_pDealerCard[i] = 0;
    }
    for (int i = 0; i < HAND_NUM; i++) {
        m_TestPlayerCard[i] = TEST_CARD_NONE;
    }
    for (int i = 0; i < HAND_NUM; i++) {
        m_TestDealerCard[i] = TEST_CARD_NONE;
    }
    field_0x1820 = 0;
}

void BlackJack::Initialize(eBlackJackType type) {
    m_Type = type;
    switch (type) {
    case BLACK_JACK_TYPE_0:
        m_MaxBet = 300;
        break;
    case BLACK_JACK_TYPE_1:
        m_MaxBet = 500;
        break;
    case BLACK_JACK_TYPE_2:
        m_MaxBet = 1000;
        break;
    case BLACK_JACK_TYPE_3:
        m_MaxBet = 2000;
        break;
    }
    eObjId id[SUIT_NUM] = {OBJ_ID_OME5, OBJ_ID_OME6, OBJ_ID_OME7, OBJ_ID_OME8};
    u16 no = 0;
    for (int i = 0; i < SUIT_NUM; i++) {
        for (int j = 0; j < NUMBER_NUM; j++) {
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
                bitOn(m_Card[no].m_Flag, BlackJackCard::FLAG_IN_PACK);
                no++;
            }
        }
    }
    BlackJackId::Initialize();
    SetDefaultDisp();
    SetBet(0);
    SetGold(CoreSave.getGold());
}

void BlackJack::Release() {
    BlackJackId::Release();
}

void BlackJack::Main() {
    (this->*StepTbl[m_Step])();
    for (int i = 0; i < HAND_NUM; i++) {
        if (m_pPlayerCard[i]) {
            m_pPlayerCard[i]->OpenMove();
        }
    }
    for (int i = 0; i < HAND_NUM; i++) {
        if (m_pPlayerCard[i]) {
            m_pPlayerCard[i]->CloseMove();
        }
    }
    for (int i = 0; i < HAND_NUM; i++) {
        if (m_pDealerCard[i]) {
            m_pDealerCard[i]->OpenMove();
        }
    }
    for (int i = 0; i < HAND_NUM; i++) {
        if (m_pDealerCard[i]) {
            m_pDealerCard[i]->CloseMove();
        }
    }
    SetGold(CoreSave.getGold());
    Move();
    Trans();
}

void BlackJack::StepStart() {
    m_Bet = 0;
    m_Prize = 0;
    m_PlayerCardNum = 0;
    m_DealerCardNum = 0;
    ResetCard();
    SetDefaultDisp();
    SetBet(0);
    SetGold(CoreSave.getGold());
    if (bitTest(m_Flag, FLAG_MAX_BET)) {
        SetStep(STEP_MAX_BET);
    } else {
        SetStep(STEP_BET);
    }
    m_Flag = 0;
}

void BlackJack::StepBet() {
    switch (m_SubStep) {
    case 0:
        SetBetState(STATE_LIGHT);
        SetBetBlink(true);
        m_SubStep++;
        /* fallthrough */
    case 1:
        if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_TEST)) {
            if (Sys.m_Key.m_Push & KEY_BLACK_JACK_TEST) {
                if (bitTest(m_Flag, FLAG_TEST)) {
                    bitOff(m_Flag, FLAG_TEST);
                } else {
                    bitOn(m_Flag, FLAG_TEST);
                }
            }
        }
        if (bitTest(m_Flag, FLAG_TEST)) {
            TestMain();
        } else if (Sys.m_Key.m_Onon & KEY_LIST_RIGHT) {
            SetBetState(STATE_ON);
            SetBetBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_MAX_BET);
        } else if (Sys.m_Key.m_Onon & KEY_LIST_LEFT) {
            SetBetState(STATE_ON);
            SetBetBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            if (m_Bet != 0) {
                SetStep(STEP_DEAL);
            } else {
                SetStep(STEP_MAX_BET);
            }
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            SetBetState(STATE_ON);
            SetBetBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_EXIT);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_Bet < m_MaxBet && CoreSave.getGold() >= BET_UNIT) {
                CoreSave.subGold(BET_UNIT);
                m_Bet += BET_UNIT;
                SetBet(m_Bet);
                SetDealState(STATE_ON);
                if (m_Bet >= m_MaxBet) {
                    SetBetState(STATE_OFF);
                    SetBetBlink(false);
                    SetMaxBetState(STATE_OFF);
                    SetStep(STEP_DEAL);
                }
                bitOff(m_Flag, FLAG_MAX_BET);
            }
            Snd.SeCall(SE_BLK_0, SE_DECIDE, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            if (m_Bet > 0) {
                CoreSave.addGold(BET_UNIT, false);
                m_Bet -= BET_UNIT;
                SetBet(m_Bet);
                if (m_Bet == 0) {
                    SetDealState(STATE_OFF);
                }
            } else {
                SetBetState(STATE_ON);
                SetBetBlink(false);
                SetStep(STEP_EXIT);
            }
            Snd.SeCall(SE_BLK_0, SE_CANCEL, -1, -1, 0, 0);
        }
        break;
    }
}

void BlackJack::StepMaxBet() {
    switch (m_SubStep) {
    case 0:
        SetMaxBetState(STATE_LIGHT);
        SetMaxBetBlink(true);
        m_SubStep++;
        /* fallthrough */
    case 1:
        if (Sys.m_Key.m_Onon & KEY_LIST_RIGHT) {
            SetMaxBetState(STATE_ON);
            SetMaxBetBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            if (m_Bet != 0) {
                SetStep(STEP_DEAL);
            } else {
                SetStep(STEP_BET);
            }
        } else if (Sys.m_Key.m_Onon & KEY_LIST_LEFT) {
            SetMaxBetState(STATE_ON);
            SetMaxBetBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_BET);
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            SetMaxBetState(STATE_ON);
            SetMaxBetBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_EXIT);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            while (m_Bet < m_MaxBet && CoreSave.getGold() >= BET_UNIT) {
                CoreSave.subGold(BET_UNIT);
                m_Bet += BET_UNIT;
                bitOn(m_Flag, FLAG_MAX_BET);
            }
            if (m_Bet != 0) {
                SetBet(m_Bet);
                SetMaxBetState(STATE_OFF);
                SetMaxBetBlink(false);
                SetBetState(STATE_OFF);
                SetStep(STEP_DEAL);
            }
            Snd.SeCall(SE_BLK_0, SE_DECIDE, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            if (m_Bet > 0) {
                CoreSave.addGold(BET_UNIT, false);
                m_Bet -= BET_UNIT;
                SetBet(m_Bet);
                if (m_Bet == 0) {
                    SetDealState(STATE_OFF);
                }
            } else {
                SetMaxBetState(STATE_ON);
                SetMaxBetBlink(false);
                SetStep(STEP_EXIT);
            }
            Snd.SeCall(SE_BLK_0, SE_CANCEL, -1, -1, 0, 0);
        }
        break;
    }
}

void BlackJack::StepDeal() {
    switch (m_SubStep) {
    case 0:
        SetDealState(STATE_LIGHT);
        SetDealBlink(true);
        m_SubStep++;
        /* fallthrough */
    case 1:
        if (Sys.m_Key.m_Onon & KEY_LIST_RIGHT) {
            if (m_Bet < m_MaxBet) {
                SetDealState(STATE_ON);
                SetDealBlink(false);
                SetStep(STEP_BET);
            }
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & KEY_LIST_LEFT) {
            if (m_Bet < m_MaxBet) {
                SetDealState(STATE_ON);
                SetDealBlink(false);
                SetStep(STEP_MAX_BET);
            }
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            SetDealState(STATE_ON);
            SetDealBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_EXIT);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            SetStep(STEP_DEAL_CARD);
            Snd.SeCall(SE_BLK_0, SE_DECIDE, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            if (m_Bet > 0) {
                CoreSave.addGold(BET_UNIT, false);
                m_Bet -= BET_UNIT;
                SetBet(m_Bet);
                SetBetState(STATE_ON);
                SetMaxBetState(STATE_ON);
                if (m_Bet == 0) {
                    SetDealBlink(false);
                    SetDealState(STATE_OFF);
                    SetStep(STEP_BET);
                }
            }
            Snd.SeCall(SE_BLK_0, SE_CANCEL, -1, -1, 0, 0);
        }
        break;
    }
}

void BlackJack::StepExit() {
    switch (m_SubStep) {
    case 0:
        SetExitDisp(true);
        SetExitBlink(true);
        m_SubStep++;
        /* fallthrough */
    case 1:
        if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            SetExitDisp(false);
            SetDealBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            if (m_Bet != 0) {
                SetStep(STEP_DEAL);
            } else {
                SetStep(STEP_BET);
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            CoreSave.addGold(m_Bet, false);
            m_Bet = 0;
            SetBet(0);
            SetStep(STEP_END);
            Snd.SeCall(SE_BLK_0, SE_DECIDE, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            if (m_Bet > 0) {
                CoreSave.addGold(BET_UNIT, false);
                m_Bet -= BET_UNIT;
                SetBet(m_Bet);
                SetBetState(STATE_ON);
                SetMaxBetState(STATE_ON);
                if (m_Bet == 0) {
                    SetDealState(STATE_OFF);
                }
            } else {
                SetStep(STEP_END);
            }
            Snd.SeCall(SE_BLK_0, SE_CANCEL, -1, -1, 0, 0);
        }
        break;
    }
}

void BlackJack::StepDealCard() {
    switch (m_SubStep) {
    case 0:
        for (int i = 0; i < HAND_NUM; i++) {
            if (m_TestPlayerCard[i] != GetTestCardNone()) {
                DrawCard(&m_pPlayerCard[i], m_TestPlayerCard[i]);
                GetCard(m_pPlayerCard, i)->Open(false);
                GetCard(m_pPlayerCard, i)->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                f32 z = i * 0.001f;
                cVec pos(1.0f, PlayerCardPos[i].y, PlayerCardPos[i].z + z);
                GetCard(m_pPlayerCard, i)->m_pObj->setPos(pos);
            }
        }
        for (int i = 0; i < HAND_NUM; i++) {
            if (m_TestPlayerCard[i] == GetTestCardNone()) {
                DrawCard(&m_pPlayerCard[i], CARD_RANDOM);
                GetCard(m_pPlayerCard, i)->Open(false);
                GetCard(m_pPlayerCard, i)->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                f32 z = i * 0.001f;
                cVec pos(1.0f, PlayerCardPos[i].y, PlayerCardPos[i].z + z);
                GetCard(m_pPlayerCard, i)->m_pObj->setPos(pos);
            }
        }
        for (int i = 0; i < HAND_NUM; i++) {
            if (m_TestDealerCard[i] != GetTestCardNone()) {
                DrawCard(&m_pDealerCard[i], m_TestDealerCard[i]);
                if (i == 0) {
                    GetCard(m_pDealerCard, i)->Open(false);
                } else {
                    GetCard(m_pDealerCard, i)->Close(false);
                }
                GetCard(m_pDealerCard, i)->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                cVec pos(1.0f, DealerCardPos[i].y, DealerCardPos[i].z + i * 0.001f);
                GetCard(m_pDealerCard, i)->m_pObj->setPos(pos);
            }
        }
        for (int i = 0; i < HAND_NUM; i++) {
            if (m_TestDealerCard[i] == GetTestCardNone()) {
                DrawCard(&m_pDealerCard[i], CARD_RANDOM);
                if (i == 0) {
                    GetCard(m_pDealerCard, i)->Open(false);
                } else {
                    GetCard(m_pDealerCard, i)->Close(false);
                }
                GetCard(m_pDealerCard, i)->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                cVec pos(1.0f, DealerCardPos[i].y, DealerCardPos[i].z + i * 0.001f);
                GetCard(m_pDealerCard, i)->m_pObj->setPos(pos);
            }
        }
        m_Timer = MOVE_FRAMES;
        m_SubStep++;
        break;
    case 1:
        if (m_Timer == 0) {
            SetBetMove(MOVE_AWAY);
            SetMaxBetMove(MOVE_AWAY);
            SetDealMove(MOVE_AWAY);
            SetExitMove(MOVE_AWAY);
            SetHitMove(MOVE_OUT);
            SetStandMove(MOVE_OUT);
            SetDoubleMove(MOVE_OUT);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2:
        if (m_Timer == 0) {
            SetHitMove(MOVE_IN);
            SetStandMove(MOVE_IN);
            if (CoreSave.getGold() >= m_Bet) {
                bitOn(m_Flag, FLAG_CAN_DOUBLE);
                SetDoubleMove(MOVE_IN);
            } else {
                bitOff(m_Flag, FLAG_CAN_DOUBLE);
                SetDoubleMove(MOVE_IN_OFF);
            }
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 3:
        if (m_Timer == 0) {
            m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pPlayerCard[m_PlayerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 4: {
        cVec from(PlayerCardPos[m_PlayerCardNum].x + 1.0f, PlayerCardPos[m_PlayerCardNum].y, PlayerCardPos[m_PlayerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_pPos->x = rate * (PlayerCardPos[m_PlayerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_PlayerCardNum++;
            m_pDealerCard[m_DealerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pDealerCard[m_DealerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case 5: {
        cVec from(DealerCardPos[m_DealerCardNum].x + 1.0f, DealerCardPos[m_DealerCardNum].y, DealerCardPos[m_DealerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pDealerCard[m_DealerCardNum]->m_pObj->m_pPos->x = rate * (DealerCardPos[m_DealerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_DealerCardNum++;
            m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pPlayerCard[m_PlayerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case 6: {
        cVec from(PlayerCardPos[m_PlayerCardNum].x + 1.0f, PlayerCardPos[m_PlayerCardNum].y, PlayerCardPos[m_PlayerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_pPos->x = rate * (PlayerCardPos[m_PlayerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_PlayerCardNum++;
            m_pDealerCard[m_DealerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pDealerCard[m_DealerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case 7: {
        cVec from(DealerCardPos[m_DealerCardNum].x + 1.0f, DealerCardPos[m_DealerCardNum].y, DealerCardPos[m_DealerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pDealerCard[m_DealerCardNum]->m_pObj->m_pPos->x = rate * (DealerCardPos[m_DealerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_DealerCardNum++;
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case 8:
        if (IsPlayerBlackJack()) {
            SetStep(STEP_BLACK_JACK);
        } else {
            SetStep(STEP_HIT);
        }
        break;
    }
}

void BlackJack::StepHit() {
    switch (m_SubStep) {
    case 0:
        SetHitDisp(true);
        SetHitBlink(true);
        m_SubStep++;
        /* fallthrough */
    case 1:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            SetHitDisp(false);
            SetHitBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_STAND);
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            if (bitTest(m_Flag, FLAG_CAN_DOUBLE)) {
                SetHitDisp(false);
                SetHitBlink(false);
                Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
                SetStep(STEP_DOUBLE);
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            SetHitBlink(false);
            SetDoubleState(STATE_OFF);
            bitOff(m_Flag, FLAG_CAN_DOUBLE);
            Snd.SeCall(SE_BLK_0, SE_DECIDE, -1, -1, 0, 0);
            SetStep(STEP_HIT_CARD);
        }
        break;
    }
}

void BlackJack::StepStand() {
    switch (m_SubStep) {
    case 0:
        SetStandDisp(true);
        SetStandBlink(true);
        m_SubStep++;
        /* fallthrough */
    case 1:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            SetStandDisp(false);
            SetStandBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_HIT);
        } else if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            if (bitTest(m_Flag, FLAG_CAN_DOUBLE)) {
                SetStandDisp(false);
                SetStandBlink(false);
                Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
                SetStep(STEP_DOUBLE);
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            SetStandBlink(false);
            Snd.SeCall(SE_BLK_0, SE_DECIDE, -1, -1, 0, 0);
            SetStep(STEP_DEALER);
        }
        break;
    }
}

void BlackJack::StepDouble() {
    switch (m_SubStep) {
    case 0:
        SetDoubleState(STATE_LIGHT);
        SetDoubleBlink(true);
        m_SubStep++;
        /* fallthrough */
    case 1:
        if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            SetDoubleState(STATE_ON);
            SetDoubleBlink(false);
            Snd.SeCall(SE_BLK_0, SE_CURSOR, -1, -1, 0, 0);
            SetStep(STEP_HIT);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            CoreSave.subGold(m_Bet);
            m_Bet *= 2;
            SetBet(m_Bet);
            SetDoubleBlink(false);
            Snd.SeCall(SE_BLK_0, SE_DECIDE, -1, -1, 0, 0);
            SetStep(STEP_DOUBLE_CARD);
        }
        break;
    }
}

void BlackJack::StepHitCard() {
    switch (m_SubStep) {
    case 0:
        m_Timer = MOVE_FRAMES;
        m_SubStep++;
        break;
    case 1:
        if (m_Timer == 0) {
            m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pPlayerCard[m_PlayerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2: {
        cVec from(PlayerCardPos[m_PlayerCardNum].x + 1.0f, PlayerCardPos[m_PlayerCardNum].y, PlayerCardPos[m_PlayerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_pPos->x = rate * (PlayerCardPos[m_PlayerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_PlayerCardNum++;
            if (IsBust(GetPlayerPoint())) {
                SetStep(STEP_LOSE);
            } else if (IsPlayerFiveCard()) {
                SetStep(STEP_FIVE_CARD);
            } else {
                m_SubStep++;
            }
        } else {
            m_Timer--;
        }
        break;
    }
    case 3:
        if (GetPlayerPoint() == POINT_MAX) {
            SetStep(STEP_DEALER);
        } else {
            SetStep(STEP_HIT);
        }
        break;
    }
}

void BlackJack::StepDealer() {
    switch (m_SubStep) {
    case 0:
        m_Timer = MOVE_FRAMES;
        m_SubStep++;
        break;
    case 1:
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2:
        m_pDealerCard[1]->Open(true);
        m_SubStep++;
        break;
    case 3:
        if (bitTest(m_pDealerCard[1]->m_Flag, BlackJackCard::FLAG_OPEN)) {
            m_SubStep++;
        }
        break;
    case 4:
        if (GetDealerPoint() < POINT_DEALER_STOP && m_DealerCardNum < HAND_NUM) {
            m_pDealerCard[m_DealerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            m_pDealerCard[m_DealerCardNum]->Open(false);
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pDealerCard[m_DealerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            SetStep(STEP_JUDGE);
        }
        break;
    case 5: {
        cVec from(DealerCardPos[m_DealerCardNum].x + 1.0f, DealerCardPos[m_DealerCardNum].y, DealerCardPos[m_DealerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pDealerCard[m_DealerCardNum]->m_pObj->m_pPos->x = rate * (DealerCardPos[m_DealerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_DealerCardNum++;
            m_SubStep--;
        } else {
            m_Timer--;
        }
        break;
    }
    }
}

void BlackJack::StepDoubleCard() {
    switch (m_SubStep) {
    case 0:
        m_Timer = MOVE_FRAMES;
        m_SubStep++;
        break;
    case 1:
        if (m_Timer == 0) {
            m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pPlayerCard[m_PlayerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2: {
        cVec from(PlayerCardPos[m_PlayerCardNum].x + 1.0f, PlayerCardPos[m_PlayerCardNum].y, PlayerCardPos[m_PlayerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_pPos->x = rate * (PlayerCardPos[m_PlayerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_PlayerCardNum++;
            if (IsBust(GetPlayerPoint())) {
                SetStep(STEP_LOSE);
            } else {
                m_SubStep++;
            }
        } else {
            m_Timer--;
        }
        break;
    }
    case 3:
        SetStep(STEP_DEALER);
        break;
    }
}

void BlackJack::StepDealerOpen() {
    switch (m_SubStep) {
    case 0:
        m_Timer = MOVE_FRAMES;
        m_SubStep++;
        break;
    case 1:
        if (m_Timer == 0) {
            for (int i = 0; i < m_DealerCardNum; i++) {
                m_pDealerCard[i]->Open(true);
                Snd.SeCall(SE_BLK_2, SE_CARD_OPEN, *m_pDealerCard[i]->m_pObj, 0, 0, 0, 0);
            }
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2: {
        bool isOpen = true;
        for (int i = 0; i < m_DealerCardNum; i++) {
            if (!bitTest(m_pDealerCard[i]->m_Flag, BlackJackCard::FLAG_OPEN)) {
                isOpen = false;
            }
        }
        if (isOpen) {
            m_SubStep++;
        }
        break;
    }
    case 3:
        SetStep(STEP_JUDGE);
        break;
    }
}

void BlackJack::StepJudge() {
    int playerPoint = GetPlayerPoint();
    int dealerPoint = GetDealerPoint();
    if (IsPlayerBlackJack()) {
        if (IsDealerBlackJack()) {
            SetStep(STEP_DRAW);
        } else {
            SetStep(STEP_BLACK_JACK);
        }
    } else if (IsDealerFiveCard()) {
        SetStep(STEP_LOSE);
    } else if (playerPoint == POINT_MAX) {
        if (IsDealerBlackJack()) {
            SetStep(STEP_LOSE);
        } else if (dealerPoint == playerPoint) {
            SetStep(STEP_DRAW);
        } else {
            SetStep(STEP_WIN);
        }
    } else if (playerPoint < POINT_MAX) {
        if (dealerPoint < playerPoint || dealerPoint > POINT_MAX) {
            SetStep(STEP_WIN);
        } else if (playerPoint == dealerPoint) {
            SetStep(STEP_DRAW);
        } else {
            SetStep(STEP_LOSE);
        }
    }
}

void BlackJack::StepWin() {
    switch (m_SubStep) {
    case 0:
        m_Timer = 20;
        m_SubStep++;
        m_Prize = (int)(2.0f * m_Bet);
        break;
    case 1:
        if (m_Timer == 0) {
            SetBet(m_Prize);
            SetBetFront(true);
            SetGoldFront(true);
            SetFilter(FILTER_IN);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2:
        if (m_Timer == 0) {
            Snd.BgmEventStart((eBgmReqNo)BGM_WIN, 0, 0);
            SetPlayerPoint(GetPlayerPoint());
            SetDealerPoint(GetDealerPoint());
            SetPlayerHandDisp(HAND_POINT);
            SetDealerHandDisp(IsBust(GetDealerPoint()) ? HAND_BUST : HAND_POINT);
            SetWinMove(MOVE_FADE);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 3:
        if (m_Timer == 0) {
            m_Timer = 300;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 4:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            m_Timer = m_Prize / 10;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 5:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            m_Prize = 0;
            SetBet(0);
            CoreSave.addGold(m_Timer * 10, false);
            m_Timer = 30;
            m_SubStep++;
        } else {
            if (m_Prize != 0) {
                m_Prize -= 10;
                SetBet(m_Prize);
            }
            CoreSave.addGold(10, false);
            m_Timer--;
        }
        break;
    case 6:
        if (m_Timer == 0 || --m_Timer == 0) {
            SetPlayerHandDisp(HAND_NONE);
            SetDealerHandDisp(HAND_NONE);
            SetWinMove(MOVE_AWAY);
            m_Timer = 30;
            m_SubStep++;
        }
        break;
    case 7:
        if (m_Timer == 0) {
            SetFilter(FILTER_AWAY);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 8:
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 9:
        SetStep(STEP_CLEAR_CARD);
        break;
    }
}

void BlackJack::StepLose() {
    switch (m_SubStep) {
    case 0:
        m_Timer = 20;
        m_SubStep++;
        break;
    case 1:
        if (m_Timer == 0) {
            SetBet(0);
            SetFilter(FILTER_IN);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2:
        if (m_Timer == 0) {
            Snd.BgmEventStart((eBgmReqNo)BGM_LOSE, 0, 0);
            SetPlayerPoint(GetPlayerPoint());
            SetPlayerHandDisp(IsBust(GetPlayerPoint()) ? HAND_BUST : HAND_POINT);
            if (!IsBust(GetPlayerPoint())) {
                SetDealerPoint(GetDealerPoint());
                if (IsDealerFiveCard()) {
                    SetDealerHandDisp(HAND_FIVE_CARD);
                } else if (IsDealerBlackJack()) {
                    SetDealerHandDisp(HAND_BLACK_JACK);
                } else {
                    SetDealerHandDisp(HAND_POINT);
                }
            }
            SetLoseMove(MOVE_FADE);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 3:
        if (m_Timer == 0) {
            m_Timer = 300;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 4:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            SetPlayerHandDisp(HAND_NONE);
            SetDealerHandDisp(HAND_NONE);
            SetLoseMove(MOVE_AWAY);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 5:
        if (m_Timer == 0) {
            SetFilter(FILTER_AWAY);
            m_Timer = 20;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 6:
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 7:
        SetStep(STEP_CLEAR_CARD);
        break;
    }
}

void BlackJack::StepDraw() {
    switch (m_SubStep) {
    case 0:
        m_Timer = 20;
        m_SubStep++;
        break;
    case 1:
        if (m_Timer == 0) {
            SetBetFront(true);
            SetGoldFront(true);
            SetFilter(FILTER_IN);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2:
        if (m_Timer == 0) {
            SetPlayerPoint(GetPlayerPoint());
            SetDealerPoint(GetDealerPoint());
            SetPlayerHandDisp(HAND_POINT);
            SetDealerHandDisp(HAND_POINT);
            SetDrawMove(MOVE_FADE);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 3:
        if (m_Timer == 0) {
            m_Timer = 300;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 4:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            m_Timer = m_Bet / 10;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 5:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            m_Bet = 0;
            SetBet(0);
            CoreSave.addGold(m_Timer * 10, false);
            m_Timer = 30;
            m_SubStep++;
        } else {
            if (m_Bet != 0) {
                m_Bet -= 10;
                SetBet(m_Bet);
            }
            CoreSave.addGold(10, false);
            m_Timer--;
        }
        break;
    case 6:
        if (m_Timer == 0) {
            SetPlayerHandDisp(HAND_NONE);
            SetDealerHandDisp(HAND_NONE);
            SetDrawMove(MOVE_AWAY);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 7:
        if (m_Timer == 0) {
            SetFilter(FILTER_AWAY);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 8:
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 9:
        SetStep(STEP_CLEAR_CARD);
        break;
    }
}

void BlackJack::StepBlackJack() {
    switch (m_SubStep) {
    case 0:
        m_Timer = 20;
        m_SubStep++;
        m_Prize = (int)(m_Bet * 4.0f);
        break;
    case 1:
        if (m_Timer == 0) {
            SetBet(m_Prize);
            SetBetFront(true);
            SetGoldFront(true);
            SetFilter(FILTER_IN);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2:
        if (m_Timer == 0) {
            Snd.BgmEventStart((eBgmReqNo)BGM_WIN, 0, 0);
            SetBlackJackMove(MOVE_FADE);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 3:
        if (m_Timer == 0) {
            m_Timer = 300;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 4:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            m_Timer = m_Prize / 10;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 5:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            m_Prize = 0;
            SetBet(0);
            CoreSave.addGold(m_Timer * 10, false);
            m_Timer = 30;
            m_SubStep++;
        } else {
            if (m_Prize != 0) {
                m_Prize -= 10;
                SetBet(m_Prize);
            }
            CoreSave.addGold(10, false);
            m_Timer--;
        }
        break;
    case 6:
        if (m_Timer == 0 || --m_Timer == 0) {
            SetPlayerHandDisp(HAND_NONE);
            SetDealerHandDisp(HAND_NONE);
            SetBlackJackMove(MOVE_AWAY);
            m_Timer = 30;
            m_SubStep++;
        }
        break;
    case 7:
        if (m_Timer == 0) {
            SetFilter(FILTER_AWAY);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 8:
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 9:
        SetStep(STEP_CLEAR_CARD);
        break;
    }
}

void BlackJack::StepFiveCard() {
    switch (m_SubStep) {
    case 0:
        m_Timer = 20;
        m_SubStep++;
        m_Prize = (int)(m_Bet * 6.0f);
        break;
    case 1:
        if (m_Timer == 0) {
            SetBet(m_Prize);
            SetBetFront(true);
            SetGoldFront(true);
            SetFilter(FILTER_IN);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2:
        if (m_Timer == 0) {
            Snd.BgmEventStart((eBgmReqNo)BGM_WIN, 0, 0);
            SetFiveCardMove(MOVE_FADE);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 3:
        if (m_Timer == 0) {
            m_Timer = 300;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 4:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            m_Timer = m_Prize / 10;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 5:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_Timer == 0) {
            m_Prize = 0;
            SetBet(0);
            CoreSave.addGold(m_Timer * 10, false);
            m_Timer = 30;
            m_SubStep++;
        } else {
            if (m_Prize != 0) {
                m_Prize -= 10;
                SetBet(m_Prize);
            }
            CoreSave.addGold(10, false);
            m_Timer--;
        }
        break;
    case 6:
        if (m_Timer == 0 || --m_Timer == 0) {
            SetPlayerHandDisp(HAND_NONE);
            SetDealerHandDisp(HAND_NONE);
            SetFiveCardMove(MOVE_AWAY);
            m_Timer = 30;
            m_SubStep++;
        }
        break;
    case 7:
        if (m_Timer == 0) {
            SetFilter(FILTER_AWAY);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 8:
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 9:
        SetStep(STEP_CLEAR_CARD);
        break;
    }
}

void BlackJack::StepClearCard() {
    switch (m_SubStep) {
    case 0:
        SetBetFront(false);
        SetGoldFront(false);
        m_Bet = 0;
        SetBet(0);
        m_Timer = MOVE_FRAMES;
        Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pPlayerCard[0]->m_pObj, 0, 0, 0, 0);
        m_SubStep++;
        /* fallthrough */
    case 1: {
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        f32 dist = -1.0f;
        for (int i = 0; i < m_PlayerCardNum; i++) {
            m_pPlayerCard[i]->m_pObj->m_pPos->x = rate * dist + PlayerCardPos[i].x;
        }
        for (int i = 0; i < m_DealerCardNum; i++) {
            m_pDealerCard[i]->m_pObj->m_pPos->x = rate * dist + DealerCardPos[i].x;
        }
        if (m_Timer == 0) {
            SetHitMove(MOVE_AWAY);
            SetStandMove(MOVE_AWAY);
            SetDoubleMove(MOVE_AWAY);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case 2:
        if (m_Timer == 0) {
            SetBetMove(MOVE_IN);
            SetMaxBetMove(MOVE_IN);
            SetDealMove(MOVE_IN);
            SetExitMove(MOVE_IN);
            m_Timer = 30;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 3:
        if (m_Timer == 0) {
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 4:
        m_Step = STEP_START;
        m_SubStep = 0;
        break;
    }
}

void BlackJack::StepEnd() {
    if (m_SubStep == 0) {
        getCockpit()->m_PrintData.resetGold();
        bitOn(m_Flag, FLAG_END);
        m_SubStep++;
    }
}

void BlackJack::SetBlackJackCamera(cVec pos, cVec at) {
    CamManager.setSubScrCamera(0);
    m_pCamera = &CamManager.m_SubScrCamera;
    m_pCamera->m_Pos = pos;
    m_pCamera->m_Target = at;
}

void BlackJack::ClearBlackJackCamera() {
    CamManager.setPlCamera(0);
}

void BlackJack::DrawCard(BlackJackCard **ppCard, u16 no) {
    BlackJackCard *pCard[CARD_NUM];
    u32 num = 0;
    for (int i = 0; i < CARD_NUM; i++) {
        if (flagTest(m_Card[i].m_Flag, BlackJackCard::FLAG_IN_PACK)) {
            pCard[num] = &m_Card[i];
            num++;
        }
    }
    if (num != 0) {
        if (no == CARD_RANDOM) {
            *ppCard = pCard[irand() % num];
        } else {
            *ppCard = &m_Card[no];
        }
        bitOff((*ppCard)->m_Flag, BlackJackCard::FLAG_IN_PACK);
    }
}

void BlackJack::ResetCard() {
    for (int i = 0; i < CARD_NUM; i++) {
        m_Card[i].m_Flag = 0;
        bitOn(m_Card[i].m_Flag, BlackJackCard::FLAG_IN_PACK);
        bitOn(m_Card[i].m_Flag, BlackJackCard::FLAG_OPEN);
        m_Card[i].m_pObj->m_pPos->x = 0.0f;
        m_Card[i].m_pObj->m_pPos->y = 0.0f;
        m_Card[i].m_pObj->m_pPos->z = 0.0f;
        m_Card[i].m_pObj->m_Rot.y = 0.0f;
        m_Card[i].m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    for (int i = 0; i < HAND_NUM; i++) {
        m_pPlayerCard[i] = 0;
    }
    for (int i = 0; i < HAND_NUM; i++) {
        m_pDealerCard[i] = 0;
    }
}

int BlackJack::GetPlayerPoint() {
    int point = 0;
    for (int i = 0; i < m_PlayerCardNum; i++) {
        cOmTrump::eNumberId no = m_pPlayerCard[i]->m_pObj->m_NumberId;
        if (no != 0) {
            if (no >= 1 && no <= 9) {
                point += no + 1;
            } else {
                point += 10;
            }
        }
    }
    u16 aceNum = 0;
    for (int i = 0; i < m_PlayerCardNum; i++) {
        if (m_pPlayerCard[i]->m_pObj->m_NumberId == 0) {
            aceNum++;
        }
    }
    while (aceNum != 0) {
        aceNum--;
        if (aceNum != 0) {
            point += 1;
        } else if (point + 11 < POINT_BUST) {
            point += 11;
        } else {
            point += 1;
        }
    }
    return point;
}

int BlackJack::GetDealerPoint() {
    int point = 0;
    for (int i = 0; i < m_DealerCardNum; i++) {
        cOmTrump::eNumberId no = m_pDealerCard[i]->m_pObj->m_NumberId;
        if (no != 0) {
            if (no >= 1 && no <= 9) {
                point += no + 1;
            } else {
                point += 10;
            }
        }
    }
    u16 aceNum = 0;
    for (int i = 0; i < m_DealerCardNum; i++) {
        if (m_pDealerCard[i]->m_pObj->m_NumberId == 0) {
            aceNum++;
        }
    }
    while (aceNum != 0) {
        aceNum--;
        if (aceNum != 0) {
            point += 1;
        } else if (point + 11 < POINT_BUST) {
            point += 11;
        } else {
            point += 1;
        }
    }
    return point;
}

bool BlackJack::IsPlayerBlackJack() {
    if (m_PlayerCardNum != 2) {
        return false;
    }
    cOmTrump::eNumberId no0 = m_pPlayerCard[0]->m_pObj->m_NumberId;
    cOmTrump::eNumberId no1 = m_pPlayerCard[1]->m_pObj->m_NumberId;
    if ((no0 == 0 && (no1 >= 9 && no1 <= 12)) || (no1 == 0 && (no0 >= 9 && no0 <= 12))) {
        return true;
    }
    return false;
}

bool BlackJack::IsDealerBlackJack() {
    if (m_DealerCardNum != 2) {
        return false;
    }
    cOmTrump::eNumberId no0 = m_pDealerCard[0]->m_pObj->m_NumberId;
    cOmTrump::eNumberId no1 = m_pDealerCard[1]->m_pObj->m_NumberId;
    if ((no0 == 0 && (no1 >= 9 && no1 <= 12)) || (no1 == 0 && (no0 >= 9 && no0 <= 12))) {
        return true;
    }
    return false;
}

bool BlackJack::IsPlayerFiveCard() {
    if (m_PlayerCardNum != HAND_NUM) {
        return false;
    }
    return GetPlayerPoint() < POINT_BUST;
}

bool BlackJack::IsDealerFiveCard() {
    if (m_DealerCardNum != HAND_NUM) {
        return false;
    }
    return GetDealerPoint() < POINT_BUST;
}

void BlackJack::SetPlayerHandDisp(u8 hand) {
    SetPlayerPointDisp(false);
    SetPlayerBustDisp(false);
    SetPlayerBlackJackDisp(false);
    SetPlayerFiveCardDisp(false);
    switch (hand) {
    case HAND_NONE:
        break;
    case HAND_POINT:
        SetPlayerPointDisp(true);
        break;
    case HAND_BUST:
        SetPlayerBustDisp(true);
        break;
    case HAND_BLACK_JACK:
        SetPlayerBlackJackDisp(true);
        break;
    case HAND_FIVE_CARD:
        SetPlayerFiveCardDisp(true);
        break;
    }
}

void BlackJack::SetDealerHandDisp(u8 hand) {
    SetDealerPointDisp(false);
    SetDealerBustDisp(false);
    SetDealerBlackJackDisp(false);
    SetDealerFiveCardDisp(false);
    switch (hand) {
    case HAND_NONE:
        break;
    case HAND_POINT:
        SetDealerPointDisp(true);
        break;
    case HAND_BUST:
        SetDealerBustDisp(true);
        break;
    case HAND_BLACK_JACK:
        SetDealerBlackJackDisp(true);
        break;
    case HAND_FIVE_CARD:
        SetDealerFiveCardDisp(true);
        break;
    }
}

void BlackJack::TestMain() {
}
