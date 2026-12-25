#include <new>
#include "bg_mode.h"
#include "bit.h"
#include "cE3.h"
#include "classFADE.h"
#include "cPlBase.h"
#include "include_asm.h"
#include "pad.h"
#include "Sys.h"

void cE3::init() {
    m_Mode = MODE_PLAY;
    m_Step = 0;
}

INCLUDE_ASM(menu__3cE3);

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

INCLUDE_ASM(movePlay__3cE3);

void cE3::moveEnding() {
    switch (m_Step) {
    case 0:
        if (m_Fade) {
            Fade.start(0, 10, 0, 0, 0xFF000000, 60);
        } else {
            Fade.start(0, 10, 0, 0xFF000000, 0xFF000000, 60);
        }
        m_Step++;
    case 1:
        if (Fade.isEnd()) {
            bitOn(Sys.m_StopFlag[0], 31);
            bitOn(Sys.m_StopFlag[0], 30);
            bitOn(Sys.m_StopFlag[0], 29);
            bitOn(Sys.m_StopFlag[0], 28);
            bitOn(Sys.m_StopFlag[0], 27);
            bitOn(Sys.m_StopFlag[0], 26);
            bitOn(Sys.m_StopFlag[0], 23);
            bitOn(Sys.m_StopFlag[0], 14);
            Set_bg_mode(BG_MODE_COLOR, 0, 0, 0);
            Fade.kill();
            m_Step++;
        }
        break;
    case 2:
        bitOff(Sys.m_Flag584, 3);
        bitOn(Sys.m_Flag584, 15);
        break;
    }
}

void cE3::setEnding(bool fade) {
    bitOn(Sys.m_Flag5e4[0], 30);
    bitOn(Sys.m_Flag5e4[0], 6);
    bitOn(Sys.m_StopFlag[0], 13);
    KeyStop();
    bitOn(Sys.m_StopFlag[0], 22);
    bitOn(Sys.m_StopFlag[0], 20);
    bitOn(Sys.m_Flag584, 3);
    Getplayer()->m_MutekiTime = 100.0f;
    m_Fade = fade;
    m_Mode = MODE_ENDING;
}

INCLUDE_ASM(func_00201F20);

INCLUDE_ASM(debugPrint__9cScenarioPCce);

INCLUDE_ASM(func_00201F80);
