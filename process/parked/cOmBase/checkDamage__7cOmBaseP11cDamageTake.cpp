/* 93.4%, same length: only $v0 and $v1 are swapped from `damage *= 2` to the store of m_Hp, and one `beqz` is a `beql` in the game. The padding in front of `div.s` is right.
   Compiles with the present headers. Tried without a change: the hit points as if / else both ways, as ?:, as inline function, with a local for m_HpMax; damage as ?:.
   The limit put into hp first (`if (hp > m_HpMax) hp = m_HpMax; m_Hp = hp;`): 74%.
   Also excluded: setHp() of cGameObj, early returns or nested tests in front, damage as a variable of the whole function, a local for m_HeatMode. The game believes $v0 is still in use behind
   the test of m_DamageFlag bit 0 (`beql`, not `beqz`), so a value in $v0 lives there: a result variable or an inline function around the tests.
   Next: tools/lreg.py on the pseudo of `damage * 2`. */
#include "cOmBase.h"
#include "cDamageUnit.h"
#include "cHeatSys.h"

int cOmBase::checkDamage(cDamageTake *take) {
    if (bitTest(m_OmFlag, 1) == 1) {
        return 0;
    }
    if (!take) {
        return 0;
    }
    if (bitTest(take->m_TakeFlag, 0)) {
    setDamageFlag(take);
    if (bitTest(m_OmFlag, 11) == 1 && !bitTest(m_DamageFlag, 1) && !bitTest(m_DamageFlag, 0)) return 0;
    int damage = take->m_Damage;
    if (g_HeatSys.m_HeatMode) {
        damage *= 2;
    }
    int hp = m_Hp - damage;
    if (hp >= m_HpMax) {
        m_Hp = m_HpMax;
    } else {
        m_Hp = hp;
    }
    m_MutekiTime = 3.0f;
    cVec dir = take->m_HitVec;
    dir = dir.normalize();
    if (damage > 60) {
        damage = 60;
    }
    m_BreakSpeed = dir * (f32)damage;
    return 1;
    }
    return 0;
}
