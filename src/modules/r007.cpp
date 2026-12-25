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
#include "types.h"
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
    if (bitCk(Sys.m_Flag58c, 9) && (Sys.m_Key.m_Onon & 0x33000000000)) { /* GUESS: gold for the developers */
        CoreSave.addGold(1000, false);
    }
    Game.m_NoSubScrTime = 15;
}

static void taskPoker() {
    bitOn(Sys.m_StopFlag2, 26);
    bitOn(Sys.m_StopFlag2, 25);
    bitOn(Sys.m_StopFlag2, 30);
    bitOn(Sys.m_StopFlag2, 31);
    bitOn(Sys.m_StopFlag2, 21);
    bitOn(Sys.m_StopFlag2, 28);
    bitOn(Sys.m_StopFlag2, 27);
    bitOn(Sys.m_StopFlag[0], 31);
    Poker *game = &Room()->m_Poker;
    game->SetDefaultDisp();
    cVec pos;
    cVec at;
    at = pos = cVec(0.0f, 0.0f, 0.0f);
    pos.z += 1.0f;
    game->SetPokerCamera(pos, at);
    Sys.m_FrameRate = 1;
    Fade.start(0, 10, 0, 0xFF000000, 0, 15);
    while (!Fade.isEnd()) {
        game->Move();
        game->Trans();
        Sce()->sleep(1);
    }
    while (!bitTest(game->m_Flag, Poker::FLAG_END)) {
        game->Main();
        Sce()->sleep(1);
    }
    Fade.start(0, 10, 0, 0, 0xFF000000, 15);
    while (!Fade.isEnd()) {
        game->Move();
        game->Trans();
        Sce()->sleep(1);
    }
    game->ClearPokerCamera();
    game->Release();
    Sys.m_FrameRate = 2;
    bitOff(Sys.m_StopFlag2, 26);
    bitOff(Sys.m_StopFlag2, 25);
    bitOff(Sys.m_StopFlag2, 30);
    bitOff(Sys.m_StopFlag2, 31);
    bitOff(Sys.m_StopFlag2, 21);
    bitOff(Sys.m_StopFlag2, 29);
    bitOff(Sys.m_StopFlag2, 28);
    bitOff(Sys.m_StopFlag2, 27);
    bitOff(Sys.m_StopFlag[0], 31);
    Sce()->beginRoomJump(Sce()->m_BackRoomNo, Sce()->getPos(), Sce()->m_BackAngY, 0, 0, 1);
    Sce()->exit();
}

static void taskBlackJack() {
    bitOn(Sys.m_StopFlag2, 26);
    bitOn(Sys.m_StopFlag2, 25);
    bitOn(Sys.m_StopFlag2, 30);
    bitOn(Sys.m_StopFlag2, 31);
    bitOn(Sys.m_StopFlag2, 21);
    bitOn(Sys.m_StopFlag2, 28);
    bitOn(Sys.m_StopFlag2, 27);
    bitOn(Sys.m_StopFlag[0], 31);
    BlackJack *game = &Room()->m_BlackJack;
    game->SetDefaultDisp();
    cVec pos;
    cVec at;
    at = pos = cVec(0.0f, 0.0f, 0.0f);
    pos.z += 1.0f;
    game->SetBlackJackCamera(pos, at);
    Sys.m_FrameRate = 1;
    Fade.start(0, 10, 0, 0xFF000000, 0, 15);
    while (!Fade.isEnd()) {
        game->Move();
        game->Trans();
        Sce()->sleep(1);
    }
    while (!bitTest(game->m_Flag, BlackJack::FLAG_END)) {
        game->Main();
        Sce()->sleep(1);
    }
    Fade.start(0, 10, 0, 0, 0xFF000000, 15);
    while (!Fade.isEnd()) {
        game->Move();
        game->Trans();
        Sce()->sleep(1);
    }
    game->ClearBlackJackCamera();
    game->Release();
    Sys.m_FrameRate = 2;
    bitOff(Sys.m_StopFlag2, 26);
    bitOff(Sys.m_StopFlag2, 25);
    bitOff(Sys.m_StopFlag2, 30);
    bitOff(Sys.m_StopFlag2, 31);
    bitOff(Sys.m_StopFlag2, 21);
    bitOff(Sys.m_StopFlag2, 29);
    bitOff(Sys.m_StopFlag2, 28);
    bitOff(Sys.m_StopFlag2, 27);
    bitOff(Sys.m_StopFlag[0], 31);
    Sce()->beginRoomJump(Sce()->m_BackRoomNo, Sce()->getPos(), Sce()->m_BackAngY, 0, 0, 1);
    Sce()->exit();
}
