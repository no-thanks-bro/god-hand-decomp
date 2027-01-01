#include <new>
#include "Slot1.h"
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

Slot1::Slot1() : m_Flag(0) {
    m_AtNo = 0xFFFF;
    m_NextPatt = SlotReelBase::PATT_ANY;
    m_pZfiver = 0;
    m_pZfiverL = 0;
    m_pWfiver = 0;
    m_pWfiverL = 0;
    m_pCamera = 0;
    m_ChanceNum = 0;
    m_TestLine = 0;
    m_TestPatt = 0;
}

void Slot1::Initialize(u16 atNo, objScroll *reelL, SlotReelBase::ePattId *pPattL, objScroll *reelS, SlotReelBase::ePattId *pPattS, objScroll *reelR,
                       SlotReelBase::ePattId *pPattR, u16 pattNum, objScroll *stick) {
    if (reelL && reelS && reelR && pPattL && pPattS && pPattR && stick && pattNum <= SlotReelBase::PATT_MAX) {
        m_Reel[REEL_L].initialize(reelL, pPattL, pattNum);
        m_Reel[REEL_S].initialize(reelS, pPattS, pattNum);
        m_Reel[REEL_R].initialize(reelR, pPattR, pattNum);
        m_Stick.initialize(stick);
        m_AtNo = atNo;
        setDisp(false);
    }
}

void Slot1::SetActBtn() {
    g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_SLOT_MACHINE, ACT_BTN_TYPE_0, (void *)startTask, this, ACT_FUNC_CALL);
}

int Slot1::startTask(Slot1 *pSlot) {
    g_SceAt.SetDisable(pSlot->m_AtNo);
    return g_Sce->taskExec((void *)mainTask, pSlot, -1);
}

void Slot1::mainTask(Slot1 *pSlot) {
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
    pSlot->m_NextPatt = SlotReelBase::PATT_ANY;
    pSlot->setButton(REEL_L, false, false);
    pSlot->setButton(REEL_S, false, false);
    pSlot->setButton(REEL_R, false, false);
    pSlot->set777(false, false);
    pSlot->setBar(false, false);
    pSlot->setTreasure(false, false);
    pSlot->setPrize(false, false);
    pSlot->m_Id.initialize((eIdNo)SlotId::ID_SLOT1);
    pSlot->m_Id.setGold(CoreSave.getGold());
    pSlot->m_Id.move();
    pSlot->m_Id.trans();
    pSlot->setDisp(true);
    pSlot->setCamera(cVec(1.5f, 133.4301f, 505.6223f), cVec(1.5f, 133.4301f, 90.8088f));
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

static void (Slot1::*StepFunc[Slot1::STEP_NUM])() = {
    &Slot1::moveBet,
    &Slot1::moveStart,
    &Slot1::moveRot,
    &Slot1::movePrize,
    &Slot1::moveEnd
};

void Slot1::move() {
    (this->*StepFunc[m_Step])();
    moveButton();
    move777();
    moveBar();
    moveTreasure();
    movePrizeLight();
    moveWindow();
    moveLine();
    moveChance();
    moveZfiver();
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

void Slot1::moveBet() {
    switch (m_SubStep) {
    case BET_INIT:
        m_Id.setPayout777(m_Payout[PAYOUT_777]);
        m_Id.setPayoutBar(m_Payout[PAYOUT_BAR]);
        m_Id.setPayoutBelze(m_Payout[PAYOUT_BELZE]);
        m_Id.setPayoutShannon(m_Payout[PAYOUT_SHANNON]);
        m_Id.setPayoutElvis(m_Payout[PAYOUT_ELVIS]);
        m_Id.setPayoutZako(m_Payout[PAYOUT_ZAKO]);
        m_BetNum = 0;
        setButton(REEL_L, false, false);
        setButton(REEL_S, false, false);
        setButton(REEL_R, false, false);
        setLine(LINE_NEXT, false, false);
        setLine(LINE_NOW, false, false);
        setLine(LINE_LAST, false, false);
        setLine(LINE_NEXT_LAST, false, false);
        setLine(LINE_LAST_NEXT, false, false);
        dispBet();
        setPrize(false, false);
        setWindow(LINE_NEXT, false, false);
        setWindow(LINE_NOW, false, false);
        setWindow(LINE_LAST, false, false);
        setWindow(LINE_NEXT_LAST, false, false);
        setWindow(LINE_LAST_NEXT, false, false);
        setChance(0, false);
        setChance(1, false);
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
            if (m_BetNum == 0 && (Sys.m_Key.m_Push & KEY_SLOT_CANCEL)) {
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
            } else if (Sys.m_Key.m_Push & KEY_SLOT_CANCEL) {
                if (m_BetNum != 0) {
                    m_BetNum--;
                    CoreSave.addGold(m_Payout[PAYOUT_PRICE], false);
                    dispBet();
                    Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
                }
            } else if (m_BetNum != 0 && (Sys.m_Key.m_Push & KEY_SLOT_START)) {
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

void Slot1::moveStart() {
    switch (m_SubStep) {
    case START_INIT: {
        int rates[] = {m_Payout[PAYOUT_RATE_777], m_Payout[PAYOUT_RATE_TREASURE], m_Payout[PAYOUT_RATE_BAR], m_Payout[PAYOUT_RATE_OTHER]};
        SlotReelBase::ePattId patts[] = {SlotReelBase::PATT_777,     SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_BAR, SlotReelBase::PATT_BELZE,
                                         SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_ELVIS,    SlotReelBase::PATT_ZAKO};
        if (m_NextPatt == SlotReelBase::PATT_ANY) {
            for (u32 i = 0; i < sizeof(rates) / sizeof(rates[0]); i++) {
                int rate = rates[i];
                if (bitTest(m_Flag, FLAG_CHANCE)) {
                    rate /= 2;
                }
                if (irand() % rate == 0) {
                    if (patts[i] == SlotReelBase::PATT_777 || patts[i] == SlotReelBase::PATT_TREASURE || patts[i] == SlotReelBase::PATT_BAR) {
                        m_NextPatt = patts[i];
                        g_ps2.Pad_act_set(0x03FF0000, (10 << Sys.m_FrameShift) << 16);
                    } else {
                        m_NextPatt = patts[(irand() & 3) + 3];
                    }
                    break;
                }
            }
            switch (m_NextPatt) {
            case SlotReelBase::PATT_777:
                m_Reel[REEL_R].m_SlipNum = m_Reel[REEL_S].m_SlipNum = m_Reel[REEL_L].m_SlipNum = 2;
                displayScrollLayer(m_Layer[LAYER_777], true);
                displayScrollLayer(m_Layer[LAYER_BAR], false);
                displayScrollLayer(m_Layer[LAYER_TREASURE], false);
                break;
            case SlotReelBase::PATT_BAR:
                m_Reel[REEL_R].m_SlipNum = m_Reel[REEL_S].m_SlipNum = m_Reel[REEL_L].m_SlipNum = 2;
                displayScrollLayer(m_Layer[LAYER_BAR], true);
                displayScrollLayer(m_Layer[LAYER_777], false);
                displayScrollLayer(m_Layer[LAYER_TREASURE], false);
                break;
            case SlotReelBase::PATT_TREASURE:
                m_Reel[REEL_R].m_SlipNum = m_Reel[REEL_S].m_SlipNum = m_Reel[REEL_L].m_SlipNum = 2;
                displayScrollLayer(m_Layer[LAYER_TREASURE], true);
                displayScrollLayer(m_Layer[LAYER_777], false);
                displayScrollLayer(m_Layer[LAYER_BAR], false);
                break;
            case SlotReelBase::PATT_ANY:
                break;
            default:
                m_Reel[REEL_R].m_SlipNum = m_Reel[REEL_S].m_SlipNum = m_Reel[REEL_L].m_SlipNum = SlotReelBase::PATT_MAX;
                break;
            }
        }
        m_Stick.setStep(SlotStick::STEP_DOWN);
        m_SubStep++;
    }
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

void Slot1::moveRot() {
    switch (m_SubStep) {
    case ROT_INIT:
        bitOff(m_Flag, FLAG_STOP_L);
        bitOff(m_Flag, FLAG_STOP_S);
        bitOff(m_Flag, FLAG_STOP_R);
        setButton(REEL_L, true, true);
        setButton(REEL_S, true, true);
        setButton(REEL_R, true, true);
        m_SubStep++;
    case ROT_STOP:
        if ((Sys.m_Key.m_Push & KEY_SLOT_STOP_L) && bitTest(m_Reel[REEL_L].m_Flag, SlotReelBase::FLAG_ROT)) {
            if (!bitTest(m_Flag, FLAG_STOP_S) && !bitTest(m_Flag, FLAG_STOP_R)) {
                switch (irand() % 3) {
                case 0:
                default:
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    break;
                case 1:
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_LAST] = m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    break;
                case 2:
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                    break;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_S) && !bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                } else if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                } else if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                }
            } else if (!bitTest(m_Flag, FLAG_STOP_S) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_LAST] = m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                } else if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                } else if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                    m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_LAST] = m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_S) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_NextPatt == SlotReelBase::PATT_ANY) {
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                        m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_NEXT][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT];
                    }
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                        m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_NEXT][1] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                    }
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                        m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_NOW][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                    }
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                        m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_LAST][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST];
                    }
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                        m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_LAST][1] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                    }
                } else {
                    if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt && m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                        m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    } else if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                        if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                            m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                        } else if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                            m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                        } else if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                            m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                        } else {
                            if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                                m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_NEXT][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT];
                            }
                            if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                                m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_LAST][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST];
                            }
                        }
                    } else if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt && m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                        m_Reel[REEL_L].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                    } else {
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                            m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_NEXT][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT];
                        }
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                            m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_NEXT][1] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                        }
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                            m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_NOW][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                        }
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                            m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_LAST][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                        }
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                            m_Reel[REEL_L].m_NgPatt[SlotReelBase::ROW_LAST][1] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST];
                        }
                    }
                }
            }
            SlotReelBase *pReel = &m_Reel[REEL_L];
            if (bitTest(m_Reel[REEL_L].m_Flag, SlotReelBase::FLAG_ROT)) {
                pReel->setStep(SlotReelBase::STEP_STOP);
            }
            setButton(REEL_L, true, false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            bitOn(m_Flag, FLAG_STOP_L);
        } else if ((Sys.m_Key.m_Push & KEY_SLOT_STOP_S) && bitTest(m_Reel[REEL_S].m_Flag, SlotReelBase::FLAG_ROT)) {
            if (!bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_R)) {
                switch (irand() % 3) {
                case 0:
                default:
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    break;
                case 1:
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_LAST] = m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    break;
                case 2:
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                    break;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                } else if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                } else if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_LAST] = m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                }
            } else if (!bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                } else if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                } else if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                    m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_LAST] = m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_NextPatt == SlotReelBase::PATT_ANY) {
                    if (isSamePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                        m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_NEXT][0] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT];
                    }
                    if (isSamePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                        m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_NOW][0] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT];
                    }
                    if (isSamePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NOW], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                        m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_NOW][1] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NOW];
                    }
                    if (isSamePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                        m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_NOW][2] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST];
                    }
                    if (isSamePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST], m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                        m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_LAST][0] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST];
                    }
                } else {
                    if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                        if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                            m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                        } else if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                            m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                        }
                    } else if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt && m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                        m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                    } else if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                        if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                            m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                        } else if (m_Reel[REEL_R].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                            m_Reel[REEL_S].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                        }
                    } else {
                        if (isPrizePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                            m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_NEXT][0] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT];
                        }
                        if (isPrizePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                            m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_NOW][0] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT];
                        }
                        if (isPrizePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                            m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_NOW][1] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NOW];
                        }
                        if (isPrizePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                            m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_NOW][2] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST];
                        }
                        if (isPrizePatt(m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                            m_Reel[REEL_S].m_NgPatt[SlotReelBase::ROW_LAST][0] = m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST];
                        }
                    }
                }
            }
            SlotReelBase *pReel = &m_Reel[REEL_S];
            if (bitTest(m_Reel[REEL_S].m_Flag, SlotReelBase::FLAG_ROT)) {
                pReel->setStep(SlotReelBase::STEP_STOP);
            }
            setButton(REEL_S, true, false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            bitOn(m_Flag, FLAG_STOP_S);
        } else if ((Sys.m_Key.m_Push & KEY_SLOT_STOP_R) && bitTest(m_Reel[REEL_R].m_Flag, SlotReelBase::FLAG_ROT)) {
            if (!bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_S)) {
                switch (irand() % 3) {
                case 0:
                default:
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    break;
                case 1:
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_LAST] = m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    break;
                case 2:
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                    break;
                }
            } else if (!bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_S)) {
                if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                } else if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                } else if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_S)) {
                if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_LAST] = m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                } else if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                } else if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                    m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_LAST] = m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_S)) {
                if (m_NextPatt == SlotReelBase::PATT_ANY) {
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT], m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                        m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_NEXT][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT];
                    }
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW], m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                        m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_NEXT][1] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                    }
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW], m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                        m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_NOW][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                    }
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST], m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                        m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_LAST][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST];
                    }
                    if (isSamePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW], m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                        m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_LAST][1] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                    }
                } else {
                    if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt && m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                        m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                    } else if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                        if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NEXT] == m_NextPatt) {
                            m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                        } else if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_NOW] == m_NextPatt) {
                            m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NOW] = m_NextPatt;
                        } else if (m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                            m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_NEXT] = m_NextPatt;
                        } else {
                            if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                                m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_NEXT][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT];
                            }
                            if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                                m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_LAST][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST];
                            }
                        }
                    } else if (m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt && m_Reel[REEL_L].m_ResultPatt[SlotReelBase::ROW_LAST] == m_NextPatt) {
                        m_Reel[REEL_R].m_StopPatt[SlotReelBase::ROW_LAST] = m_NextPatt;
                    } else {
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT])) {
                            m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_NEXT][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NEXT];
                        }
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                            m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_NEXT][1] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                        }
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                            m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_NOW][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                        }
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW])) {
                            m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_LAST][0] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_NOW];
                        }
                        if (isPrizePatt(m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST])) {
                            m_Reel[REEL_R].m_NgPatt[SlotReelBase::ROW_LAST][1] = m_Reel[REEL_S].m_ResultPatt[SlotReelBase::ROW_LAST];
                        }
                    }
                }
            }
            SlotReelBase *pReel = &m_Reel[REEL_R];
            if (bitTest(m_Reel[REEL_R].m_Flag, SlotReelBase::FLAG_ROT)) {
                pReel->setStep(SlotReelBase::STEP_STOP);
            }
            setButton(REEL_R, true, false);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            bitOn(m_Flag, FLAG_STOP_R);
        }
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

static void (Slot1::*PrizeFunc[Slot1::PRIZE_NUM])() = {
    &Slot1::movePrizeCheck,
    &Slot1::movePrize777,
    &Slot1::movePrizeTreasure,
    &Slot1::movePrizeBar,
    &Slot1::movePrizeBelze,
    &Slot1::movePrizeShannon,
    &Slot1::movePrizeElvis,
    &Slot1::movePrizeZako,
    &Slot1::movePrizeChance,
    &Slot1::movePrizeChanceEnd,
    &Slot1::movePrizeNone
};

void Slot1::movePrize() {
    (this->*PrizeFunc[m_SubStep])();
}

void Slot1::movePrizeCheck() {
    SlotReelBase::ePattId hit[HIT_NUM][REEL_NUM] = {
        {SlotReelBase::PATT_777, SlotReelBase::PATT_777, SlotReelBase::PATT_777},
        {SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_TREASURE},
        {SlotReelBase::PATT_BAR, SlotReelBase::PATT_BAR, SlotReelBase::PATT_BAR},
        {SlotReelBase::PATT_BELZE, SlotReelBase::PATT_BELZE, SlotReelBase::PATT_BELZE},
        {SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_SHANNON},
        {SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_ELVIS, SlotReelBase::PATT_ELVIS},
        {SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_ZAKO, SlotReelBase::PATT_ZAKO},
        {SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_CHANCE, SlotReelBase::PATT_CHANCE},
        {SlotReelBase::PATT_CHANCE_END, SlotReelBase::PATT_CHANCE_END, SlotReelBase::PATT_CHANCE_END}
    };
    int i;
    switch (m_BetNum) {
    case 3:
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_NextPatt == hit[i][0] && m_Reel[REEL_S].m_NowPatt == hit[i][1] && m_Reel[REEL_R].m_LastPatt == hit[i][2]) {
                m_HitLine = LINE_NEXT_LAST;
                setStep(STEP_PRIZE, PRIZE_HIT + i);
                return;
            }
        }
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_LastPatt == hit[i][0] && m_Reel[REEL_S].m_NowPatt == hit[i][1] && m_Reel[REEL_R].m_NextPatt == hit[i][2]) {
                m_HitLine = LINE_LAST_NEXT;
                setStep(STEP_PRIZE, PRIZE_HIT + i);
                return;
            }
        }
    case 2:
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_NextPatt == hit[i][0] && m_Reel[REEL_S].m_NextPatt == hit[i][1] && m_Reel[REEL_R].m_NextPatt == hit[i][2]) {
                m_HitLine = LINE_NEXT;
                setStep(STEP_PRIZE, PRIZE_HIT + i);
                return;
            }
        }
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_LastPatt == hit[i][0] && m_Reel[REEL_S].m_LastPatt == hit[i][1] && m_Reel[REEL_R].m_LastPatt == hit[i][2]) {
                m_HitLine = LINE_LAST;
                setStep(STEP_PRIZE, PRIZE_HIT + i);
                return;
            }
        }
    case 1:
        for (i = 0; i < HIT_NUM; i++) {
            if (m_Reel[REEL_L].m_NowPatt == hit[i][0] && m_Reel[REEL_S].m_NowPatt == hit[i][1] && m_Reel[REEL_R].m_NowPatt == hit[i][2]) {
                m_HitLine = LINE_NOW;
                setStep(STEP_PRIZE, PRIZE_HIT + i);
                return;
            }
        }
    }
    m_HitLine = LINE_NONE;
    setStep(STEP_PRIZE, PRIZE_NONE);
}

void Slot1::movePrize777() {
    switch (m_SubStep2) {
    case PAY_INIT:
        m_NextPatt = SlotReelBase::PATT_ANY;
        SetEffect(eEffDataType_Room, eEffId_1, 0, 0, -1, EFF_OWNER_SAME);
        setLine(m_HitLine, true, true);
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
            setLine(m_HitLine, false, false);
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

void Slot1::movePrizeTreasure() {
    switch (m_SubStep2) {
    case TICKET_INIT:
        m_NextPatt = SlotReelBase::PATT_ANY;
        m_Timer = 120;
        m_SubStep2++;
        break;
    case TICKET_START:
        SetEffect(eEffDataType_Room, eEffId_2, 0, 0, -1, EFF_OWNER_SAME);
        setLine(m_HitLine, true, true);
        setTreasure(true, true);
        Snd.BgmEventStart(BGM_REQ_SLOT_WIN, 0, 0);
        m_SubStep2++;
        break;
    case TICKET_ADD:
        if (countDown()) {
            if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_CASINO_TICKET)) {
                CoreSave.m_pSave->m_Flag |= CORE_SAVE::FLAG_CASINO_TICKET;
                m_Id.setMess(SlotId::MESS_TICKET, true);
                m_SubStep2++;
            } else {
                m_SubStep2 = TICKET_CHECK_MAX;
            }
            CoreSave.addCasinoTicket(1);
            Cockpit->m_Item.setTicketNum(CoreSave.getCasinoTicketNum());
            setLine(m_HitLine, false, false);
            setTreasure(false, false);
        }
        break;
    case TICKET_MESS:
        if (Sys.m_Key.m_Push & KEY_SLOT_ANY) {
            m_Timer = 30;
            m_Id.setMess(SlotId::MESS_TICKET, false);
            m_SubStep2++;
        }
        break;
    case TICKET_CHECK_MAX:
        if (CoreSave.getCasinoTicketNum() >= TICKET_MAX) {
            if (countDown()) {
                m_Id.setMess(SlotId::MESS_TICKET_MAX, true);
                m_SubStep2++;
            }
        } else {
            m_SubStep2 = TICKET_END;
        }
        break;
    case TICKET_MAX_MESS:
        if (Sys.m_Key.m_Push & KEY_SLOT_ANY) {
            m_Id.setMess(SlotId::MESS_TICKET_MAX, false);
            m_SubStep2++;
        }
        break;
    case TICKET_END:
        setStep(STEP_BET);
        break;
    }
}

void Slot1::movePrizeBar() {
    switch (m_SubStep2) {
    case PAY_INIT:
        m_NextPatt = SlotReelBase::PATT_ANY;
        SetEffect(eEffDataType_Room, eEffId_2, 0, 0, -1, EFF_OWNER_SAME);
        setLine(m_HitLine, true, true);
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
            setLine(m_HitLine, false, false);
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

void Slot1::movePrizeBelze() {
    switch (m_SubStep2) {
    case PAY_INIT:
        m_NextPatt = SlotReelBase::PATT_ANY;
        setLine(m_HitLine, true, true);
        setPrize(true, true);
        m_Timer = 60;
        m_SubStep2++;
        break;
    case PAY_START:
        if (countDown()) {
            m_AddGold = PAY_GOLD_SMALL;
            m_AddNum = m_Payout[PAYOUT_BELZE] / PAY_GOLD_SMALL;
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
            setLine(m_HitLine, false, false);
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

void Slot1::movePrizeShannon() {
    switch (m_SubStep2) {
    case PAY_INIT:
        m_NextPatt = SlotReelBase::PATT_ANY;
        setLine(m_HitLine, true, true);
        setPrize(true, true);
        m_Timer = 60;
        m_SubStep2++;
        break;
    case PAY_START:
        if (countDown()) {
            m_AddGold = PAY_GOLD_SMALL;
            m_AddNum = m_Payout[PAYOUT_SHANNON] / PAY_GOLD_SMALL;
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
            setLine(m_HitLine, false, false);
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

void Slot1::movePrizeElvis() {
    switch (m_SubStep2) {
    case PAY_INIT:
        m_NextPatt = SlotReelBase::PATT_ANY;
        setLine(m_HitLine, true, true);
        setPrize(true, true);
        m_Timer = 60;
        m_SubStep2++;
        break;
    case PAY_START:
        if (countDown()) {
            m_AddGold = PAY_GOLD_SMALL;
            m_AddNum = m_Payout[PAYOUT_ELVIS] / PAY_GOLD_SMALL;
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
            setLine(m_HitLine, false, false);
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

void Slot1::movePrizeZako() {
    switch (m_SubStep2) {
    case PAY_INIT:
        m_NextPatt = SlotReelBase::PATT_ANY;
        setLine(m_HitLine, true, true);
        setPrize(true, true);
        m_Timer = 60;
        m_SubStep2++;
        break;
    case PAY_START:
        if (countDown()) {
            m_AddGold = PAY_GOLD_SMALL;
            m_AddNum = m_Payout[PAYOUT_ZAKO] / PAY_GOLD_SMALL;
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
            setLine(m_HitLine, false, false);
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

void Slot1::movePrizeChance() {
    switch (m_SubStep2) {
    case CHANCE_INIT:
        m_ChanceNum = CHANCE_NUM;
        if (!bitTest(m_Flag, FLAG_CHANCE)) {
            setZfiver(ZFIVER_ON);
            bitOn(m_Flag, FLAG_CHANCE);
        }
        m_SubStep2++;
        break;
    case CHANCE_START:
        setLine(m_HitLine, true, true);
        setChance(0, true);
        m_Timer = 120;
        m_SubStep2++;
        break;
    case CHANCE_WAIT:
        if (countDown()) {
            setLine(m_HitLine, false, false);
            m_SubStep2++;
        }
        break;
    case CHANCE_END:
        setStep(STEP_BET);
        break;
    }
}

void Slot1::movePrizeChanceEnd() {
    switch (m_SubStep2) {
    case CHANCE_INIT:
        m_NextPatt = SlotReelBase::PATT_ANY;
        m_ChanceNum = 0;
        bitOff(m_Flag, FLAG_CHANCE);
        setZfiver(ZFIVER_OFF);
        m_SubStep2++;
        break;
    case CHANCE_START:
        setLine(m_HitLine, true, true);
        setWindow(m_HitLine, true, true);
        m_Timer = 60;
        m_SubStep2++;
        break;
    case CHANCE_WAIT:
        if (countDown()) {
            set777(false, false);
            setBar(false, false);
            setTreasure(false, false);
            setLine(m_HitLine, false, false);
            setWindow(m_HitLine, false, false);
            m_SubStep2++;
        }
        break;
    case CHANCE_END:
        setStep(STEP_BET);
        break;
    }
}

void Slot1::movePrizeNone() {
    switch (m_SubStep2) {
    case 0:
        if (m_ChanceNum != 0) {
            m_ChanceNum--;
            if (m_ChanceNum == 0) {
                bitOff(m_Flag, FLAG_CHANCE);
                setZfiver(ZFIVER_OFF);
            }
        }
        m_SubStep2++;
        break;
    case 1:
        setStep(STEP_BET);
        break;
    }
}

void Slot1::moveEnd() {
    switch (m_SubStep) {
    case END_INIT:
        Cockpit->m_PrintData.resetGold();
        m_SubStep++;
    case END_WAIT:
        bitOn(m_Flag, FLAG_END);
        break;
    }
}

void Slot1::SetSlotLayer(int *layer) {
    for (int i = 0; i < LAYER_NUM; i++) {
        m_Layer[i] = layer[i];
    }
}

void Slot1::setDisp(int isPlay) {
    clearDisp();
    if (isPlay) {
        displayScrollLayer(m_Layer[LAYER_ON], true);
    } else {
        displayScrollLayer(m_Layer[LAYER_OFF], true);
    }
}

void Slot1::clearDisp() {
    for (int i = 0; i < LAYER_NUM; i++) {
        displayScrollLayer(m_Layer[i], false);
    }
}

void Slot1::setCamera(const cVec &pos, const cVec &target) {
    CamManager.setSubScrCamera(0);
    m_pCamera = &CamManager.m_SubScrCamera;
    m_pCamera->m_Pos = pos;
    m_pCamera->m_Target = target;
}

void Slot1::resetCamera() {
    CamManager.setPlCamera(0);
}

void Slot1::moveTestMenu() {
    if (Sys.m_Key.m_Onon & KEY_LIST_UP) {
        if (--m_TestLine < 0) {
            m_TestLine = TEST_LINE_NUM - 1;
        }
    } else if (Sys.m_Key.m_Onon & KEY_LIST_DOWN) {
        if (++m_TestLine >= TEST_LINE_NUM) {
            m_TestLine = 0;
        }
    }
    switch (m_TestLine) {
    case TEST_LINE_SLOW:
        if (Sys.m_Key.m_Onon & (KEY_LIST_LEFT | KEY_LIST_RIGHT)) {
            if (bitTest(m_Flag, FLAG_SLOW)) {
                bitOff(m_Flag, FLAG_SLOW);
            } else {
                bitOn(m_Flag, FLAG_SLOW);
            }
        }
        break;
    case TEST_LINE_PATT:
        if (Sys.m_Key.m_Onon & KEY_LIST_LEFT) {
            if (--m_TestPatt < 0) {
                m_TestPatt = TEST_PATT_NUM - 1;
            }
        } else if (Sys.m_Key.m_Onon & KEY_LIST_RIGHT) {
            if (++m_TestPatt >= TEST_PATT_NUM) {
                m_TestPatt = 0;
            }
        }
        break;
    }
    int h = 16; /* of a line */
    char *names[TEST_PATT_NUM] = {"OFF", "777", "TREASURE_BOX", "BAR", "BELZE", "SHANNON", "ELVIS", "LITTLE_ZAKO"};
    printf(8, 16, 32, 32, 0, 0, "SLOW_MODE:%s", bitTest(m_Flag, FLAG_SLOW) ? "ON" : "OFF");
    printf(8, 16, 32, 48, 0, 0, "ATARI    :%s", names[m_TestPatt]);
    printf(8, 16, 21, m_TestLine * h + 32, 0, 0, ">");
}

void Slot1::dispBet() {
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

void Slot1::setButton(u16 no, bool isDisp, bool isBlink) {
    switch (no) {
    case REEL_L:
        m_ButtonBlink[REEL_L] = 0;
        if (isBlink) {
            m_ButtonBlink[REEL_L] = BLINK_MOVE;
        }
        if (isDisp) {
            displayScrollLayer(m_Layer[LAYER_BUTTON_L], true);
            m_ButtonBlink[REEL_L] |= BLINK_DISP;
        } else {
            displayScrollLayer(m_Layer[LAYER_BUTTON_L], false);
        }
        break;
    case REEL_S:
        m_ButtonBlink[REEL_S] = 0;
        if (isBlink) {
            m_ButtonBlink[REEL_S] = BLINK_MOVE;
        }
        if (isDisp) {
            displayScrollLayer(m_Layer[LAYER_BUTTON_S], true);
            m_ButtonBlink[REEL_S] |= BLINK_DISP;
        } else {
            displayScrollLayer(m_Layer[LAYER_BUTTON_S], false);
        }
        break;
    case REEL_R:
        m_ButtonBlink[REEL_R] = 0;
        if (isBlink) {
            m_ButtonBlink[REEL_R] = BLINK_MOVE;
        }
        if (isDisp) {
            displayScrollLayer(m_Layer[LAYER_BUTTON_R], true);
            m_ButtonBlink[REEL_R] |= BLINK_DISP;
        } else {
            displayScrollLayer(m_Layer[LAYER_BUTTON_R], false);
        }
        break;
    }
}

void Slot1::moveButton() {
    static int layers[REEL_NUM] = {LAYER_BUTTON_L, LAYER_BUTTON_S, LAYER_BUTTON_R};
    for (int i = 0; i < REEL_NUM; i++) {
        if (m_ButtonBlink[i] & BLINK_MOVE) {
            m_ButtonBlink[i]++;
            if ((m_ButtonBlink[i] & BLINK_COUNT) > BLINK_TIME_BUTTON) {
                u16 blink = ~m_ButtonBlink[i] & BLINK_DISP;
                blink |= BLINK_MOVE;
                m_ButtonBlink[i] = blink;
                if (m_ButtonBlink[i] & BLINK_DISP) {
                    displayScrollLayer(m_Layer[layers[i]], true);
                } else {
                    displayScrollLayer(m_Layer[layers[i]], false);
                }
            }
        }
    }
}

void Slot1::set777(bool isDisp, bool isBlink) {
    m_777Blink = 0;
    if (isBlink) {
        m_777Blink = BLINK_MOVE;
    }
    if (isDisp) {
        m_777Blink |= BLINK_DISP;
        displayScrollLayer(m_Layer[LAYER_PRIZE], true);
        displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], true);
        displayScrollLayer(m_Layer[LAYER_777], true);
        displayScrollLayer(m_Layer[LAYER_777_OFF], true);
    } else {
        displayScrollLayer(m_Layer[LAYER_PRIZE], false);
        displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], false);
        displayScrollLayer(m_Layer[LAYER_777], false);
        displayScrollLayer(m_Layer[LAYER_777_OFF], false);
    }
}

void Slot1::move777() {
    if (m_777Blink & BLINK_MOVE) {
        m_777Blink++;
        if ((m_777Blink & BLINK_COUNT) >= BLINK_TIME) {
            u16 blink = ~m_777Blink & BLINK_DISP;
            blink |= BLINK_MOVE;
            m_777Blink = blink;
            if (m_777Blink & BLINK_DISP) {
                displayScrollLayer(m_Layer[LAYER_PRIZE], true);
                displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], true);
                displayScrollLayer(m_Layer[LAYER_777], true);
                displayScrollLayer(m_Layer[LAYER_777_OFF], false);
            } else {
                displayScrollLayer(m_Layer[LAYER_PRIZE], false);
                displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], false);
                displayScrollLayer(m_Layer[LAYER_777], false);
                displayScrollLayer(m_Layer[LAYER_777_OFF], true);
            }
        }
    }
}

void Slot1::setBar(bool isDisp, bool isBlink) {
    m_BarBlink = 0;
    if (isBlink) {
        m_BarBlink = BLINK_MOVE;
    }
    if (isDisp) {
        m_BarBlink |= BLINK_DISP;
        displayScrollLayer(m_Layer[LAYER_PRIZE], true);
        displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], true);
        displayScrollLayer(m_Layer[LAYER_BAR], true);
        displayScrollLayer(m_Layer[LAYER_BAR_OFF], true);
    } else {
        displayScrollLayer(m_Layer[LAYER_PRIZE], false);
        displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], false);
        displayScrollLayer(m_Layer[LAYER_BAR], false);
        displayScrollLayer(m_Layer[LAYER_BAR_OFF], false);
    }
}

void Slot1::moveBar() {
    if (m_BarBlink & BLINK_MOVE) {
        m_BarBlink++;
        if ((m_BarBlink & BLINK_COUNT) >= BLINK_TIME) {
            u16 blink = ~m_BarBlink & BLINK_DISP;
            blink |= BLINK_MOVE;
            m_BarBlink = blink;
            if (m_BarBlink & BLINK_DISP) {
                displayScrollLayer(m_Layer[LAYER_PRIZE], true);
                displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], true);
                displayScrollLayer(m_Layer[LAYER_BAR], true);
                displayScrollLayer(m_Layer[LAYER_BAR_OFF], false);
            } else {
                displayScrollLayer(m_Layer[LAYER_PRIZE], false);
                displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], false);
                displayScrollLayer(m_Layer[LAYER_BAR], false);
                displayScrollLayer(m_Layer[LAYER_BAR_OFF], true);
            }
        }
    }
}

void Slot1::setTreasure(bool isDisp, bool isBlink) {
    m_TreasureBlink = 0;
    if (isBlink) {
        m_TreasureBlink = BLINK_MOVE;
    }
    if (isDisp) {
        m_TreasureBlink |= BLINK_DISP;
        displayScrollLayer(m_Layer[LAYER_PRIZE], true);
        displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], true);
        displayScrollLayer(m_Layer[LAYER_TREASURE], true);
        displayScrollLayer(m_Layer[LAYER_TREASURE_OFF], true);
    } else {
        displayScrollLayer(m_Layer[LAYER_PRIZE], false);
        displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], false);
        displayScrollLayer(m_Layer[LAYER_TREASURE], false);
        displayScrollLayer(m_Layer[LAYER_TREASURE_OFF], false);
    }
}

void Slot1::moveTreasure() {
    if (m_TreasureBlink & BLINK_MOVE) {
        m_TreasureBlink++;
        if ((m_TreasureBlink & BLINK_COUNT) >= BLINK_TIME) {
            u16 blink = ~m_TreasureBlink & BLINK_DISP;
            blink |= BLINK_MOVE;
            m_TreasureBlink = blink;
            if (m_TreasureBlink & BLINK_DISP) {
                displayScrollLayer(m_Layer[LAYER_PRIZE], true);
                displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], true);
                displayScrollLayer(m_Layer[LAYER_TREASURE], true);
                displayScrollLayer(m_Layer[LAYER_TREASURE_OFF], false);
            } else {
                displayScrollLayer(m_Layer[LAYER_PRIZE], false);
                displayScrollLayer(m_Layer[LAYER_PRIZE_BACK], false);
                displayScrollLayer(m_Layer[LAYER_TREASURE], false);
                displayScrollLayer(m_Layer[LAYER_TREASURE_OFF], true);
            }
        }
    }
}

void Slot1::setPrize(bool isDisp, bool isBlink) {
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

void Slot1::movePrizeLight() {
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

void Slot1::setWindow(u16 line, bool isDisp, bool isBlink) {
    int windows[LINE_NUM][REEL_NUM] = {
        {LAYER_WINDOW, LAYER_WINDOW + 1, LAYER_WINDOW + 2},
        {LAYER_WINDOW + 3, LAYER_WINDOW + 4, LAYER_WINDOW + 5},
        {LAYER_WINDOW + 6, LAYER_WINDOW + 7, LAYER_WINDOW + 8},
        {LAYER_WINDOW, LAYER_WINDOW + 4, LAYER_WINDOW + 8},
        {LAYER_WINDOW + 6, LAYER_WINDOW + 4, LAYER_WINDOW + 2}
    };
    if (line < LINE_NUM) {
        m_WindowBlink = line << BLINK_NO_SHIFT;
        if (isBlink) {
            m_WindowBlink |= BLINK_MOVE;
        }
        if (isDisp) {
            m_WindowBlink |= BLINK_DISP;
            displayScrollLayer(m_Layer[windows[line][0]], true);
            displayScrollLayer(m_Layer[windows[line][1]], true);
            displayScrollLayer(m_Layer[windows[line][2]], true);
            displayScrollLayer(m_Layer[LAYER_WINDOW_BACK], true);
        } else {
            displayScrollLayer(m_Layer[windows[line][0]], false);
            displayScrollLayer(m_Layer[windows[line][1]], false);
            displayScrollLayer(m_Layer[windows[line][2]], false);
            displayScrollLayer(m_Layer[LAYER_WINDOW_BACK], false);
        }
    }
}

void Slot1::moveWindow() {
    if (m_WindowBlink & BLINK_MOVE) {
        m_WindowBlink++;
        if ((m_WindowBlink & BLINK_NO_COUNT) > BLINK_TIME_WINDOW) {
            int windows[LINE_NUM][REEL_NUM] = {
                {LAYER_WINDOW, LAYER_WINDOW + 1, LAYER_WINDOW + 2},
                {LAYER_WINDOW + 3, LAYER_WINDOW + 4, LAYER_WINDOW + 5},
                {LAYER_WINDOW + 6, LAYER_WINDOW + 7, LAYER_WINDOW + 8},
                {LAYER_WINDOW, LAYER_WINDOW + 4, LAYER_WINDOW + 8},
                {LAYER_WINDOW + 6, LAYER_WINDOW + 4, LAYER_WINDOW + 2}
            };
            u16 blink = ~m_WindowBlink & BLINK_DISP;
            blink |= m_WindowBlink & (BLINK_NO << BLINK_NO_SHIFT);
            blink |= BLINK_MOVE;
            m_WindowBlink = blink;
            u16 line = (m_WindowBlink >> BLINK_NO_SHIFT) & BLINK_NO;
            if (m_WindowBlink & BLINK_DISP) {
                displayScrollLayer(m_Layer[windows[line][0]], true);
                displayScrollLayer(m_Layer[windows[line][1]], true);
                displayScrollLayer(m_Layer[windows[line][2]], true);
                displayScrollLayer(m_Layer[LAYER_WINDOW_BACK], true);
            } else {
                displayScrollLayer(m_Layer[windows[line][0]], false);
                displayScrollLayer(m_Layer[windows[line][1]], false);
                displayScrollLayer(m_Layer[windows[line][2]], false);
                displayScrollLayer(m_Layer[LAYER_WINDOW_BACK], false);
            }
        }
    }
}

void Slot1::setLine(u16 line, bool isDisp, bool isBlink) {
    int layers[LINE_NUM] = {LAYER_LINE_NEXT, LAYER_LINE_NOW, LAYER_LINE_LAST, LAYER_LINE_NEXT_LAST, LAYER_LINE_LAST_NEXT};
    if (line < LINE_NUM) {
        m_LineBlink = line << BLINK_NO_SHIFT;
        if (isBlink) {
            m_LineBlink |= BLINK_MOVE;
        }
        if (isDisp) {
            m_LineBlink |= BLINK_DISP;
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

void Slot1::moveLine() {
    if (m_LineBlink & BLINK_MOVE) {
        m_LineBlink++;
        if ((m_LineBlink & BLINK_NO_COUNT) >= BLINK_TIME) {
            int layers[LINE_NUM] = {LAYER_LINE_NEXT, LAYER_LINE_NOW, LAYER_LINE_LAST, LAYER_LINE_NEXT_LAST, LAYER_LINE_LAST_NEXT};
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

void Slot1::setChance(u16 no, bool isDisp) {
    if (no < 3) {
        if (isDisp) {
            m_ChanceBlink = (no << BLINK_NO_SHIFT) | BLINK_MOVE;
        } else {
            m_ChanceBlink = 0;
            switch (no) {
            case 0:
                displayScrollLayer(m_Layer[LAYER_CHANCE], false);
                break;
            case 1:
                displayScrollLayer(m_Layer[LAYER_CHANCE], false);
                break;
            }
        }
    }
}

void Slot1::moveChance() {
    if (m_ChanceBlink & BLINK_MOVE) {
        m_ChanceBlink++;
        if ((m_ChanceBlink & BLINK_COUNT) >= BLINK_TIME) {
            u16 blink = ~m_ChanceBlink & BLINK_DISP;
            blink |= m_ChanceBlink & (1 << BLINK_NO_SHIFT);
            blink |= BLINK_MOVE;
            m_ChanceBlink = blink;
            if (m_ChanceBlink & BLINK_DISP) {
                displayScrollLayer(m_Layer[LAYER_CHANCE], true);
            } else {
                displayScrollLayer(m_Layer[LAYER_CHANCE], false);
            }
        }
    }
}

void Slot1::setZfiver(u8 type) {
    if (type < ZFIVER_NUM && m_pZfiver && m_pZfiverL) {
        displayScrollLayer(m_Layer[LAYER_ZFIVER], false);
        displayScrollLayer(m_Layer[LAYER_ZFIVER_L], false);
        displayScrollLayer(m_Layer[LAYER_WFIVER], false);
        displayScrollLayer(m_Layer[LAYER_WFIVER_L], false);
        displayScrollLayer(m_Layer[LAYER_ZFIVER_BACK], false);
        displayScrollLayer(m_Layer[LAYER_ZFIVER_L_BACK], false);
        bitOff(m_Flag, FLAG_ZFIVER);
        switch (type) {
        case ZFIVER_OFF:
            break;
        case ZFIVER_ON:
            m_pZfiver->m_pPos->x = 0.0f;
            m_pZfiverL->m_pPos->x = 0.0f;
            displayScrollLayer(m_Layer[LAYER_ZFIVER], true);
            displayScrollLayer(m_Layer[LAYER_ZFIVER_BACK], true);
            bitOn(m_Flag, FLAG_ZFIVER);
            break;
        }
    }
}

void Slot1::moveZfiver() {
    if (m_pZfiver && m_pZfiverL && bitTest(m_Flag, FLAG_ZFIVER)) {
        m_pZfiver->m_pPos->x -= 1.0f;
        m_pZfiverL->m_pPos->x -= 1.0f;
        if (m_pZfiver->m_pPos->x < -130.0f) {
            m_pZfiver->m_pPos->x = 0.0f;
            m_pZfiverL->m_pPos->x = 0.0f;
        }
        if (m_pZfiver->m_pPos->x < -50.0f && m_pZfiver->m_pPos->x > -60.0f) {
            displayScrollLayer(m_Layer[LAYER_ZFIVER_L], true);
            displayScrollLayer(m_Layer[LAYER_ZFIVER_L_BACK], true);
        } else {
            displayScrollLayer(m_Layer[LAYER_ZFIVER_L], false);
            displayScrollLayer(m_Layer[LAYER_ZFIVER_L_BACK], false);
        }
    }
}
