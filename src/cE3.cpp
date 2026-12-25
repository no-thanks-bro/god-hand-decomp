#include <new>
#include "cE3.h"
#include "include_asm.h"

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

INCLUDE_ASM(moveEnding__3cE3);

INCLUDE_ASM(setEnding__3cE3b);

INCLUDE_ASM(func_00201F20);

INCLUDE_ASM(debugPrint__9cScenarioPCce);

INCLUDE_ASM(func_00201F80);
