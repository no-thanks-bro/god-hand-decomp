/* r110, whole file: all its functions match (try.py --image r110, the task with -f taskEvent__Fv@r110:0x210). Waits only for bit.h: put the #include in the place
   of the stand-ins and move the file to src/modules/. getReserveJumpPosition stays open as in r002. */
#include <new>

#include "Sys.h"
#include "cEvent.h"
#include "cScenario.h"
#include "include_asm.h"

/* stand-ins: begin (bit.h) */
inline void bitOn(u32 &flag, int no) { flag |= 1 << no; }
inline void bitOff(u32 &flag, int no) { flag &= ~(1 << no); }
/* stand-ins: end */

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
    bitOn(Sys.m_Flag584, 17);
    Event.playStartWait(Event.m_pReserve->m_EventNo);
    bitOff(Sys.m_Flag584, 17);
    Event.beginReserveJump();
    Sce()->exit();
}

INCLUDE_DATA
