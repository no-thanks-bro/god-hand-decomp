/* The whole file of r003: 10 of 12 functions match (R003Move, taskEvent, all inline functions).
   R003Init 75.8%: the same instructions, other order: the game stores m_WindSpeed, m_WindWidth, m_WindTime after the pointer and keeps the address
   of the pointer in $s0 over the call. Tried: a local for the object, the plain pointer. Next idea: a constructor, or the form Room()->.
   MoveFlag 52.0%, 223 instead of 222 instructions: one float register too many ($f26): a constant is taken out of the loop that the game loads inside it
   (0.5 is loaded behind the test of the flag). The game reads the number of the flags from .rodata (lwc1, cvt.s.w) for the length of the gust,
   but has the constant 6 in the loop: it goes through a reference there, as in an inline function with const int & (range.h). One try so far. */
#include <new>
#include <stl_algobase.h>

#include "cEvent.h"
#include "cObjBaseArray.h"
#include "cOl1c.h"
#include "cScenario.h"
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
const char *FlagName[] = {"om030", "om031", "om032", "om033", "om034", "om035"};
const int FLAG_NUM = sizeof(FlagName) / sizeof(FlagName[0]);

void MoveFlag();
}

void R003Init() {
    pRoom = new cR003;
    pRoom->m_WindTime = 0.0f;
    pRoom->m_WindWidth = 0.5f;
    pRoom->m_WindSpeed = 0.01f;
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
void MoveFlag() {
    for (int i = 0; i < FLAG_NUM; i++) {
        cOl1c *flag = (cOl1c *)objbaseArray.SearchOM(FlagName[i]);
        if (flag) {
            cVec move;
            cVec dir;
            VecRotVec(move, cVec(frand(-0.5f, 0.5f), frand(0.0f, 1.0f), 0.2f) * 1.0f, flag->m_Rot, 0);
            VecRotVec(dir, cVec(0.0f, 0.0f, -1.0f), flag->m_Rot, 0);
            if (Rnd() < 8) {
                cVec pos = *flag->m_pPos + move;
                flag->m_Cloth.AddWind(pos, 0.7f, dir, frand(0.05f, 0.15f));
            }
            f32 time = Room()->m_WindTime - i * 0.5f;
            f32 wind = time < Room()->m_WindWidth ? time : Room()->m_WindWidth * 2.0f - time;
            if (wind < 0.0f) {
                wind = 0.0f;
            }
            f32 power = wind < Room()->m_WindWidth ? wind : Room()->m_WindWidth;
            flag->m_Cloth.AddWind(*flag->m_pPos, 3.0f, dir, power);
            Room()->m_WindTime += Room()->m_WindSpeed;
            if (Room()->m_WindWidth * 2.0f + FLAG_NUM * 0.5f < Room()->m_WindTime) {
                Room()->m_WindTime = 0.0f;
                Room()->m_WindWidth = frand(0.2f, 0.5f);
                Room()->m_WindSpeed = frand(0.0001f, 0.05f);
            }
        }
    }
}
}
