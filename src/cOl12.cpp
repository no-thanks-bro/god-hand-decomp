#include <new>
#include "cOl12.h"
#include "cDamageUnit.h"
#include "include_asm.h"

cOl12::cOl12() {
    m_BrokenFlag[0] = 0;
}

cOl12::~cOl12() {
    for (int i = 0; i < POST_NUM; i++) {
        if (m_pDamageTake[i]) {
            g_DmgManage.ReleaseDamageTake(m_pDamageTake[i]);
            m_pDamageTake[i] = 0;
        }
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

INCLUDE_ASM(Initialize__5cOl12);

INCLUDE_ASM(Move__5cOl12);

void cOl12::R0_wait() {
    for (int i = 0; i < POST_NUM; i++) {
        if (checkDamage(m_pDamageTake[i]) == 1) {
            int damage = m_pDamageTake[i]->m_Damage;
            m_PostHp[i] -= damage;
            if (m_PostHp[i] < 0) {
                m_BreakPost = i;
                bitOn(m_OmStat, OM_STAT_BREAK);
                m_Rno0 = R0_BREAK;
                m_Rno1 = BREAK_POST;
                m_Rno2 = 0;
                m_Rno3 = 0;
            } else {
                m_Rno0 = R0_DAMAGE;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        }
    }
}

void cOl12::R0_damage() {
    switch (m_Rno1) {
    case 0:
        m_Timer = 15;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case 1:
        if (--m_Timer <= 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

INCLUDE_ASM(R0_break__5cOl12);

void cOl12::R0_die() {
    dieCommon();
}

INCLUDE_ASM(startPiece__5cOl12iRC4cVecT2i);

void cOl12::breakPost(u32 no) {
    if (m_pDamageTake[no]) {
        m_pDamageTake[no]->SetDamageCollActive(false);
    }
    bitOnTop(m_BrokenFlag, no);
}

INCLUDE_ASM(breakGroup__5cOl12Uii);
