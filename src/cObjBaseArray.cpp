#include "cObjBaseArray.h"
#include "cOmBase.h"

cOmBase *cObjBaseArray::SearchOM(unsigned long name) {
    for (cObjBase **pp = begin(); pp < end(); pp++) {
        cObjBase *pObj = *pp;
        if (isIdInRange(pObj->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            cOmBase *pOm = (cOmBase *)pObj;
            if (pOm->m_SaveName == name) {
                return pOm;
            }
        }
    }
    return NULL;
}
