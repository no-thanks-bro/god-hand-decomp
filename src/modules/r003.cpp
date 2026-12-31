#include <new>
#include <stl_algobase.h>

#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOl1c.h"
#include "cScenario.h"
#include "include_asm.h"
#include "rnd.h"
#include "types.h"
#include "vec.h"

/* the wind in the flags: a gust that runs from one to the next */
class cR003 {
public:
    f32 m_WindTime;  /* 0x0 */
    f32 m_WindWidth; /* 0x4 half the length of the gust */
    f32 m_WindSpeed; /* 0x8 */
};

static cR003 *pRoom;
inline cR003 *&Room() { return pRoom; }

static void taskEvent();

namespace {
static const char *FlagName[] = {"om030", "om031", "om032", "om033", "om034", "om035"};
const int FLAG_NUM = sizeof(FlagName) / sizeof(FlagName[0]);

void MoveFlag();
}

void R003Init() {
    Room() = new cR003;
    Room()->m_WindTime = 0.0f;
    Room()->m_WindWidth = 0.5f;
    Room()->m_WindSpeed = 0.01f;
    if (Event.isSetReserveEvent() && Event.isSetReserveEventPosition()) {
        Sce()->taskExec(taskEvent, -1);
    }
}

void R003Move() {
    MoveFlag();
}

static void taskEvent() {
    Event.playStartWait(Event.m_pReserve->m_EventNo);
    Event.beginReserveJump();
    Sce()->exit();
}

namespace {
inline f32 getWind(f32 time, f32 width) {
    f32 wind;
    if (time < width) {
        wind = time;
    } else {
        wind = width * 2.0f - time;
    }
    return wind;
}

inline void addWind(cOl1c *flag, const cVec &pos, f32 range, const cVec &dir, f32 power) {
    flag->m_Cloth.AddWind(pos, range, dir, power);
}

INCLUDE_ASM(MoveFlag__45_GLOBAL_$N$D__GodHand_prog_st0_r003.cpp46baaav);
}
