/* 85.00%, only registers: `this` gets $s2 and pObj $s1, the game has them the other way round; the first unit is loaded once and copied to $s0.
   Excluded: the first unit in a local before the test, one return per test, one variable for the walk and the new unit, the body inside of the if.
   Next idea: addSphere of the unit has the same form and matches; an inline function for the last unit of the list. */
#include "cCollisionSolidManage.h"

void cCollisionSolidManage::CreateUnit(cGameObj *pObj, cCollisionSolidManageUnit::ePRIORITY priority, f32 rate) {
    if (!pObj || findUnit(pObj)) {
        return;
    }
    cCollisionSolidManageUnit *pUnit;
    if (m_pTop) {
        cCollisionSolidManageUnit *p = m_pTop;
        while (p->m_pNext) {
            p = p->m_pNext;
        }
        pUnit = p->m_pNext = new cCollisionSolidManageUnit(pObj, priority, rate);
    } else {
        pUnit = m_pTop = new cCollisionSolidManageUnit(pObj, priority, rate);
    }
    if (pUnit) {
        m_Num++;
    }
}
