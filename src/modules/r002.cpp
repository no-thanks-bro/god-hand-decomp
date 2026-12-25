#include <new>

#include "cEvent.h"
#include "cScenario.h"
#include "include_asm.h"

class cR002 {
};

static cR002 *pRoom;

static void taskEvent();

void R002Init() {
    pRoom = new cR002;
    if (Event.isSetReserveEvent() && Event.isSetReserveEventPosition()) {
        Sce()->taskExec(taskEvent, -1);
    }
}

void R002Move() {
}

static void taskEvent() {
    Event.playStartWait(Event.m_pReserve->m_EventNo);
    Event.beginReserveJump();
    Sce()->exit();
}

INCLUDE_DATA
