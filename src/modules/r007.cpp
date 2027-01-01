#include <new>

#include "bit.h"
#include "BlackJack.h"
#include "cCoreSave.h"
#include "cGame.h"
#include "classFADE.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "pad.h"
#include "Poker.h"
#include "Sys.h"
#include "vec.h"

/* the tables of the casino: poker on one side, black jack on the other */
class cR007 {
public:
    Poker m_Poker;         /* 0x0000 */
    BlackJack m_BlackJack; /* 0x3060 */
};

static cR007 *pRoom;
inline cR007 *&Room() { return pRoom; }

static void taskPoker();
static void taskBlackJack();

void R007Init() {
    Room() = new cR007;
    if (Getplayer()) {
        if (Getplayer()->m_pPos->x > 0.0f) {
            if (Getplayer()->m_pPos->x < 10.0f) {
                Room()->m_Poker.Initialize(Poker::POKER_TYPE_0);
            } else if (Getplayer()->m_pPos->x < 20.0f) {
                Room()->m_Poker.Initialize(Poker::POKER_TYPE_1);
            } else if (Getplayer()->m_pPos->x < 30.0f) {
                Room()->m_Poker.Initialize(Poker::POKER_TYPE_2);
            } else if (Getplayer()->m_pPos->x < 40.0f) {
                Room()->m_Poker.Initialize(Poker::POKER_TYPE_3);
            }
            Sce()->taskExec(taskPoker, -1);
        } else {
            if (Getplayer()->m_pPos->z < 10.0f) {
                Room()->m_BlackJack.Initialize(BlackJack::BLACK_JACK_TYPE_0);
            } else if (Getplayer()->m_pPos->z < 20.0f) {
                Room()->m_BlackJack.Initialize(BlackJack::BLACK_JACK_TYPE_1);
            } else if (Getplayer()->m_pPos->z < 30.0f) {
                Room()->m_BlackJack.Initialize(BlackJack::BLACK_JACK_TYPE_2);
            } else if (Getplayer()->m_pPos->z < 40.0f) {
                Room()->m_BlackJack.Initialize(BlackJack::BLACK_JACK_TYPE_3);
            }
            Sce()->taskExec(taskBlackJack, -1);
        }
    }
    Game.m_NoSubScrTime = 15;
}

void R007Move() {
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_TEST) && (Sys.m_Key.m_Onon & KEY_TEST_GOLD)) {
        CoreSave.addGold(1000, false);
    }
    Game.m_NoSubScrTime = 15;
}

static void taskPoker() {
    bitOn(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL01);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
    Poker *pGame = &Room()->m_Poker;
    pGame->SetDefaultDisp();
    cVec pos;
    cVec at;
    at = pos = cVec(0.0f, 0.0f, 0.0f);
    pos.z += 1.0f;
    pGame->SetPokerCamera(pos, at);
    Sys.m_FrameRate = 1;
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    while (!Fade.isEnd()) {
        pGame->Move();
        pGame->Trans();
        Sce()->sleep(1);
    }
    while (!bitTest(pGame->m_Flag, Poker::FLAG_END)) {
        pGame->Main();
        Sce()->sleep(1);
    }
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    while (!Fade.isEnd()) {
        pGame->Move();
        pGame->Trans();
        Sce()->sleep(1);
    }
    pGame->ClearPokerCamera();
    pGame->Release();
    Sys.m_FrameRate = 2;
    bitOff(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_PL01);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_OM);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_PL);
    Sce()->beginRoomJump(Sce()->m_BackRoomNo, Sce()->getPos(), Sce()->m_BackAngY, 0, 0, 1);
    Sce()->exit();
}

static void taskBlackJack() {
    bitOn(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_PL01);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOn(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
    BlackJack *pGame = &Room()->m_BlackJack;
    pGame->SetDefaultDisp();
    cVec pos;
    cVec at;
    at = pos = cVec(0.0f, 0.0f, 0.0f);
    pos.z += 1.0f;
    pGame->SetBlackJackCamera(pos, at);
    Sys.m_FrameRate = 1;
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    while (!Fade.isEnd()) {
        pGame->Move();
        pGame->Trans();
        Sce()->sleep(1);
    }
    while (!bitTest(pGame->m_Flag, BlackJack::FLAG_END)) {
        pGame->Main();
        Sce()->sleep(1);
    }
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    while (!Fade.isEnd()) {
        pGame->Move();
        pGame->Trans();
        Sce()->sleep(1);
    }
    pGame->ClearBlackJackCamera();
    pGame->Release();
    Sys.m_FrameRate = 2;
    bitOff(Sys.m_StopFlag2, cSys::STOP2_FILTER);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_COCKPIT);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_EM);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_PL);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_PL01);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_OM);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_EFFECT);
    bitOff(Sys.m_StopFlag2, cSys::STOP2_SCROLL);
    bitOff(Sys.m_StopFlag[0], cSys::STOP_PL);
    Sce()->beginRoomJump(Sce()->m_BackRoomNo, Sce()->getPos(), Sce()->m_BackAngY, 0, 0, 1);
    Sce()->exit();
}
