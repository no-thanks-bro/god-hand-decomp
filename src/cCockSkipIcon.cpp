#include "cCockSkipIcon.h"
#include "Sys.h"

void cCockSkipIcon::systemInit() {
    cCockBase::systemInit();
    m_IsShow = 0;
}

void cCockSkipIcon::roomInit() {
    cCockBase::roomInit();
    if (Sys.m_RoomNo == ROOM_TITLE) {
        m_OffsetX = -130.0f;
        m_OffsetY = 5.0f;
    } else {
        m_OffsetX = 0.0f;
        m_OffsetY = 0.0f;
    }
}

void cCockSkipIcon::move() {
    if (m_IsShow) {
        m_IsNoTrans = 0;
    } else {
        m_IsNoTrans = 1;
    }
    m_IsShow = 0;
}

void cCockSkipIcon::trans() {
}
