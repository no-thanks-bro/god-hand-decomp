#include <new>
#include "cCockpit.h"
#include "CasinoWork.h"
#include "bit.h"
#include "cCoreSave.h"
#include "cGame.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cScrSpriteDraw.h"
#include "cSnd.h"
#include "classFADE.h"
#include "pad.h"
#include "string.h"
#include "Sys.h"

static cCockpit CockpitWork;
cCockpit *Cockpit = &CockpitWork;

int cCockpit::entry(cCockBase *pPart, int no) {
    int entryNo = getFreeEntry();
    if (entryNo < 0) {
        return 0;
    }
    m_Entry[entryNo].pPart = pPart;
    m_Entry[entryNo].no = no;
    return 1;
}

int cCockpit::getFreeEntry() {
    for (int i = 0; i < ENTRY_NUM; i++) {
        if (!m_Entry[i].pPart) {
            return i;
        }
    }
    return -1;
}

void cCockpit::systemInit() {
    memset(m_Entry, 0, sizeof(m_Entry));
    entry(&m_Rader, 1);
    entry(&m_PlBar, 3);
    entry(&m_Roulette, 6);
    entry(&m_EmBar, 4);
    entry(&m_ActButton, 7);
    entry(&m_Alert, 8);
    entry(&m_Mess, 14);
    entry(&m_GetPoint, 9);
    entry(&m_Scroll, 15);
    entry(&m_Item, 16);
    entry(&m_PrintData, 17);
    m_GameOver.systemInit();
    m_Loading.systemInit();
    m_BossBar.systemInit();
    m_MiddleBoss.systemInit();
    m_LastBossBar.systemInit();
    m_Tutorial.systemInit();
    for (int i = 0; i < ENTRY_NUM; i++) {
        if (m_Entry[i].pPart) {
            m_Entry[i].pPart->systemInit();
        }
    }
    m_Step = STEP_GAME_OVER;
}

void cCockpit::roomInit() {
    for (int i = 0; i < ENTRY_NUM; i++) {
        if (m_Entry[i].pPart) {
            m_Entry[i].pPart->roomInit();
        }
    }
    m_Step = STEP_GAME_OVER;
    startSlide(0);
}

void cCockpit::move() {
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME)) {
        return;
    }
    if (!bitCk(Sys.m_StopFlag, cSys::STOP_COCKPIT)) {
        if (!(Sys.m_Flag5e4[0] & cSys::MASK5E4_TITLE)) {
            beginMove();
        }
        m_BossBar.move();
        m_MiddleBoss.move();
        m_LastBossBar.move();
        m_Tutorial.move();
        for (int i = 0; i < ENTRY_NUM; i++) {
            if (m_Entry[i].pPart && !m_Entry[i].pPart->m_IsNoMove) {
                m_Entry[i].pPart->move();
            }
        }
    } else if (bitCk(Sys.m_StopFlag, cSys::STOP_COCKPIT)) {
        m_Mess.move();
    }
    if (isBossBar() || isMiddleBoss() || isLastBossBar()) {
        m_PrintData.setFlag2();
    }
    if (isBossBar() || isMiddleBoss()) {
        m_Scroll.setFlag1();
    } else if (isLastBossBar()) {
        m_Scroll.setFlag2();
    }
    if (bitCk(&Sys.m_Flag584, cSys::FLAG584_SEPIA)) {
        ScrDraw->clearZ(OT_TYPE_6, 5);
    }
}

/* GUESS: the name. The game stands still under the words for its end */
inline void stopGame() {
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_PL);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_EM);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_OM);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_EFFECT);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_OBJ);
    bitOnTop(Sys.m_StopFlag, cSys::NOSTOP_VIB);
    g_ps2.Pad_act_all_stop();
    for (s16 blk = 0; blk < SE_BLK_NUM; blk++) {
        Snd.SeFadeOutBlk(blk, 10);
    }
}

void cCockpit::trans() {
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME)) {
        return;
    }
    if (flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER) && !(Sys.m_Flag58c[2] & cSys::FLAG594_E3)) {
        switch (m_Step) {
        case STEP_GAME_OVER:
            m_GameOver.roomInit();
            m_Step++;
            m_Timer = 150;
            if (g_Sce->m_IsExtraGame) {
                Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
                m_Timer = 30;
                m_Step = STEP_EXTRA_GAME;
            } else if (bitTest(g_CasinoWork.m_Flag, CasinoWork::BIT_KUROHUKU)) {
                Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 30);
                m_Timer = 30;
                m_Step = STEP_KUROHUKU;
            }
            break;
        case STEP_WAIT:
            if (m_Timer > 0) {
                m_Timer--;
            } else {
                stopGame();
            }
            m_GameOver.move();
            m_GameOver.trans();
            if (m_GameOver.isEnd()) {
                m_Step++;
                Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0xFF000000, 1);
            }
            break;
        case STEP_CONTINUE: {
            Game.m_Step = cGame::STEP_ROOM_EXIT;
            Game.m_ExitStep = 0;
            Game.field_0x002 = 0;
            Game.field_0x003 = 0;
            cRoomJump jump(Sys.m_pRoomJumpTbl);
            if (m_GameOver.m_IsYes) {
                Sys.m_Flag584 |= cSys::MASK584_CONTINUE;
            } else if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) {
                cVec pos = Sys.m_NextPos;
                f32 angY = Sys.m_NextAngY;
                jump.setNextPos(0, 0, 0);
                Sys.m_NextPos = pos;
                Sys.m_NextAngY = angY;
            } else {
                jump.setNextPos(ROOM_TITLE, 0, 0);
            }
            bitOn(Sys.m_Flag58c, cSys::FLAG58C_FORCE_JUMP);
            bitOff(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            m_Step = STEP_GAME_OVER;
            break;
        }
        case STEP_EXTRA_GAME:
            if (m_Timer > 0) {
                m_Timer--;
            } else {
                stopGame();
                bitOff(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
                g_Sce->endExtraGame();
                m_Step++;
            }
            break;
        case STEP_KUROHUKU:
            if (m_Timer > 0) {
                m_Timer--;
            } else {
                stopGame();
                bitOff(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
                g_Sce->endKurohukuBattle();
                m_Step++;
            }
            break;
        }
        return;
    }
    if (!bitCk(&Sys.m_StopFlag2, cSys::STOP2_COCKPIT)) {
        m_BossBar.trans();
        m_MiddleBoss.trans();
        m_LastBossBar.trans();
        m_Tutorial.trans();
        for (int i = 0; i < ENTRY_NUM; i++) {
            if (m_Entry[i].pPart && !m_Entry[i].pPart->m_IsNoTrans) {
                m_Entry[i].pPart->trans();
            }
        }
    } else if (bitCk(&Sys.m_StopFlag2, cSys::STOP2_COCKPIT)) {
        m_Mess.trans();
    }
}

void cCockpit::beginMove() { /* does nothing */
}

void cCockpit::startSlide(int isOut) {
    for (int i = 0; i < ENTRY_NUM; i++) {
        cCockBase *pPart = m_Entry[i].pPart;
        if (pPart) {
            pPart->m_IsSlide = 1;
            pPart->m_IsSlideOut = isOut;
        }
    }
}

void cCockpit::beginRoomExit() { /* does nothing */
}

void cCockpit::roomExit() {
    m_Item.roomExit();
    m_BossBar.roomExit();
    m_MiddleBoss.roomExit();
    m_LastBossBar.roomExit();
    m_Tutorial.roomExit();
    m_PlBar.initData();
}
