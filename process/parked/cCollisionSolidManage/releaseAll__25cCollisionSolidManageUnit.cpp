/* 70.97%, 30 instructions of 31. `this` gets $s1 and the next solid $s0, the game has them the other way round, and the loop ends with bnel.
   Excluded: do/while inside an if, the solid in a local first, a test before delete. Next idea: an inline function that takes one solid out of the list. */
#include "cCollisionSolidManage.h"

void cCollisionSolidManageUnit::releaseAll() {
    while (m_pSolid) {
        cCollisionSolid *pNext = m_pSolid->m_pNext;
        delete m_pSolid;
        m_pSolid = pNext;
        s_SolidNum--;
    }
}
