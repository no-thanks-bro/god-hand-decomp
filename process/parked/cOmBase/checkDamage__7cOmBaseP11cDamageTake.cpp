/* 88%: two rows of registers, and one `nop` in front of `div.s` (padding, process/leads/compiler.md). Needs g_HeatSys (cHeatSys.h, u8 at 0x10: damage counts twice).
   Next: the jump behind the test of bit 11 goes to the last `return 0` (beql), ours has a block of its own (b): the good case inside of the `if`.
   cVec needs, in front of magnitude() (it is called, not inlined):
     cVec operator*(f32 s) const { cVec r = *this; r *= s; return r; }
     cVec normalize() const { cVec r; f32 length = magnitude(); if (length > 0.0f) { f32 s = 1.0f / length; r.x = x * s; r.y = y * s; r.z = z * s; r.w = w; } return r; } */
#include "cOmBase.h"

int cOmBase::checkDamage(cDamageTake *take) {
    if (bitTest(m_OmFlag, 1) == true) {
        return 0;
    }
    if (!take) {
        return 0;
    }
    if (!bitTest(take->m_TakeFlag, 0)) {
        return 0;
    }
    setDamageFlag(take);
    if (bitTest(m_OmFlag, 11) == true) {
        if (!bitTest(m_DamageFlag, 1) && !bitTest(m_DamageFlag, 0)) {
            return 0;
        }
    }
    int damage = take->m_Damage;
    if (g_HeatSys.m_IsHeat) {
        damage *= 2;
    }
    int hp = m_Hp - damage;
    if (hp >= m_HpMax) {
        m_Hp = m_HpMax;
    } else {
        m_Hp = hp;
    }
    field_0x54c = 3.0f;
    cVec dir = take->m_HitVec;
    dir = dir.normalize();
    if (damage > 60) {
        damage = 60;
    }
    m_BreakSpeed = dir * (f32)damage;
    return 1;
}
