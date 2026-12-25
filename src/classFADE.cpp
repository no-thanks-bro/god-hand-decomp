#include "Sys.h"
#include "classFADE.h"
#include "display.h"
#include "include_asm.h"

void classFADE::start(u32 priority, u32 status, u32 blend, u32 from, u32 to, u32 time) {
    m_From.rgba = from;
    m_To.rgba = to;
    m_Priority = priority;
    m_Status = status | FADE_ON;
    m_Time = time;
    m_Time <<= Sys.m_Unknown564;
    m_Count = 0;
    m_X = (0x800 - DISPLAY_W / 2) << 4;
    m_Y = DISPLAY_TOP << 4;
    m_W = 512 * 16;
    m_H = 448 * 16;
    switch (blend) {
    case FADE_BLEND_NORMAL:
        m_Alpha = 0x8000000044;
        break;
    case FADE_BLEND_ADD:
        m_Alpha = 0x8000000029;
        break;
    case FADE_BLEND_SUB:
        m_Alpha = 0x80000000A1;
        break;
    }
    setOt(OT_TYPE_7, 1);
}

INCLUDE_ASM(move__9classFADE);

void classFADE::kill() {
    m_Status = 0;
}

u8 classFADE::status() {
    return m_Status;
}

void classFADE::setOt(eOtType type, u32 no) {
    m_OtType = type;
    m_OtNo = no;
}

void classFADE::init() {
}

INCLUDE_ASM(stopCk__FUi);

INCLUDE_ASM(__7GP_INFO);

INCLUDE_ASM(bitCkTop__FPCUiUi);
