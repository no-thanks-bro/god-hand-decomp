#include <new>
#include "Slot2.h"
#include "bit.h"
#include "cActionButton.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cSceAtManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "classFADE.h"
#include "espSys.h"
#include "moji.h"
#include "pad.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"

Slot2::Slot2() : m_Flag(0) {
    m_AtNo = 0xFFFF;
    m_TestPatt = 0;
    m_pCamera = 0;
}

void Slot2::Initialize(u16 atNo, objScroll *reelL, SlotReelBase::ePattId *pPattL, objScroll *reelS, SlotReelBase::ePattId *pPattS, objScroll *reelR,
                       SlotReelBase::ePattId *pPattR, u16 pattNum, objScroll *stick) {
    if (reelL && reelS && reelR && pPattL && pPattS && pPattR && stick && pattNum <= SlotReelBase::PATT_MAX) {
        m_Reel[REEL_L].initialize(reelL, pPattL, pattNum);
        m_Reel[REEL_S].initialize(reelS, pPattS, pattNum);
        m_Reel[REEL_R].initialize(reelR, pPattR, pattNum);
        m_Stick.initialize(stick);
        m_AtNo = atNo;
        setDisp(false);
        m_777Blink = 0;
        m_BarBlink = 0;
        m_TreasureBlink = 0;
        m_PrizeBlink = 0;
        m_LineBlink = 0;
        m_Line = 0;
    }
}

void Slot2::SetActBtn() {
    g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_SLOT_MACHINE, ACT_BTN_TYPE_0, (void *)startTask, this, ACT_FUNC_CALL);
}

int Slot2::startTask(Slot2 *pSlot) {
    g_SceAt.SetDisable(pSlot->m_AtNo);
    return g_Sce->taskExec((void *)mainTask, pSlot, -1);
}

void Slot2::mainTask(Slot2 *pSlot) {
    g_Sce->startSoftEvent(SOFT_EVENT_0);
    bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_KEY);
    Snd.BattleBgmAllPause(20.0f);
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    while (!Fade.isEnd()) {
        g_Sce->sleep(1);
    }
    Snd.BgmEventStart(BGM_REQ_SLOT, 0, 0);
    Sys.m_FrameRate = 1;
    pSlot->m_Flag = 0;
    pSlot->setStep(STEP_BET);
    pSlot->m_BetNum = 0;
    pSlot->set777(false, false);
    pSlot->setBar(false, false);
    pSlot->setTreasure(false, false);
    pSlot->setPrize(false, false);
    pSlot->m_Id.initialize((eIdNo)SlotId::ID_SLOT2);
    pSlot->m_Id.setGold(CoreSave.getGold());
    pSlot->setDisp(true);
    pSlot->setCamera(cVec(1.5f, 113.59f, 505.7248f), cVec(1.5f, 113.59f, 94.0056f));
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    while (1) {
        if (Fade.isEnd()) {
            Fade.kill();
            break;
        }
        pSlot->m_Id.move();
        pSlot->m_Id.trans();
        g_Sce->sleep(1);
    }
    while (!bitTest(pSlot->m_Flag, FLAG_END)) {
        pSlot->move();
        g_Sce->sleep(1);
    }
    Snd.BgmEventFade(BGM_REQ_SLOT, 15.0f, 0.0f, -1.0f);
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    while (!Fade.isEnd()) {
        pSlot->m_Id.move();
        pSlot->m_Id.trans();
        g_Sce->sleep(1);
    }
    Sys.m_FrameRate = 2;
    Snd.BattleBgmAllPauseOff(20.0f);
    pSlot->m_Id.release();
    CoreSave.initAddGold();
    pSlot->setDisp(false);
    pSlot->resetCamera();
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    g_Sce->sleep(15);
    Fade.kill();
    g_SceAt.SetEnable(pSlot->m_AtNo);
    g_Sce->endSoftEvent();
    g_Sce->exit();
}

static void (Slot2::*StepFunc[Slot2::STEP_NUM])() = {
    &Slot2::moveBet,
    &Slot2::moveStart,
    &Slot2::moveRot,
    &Slot2::movePrize,
    &Slot2::moveEnd
};

void Slot2::move() {
    (this->*StepFunc[m_Step])();
    move777();
    moveBar();
    moveTreasure();
    movePrizeLight();
    moveLine();
    m_Stick.move();
    m_Reel[REEL_L].move();
    m_Reel[REEL_S].move();
    m_Reel[REEL_R].move();
    m_Id.setGold(CoreSave.getGold());
    m_Id.move();
    m_Id.trans();
    if (Sys.m_Flag58c[0] & cSys::MASK58C_TEST) {
        moveTestMenu();
    }
}

void Slot2::moveBet() {
    switch (m_SubStep) {
    case BET_INIT:
        m_Id.setPayout777(m_Payout[PAYOUT_777]);
        m_Id.setPayoutBar(m_Payout[PAYOUT_BAR]);
        m_Id.setPayoutBelze(m_Payout[PAYOUT_BELZE]);
        m_Id.setPayoutShannon(m_Payout[PAYOUT_SHANNON]);
        m_Id.setPayoutElvis(m_Payout[PAYOUT_ELVIS]);
        m_Id.setPayoutZako(m_Payout[PAYOUT_ZAKO]);
        m_BetNum = 0;
        setLine(false, false);
        dispBet();
        set777(false, false);
        setBar(false, false);
        setTreasure(false, false);
        setPrize(false, false);
        m_Reel[REEL_L].setStep(SlotReelBase::STEP_INIT);
        m_Reel[REEL_S].setStep(SlotReelBase::STEP_INIT);
        m_Reel[REEL_R].setStep(SlotReelBase::STEP_INIT);
        m_SubStep++;
    case BET_WAIT:
        if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_TEST) && (Sys.m_Key.m_Onon & KEY_TEST_GOLD)) {
            CoreSave.addGold(TEST_GOLD, false);
        }
        if (bitTest(m_Reel[REEL_L].m_Flag, SlotReelBase::FLAG_READY) && bitTest(m_Reel[REEL_S].m_Flag, SlotReelBase::FLAG_READY) &&
            bitTest(m_Reel[REEL_R].m_Flag, SlotReelBase::FLAG_READY)) {
            if (m_BetNum == 0 && (Sys.m_Key.m_Push & KEY_SLOT2_CANCEL)) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
                setStep(STEP_END);
            } else if (Sys.m_Key.m_Push & KEY_SLOT_BET) {
                if (m_BetNum < BET_MAX) {
                    if (CoreSave.getGold() >= m_Payout[PAYOUT_PRICE]) {
                        m_BetNum++;
                        CoreSave.subGold(m_Payout[PAYOUT_PRICE]);
                        dispBet();
                        Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
                    }
                }
            } else if (Sys.m_Key.m_Push & KEY_SLOT2_CANCEL) {
                if (m_BetNum != 0) {
                    m_BetNum--;
                    CoreSave.addGold(m_Payout[PAYOUT_PRICE], false);
                    dispBet();
                    Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
                }
            } else if (m_BetNum != 0 && (Sys.m_Key.m_Push & KEY_SLOT2_START)) {
                setStep(STEP_START);
            } else if (Sys.m_Key.m_Push & KEY_SLOT_HELP) {
                m_Id.setLight(SlotId::LIGHT_ON);
                m_Timer = 15;
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                m_SubStep++;
            }
        }
        break;
    case BET_HELP_OPEN:
        if (countDown()) {
            m_Id.setBonusDisp(true);
            m_Timer = 10;
            m_SubStep++;
        }
        break;
    case BET_HELP:
        if (countDown() && (Sys.m_Key.m_Push & KEY_SLOT_HELP_CLOSE)) {
            m_Id.setBonusDisp(false);
            m_Id.setLight(SlotId::LIGHT_FADE);
            m_Timer = 10;
            m_SubStep++;
        }
        break;
    case BET_HELP_CLOSE:
        if (countDown()) {
            m_SubStep = BET_WAIT;
        }
        break;
    }
}

void Slot2::moveStart() {
    switch (m_SubStep) {
    case START_INIT:
        m_Stick.setStep(SlotStick::STEP_DOWN);
        m_SubStep++;
    case START_REEL_L:
        if (bitTest(m_Stick.m_Flag, SlotStick::FLAG_DOWN)) {
            cVec pos;
            m_Reel[REEL_L].getPos(pos);
            m_RotSe = Snd.SeCall(SE_BLK_ROOM, SE_ROT, pos.v, 0, 0);
            if (bitTest(m_Reel[REEL_L].m_Flag, SlotReelBase::FLAG_READY)) {
                m_Reel[REEL_L].setStep(SlotReelBase::STEP_START);
            }
            m_Timer = 5;
            m_SubStep++;
        }
        break;
    case START_REEL_S:
        if (countDown()) {
            SlotReelBase *pReel = &m_Reel[REEL_S];
            if (bitTest(m_Reel[REEL_S].m_Flag, SlotReelBase::FLAG_READY)) {
                pReel->setStep(SlotReelBase::STEP_START);
            }
            m_Timer = 5;
            m_SubStep++;
        }
        break;
    case START_REEL_R:
        if (countDown()) {
            SlotReelBase *pReel = &m_Reel[REEL_R];
            if (bitTest(m_Reel[REEL_R].m_Flag, SlotReelBase::FLAG_READY)) {
                pReel->setStep(SlotReelBase::STEP_START);
            }
            m_SubStep++;
        }
        break;
    case START_WAIT:
        if (bitTest(m_Reel[REEL_L].m_Flag, SlotReelBase::FLAG_ROT) && bitTest(m_Reel[REEL_S].m_Flag, SlotReelBase::FLAG_ROT) &&
            bitTest(m_Reel[REEL_R].m_Flag, SlotReelBase::FLAG_ROT)) {
            setStep(STEP_ROT);
        }
        break;
    }
}

void Slot2::moveRot() {
    switch (m_SubStep) {
    case ROT_INIT: {
        int rates[] = {m_Payout[PAYOUT_RATE_777], m_Payout[PAYOUT_RATE_TREASURE], m_Payout[PAYOUT_RATE_BAR], m_Payout[PAYOUT_RATE_OTHER]};
        SlotReelBase::ePattId patts[] = {SlotReelBase::PATT_777,     SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_BAR, SlotReelBase::PATT_BELZE,
                                         SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_ELVIS,    SlotReelBase::PATT_ZAKO};
        m_NextPatt = SlotReelBase::PATT_ANY;
        for (int i = 0; i < sizeof(rates) / sizeof(rates[0]); i++) {
            if ((int)frand(0.0f, rates[i]) == 0) {
                if (i < 3) {
                    m_NextPatt = patts[i];
                } else {
                    m_NextPatt = patts[(irand() & 3) + 3];
                }
                m_Line = irand() % LINE_NUM;
                break;
            }
        }
        m_Timer = 60;
        m_SubStep++;
    }
    case ROT_STOP_L:
        if (countDown()) {
            if (isDrawn()) {
                switch (m_Line) {
                case LINE_NOW:
                    m_Reel[REEL_L].setStop(m_NextPatt, SlotReelBase::ROW_NOW);
                    break;
                case LINE_NEXT:
                    m_Reel[REEL_L].setStop(m_NextPatt, SlotReelBase::ROW_NEXT);
                    break;
                case LINE_LAST:
                    m_Reel[REEL_L].setStop(m_NextPatt, SlotReelBase::ROW_LAST);
                    break;
                case LINE_NEXT_LAST:
                    m_Reel[REEL_L].setStop(m_NextPatt, SlotReelBase::ROW_NEXT);
                    break;
                case LINE_LAST_NEXT:
                    m_Reel[REEL_L].setStop(m_NextPatt, SlotReelBase::ROW_LAST);
                    break;
                }
            }
            SlotReelBase *pReel = &m_Reel[REEL_L];
            if (bitTest(m_Reel[REEL_L].m_Flag, SlotReelBase::FLAG_ROT)) {
                pReel->setStep(SlotReelBase::STEP_STOP);
            }
            m_Timer = 60;
            m_SubStep++;
        }
        break;
    case ROT_STOP_S:
        if (countDown()) {
            if (isDrawn()) {
                switch (m_Line) {
                case LINE_NOW:
                    m_Reel[REEL_S].setStop(m_NextPatt, SlotReelBase::ROW_NOW);
                    break;
                case LINE_NEXT:
                    m_Reel[REEL_S].setStop(m_NextPatt, SlotReelBase::ROW_NEXT);
                    break;
                case LINE_LAST:
                    m_Reel[REEL_S].setStop(m_NextPatt, SlotReelBase::ROW_LAST);
                    break;
                case LINE_NEXT_LAST:
                    m_Reel[REEL_S].setStop(m_NextPatt, SlotReelBase::ROW_NOW);
                    break;
                case LINE_LAST_NEXT:
                    m_Reel[REEL_S].setStop(m_NextPatt, SlotReelBase::ROW_NOW);
                    break;
                }
            }
            SlotReelBase *pReel = &m_Reel[REEL_S];
            if (bitTest(m_Reel[REEL_S].m_Flag, SlotReelBase::FLAG_ROT)) {
                pReel->setStep(SlotReelBase::STEP_STOP);
            }
            m_Timer = 60;
            m_SubStep++;
        }
        break;
    case ROT_STOP_R:
        if (countDown()) {
            if (isDrawn()) {
                switch (m_Line) {
                case LINE_NOW:
                    m_Reel[REEL_R].setStop(m_NextPatt, SlotReelBase::ROW_NOW);
                    break;
                case LINE_NEXT:
                    m_Reel[REEL_R].setStop(m_NextPatt, SlotReelBase::ROW_NEXT);
                    break;
                case LINE_LAST:
                    m_Reel[REEL_R].setStop(m_NextPatt, SlotReelBase::ROW_LAST);
                    break;
                case LINE_NEXT_LAST:
                    m_Reel[REEL_R].setStop(m_NextPatt, SlotReelBase::ROW_LAST);
                    break;
                case LINE_LAST_NEXT:
                    m_Reel[REEL_R].setStop(m_NextPatt, SlotReelBase::ROW_NEXT);
                    break;
                }
            } else {
                m_Reel[REEL_R].m_NgPatt[0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT];
                m_Reel[REEL_R].m_NgPatt[1] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                m_Reel[REEL_R].m_NgPatt[2] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST];
            }
            SlotReelBase *pReel = &m_Reel[REEL_R];
            if (bitTest(m_Reel[REEL_R].m_Flag, SlotReelBase::FLAG_ROT)) {
                pReel->setStep(SlotReelBase::STEP_STOP);
            }
            m_SubStep++;
        }
        break;
    case ROT_WAIT:
        if (bitTest(m_Reel[REEL_L].m_Flag, SlotReelBase::FLAG_STOP) && bitTest(m_Reel[REEL_S].m_Flag, SlotReelBase::FLAG_STOP) &&
            bitTest(m_Reel[REEL_R].m_Flag, SlotReelBase::FLAG_STOP)) {
            Snd.SeStop((eSndId)m_RotSe);
            m_SubStep++;
        }
        break;
    case ROT_END:
        setStep(STEP_PRIZE);
        break;
    }
}

static void (Slot2::*PrizeFunc[Slot2::PRIZE_NUM])() = {
    &Slot2::movePrizeCheck,
    &Slot2::movePrize777,
    &Slot2::movePrizeTreasure,
    &Slot2::movePrizeBar,
    &Slot2::movePrizeSmall,
    &Slot2::movePrizeNone
};

void Slot2::movePrize() {
    (this->*PrizeFunc[m_SubStep])();
}

void Slot2::movePrizeCheck() {
    SlotReelBase::ePattId hit[HIT_NUM][REEL_NUM] = {
        {SlotReelBase::PATT_777, SlotReelBase::PATT_777, SlotReelBase::PATT_777},
        {SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_TREASURE},
        {SlotReelBase::PATT_BAR, SlotReelBase::PATT_BAR, SlotReelBase::PATT_BAR},
        {SlotReelBase::PATT_BELZE, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_BELZE},
        {SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_SHANNON},
        {SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_ELVIS},
        {SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_ZAKO}
    };
    int i;
    switch (m_BetNum) {
    case 3:
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_NextPatt == hit[i][0] && m_Reel[REEL_S].m_NowPatt == hit[i][1] && m_Reel[REEL_R].m_LastPatt == hit[i][2]) {
                switch (i) {
                case 0:
                    setStep(STEP_PRIZE, PRIZE_777);
                    break;
                case 1:
                    setStep(STEP_PRIZE, PRIZE_TREASURE);
                    break;
                case 2:
                    setStep(STEP_PRIZE, PRIZE_BAR);
                    break;
                default:
                    setStep(STEP_PRIZE, PRIZE_SMALL);
                    break;
                }
                return;
            }
        }
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_LastPatt == hit[i][0] && m_Reel[REEL_S].m_NowPatt == hit[i][1] && m_Reel[REEL_R].m_NextPatt == hit[i][2]) {
                switch (i) {
                case 0:
                    setStep(STEP_PRIZE, PRIZE_777);
                    break;
                case 1:
                    setStep(STEP_PRIZE, PRIZE_TREASURE);
                    break;
                case 2:
                    setStep(STEP_PRIZE, PRIZE_BAR);
                    break;
                default:
                    setStep(STEP_PRIZE, PRIZE_SMALL);
                    break;
                }
                return;
            }
        }
    case 2:
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_NextPatt == hit[i][0] && m_Reel[REEL_S].m_NextPatt == hit[i][1] && m_Reel[REEL_R].m_NextPatt == hit[i][2]) {
                switch (i) {
                case 0:
                    setStep(STEP_PRIZE, PRIZE_777);
                    break;
                case 1:
                    setStep(STEP_PRIZE, PRIZE_TREASURE);
                    break;
                case 2:
                    setStep(STEP_PRIZE, PRIZE_BAR);
                    break;
                default:
                    setStep(STEP_PRIZE, PRIZE_SMALL);
                    break;
                }
                return;
            }
        }
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_LastPatt == hit[i][0] && m_Reel[REEL_S].m_LastPatt == hit[i][1] && m_Reel[REEL_R].m_LastPatt == hit[i][2]) {
                switch (i) {
                case 0:
                    setStep(STEP_PRIZE, PRIZE_777);
                    break;
                case 1:
                    setStep(STEP_PRIZE, PRIZE_TREASURE);
                    break;
                case 2:
                    setStep(STEP_PRIZE, PRIZE_BAR);
                    break;
                default:
                    setStep(STEP_PRIZE, PRIZE_SMALL);
                    break;
                }
                return;
            }
        }
    case 1:
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_NowPatt == hit[i][0] && m_Reel[REEL_S].m_NowPatt == hit[i][1] && m_Reel[REEL_R].m_NowPatt == hit[i][2]) {
                switch (i) {
                case 0:
                    setStep(STEP_PRIZE, PRIZE_777);
                    break;
                case 1:
                    setStep(STEP_PRIZE, PRIZE_TREASURE);
                    break;
                case 2:
                    setStep(STEP_PRIZE, PRIZE_BAR);
                    break;
                default:
                    setStep(STEP_PRIZE, PRIZE_SMALL);
                    break;
                }
                return;
            }
        }
    }
    setStep(STEP_PRIZE, PRIZE_NONE);
}

void Slot2::movePrize777() {
    switch (m_SubStep2) {
    case PAY_INIT:
        SetEffect(eEffDataType_Room, eEffId_1, 0, 0, -1, EFF_OWNER_SAME);
        setLine(true, true);
        set777(true, true);
        m_Timer = 60;
        m_SubStep2++;
        break;
    case PAY_START:
        if (countDown()) {
            Snd.BgmEventStart(BGM_REQ_SLOT_WIN, 0, 0);
            m_AddGold = PAY_GOLD_LARGE;
            m_AddNum = m_Payout[PAYOUT_777] / PAY_GOLD_LARGE;
            cVec pos;
            m_Reel[REEL_L].getPos(pos);
            m_PrizeSe = Snd.SeCall(SE_BLK_ROOM, SE_PRIZE, pos.v, 0, 0);
            m_SubStep2++;
        }
        break;
    case PAY_MOVE:
        if (m_AddNum == 0 || CoreSave.isGoldMax() || (Sys.m_Key.m_Onon & KEY_SLOT_ANY)) {
            Snd.SeStop((eSndId)m_PrizeSe);
            CoreSave.addGold(m_AddGold * m_AddNum, false);
            setLine(false, false);
            set777(false, false);
            m_SubStep2++;
        } else {
            CoreSave.addGold(m_AddGold, false);
            m_AddNum--;
        }
        break;
    case PAY_END:
        setStep(STEP_BET);
        break;
    }
}

void Slot2::movePrizeTreasure() {
    switch (m_SubStep2) {
    case TICKET_INIT:
        m_Timer = 120;
        m_SubStep2++;
        break;
    case TICKET_START:
        SetEffect(eEffDataType_Room, eEffId_2, 0, 0, -1, EFF_OWNER_SAME);
        setLine(true, true);
        setTreasure(true, true);
        Snd.BgmEventStart(BGM_REQ_SLOT_WIN, 0, 0);
        m_SubStep2++;
        break;
    case TICKET_ADD:
        if (countDown()) {
            if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_CASINO_TICKET)) {
                CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_CASINO_TICKET;
                if (Sys.m_Language == cSys::LANGUAGE_JP || Sys.m_RoomNo == 5) {
                    m_Id.setMess(SlotId::MESS_TICKET, true);
                } else if (Sys.m_RoomNo == 6) {
                    m_Id.setMess(SlotId::MESS_TICKET, true);
                }
                m_SubStep2++;
            } else {
                m_SubStep2 = TICKET_CHECK_MAX;
            }
            CoreSave.addCasinoTicket(1);
            Cockpit->m_Item.setTicketNum(CoreSave.getCasinoTicketNum());
            setLine(false, false);
            setTreasure(false, false);
        }
        break;
    case TICKET_MESS:
        if (Sys.m_Key.m_Push & KEY_SLOT_ANY) {
            m_Timer = 30;
            if (Sys.m_Language == cSys::LANGUAGE_JP || Sys.m_RoomNo == 5) {
                m_Id.setMess(SlotId::MESS_TICKET, false);
            } else if (Sys.m_RoomNo == 6) {
                m_Id.setMess(SlotId::MESS_TICKET, false);
            }
            m_SubStep2++;
        }
        break;
    case TICKET_CHECK_MAX:
        if (CoreSave.getCasinoTicketNum() >= TICKET_MAX) {
            if (countDown()) {
                if (Sys.m_Language == cSys::LANGUAGE_JP || Sys.m_RoomNo == 5) {
                    m_Id.setMess(SlotId::MESS_TICKET_MAX_R005, true);
                } else if (Sys.m_RoomNo == 6) {
                    m_Id.setMess(SlotId::MESS_TICKET_MAX, true);
                }
                m_SubStep2++;
            }
        } else {
            m_SubStep2 = TICKET_END;
        }
        break;
    case TICKET_MAX_MESS:
        if (Sys.m_Key.m_Push & KEY_SLOT_ANY) {
            if (Sys.m_Language == cSys::LANGUAGE_JP || Sys.m_RoomNo == 5) {
                m_Id.setMess(SlotId::MESS_TICKET_MAX_R005, false);
            } else if (Sys.m_RoomNo == 6) {
                m_Id.setMess(SlotId::MESS_TICKET_MAX, false);
            }
            m_SubStep2++;
        }
        break;
    case TICKET_END:
        setStep(STEP_BET);
        break;
    }
}

void Slot2::movePrizeBar() {
    switch (m_SubStep2) {
    case PAY_INIT:
        SetEffect(eEffDataType_Room, eEffId_2, 0, 0, -1, EFF_OWNER_SAME);
        setLine(true, true);
        setBar(true, true);
        m_Timer = 60;
        m_SubStep2++;
        break;
    case PAY_START:
        if (countDown()) {
            Snd.BgmEventStart(BGM_REQ_SLOT_BAR, 0, 0);
            m_AddGold = PAY_GOLD_LARGE;
            m_AddNum = m_Payout[PAYOUT_BAR] / PAY_GOLD_LARGE;
            cVec pos;
            m_Reel[REEL_L].getPos(pos);
            m_PrizeSe = Snd.SeCall(SE_BLK_ROOM, SE_PRIZE, pos.v, 0, 0);
            m_SubStep2++;
        }
        break;
    case PAY_MOVE:
        if (m_AddNum == 0 || CoreSave.isGoldMax() || (Sys.m_Key.m_Onon & KEY_SLOT_ANY)) {
            Snd.SeStop((eSndId)m_PrizeSe);
            CoreSave.addGold(m_AddGold * m_AddNum, false);
            setLine(false, false);
            setBar(false, false);
            m_SubStep2++;
        } else {
            CoreSave.addGold(m_AddGold, false);
            m_AddNum--;
        }
        break;
    case PAY_END:
        setStep(STEP_BET);
        break;
    }
}

void Slot2::movePrizeSmall() {
    switch (m_SubStep2) {
    case PAY_INIT:
        setLine(true, true);
        setPrize(true, true);
        m_Timer = 60;
        m_SubStep2++;
        break;
    case PAY_START:
        if (countDown()) {
            if (m_NextPatt == SlotReelBase::PATT_BELZE) {
                m_AddGold = PAY_GOLD_SMALL;
                m_AddNum = m_Payout[PAYOUT_BELZE] / PAY_GOLD_SMALL;
            } else if (m_NextPatt == SlotReelBase::PATT_SHANNON) {
                m_AddGold = PAY_GOLD_SMALL;
                m_AddNum = m_Payout[PAYOUT_SHANNON] / PAY_GOLD_SMALL;
            } else if (m_NextPatt == SlotReelBase::PATT_ELVIS) {
                m_AddGold = PAY_GOLD_SMALL;
                m_AddNum = m_Payout[PAYOUT_ELVIS] / PAY_GOLD_SMALL;
            } else if (m_NextPatt == SlotReelBase::PATT_ZAKO) {
                m_AddGold = PAY_GOLD_SMALL;
                m_AddNum = m_Payout[PAYOUT_ZAKO] / PAY_GOLD_SMALL;
            }
            cVec pos;
            m_Reel[REEL_L].getPos(pos);
            m_PrizeSe = Snd.SeCall(SE_BLK_ROOM, SE_PRIZE, pos.v, 0, 0);
            m_SubStep2++;
        }
        break;
    case PAY_MOVE:
        if (m_AddNum == 0 || CoreSave.isGoldMax() || (Sys.m_Key.m_Onon & KEY_SLOT_ANY)) {
            Snd.SeStop((eSndId)m_PrizeSe);
            CoreSave.addGold(m_AddGold * m_AddNum, false);
            setLine(false, false);
            setPrize(false, false);
            m_SubStep2++;
        } else {
            CoreSave.addGold(m_AddGold, false);
            m_AddNum--;
        }
        break;
    case PAY_END:
        setStep(STEP_BET);
        break;
    }
}

void Slot2::movePrizeNone() {
    switch (m_SubStep2) {
    case 0:
        m_SubStep2 = 1;
        break;
    case 1:
        m_SubStep2 = 2;
        break;
    case 2:
        setStep(STEP_BET);
        break;
    }
}

void Slot2::moveEnd() {
    switch (m_SubStep) {
    case END_INIT:
        Cockpit->m_PrintData.resetGold();
        m_SubStep++;
    case END_WAIT:
        bitOn(m_Flag, FLAG_END);
        break;
    }
}

void Slot2::SetSlotLayer(int *layer) {
    for (int i = 0; i < LAYER_NUM; i++) {
        m_Layer[i] = layer[i];
    }
}

void Slot2::setDisp(int isPlay) {
    clearDisp();
    if (isPlay) {
        displayScrollLayer(m_Layer[LAYER_ON], true);
        displayScrollLayer(m_Layer[LAYER_ON + 2], true);
        displayScrollLayer(m_Layer[LAYER_ON + 3], true);
        displayScrollLayer(m_Layer[LAYER_ON + 4], true);
    } else {
        displayScrollLayer(m_Layer[LAYER_OFF], true);
    }
}

void Slot2::clearDisp() {
    for (int i = 0; i < LAYER_NUM; i++) {
        displayScrollLayer(m_Layer[i], false);
    }
}

void Slot2::setCamera(const cVec &pos, const cVec &target) {
    CamManager.setSubScrCamera(0);
    m_pCamera = &CamManager.m_SubScrCamera;
    m_pCamera->m_Pos = pos;
    m_pCamera->m_Target = target;
}

void Slot2::resetCamera() {
    CamManager.setPlCamera(0);
}

void Slot2::moveTestMenu() {
    if (Sys.m_Key.m_Onon & KEY_LIST_LEFT) {
        if (--m_TestPatt < 0) {
            m_TestPatt = TEST_PATT_NUM - 1;
        }
    } else if (Sys.m_Key.m_Onon & KEY_LIST_RIGHT) {
        if (++m_TestPatt >= TEST_PATT_NUM) {
            m_TestPatt = 0;
        }
    }
    char *names[TEST_PATT_NUM] = {"OFF", "777", "TREASURE_BOX", "BAR", "BELZE", "SHANNON", "ELVIS", "LITTLE_ZAKO"};
    printf(8, 16, 32, 32, 0, 0, "ATARI:%s", names[m_TestPatt]);
}

void Slot2::dispBet() {
    switch (m_BetNum) {
    case 0:
        displayScrollLayer(m_Layer[LAYER_LINE_NOW], false);
        displayScrollLayer(m_Layer[LAYER_LINE_NEXT], false);
        displayScrollLayer(m_Layer[LAYER_LINE_LAST], false);
        displayScrollLayer(m_Layer[LAYER_LINE_NEXT_LAST], false);
        displayScrollLayer(m_Layer[LAYER_LINE_LAST_NEXT], false);
        break;
    case 1:
        displayScrollLayer(m_Layer[LAYER_LINE_NOW], true);
        displayScrollLayer(m_Layer[LAYER_LINE_NEXT], false);
        displayScrollLayer(m_Layer[LAYER_LINE_LAST], false);
        displayScrollLayer(m_Layer[LAYER_LINE_NEXT_LAST], false);
        displayScrollLayer(m_Layer[LAYER_LINE_LAST_NEXT], false);
        break;
    case 2:
        displayScrollLayer(m_Layer[LAYER_LINE_NOW], true);
        displayScrollLayer(m_Layer[LAYER_LINE_NEXT], true);
        displayScrollLayer(m_Layer[LAYER_LINE_LAST], true);
        displayScrollLayer(m_Layer[LAYER_LINE_NEXT_LAST], false);
        displayScrollLayer(m_Layer[LAYER_LINE_LAST_NEXT], false);
        break;
    case 3:
        displayScrollLayer(m_Layer[LAYER_LINE_NOW], true);
        displayScrollLayer(m_Layer[LAYER_LINE_NEXT], true);
        displayScrollLayer(m_Layer[LAYER_LINE_LAST], true);
        displayScrollLayer(m_Layer[LAYER_LINE_NEXT_LAST], true);
        displayScrollLayer(m_Layer[LAYER_LINE_LAST_NEXT], true);
        break;
    }
}

void Slot2::set777(bool isDisp, bool isBlink) {
    m_777Blink = 0;
    if (isBlink) {
        m_777Blink = BLINK_MOVE;
    }
    if (isDisp) {
        m_777Blink |= BLINK_DISP;
        displayScrollLayer(m_Layer[LAYER_PRIZE], true);
        displayScrollLayer(m_Layer[LAYER_777], true);
    } else {
        displayScrollLayer(m_Layer[LAYER_PRIZE], false);
        displayScrollLayer(m_Layer[LAYER_777], false);
    }
}

void Slot2::move777() {
    if (m_777Blink & BLINK_MOVE) {
        m_777Blink++;
        if ((m_777Blink & BLINK_COUNT) >= BLINK_TIME) {
            u16 blink = ~m_777Blink & BLINK_DISP;
            blink |= BLINK_MOVE;
            m_777Blink = blink;
            if (m_777Blink & BLINK_DISP) {
                displayScrollLayer(m_Layer[LAYER_PRIZE], true);
                displayScrollLayer(m_Layer[LAYER_777], true);
            } else {
                displayScrollLayer(m_Layer[LAYER_PRIZE], false);
                displayScrollLayer(m_Layer[LAYER_777], false);
            }
        }
    }
}

void Slot2::setBar(bool isDisp, bool isBlink) {
    m_BarBlink = 0;
    if (isBlink) {
        m_BarBlink = BLINK_MOVE;
    }
    if (isDisp) {
        m_BarBlink |= BLINK_DISP;
        displayScrollLayer(m_Layer[LAYER_PRIZE], true);
    } else {
        displayScrollLayer(m_Layer[LAYER_PRIZE], false);
    }
}

void Slot2::moveBar() {
    if (m_BarBlink & BLINK_MOVE) {
        m_BarBlink++;
        if ((m_BarBlink & BLINK_COUNT) >= BLINK_TIME) {
            u16 blink = ~m_BarBlink & BLINK_DISP;
            blink |= BLINK_MOVE;
            m_BarBlink = blink;
            if (m_BarBlink & BLINK_DISP) {
                displayScrollLayer(m_Layer[LAYER_PRIZE], true);
            } else {
                displayScrollLayer(m_Layer[LAYER_PRIZE], false);
            }
        }
    }
}

void Slot2::setTreasure(bool isDisp, bool isBlink) {
    m_TreasureBlink = 0;
    if (isBlink) {
        m_TreasureBlink = BLINK_MOVE;
    }
    if (isDisp) {
        m_TreasureBlink |= BLINK_DISP;
        displayScrollLayer(m_Layer[LAYER_PRIZE], true);
    } else {
        displayScrollLayer(m_Layer[LAYER_PRIZE], false);
    }
}

void Slot2::moveTreasure() {
    if (m_TreasureBlink & BLINK_MOVE) {
        m_TreasureBlink++;
        if ((m_TreasureBlink & BLINK_COUNT) >= BLINK_TIME) {
            u16 blink = ~m_TreasureBlink & BLINK_DISP;
            blink |= BLINK_MOVE;
            m_TreasureBlink = blink;
            if (m_TreasureBlink & BLINK_DISP) {
                displayScrollLayer(m_Layer[LAYER_PRIZE], true);
            } else {
                displayScrollLayer(m_Layer[LAYER_PRIZE], false);
            }
        }
    }
}

void Slot2::setPrize(bool isDisp, bool isBlink) {
    m_PrizeBlink = 0;
    if (isBlink) {
        m_PrizeBlink = BLINK_MOVE;
    }
    if (isDisp) {
        m_PrizeBlink |= BLINK_DISP;
        displayScrollLayer(m_Layer[LAYER_PRIZE], true);
    } else {
        displayScrollLayer(m_Layer[LAYER_PRIZE], false);
    }
}

void Slot2::movePrizeLight() {
    if (m_PrizeBlink & BLINK_MOVE) {
        m_PrizeBlink++;
        if ((m_PrizeBlink & BLINK_COUNT) >= BLINK_TIME) {
            u16 blink = ~m_PrizeBlink & BLINK_DISP;
            blink |= BLINK_MOVE;
            m_PrizeBlink = blink;
            if (m_PrizeBlink & BLINK_DISP) {
                displayScrollLayer(m_Layer[LAYER_PRIZE], true);
            } else {
                displayScrollLayer(m_Layer[LAYER_PRIZE], false);
            }
        }
    }
}

void Slot2::setLine(bool isDisp, bool isBlink) {
    int layers[LINE_NUM] = {LAYER_LINE_NOW, LAYER_LINE_NEXT, LAYER_LINE_LAST, LAYER_LINE_NEXT_LAST, LAYER_LINE_LAST_NEXT};
    m_LineBlink = m_Line << BLINK_NO_SHIFT;
    if (isBlink) {
        m_LineBlink |= BLINK_MOVE;
    }
    if (isDisp) {
        m_LineBlink |= BLINK_DISP;
        for (int i = 0; i < LINE_NUM; i++) {
            displayScrollLayer(m_Layer[layers[i]], i == m_Line);
        }
    } else {
        for (int i = 0; i < LINE_NUM; i++) {
            displayScrollLayer(m_Layer[layers[i]], false);
        }
    }
}

void Slot2::moveLine() {
    if (m_LineBlink & BLINK_MOVE) {
        m_LineBlink++;
        if ((m_LineBlink & BLINK_NO_COUNT) >= BLINK_TIME) {
            int layers[LINE_NUM] = {LAYER_LINE_NOW, LAYER_LINE_NEXT, LAYER_LINE_LAST, LAYER_LINE_NEXT_LAST, LAYER_LINE_LAST_NEXT};
            u16 blink = ~m_LineBlink & BLINK_DISP;
            blink |= m_LineBlink & (BLINK_NO << BLINK_NO_SHIFT);
            blink |= BLINK_MOVE;
            m_LineBlink = blink;
            u16 line = (m_LineBlink >> BLINK_NO_SHIFT) & BLINK_NO;
            if (m_LineBlink & BLINK_DISP) {
                for (int i = 0; i < LINE_NUM; i++) {
                    displayScrollLayer(m_Layer[layers[i]], i == line);
                }
            } else {
                for (int i = 0; i < LINE_NUM; i++) {
                    displayScrollLayer(m_Layer[layers[i]], false);
                }
            }
        }
    }
}
