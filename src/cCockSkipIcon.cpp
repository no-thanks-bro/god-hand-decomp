#include "cCockSkipIcon.h"
#include "Sys.h"

void cCockSkipIcon::systemInit() {
    cCockBase::systemInit();
    m_IsShow = 0;
}

void cCockSkipIcon::roomInit() {
    cCockBase::roomInit();
    if (Sys.m_RoomNo == 0x20) {
        m_OffsetX = -130.0f;
        m_OffsetY = 5.0f;
    } else {
        m_OffsetX = 0.0f;
        m_OffsetY = 0.0f;
    }
}

void cCockSkipIcon::move() {
    if (m_IsShow) {
        field_0x78 = 0;
    } else {
        field_0x78 = 1;
    }
    m_IsShow = 0;
}

void cCockSkipIcon::trans() {
}
