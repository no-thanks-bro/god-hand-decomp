#include "Sys.h"
#include "classFADE.h"
#include "display.h"

classFADE Fade;

void classFADE::start(u32 priority, u32 status, u32 blend, u32 from, u32 to, u32 time) {
    m_From.rgba = from;
    m_To.rgba = to;
    m_Priority = priority;
    m_Status = status | FADE_ON;
    m_Time = time;
    m_Time <<= Sys.m_FrameShift;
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

void classFADE::move() {
    int diff;
    u8 r, g, b, a;
    u32 color;

    if (stopCk(cSys::NOSTOP2_FADE)) {
        return;
    }
    if (!(m_Status & FADE_ON)) { 
        return;
    }
    if (m_Time == m_Count) {
        if (!(m_Status & FADE_KEEP)) {
            m_Status = 0;
        } else {
            m_Status |= FADE_END;
        }
        r = m_To.c.r;
        g = m_To.c.g;
        b = m_To.c.b;
        a = m_To.c.a;
        goto draw; /* this file is compiled without optimisation: the jump into the other branch is the one of the source */
    } else {
        r = m_From.c.r;
        diff = m_To.c.r - r;
        r += m_Count * diff / m_Time;
        g = m_From.c.g;
        diff = m_To.c.g - g;
        g += m_Count * diff / m_Time;
        b = m_From.c.b;
        diff = m_To.c.b - b;
        b += m_Count * diff / m_Time;
        a = m_From.c.a;
        diff = m_To.c.a - a;
        a += m_Count * diff / m_Time;
        m_Count++;
    draw:
        GP_INFO info;
        info.m_Flag = GP_INFO::TEST | GP_INFO::ALPHA;
        if (m_Status & FADE_NO_ZTEST2) {
            info.m_Test = 0x30000;
        } else if (m_Status & FADE_NO_ZTEST) {
            info.m_Test = 0x30000;
        } else {
            info.m_Test = 0x70000;
        }
        info.m_Alpha = m_Alpha;
        color = (a << 24) | (b << 16) | (g << 8) | r;
        Gp_draw_rect(m_X, m_Y, 0xFFFFL - m_Priority, m_W, m_H, color, 0.0f, &info, m_OtType, m_OtNo, 0);
    }
}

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

