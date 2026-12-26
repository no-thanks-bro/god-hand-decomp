/* 0x1dfde0, 81%, whole; the order of all calls is right. Left: the second wait for the fade (it draws m_Id) is entered at its test with `b` in the game,
   ours has the test twice; the fourth wait, with the same text, has it twice in the game too. The address of Fade is then made anew in the loop, ours keeps it in $s5;
   the other saved registers follow from that. Excluded: for (;;), while (1), do with break, continue, == false, an inline function for one or both waits.
   Next idea: something between setCamera and the loop that belongs to it, or CoreSave held in $fp because it is used once more. */
#include "Slot1.h"

void Slot1::mainTask(Slot1 *pSlot) {
    g_Sce->startSoftEvent(SOFT_EVENT_0);
    bitOffTop(Sys.m_StopFlag, 6);
    Snd.BattleBgmAllPause(20.0f);
    Fade.start(0, 10, 0, 0, 0xFF000000, 15);
    while (!Fade.isEnd()) {
        g_Sce->sleep(1);
    }
    Snd.BgmEventStart((eBgmReqNo)49, 0, 0);
    Sys.m_FrameRate = 1;
    pSlot->m_Flag = 0;
    pSlot->setStep(STEP_BET);
    pSlot->m_BetNum = 0;
    pSlot->m_NextPatt = SlotReelBase::PATT_ANY;
    pSlot->setButton(0, false, false);
    pSlot->setButton(1, false, false);
    pSlot->setButton(2, false, false);
    pSlot->set777(false, false);
    pSlot->setBar(false, false);
    pSlot->setTreasure(false, false);
    pSlot->setPrize(false, false);
    pSlot->m_Id.initialize((eIdNo)0);
    pSlot->m_Id.setGold(CoreSave.getGold());
    pSlot->m_Id.move();
    pSlot->m_Id.trans();
    pSlot->setDisp(true);
    pSlot->setCamera(cVec(1.5f, 133.4301f, 505.6223f), cVec(1.5f, 133.4301f, 90.8088f));
    Fade.start(0, 10, 0, 0xFF000000, 0, 15);
    while (!Fade.isEnd()) {
        pSlot->m_Id.move();
        pSlot->m_Id.trans();
        g_Sce->sleep(1);
    }
    Fade.kill();
    while (!bitTest(pSlot->m_Flag, FLAG_END)) {
        pSlot->move();
        g_Sce->sleep(1);
    }
    Snd.BgmEventFade((eBgmReqNo)49, 15.0f, 0.0f, -1.0f);
    Fade.start(0, 10, 0, 0, 0xFF000000, 15);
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
    resetCamera();
    Fade.start(0, 10, 0, 0xFF000000, 0, 15);
    g_Sce->sleep(15);
    Fade.kill();
    g_SceAt.SetEnable(pSlot->m_AtNo);
    g_Sce->endSoftEvent();
    g_Sce->exit();
}
