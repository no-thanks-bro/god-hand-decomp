/* 52%. Open: the test of the object's number (0x300 <= m_Id < 0x500). The game keeps a jump and a bool that is widened again
   (slti 0x300; bnez; $a3 = 0; $a3 = slti 0x500; andi 0xFF); with every form of an inline isOm() below the compiler makes a movn or
   joins both limits into one sltiu. The end pointer is copied too ($a0 to $t0).
   Tried: && with int and u16 (also with the limits as parameters), if with a result variable, two returns, bool and u8 as result.
   The same test stands five times in cObj::setId (0x14e690; 0x100 <= id < 0x1FF and so on): it is the inline range check that cModel::getParts needs too.
   Next idea: that check; then the list is a container with begin() and end(), whose iterator is compared through an inline function. */
#include <new>
#include "cObjBaseArray.h"
#include "cOmBase.h"

inline bool isOm(int id) {
    bool om = false;
    if (id >= OBJ_ID_OM) {
        om = id < OBJ_ID_EF;
    }
    return om;
}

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
