#include "cCockBase.h"
#include "include_asm.h"

void cCockBase::systemInit() {
    m_SlideStartX = 0.0f;
    m_SlideStartY = 0.0f;
    m_SlideEndX = 0.0f;
    m_SlideEndY = 0.0f;
    m_OffsetX = 0.0f;
    m_OffsetY = 0.0f;
    field_0x68 = 0.0f;
    field_0x6c = 0.0f;
    m_SlideFrames = 0;
    m_SlideCount = 0;
    m_IsStop = 0;
    m_IsSlide = 0;
    m_IsSlideOut = 0;
    field_0x77 = 0;
    field_0x78 = 0;
    m_State = 0;
    field_0x7a = 0;
    field_0x7b = 0;
    field_0x7c = 0;
}

void cCockBase::roomInit() {
    m_IsStop = 0;
    m_State = 0;
    field_0x7a = 0;
    field_0x7b = 0;
    field_0x7c = 0;
}

INCLUDE_ASM(move__9cCockBase);

void cCockBase::trans() {
}
