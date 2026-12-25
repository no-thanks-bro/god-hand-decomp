/* 90.32%, 31 instructions of 31, with the first solid taken out by an inline function that gets the head of the list by reference (without it 70.97%, 30 of 31).
   Left: the loop ends with bnez and a copy of `this` in $v1, the game reads m_pSolid again: lw v1,4(s0); bnel; lw a2,4(s0).
   Excluded, all 70.97%: while, while (1), do, for, a local for the solid, a test before delete, the inline function with the unit as parameter, a getter for m_pSolid.
   Next idea: the inline function as a member of the unit, or one that also returns the next solid. */
#include "cCollisionSolidManage.h"

static inline void releaseFirst(cCollisionSolid *&pTop) {
    cCollisionSolid *p = pTop;
    cCollisionSolid *pNext = p->m_pNext;
    delete p;
    pTop = pNext;
}

void cCollisionSolidManageUnit::releaseAll() {
    while (m_pSolid) {
        releaseFirst(m_pSolid);
        s_SolidNum--;
    }
}
