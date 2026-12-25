#include "cObj.h"
#include "include_asm.h"

cObj::cObj() {
}

INCLUDE_ASM(_$_4cObj);

void cObj::setId(eObjId id) {
    m_Id = id;
    m_IdFlag = 0;
    if (isIdInRange(m_Id, OBJ_ID_PL, OBJ_ID_EM - 1)) {
        m_IdFlag = 0x80000000;
    } else if (isIdInRange(m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
        m_IdFlag = 0x40000000;
    } else if (isIdInRange(m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
        m_IdFlag = 0x20000000;
    } else if (isIdInRange(m_Id, OBJ_ID_EF, OBJ_ID_EL)) {
        m_IdFlag = 0x10000000;
    } else if (isIdInRange(m_Id, OBJ_ID_EL, 0x700)) {
        m_IdFlag = 0x800000;
    }
}

void cObj::R0_scenario() {
}

INCLUDE_ASM(setTestReg__4cObjUl);

INCLUDE_ASM(func_0014E818);

INCLUDE_ASM(__tf4cObj);

INCLUDE_ASM(Release__4cObj);

INCLUDE_ASM(setSuspend__4cObjb);
