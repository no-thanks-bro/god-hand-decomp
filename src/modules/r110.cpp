#include <new>

#include "Sys.h"
#include "bit.h"
#include "cEvent.h"
#include "cScenario.h"

class cR110 {
};

static cR110 *pRoom;

static void taskEvent();

void R110Init() {
    pRoom = new cR110;
    if (Event.isSetReserveEvent() && Event.isSetReserveEventPosition()) {
        Sce()->taskExec(taskEvent, -1);
    }
}

void R110Move() {
}

static void taskEvent() {
    bitOn(Sys.m_Flag584, cSys::FLAG584_SEPIA);
    Event.playStartWait(Event.m_pReserve->m_EventNo);
    bitOff(Sys.m_Flag584, cSys::FLAG584_SEPIA);
    Event.beginReserveJump();
    Sce()->exit();
}
