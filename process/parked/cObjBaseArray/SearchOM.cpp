/* 89%. The range check is solved: toFlag of range.h, the limits as parameters of type int by value (not as references).
   Open: the game loads the end pointer into $a0, compares it and then copies it to $t0 (daddu $t0, $a0, $zero); here it is in $t0 from the start.
   Next idea: the list is a container; its end() is given to the loop through an inline function or an iterator.
   cObj::setId (0x14e690) has the same check five times: try inIdRange there first. */
#include <new>
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "range.h"
inline int inIdRange(int id, int a, int b) { return toFlag(id >= a && id < b); }
inline int isOm(int id) { return inIdRange(id, 0x300, 0x500); }
cOmBase *cObjBaseArray::SearchOM(unsigned long name) {
    cObjBase **pEnd = m_pList->m_pEnd;
    for (cObjBase **pp = m_pList->m_pBegin; pp < pEnd; pp++) {
        cObjBase *pObj = *pp;
        if (isOm(pObj->m_Id)) {
            cOmBase *pOm = (cOmBase *)pObj;
            if (pOm->m_SaveName == name) {
                return pOm;
            }
        }
    }
    return NULL;
}
