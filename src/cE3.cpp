#include <new>
#include "bg_mode.h"
#include "bit.h"
#include "cE3.h"
#include "classFADE.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "cWorldTime.h"
#include "moji.h"
#include "pad.h"
#include "Sys.h"

cE3 g_E3;

void cE3::init() {
    m_Mode = MODE_PLAY;
    m_Step = 0;
}

void cE3::menu() {
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        return;
    }
    if (!Sys.m_Pad[1].m_Connected) {
        return;
    }
    if (m_TimeLimit > 0) {
        printf(10, 16, 50, 50, 0, 0, "TIME LIMIT = %d [min]", m_TimeLimit);
    } else {
        printf(10, 16, 50, 50, 0, 0, "TIME LIMIT = unlimited");
    }
    if (Sys.m_Pad[1].m_Onon & PAD_RIGHT) {
        m_TimeLimit++;
    }
    if (Sys.m_Pad[1].m_Onon & PAD_LEFT) {
        m_TimeLimit--;
    }
    m_TimeLimit = m_TimeLimit < 0 ? 0 : m_TimeLimit > 120 ? 120 : m_TimeLimit;
}

void cE3::move() {
    switch (m_Mode) {
    case MODE_PLAY:
        movePlay();
        break;
    case MODE_ENDING:
        moveEnding();
        break;
    }
}

void cE3::movePlay() {
    if (Sys.m_RoomNo == ROOM_TITLE) {
        return;
    }
    if (!bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_TITLE) && bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_DOOR_JUMP)) {
        return;
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_GAME)) {
        return;
    }
    if (m_TimeLimit > 0) {
        u32 minute;
        WorldTime.getGlobalHMS(0, &minute, 0);
        if (minute >= m_TimeLimit) {
            setEnding(true);
        }
        g_Sce->debugPrint("limit=%d", m_TimeLimit * 1800 - WorldTime.m_GlobalTime);
    }
    if (flagTest((const int &)Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        setEnding(true);
    }
}

void cE3::moveEnding() {
    switch (m_Step) {
    case 0:
        if (m_Fade) {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 60);
        } else {
            Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0xFF000000, 60);
        }
        m_Step++;
    case 1:
        if (Fade.isEnd()) {
            bitOn(Sys.m_StopFlag[0], cSys::STOP_PL);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_EM);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_OM);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_EFFECT);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_SCROLL);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_VIB);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_CAMERA);
            bitOn(Sys.m_StopFlag[0], cSys::STOP_LIGHT);
            Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
            Fade.kill();
            m_Step++;
        }
        break;
    case 2:
        bitOff(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        bitOn(Sys.m_Flag584, cSys::FLAG584_SOFT_RESET);
        break;
    }
}

void cE3::setEnding(bool fade) {
    bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_UNPLAYABLE);
    bitOn(Sys.m_Flag5e4[0], cSys::FLAG5E4_SOFT_EVENT);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_TIME);
    KeyStop();
    bitOn(Sys.m_StopFlag[0], cSys::STOP_ACT_BTN);
    bitOn(Sys.m_StopFlag[0], cSys::STOP_SCE_AT);
    bitOn(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
    Getplayer()->m_MutekiTime = 100.0f;
    m_Fade = fade;
    m_Mode = MODE_ENDING;
}
