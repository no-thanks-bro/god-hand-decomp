#include "cOmScrfix.h"
#include "cDamageUnit.h"
#include "include_asm.h"

cOmScrfix::cOmScrfix() {
}

cOmScrfix::~cOmScrfix() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

INCLUDE_ASM(Initialize__9cOmScrfix);

INCLUDE_ASM(Move__9cOmScrfix);

INCLUDE_ASM(func_001C2B08);

INCLUDE_ASM(setDamageEffect__9cOmScrfix);

INCLUDE_ASM(callDamageSe__9cOmScrfix);

INCLUDE_ASM(func_001C2C40);

INCLUDE_ASM(setBreakEffect__9cOmScrfix);

INCLUDE_ASM(callBreakSe__9cOmScrfix);

INCLUDE_ASM(func_001C2DA0);

INCLUDE_ASM(func_001C3070);

INCLUDE_ASM(func_001C3090);

INCLUDE_ASM(func_001C3540);

INCLUDE_ASM(setPos__9cOmScrfixRC4cVec);

INCLUDE_ASM(setRot__9cOmScrfixRC4cVec);

INCLUDE_ASM(setBreak__9cOmScrfix);

