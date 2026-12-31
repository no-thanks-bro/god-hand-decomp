#include "cCockEventEdge.h"
#include "cScrSpriteDraw.h"
#include "Sys.h"

void cCockEventEdge::systemInit() {
    m_Count = COUNT_MAX;
    m_IsHold = 0;
    m_IsOn = 0;
}

void cCockEventEdge::roomInit() {
    m_Count = COUNT_MAX;
    m_IsHold = 0;
    m_IsOn = 0;
}

void cCockEventEdge::move() {
    if (Sys.m_RoomNo == ROOM_TITLE) {
        return;
    }
    if (m_IsHold) {
        return;
    }
    if (Sys.m_Flag5e4[0] & cSys::MASK5E4_UNPLAYABLE) {
        m_Count--;
    } else if (m_IsOn) {
        m_Count--;
    } else {
        m_Count++;
    }
    m_Count = m_Count < 0 ? 0 : m_Count > COUNT_MAX ? COUNT_MAX : m_Count;
}

void cCockEventEdge::trans() {
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUB_SCR)) {
        return;
    }
    if (Sys.m_RoomNo == ROOM_TITLE) {
        return;
    }
    ScrDraw->drawInit();
    ScrDraw->drawPolyF(0.0f, 0.0f, 512.0f, 4.0f, 0);
    ScrDraw->drawPolyF(0.0f, 445.0f, 512.0f, 3.0f, 0);
}
