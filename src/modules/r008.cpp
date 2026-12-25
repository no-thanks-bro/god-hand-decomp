#include <new>

#include "cEvent.h"
#include "cScenario.h"
#include "include_asm.h"

class cR008 {
};

static cR008 *pRoom;

static void taskEvent();

void R008Init() {
    pRoom = new cR008;
    if (Event.isSetReserveEvent() && Event.isSetReserveEventPosition()) {
        Sce()->taskExec(taskEvent, -1);
    }
}

void R008Move() {
}

static void taskEvent() {
    Event.playStartWait(Event.m_pReserve->m_EventNo);
    Event.beginReserveJump();
    Sce()->exit();
}

INCLUDE_DATA
