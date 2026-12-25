/* breakGroup__5cOl12Uii: 81.9%, [flow]: the compiler copies the test of the loop in front of it (duplicate_loop_exit_test) and moves the end out of the loop. The game begins with a
   jump to the test at the bottom and reads the table in each round, [n][0] and [n][1] with an address of their own.
   Tried: for, while, while (1), for (;;) with the exit first, `&&`, `||`, two breaks, m_PartsNum through a getter, first and number through inline functions, a struct for the table.
   Next: something in the test that forbids the copy (more than 20 instructions, a label of an inline function with a branch). */
#include <new>
#include "cOl12.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "rnd.h"

/* the first joint of a group and the number of joints */
static const u8 PartsGroup[cOl12::GROUP_NUM][2] = {
    { 0, 1 }, { 1, 1 }, { 2, 1 }, { 3, 5 }, { 8, 5 }, { 13, 6 }
};

void cOl12::breakGroup(u32 no, int group) {
    bitOnTop(m_BrokenFlag, no);
    setMeshDispFromLayer(no, false);
    setMeshDispFromLayer(no | LAYER_PIECES, true);
    setMeshTransFromLayer(no, false);
    setMeshTransFromLayer(no | LAYER_PIECES, false);
    m_ModelFlag |= 0x10000;
    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.02f;
    for (int i = PartsGroup[group][0]; i < PartsGroup[group][0] + PartsGroup[group][1] && m_PartsNum != i; i++) {
        startPiece(i, speed, rotSpeed, group);
    }
}
