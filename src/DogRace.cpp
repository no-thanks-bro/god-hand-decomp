#include "DogRace.h"
#include "bit.h"
#include "cActionButton.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCoreSave.h"
#include "cDvd.h"
#include "cIDManager.h"
#include "classFADE.h"
#include "cSceAtManager.h"
#include "cScenario.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "fpu.h"
#include "memory.h"
#include "motion.h"
#include "objScroll.h"
#include "pad.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "Sys.h"

static cVec BetDogPos(0.45f, -0.21f, 0.95f);
static cVec BetDogRot(0.0f, -0.20944f, 0.0f);
static cVec BetCamPos(0.0f, 0.0f, 3.0f);
static cVec BetCamTarget(0.0f, 0.0f, 0.0f);
static cVec RaceCamPos(-25.84f, 1.59f, -9.72f);
static cVec RaceCamTarget(-33.13f, 0.22f, -5.92f);
static f32 GoalZ = -45.55f;

static DOG_PARAM DogParam[DogRace::DOG_NUM][DogRace::DOG_KIND_NUM] = {
    {
        {DogRaceDog::MESS_JAMBALICIOUS, 5, 1.02f, 2.0f, 1.28f, 0.0f, 20, 0.85f, 1.05f},
        {DogRaceDog::MESS_AMATERASU, 16, 1.07f, 5.0f, 1.35f, 0.0f, 35, 0.85f, 1.0f},
        {DogRaceDog::MESS_DIRTY_SANCHEZ, 12, 0.95f, 1.0f, 1.3f, 0.0f, 10, 0.95f, 1.1f},
        {DogRaceDog::MESS_FANBOY, 6, 1.01f, -1.0f, 1.18f, 0.0f, 15, 0.85f, 1.05f},
        {DogRaceDog::MESS_CHICHI_HUAHUA, 1, 1.06f, 3.0f, 1.25f, 0.0f, 80, 0.7f, 1.15f}
    },
    {
        {DogRaceDog::MESS_MIKAMIS_HEAD, 10, 0.97f, -5.0f, 1.35f, 0.0f, 5, 0.85f, 1.15f},
        {DogRaceDog::MESS_MASSIVE_DAMAGE, 8, 1.0f, 0.0f, 1.15f, 0.0f, 10, 0.9f, 1.1f},
        {DogRaceDog::MESS_LEG_HUMPER, 4, 1.04f, -2.0f, 1.13f, 0.0f, 5, 0.85f, 1.15f},
        {DogRaceDog::MESS_CHUCKS_BEARD, 12, 0.92f, 5.0f, 1.1f, 0.0f, 1, 1.05f, 1.15f},
        {DogRaceDog::MESS_EL_PEDRO_LOCO, 7, 0.98f, -1.0f, 1.2f, 0.0f, 5, 0.85f, 1.15f}
    },
    {
        {DogRaceDog::MESS_MACHO_SUAVE, 16, 0.95f, 3.0f, 1.35f, 0.0f, 50, 0.85f, 1.15f},
        {DogRaceDog::MESS_FISSION_MAILED, 11, 1.03f, 1.0f, 1.13f, 0.0f, 10, 0.85f, 1.15f},
        {DogRaceDog::MESS_FLEA_FAST, 6, 1.06f, 4.0f, 1.23f, 0.0f, 1, 0.85f, 1.05f},
        {DogRaceDog::MESS_SEXY_MAID, 10, 1.0f, 1.0f, 1.12f, 0.0f, 15, 0.85f, 1.1f},
        {DogRaceDog::MESS_GENERAL_LEE, 12, 0.98f, 3.0f, 1.14f, 0.0f, 5, 0.85f, 1.15f}
    },
    {
        {DogRaceDog::MESS_37_IN_A_ROW, 7, 0.98f, 2.0f, 1.18f, 0.0f, 5, 0.95f, 1.15f},
        {DogRaceDog::MESS_SALTY_DOG, 5, 1.02f, -1.0f, 1.12f, 0.0f, 5, 0.85f, 1.15f},
        {DogRaceDog::MESS_MOJO, 8, 1.04f, 5.0f, 1.07f, 0.0f, 5, 0.95f, 1.15f},
        {DogRaceDog::MESS_BOOM_HEADSHOT, 16, 1.01f, -2.0f, 1.11f, 0.0f, 20, 0.85f, 1.05f},
        {DogRaceDog::MESS_LUCKY_CLOVER, 1, 0.98f, 2.0f, 1.23f, 0.0f, 1, 1.0f, 1.15f}
    },
    {
        {DogRaceDog::MESS_BURRITO_LIBRE, 13, 1.07f, 3.0f, 1.21f, 0.0f, 20, 0.85f, 1.15f},
        {DogRaceDog::MESS_VIEWTIFUL_PUP, 3, 0.96f, 5.0f, 1.31f, 0.0f, 15, 0.9f, 1.1f},
        {DogRaceDog::MESS_49_CENT, 1, 1.08f, -5.0f, 1.05f, 0.0f, 90, 0.85f, 1.15f},
        {DogRaceDog::MESS_MORE_COWBELL, 4, 1.03f, 3.0f, 1.19f, 0.0f, 1, 0.95f, 1.05f},
        {DogRaceDog::MESS_WHIPS_CHAINS, 9, 0.92f, -3.0f, 1.08f, 0.0f, 5, 0.95f, 1.15f}
    }
};

DogRace::DogRace() : m_Flag(0) {
    int i;
    m_pCamera = 0;
    m_AtNo = 0xFFFF;
    for (i = 0; i < DOG_NUM * 2; i++) {
        m_pDoor[i] = 0;
    }
    for (i = 0; i < DOG_NUM; i++) {
        m_pGoal[i] = 0;
    }
    for (i = 0; i < DOG_NUM; i++) {
        m_pStart[i] = 0;
    }
}

void DogRace::Initialize() {
    displayScrollLayer(LAYER_RACE, false);
    m_pStart[0] = (objScroll *)scrArray.SearchScroll("poly1");
    m_pStart[1] = (objScroll *)scrArray.SearchScroll("poly2");
    m_pStart[2] = (objScroll *)scrArray.SearchScroll("poly3");
    m_pStart[3] = (objScroll *)scrArray.SearchScroll("poly4");
    m_pStart[4] = (objScroll *)scrArray.SearchScroll("poly5");
    m_pDoor[0] = (objScroll *)scrArray.SearchScroll("_5door_r");
    m_pDoor[1] = (objScroll *)scrArray.SearchScroll("_5door_l");
    m_pDoor[2] = (objScroll *)scrArray.SearchScroll("_4door_r");
    m_pDoor[3] = (objScroll *)scrArray.SearchScroll("_4door_l");
    m_pDoor[4] = (objScroll *)scrArray.SearchScroll("_3door_r");
    m_pDoor[5] = (objScroll *)scrArray.SearchScroll("_3door_l");
    m_pDoor[6] = (objScroll *)scrArray.SearchScroll("_2door_r");
    m_pDoor[7] = (objScroll *)scrArray.SearchScroll("_2door_l");
    m_pDoor[8] = (objScroll *)scrArray.SearchScroll("_1door_r");
    m_pDoor[9] = (objScroll *)scrArray.SearchScroll("_1door_l");
}

void DogRace::init() {
    displayScrollLayer(LAYER_RACE, true);
    m_Flag = 0;
    setStep(STEP_BET);
    m_Select = 0;
    m_Bet = 0;
    if (CoreSave.getClearNum() != 0 || CoreSave.ckClearStage(CLEAR_STAGE)) {
        m_BetMax = BET_MAX_CLEAR;
    } else {
        m_BetMax = BET_MAX;
    }
    for (int i = 0; i < DOG_NUM; i++) {
        m_pGoal[i] = 0;
    }
    for (int i = 0; i < DOG_NUM; i++) {
        DOG_PARAM param = DogParam[i][irand() % DOG_KIND_NUM];
        if (param.m_Wait >= 16 || param.m_Wait * 2 >= frand(0.0f, 100.0f)) {
            param.m_Wait = 30;
        }
        m_Dog[i].initialize(i, param);
    }
    {
        DogRaceDog *pDog[DOG_NUM];
        for (int i = 0; i < DOG_NUM; i++) {
            pDog[i] = &m_Dog[i];
        }
        for (int i = 0; i < DOG_NUM - 1; i++) {
            for (int j = i + 1; j < DOG_NUM; j++) {
                if (pDog[i]->m_Ability < pDog[j]->m_Ability) {
                    DogRaceDog *pTemp = pDog[i];
                    pDog[i] = pDog[j];
                    pDog[j] = pTemp;
                }
            }
        }
        int oddsRange[DOG_NUM][2] = {{20, 50}, {30, 80}, {50, 100}, {80, 150}, {100, 200}};
        int odds;
        odds = irand() % (oddsRange[0][1] - oddsRange[0][0]) + oddsRange[0][0];
        pDog[0]->m_Odds = odds;
        if (odds >= oddsRange[1][0]) {
            odds = odds + irand() % (oddsRange[1][1] - odds);
        } else {
            odds = irand() % (oddsRange[1][1] - oddsRange[1][0]) + oddsRange[1][0];
        }
        pDog[1]->m_Odds = odds;
        if (odds >= oddsRange[2][0]) {
            odds = odds + irand() % (oddsRange[2][1] - odds);
        } else {
            odds = irand() % (oddsRange[2][1] - oddsRange[2][0]) + oddsRange[2][0];
        }
        pDog[2]->m_Odds = odds;
        if (odds >= oddsRange[3][0]) {
            odds = odds + irand() % (oddsRange[3][1] - odds);
        } else {
            odds = irand() % (oddsRange[3][1] - oddsRange[3][0]) + oddsRange[3][0];
        }
        pDog[3]->m_Odds = odds;
        if (odds >= oddsRange[4][0]) {
            odds = odds + irand() % (oddsRange[4][1] - odds);
        } else {
            odds = irand() % (oddsRange[4][1] - oddsRange[4][0]) + oddsRange[4][0];
        }
        pDog[4]->m_Odds = odds;
    }
    closeDoor(0, false);
    closeDoor(1, false);
    closeDoor(2, false);
    closeDoor(3, false);
    closeDoor(4, false);
    m_pData = 0;
    char path[64];
    getIDManager()->getLocalFileName(path, "iddograce", -1);
    eDvdId id = Dvd.ReadAlloc(path, (void **)&m_pData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    if (id == 0) {
        return;
    }
    Dvd.CheckWait(id);
    IDSys->pManager->setIDData((eIdData)ID_DATA_DOG_RACE, m_pData);
    m_BetId.initialize();
    m_StartId.initialize();
    m_ResultId.initialize();
    setCamera(BetCamPos, BetCamTarget);
    m_BetId.setBetMax(m_BetMax);
    m_BetId.setBet(0);
    m_BetId.setGold(CoreSave.getGold());
    m_BetId.setPage(DogRaceBetId::PAGE_SELECT);
    m_BetId.setName(0, m_Dog[0].getName());
    m_BetId.setName(1, m_Dog[1].getName());
    m_BetId.setName(2, m_Dog[2].getName());
    m_BetId.setName(3, m_Dog[3].getName());
    m_BetId.setName(4, m_Dog[4].getName());
    m_BetId.setOdds(0, m_Dog[0].getOdds());
    m_BetId.setOdds(1, m_Dog[1].getOdds());
    m_BetId.setOdds(2, m_Dog[2].getOdds());
    m_BetId.setOdds(3, m_Dog[3].getOdds());
    m_BetId.setOdds(4, m_Dog[4].getOdds());
}

void DogRace::release() {
    for (int i = 0; i < DOG_NUM; i++) {
        m_Dog[i].release();
    }
    m_ResultId.release();
    m_StartId.release();
    m_BetId.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_DOG_RACE);
    if (m_pData) {
        cHeap::owner(m_pData)->free(m_pData);
    }
    resetCamera();
}

void DogRace::SetActBtn() {
    g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_DOG_RACE, ACT_BTN_TYPE_0, (void *)startTask, this, ACT_FUNC_CALL);
}

int DogRace::startTask(DogRace *pRace) {
    g_SceAt.SetDisable(pRace->m_AtNo);
    return g_Sce->taskExec((void *)mainTask, pRace, -1);
}

void DogRace::mainTask(DogRace *pRace) {
    g_Sce->startSoftEvent(SOFT_EVENT_0);
    bitOffTop(Sys.m_StopFlag, cSys::NOSTOP_KEY);
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    while (!Fade.isEnd()) {
        g_Sce->sleep(1);
    }
    pRace->init();
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
    bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
    while (!bitTest(pRace->m_Flag, FLAG_END)) {
        pRace->move();
        g_Sce->sleep(1);
    }
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_OM);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
    bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
    pRace->release();
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    while (!Fade.isEnd()) {
        g_Sce->sleep(1);
    }
    Snd.BattleBgmAllPauseOff(20.0f);
    Fade.kill();
    g_SceAt.SetEnable(pRace->m_AtNo);
    g_Sce->endSoftEvent();
    g_Sce->exit();
}

static void (DogRace::*StepFunc[DogRace::STEP_NUM])() = {
    &DogRace::moveBet,
    &DogRace::moveRace,
    &DogRace::moveResult,
    &DogRace::moveEnd
};

void DogRace::move() {
    (this->*StepFunc[m_Step])();
    moveDoor();
}

void DogRace::moveBet() {
    switch (m_SubStep) {
    case BET_INIT:
        m_Select = 0;
        for (int i = 0; i < DOG_NUM; i++) {
            m_Dog[i].setPos(BetDogPos);
            m_Dog[i].setRot(BetDogRot);
            m_Dog[i].setMotionWait();
            if (i == m_Select) {
                m_Dog[i].setDisp(true);
            } else {
                m_Dog[i].setDisp(false);
            }
            m_Dog[i].setStat2();
            bitOn(m_Dog[i].m_pObj->m_Stat, cOm71::STAT_NO_SPEED);
        }
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        m_SubStep++;
        break;
    case BET_FADE:
        if (Fade.isEnd()) {
            m_SubStep++;
        }
        break;
    case BET_SELECT:
        moveTestKey();
        bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_GAME); /* FAKE: the game takes the address of this flag here; what it asked for is gone */
        if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            if (Sys.m_Key.m_Onon & KEY_LIST_UP) {
                m_Select--;
                if (m_Select < 0) {
                    m_Select = DOG_NUM - 1;
                }
            } else if (Sys.m_Key.m_Onon & KEY_LIST_DOWN) {
                m_Select++;
                if (m_Select >= DOG_NUM) {
                    m_Select = 0;
                }
            }
            for (int i = 0; i < DOG_NUM; i++) {
                m_Dog[i].setDisp(i == m_Select);
            }
            m_BetId.setSelect(m_Select);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            m_BetId.setPage(DogRaceBetId::PAGE_BET);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
            m_SubStep += 2;
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_SubStep++;
        }
        break;
    case BET_CANCEL:
        if (Fade.isEnd()) {
            setStep(STEP_END);
        }
        break;
    case BET_GOLD:
        if (Sys.m_Key.m_Onon & KEY_LIST_UP) {
            if (m_Bet < m_BetMax && CoreSave.getGold() >= BET_UNIT) {
                CoreSave.subGold(BET_UNIT);
                m_Bet += BET_UNIT;
                m_BetId.setBet(m_Bet);
                m_BetId.setGold(CoreSave.getGold());
                Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            }
        } else if (Sys.m_Key.m_Onon & KEY_LIST_DOWN) {
            if (m_Bet > 0) {
                CoreSave.addGold(BET_UNIT, false);
                m_Bet -= BET_UNIT;
                m_BetId.setBet(m_Bet);
                m_BetId.setGold(CoreSave.getGold());
                Snd.SeCall(SE_BLK_CORE, SE_NO_CURSOR, -1, -1, 0, 0);
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_Bet > 0) {
                Snd.BattleBgmAllPause(20.0f);
                Snd.SeCall(SE_BLK_CORE, SE_NO_DECIDE, -1, -1, 0, 0);
                Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
                m_SubStep++;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            CoreSave.addGold(m_Bet, false);
            m_Bet = 0;
            m_BetId.setBet(0);
            m_BetId.setGold(CoreSave.getGold());
            Snd.SeCall(SE_BLK_CORE, SE_NO_CANCEL, -1, -1, 0, 0);
            m_BetId.setPage(DogRaceBetId::PAGE_SELECT);
            m_SubStep -= 2;
        }
        break;
    case BET_END:
        if (Fade.isEnd()) {
            setStep(STEP_RACE);
        }
        break;
    }
    m_BetId.move();
    m_BetId.trans();
}

void DogRace::moveRace() {
    switch (m_SubStep) {
    case RACE_INIT:
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_OM);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
        bitOffTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
        for (int i = 0; i < DOG_NUM; i++) {
            if (m_pStart[i]) {
                m_Dog[i].setPos(*m_pStart[i]->m_pPos);
            }
            m_Dog[i].setRot(cVec(0.0f, PI, 0.0f));
            m_Dog[i].show();
            bitOff(m_Dog[i].m_pObj->m_Stat, cOm71::STAT_NO_SPEED);
            SetMotionStep(m_Dog[i].m_pObj, 1.0f);
        }
        setCamera(RaceCamPos, RaceCamTarget);
        m_Se[SE_NOISE] = Snd.SeCall(SE_BLK_ROOM, SE_NO_NOISE, m_pCamera->m_Pos.v, 0, 0);
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        m_SubStep++;
        break;
    case RACE_FADE:
        if (Fade.isEnd()) {
            Snd.BgmEventStart(BGM_REQ_DOG_RACE, 0, 0);
            m_StartId.startCount();
            m_SubStep++;
        }
        break;
    case RACE_COUNT:
        if (m_StartId.isCountEnd()) {
            openDoor(0, true);
            openDoor(1, true);
            openDoor(2, true);
            openDoor(3, true);
            openDoor(4, true);
            m_Se[SE_START] = Snd.SeCall(SE_BLK_ROOM, SE_NO_START, m_pCamera->m_Pos.v, 0, 0);
            m_SubStep++;
        }
        break;
    case RACE_RUN: {
        moveFall();
        moveSpurt();
        moveStart();
        moveCamera();
        checkSpurtSe();
        cVec pos;
        for (int i = 0; i < DOG_NUM; i++) {
            m_Dog[i].getPos(pos);
            if (pos.z <= GoalZ) {
                m_StartId.setGoal(DogRaceStartId::GOAL_IN);
                m_Timer = 30;
                m_SubStep++;
                break;
            }
        }
        break;
    }
    case RACE_FIRST:
        if (countDown()) {
            m_Timer = 60;
            m_SubStep++;
        }
        break;
    case RACE_LAST:
        if (countDown()) {
            cVec pos;
            int isAll = 1;
            for (int i = 0; i < DOG_NUM; i++) {
                m_Dog[i].getPos(pos);
                if (pos.z > GoalZ) {
                    isAll = 0;
                }
            }
            if (isAll) {
                Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
                Snd.SeStop((eSndId)m_Se[SE_NOISE]);
                Snd.SeStop((eSndId)m_Se[SE_START]);
                Snd.SeStop((eSndId)m_Se[SE_SPURT]);
                m_SubStep++;
            }
        }
        break;
    case RACE_END:
        if (Fade.isEnd()) {
            setStep(STEP_RESULT);
        }
        break;
    }
    cVec pos;
    switch (m_Select) {
    case 0:
        m_Dog[0].getPos(pos);
        pos.y += 0.6f;
        pos.z += 0.2f;
        break;
    case 1:
        m_Dog[1].getPos(pos);
        pos.y += 0.5f;
        pos.z += 0.2f;
        break;
    case 2:
        m_Dog[2].getPos(pos);
        pos.y += 0.4f;
        pos.z += 0.2f;
        break;
    case 3:
        m_Dog[3].getPos(pos);
        pos.y += 0.4f;
        pos.z += 0.2f;
        break;
    case 4:
        m_Dog[4].getPos(pos);
        pos.y += 0.4f;
        pos.z += 0.2f;
        break;
    }
    if (pos.z > GoalZ - 10.0f) {
        m_StartId.setMark(pos, pos.z > GoalZ - 10.0f);
    }
    checkGoal();
    m_StartId.move();
    m_StartId.trans();
}

void DogRace::moveResult() {
    switch (m_SubStep) {
    case RESULT_INIT:
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_FILTER);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_COCKPIT);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EM);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL01);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_EFFECT);
        bitOnTop(&Sys.m_StopFlag2, cSys::NOSTOP2_SCROLL);
        setCamera(BetCamPos, BetCamTarget);
        for (int i = 0; i < DOG_NUM; i++) {
            if (i == m_Select) {
                m_Dog[i].setPos(BetDogPos);
                m_Dog[m_Select].setRot(BetDogRot);
                m_Dog[m_Select].setDisp(true);
                m_Dog[m_Select].setStat2();
                bitOn(m_Dog[m_Select].m_pObj->m_Stat, cOm71::STAT_NO_SPEED);
                if (m_pGoal[i]) {
                    if (m_pGoal[0]->m_No == m_Select) {
                        m_Dog[m_Select].setMotionWin();
                        m_WinGold = m_Dog[m_Select].getOdds() * m_Bet / 10;
                        m_ResultId.setWinGold(m_WinGold);
                        m_ResultId.setGold(CoreSave.getGold());
                        m_ResultId.setResult(true, true);
                    } else {
                        m_Dog[m_Select].setMotionLose();
                        m_WinGold = 0;
                        m_ResultId.setWinGold(0);
                        m_ResultId.setGold(CoreSave.getGold());
                        m_ResultId.setResult(true, false);
                    }
                }
            } else {
                m_Dog[i].setDisp(false);
            }
        }
        for (int i = 0; i < DOG_NUM; i++) {
            if (m_pGoal[i]->m_No == m_Select) {
                m_ResultId.setCursor(i);
                m_ResultId.setCursorMove(true);
                break;
            }
        }
        for (int i = 0; i < DOG_NUM; i++) {
            if (m_pGoal[i]) {
                m_ResultId.setRank(i, m_pGoal[i]->m_No, m_pGoal[i]->m_Param.m_Name);
            }
        }
        Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
        m_SubStep++;
        break;
    case RESULT_FADE:
        if (Fade.isEnd()) {
            if (m_pGoal[0]) {
                if (m_pGoal[0]->m_No == m_Select) {
                    Snd.BgmEventStart(BGM_REQ_DOG_RACE_WIN, 0, 0);
                    Snd.SeCall(SE_BLK_CORE, SE_NO_WIN, m_pCamera->m_Pos.v, 0, 0);
                } else {
                    Snd.BgmEventStart(BGM_REQ_DOG_RACE_LOSE, 0, 0);
                    Snd.SeCall(SE_BLK_CORE, SE_NO_LOSE, m_pCamera->m_Pos.v, 0, 0);
                }
            }
            m_Timer = 60;
            m_SubStep++;
        }
        break;
    case RESULT_WAIT:
        if (countDown()) {
            m_PayNum = m_WinGold / PAY_GOLD;
            m_SubStep++;
        }
        break;
    case RESULT_GOLD:
        if ((Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) || m_PayNum == 0) {
            CoreSave.addGold(m_PayNum * PAY_GOLD, false);
            CoreSave.initAddGold();
            m_WinGold = 0;
            m_SubStep++;
        } else {
            CoreSave.addGold(PAY_GOLD, false);
            m_WinGold -= PAY_GOLD;
            m_PayNum--;
        }
        m_ResultId.setWinGold(m_WinGold);
        m_ResultId.setGold(CoreSave.getGold());
        break;
    case RESULT_KEY:
        if (Sys.m_Key.m_Push & (KEY_MENU_DECIDE | KEY_MENU_CANCEL)) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
            m_SubStep++;
        }
        break;
    case RESULT_END:
        if (Fade.isEnd()) {
            setStep(STEP_END);
        }
        break;
    }
    m_ResultId.move();
    m_ResultId.trans();
}

void DogRace::moveEnd() {
    switch (m_SubStep) {
    case 0:
        Snd.BgmEventFade(BGM_REQ_DOG_RACE_WIN, 15.0f, 0.0f, -1.0f);
        Snd.BgmEventFade(BGM_REQ_DOG_RACE_LOSE, 15.0f, 0.0f, -1.0f);
        displayScrollLayer(LAYER_RACE, false);
        Cockpit->m_PrintData.resetGold();
        m_Flag |= 1 << FLAG_END;
        m_SubStep++;
        break;
    }
}

void DogRace::setCamera(cVec pos, cVec target) {
    CamManager.setSubScrCamera(0);
    m_pCamera = &CamManager.m_SubScrCamera;
    m_pCamera->m_Pos = pos;
    m_pCamera->m_Target = target;
}

void DogRace::moveCamera() {
    cVec dir = RaceCamTarget - RaceCamPos;
    if (m_pCamera->m_Target.z > -35.0f) {
        DogRaceDog *pDog = getRank(0);
        if (pDog) {
            cVec pos;
            pDog->getPos(pos);
            if (pos.z < m_pCamera->m_Target.z) {
                m_pCamera->m_Target.z += (pos.z - m_pCamera->m_Target.z) * 0.1f;
                m_pCamera->m_Pos.z = m_pCamera->m_Target.z - dir.z;
            }
        }
    } else {
        DogRaceDog *pDog = getRank(0);
        if (pDog) {
            cVec pos;
            pDog->getPos(pos);
            f32 z = pos.z - 1.5f;
            if (z < m_pCamera->m_Target.z) {
                m_pCamera->m_Target.z += (z - m_pCamera->m_Target.z) * 0.1f;
            }
            m_pCamera->m_Pos.z += (m_pCamera->m_Target.z - m_pCamera->m_Pos.z) * 0.001f;
            if (m_pCamera->m_Target.z < m_pCamera->m_Pos.z) {
                m_pCamera->m_Pos.z = m_pCamera->m_Target.z;
            }
        }
    }
}

void DogRace::resetCamera() {
    CamManager.setPlCamera(0);
}

void DogRace::moveSpurt() {
    DogRaceDog *pDog = m_Dog;
    for (int i = 0; i < DOG_NUM; i++, pDog++) {
        if (!bitTest(pDog->m_Flag, DogRaceDog::FLAG_SPURT)) {
            DOG_PARAM param;
            pDog->getParam(param);
            f32 spurtPos = param.m_SpurtPos + -30.0f;
            cVec pos;
            pDog->getPos(pos);
            if (pos.z <= spurtPos) {
                SetMotionStep(pDog->m_pObj, param.m_SpurtSpeed);
                bitOn(pDog->m_Flag, DogRaceDog::FLAG_SPURT);
            }
        }
    }
}

void DogRace::moveStart() {
    for (int i = 0; i < DOG_NUM; i++) {
        if (!bitTest(m_Dog[i].m_Flag, DogRaceDog::FLAG_START)) {
            if (m_Dog[i].countWait()) {
                DOG_PARAM param;
                m_Dog[i].getParam(param);
                bitOn(m_Dog[i].m_Flag, DogRaceDog::FLAG_START);
                m_Dog[i].m_pObj->SetMotionRun();
                m_Dog[i].setSpeed(param.m_StartSpeed);
            }
        }
    }
}

void DogRace::moveFall() {
    DogRaceDog *pDog = m_Dog;
    for (int i = 0; i < DOG_NUM; i++, pDog++) {
        DOG_PARAM param;
        pDog->getParam(param);
        if (param.m_FallPos != 0.0f && !bitTest(pDog->m_Flag, DogRaceDog::FLAG_NO_FALL)) {
            cVec pos;
            pDog->getPos(pos);
            DOG_PARAM param;
            pDog->getParam(param);
            if (param.m_FallPos > pos.z) {
                pDog->m_pObj->SetMotionKokeru();
                bitOn(pDog->m_Flag, DogRaceDog::FLAG_NO_FALL);
            }
        }
    }
}

void DogRace::openDoor(u16 no, bool isMove) {
    if (no < DOG_NUM) {
        int right = no * 2;
        int left = no * 2 + 1;
        u32 open = no + FLAG_DOOR_OPEN;
        u32 move = no + FLAG_DOOR_MOVE;
        if (isMove) {
            clearFlag(open);
            setFlag(move);
        } else if (m_pDoor[right] && m_pDoor[left]) {
            m_pDoor[right]->m_Rot.y = PI / 2.0f;
            m_pDoor[left]->m_Rot.y = -PI / 2.0f;
            m_pDoor[right]->calcParts();
            m_pDoor[left]->calcParts();
            setFlag(open);
            clearFlag(move);
        }
    }
}

void DogRace::closeDoor(u16 no, bool isMove) {
    if (no < DOG_NUM) {
        int right = no * 2;
        int left = no * 2 + 1;
        u32 open = no + FLAG_DOOR_OPEN;
        u32 move = no + FLAG_DOOR_MOVE;
        if (isMove) {
            setFlag(open);
            setFlag(move);
        } else if (m_pDoor[right] && m_pDoor[left]) {
            m_pDoor[right]->m_Rot.y = 0.0f;
            m_pDoor[left]->m_Rot.y = 0.0f;
            m_pDoor[right]->calcParts();
            m_pDoor[left]->calcParts();
            clearFlag(open);
            clearFlag(move);
        }
    }
}

void DogRace::moveDoor() {
    f32 speed = PI / 10.0f;
    f32 angle = PI / 2.0f;
    for (int i = 0; i < DOG_NUM; i++) {
        int right = i * 2;
        int left = i * 2 + 1;
        u32 open = i + FLAG_DOOR_OPEN;
        u32 move = i + FLAG_DOOR_MOVE;
        if (ckFlag(move) && m_pDoor[right] && m_pDoor[left]) {
            if (!ckFlag(open)) {
                u8 endNum = 0;
                m_pDoor[right]->m_Rot.y += speed;
                if (m_pDoor[right]->m_Rot.y >= angle) {
                    m_pDoor[right]->m_Rot.y = angle;
                    endNum++;
                }
                m_pDoor[right]->calcParts();
                m_pDoor[left]->m_Rot.y -= speed;
                if (m_pDoor[left]->m_Rot.y <= -angle) {
                    m_pDoor[left]->m_Rot.y = -angle;
                    endNum++;
                }
                m_pDoor[left]->calcParts();
                if (endNum == 2) {
                    setFlag(open);
                    clearFlag(move);
                    Snd.SeCall(SE_BLK_ROOM, SE_NO_DOOR, m_pDoor[right]->m_Rot.v, 0, 0);
                }
            } else {
                u8 endNum = 0;
                m_pDoor[right]->m_Rot.y -= speed;
                if (m_pDoor[right]->m_Rot.y <= 0.0f) {
                    m_pDoor[right]->m_Rot.y = 0.0f;
                    endNum++;
                }
                m_pDoor[right]->calcParts();
                m_pDoor[left]->m_Rot.y += speed;
                if (m_pDoor[left]->m_Rot.y >= 0.0f) {
                    m_pDoor[left]->m_Rot.y = 0.0f;
                    endNum++;
                }
                m_pDoor[left]->calcParts();
                if (endNum == 2) {
                    clearFlag(open);
                    clearFlag(move);
                }
            }
        }
    }
}

DogRaceDog *DogRace::getRank(u8 rank) {
    if (rank >= DOG_NUM) {
        return 0;
    }
    DogRaceDog *pDog[DOG_NUM];
    for (int i = 0; i < DOG_NUM; i++) {
        pDog[i] = &m_Dog[i];
    }
    for (int i = 0; i < DOG_NUM - 1; i++) {
        for (int j = i + 1; j < DOG_NUM; j++) {
            cVec pos[2];
            pDog[i]->getPos(pos[0]);
            pDog[j]->getPos(pos[1]);
            if (pos[0].z > pos[1].z) {
                DogRaceDog *pTemp = pDog[i];
                pDog[i] = pDog[j];
                pDog[j] = pTemp;
            }
        }
    }
    return pDog[rank];
}

void DogRace::checkGoal() {
    DogRaceDog *pDog[DOG_NUM];
    for (int i = 0; i < DOG_NUM; i++) {
        pDog[i] = 0;
    }
    DogRaceDog **ppGoal = m_pGoal;
    int num = 0;
    for (int i = 0; i < DOG_NUM; i++) {
        DogRaceDog *pNow = &m_Dog[i];
        if (!bitTest(pNow->m_Flag, DogRaceDog::FLAG_GOAL)) {
            cVec pos;
            pNow->getPos(pos);
            if (pos.z <= GoalZ + 0.2f) {
                pDog[num++] = pNow;
                bitOn(pNow->m_Flag, DogRaceDog::FLAG_GOAL);
                bitOn(pNow->m_Flag, DogRaceDog::FLAG_NO_FALL);
            }
        }
    }
    for (int i = 0; i < num - 1; i++) {
        for (int j = i + 1; j < num; j++) {
            if (pDog[i] && pDog[j]) {
                cVec pos[2];
                f32 dist[2];
                pDog[i]->getPos(pos[0]);
                pDog[j]->getPos(pos[1]);
                dist[0] = fpuAbs(GoalZ - pos[0].z);
                dist[1] = fpuAbs(GoalZ - pos[1].z);
                if (dist[0] > dist[1]) {
                    DogRaceDog *pTemp = pDog[i];
                    pDog[i] = pDog[j];
                    pDog[j] = pTemp;
                }
            }
        }
    }
    int no = 0;
    for (int i = 0; i < DOG_NUM; i++) {
        if (ppGoal[i] == 0) {
            ppGoal[i] = pDog[no++];
        }
    }
}

void DogRace::checkSpurtSe() {
    if (!bitTest(m_Flag, FLAG_SPURT_SE)) {
        DogRaceDog *pDog = getRank(0);
        if (pDog && bitTest(pDog->m_Flag, DogRaceDog::FLAG_SPURT)) {
            m_Se[SE_SPURT] = Snd.SeCall(SE_BLK_ROOM, SE_NO_SPURT, m_pCamera->m_Pos.v, 0, 0);
            m_Flag |= 1 << FLAG_SPURT_SE;
        }
    }
}

void DogRace::moveTestKey() {
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_TEST) && (Sys.m_Key.m_Onon & KEY_TEST_GOLD)) {
        CoreSave.addGold(TEST_GOLD, false);
        m_BetId.setGold(CoreSave.getGold());
    }
}
