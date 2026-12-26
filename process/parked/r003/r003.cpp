/* The whole file of r003: 10 of 12 functions match (R003Move, taskEvent, all inline functions).
   R003Init 97.0%: only m_WindWidth is stored before m_WindSpeed, the game has them the other way round (the constants are loaded in our order).
   All six orders of the three statements in the constructor were tried. Next idea: a base class or a member that sets one of them.
   MoveFlag 93.7%, 222 of 222 instructions: only the address of FLAG_NUM (.rodata) is wrong. The game builds the whole address again in the loop (lui, addiu, lwc1 0(v0)):
   very likely the address was taken out of the loop as one value and got no register, like &dir, which matches since the two calls go through addWind.
   Here only its upper half is taken out and takes $fp from the table FlagName. Excluded: a local reference or pointer (96.4%, the address is joined with the load),
   volatile, two uses of getDelay, a return by reference. Next idea: a function that takes the number of the flags by reference and uses it in two places far apart. */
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
    cR003() {
        m_WindTime = 0.0f;
        m_WindWidth = 0.5f;
        m_WindSpeed = 0.01f;
    }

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
    Room() = new cR003;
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

inline f32 getDelay(const int &no) { return no * 0.5f; }

inline void addWind(cOl1c *flag, const cVec &pos, f32 range, const cVec &dir, f32 power) {
    flag->m_Cloth.AddWind(pos, range, dir, power);
}

void MoveFlag() {
    for (int i = 0; i < FLAG_NUM; i++) {
        cOl1c *flag = (cOl1c *)objbaseArray.SearchOM(FlagName[i]);
        if (flag) {
            cVec move;
            cVec dir;
            VecRotVec(move, cVec(frand(-0.5f, 0.5f), frand(0.0f, 1.0f), 0.2f) * 1.0f, flag->m_Rot, 0);
            dir = cVec(0.0f, 0.0f, -1.0f);
            if (Rnd() < 8) {
                cVec pos = *flag->m_pPos + move;
                f32 power = frand(0.05f, 0.15f);
                addWind(flag, pos, 0.7f, dir, power);
            }
            f32 time = Room()->m_WindTime - i * 0.5f;
            f32 wind = getWind(time, Room()->m_WindWidth);
            if (wind < 0.0f) {
                wind = 0.0f;
            }
            f32 power = wind < Room()->m_WindWidth ? wind : Room()->m_WindWidth;
            addWind(flag, *flag->m_pPos, 3.0f, dir, power);
            f32 delay = getDelay(FLAG_NUM);
            Room()->m_WindTime += Room()->m_WindSpeed;
            if (Room()->m_WindWidth * 2.0f + delay < Room()->m_WindTime) {
                Room()->m_WindTime = 0.0f;
                Room()->m_WindWidth = frand(0.2f, 0.5f);
                Room()->m_WindSpeed = frand(0.0001f, 0.05f);
            }
        }
    }
}
}
