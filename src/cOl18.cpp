#include <new>
#include "cOl18.h"
#include "cDamageUnit.h"
#include "include_asm.h"

cOl18::cOl18() {
}

cOl18::~cOl18() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

INCLUDE_ASM(Initialize__5cOl18);

void cOl18::Move() {
    cOmScrfix::Move();
}
