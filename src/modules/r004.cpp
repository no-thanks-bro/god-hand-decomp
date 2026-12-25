#include <new>

#include "cEvent.h"
#include "cScenario.h"
#include "include_asm.h"

class cR004 {
};

static cR004 *pRoom;

static void taskEvent();

void R004Init() {
    pRoom = new cR004;
    if (Event.isSetReserveEvent() && Event.isSetReserveEventPosition()) {
        Sce()->taskExec(taskEvent, -1);
    }
}

void R004Move() {
}

static void taskEvent() {
    Event.playStartWait(Event.m_pReserve->m_EventNo);
    Event.beginReserveJump();
    Sce()->exit();
}

INCLUDE_DATA
