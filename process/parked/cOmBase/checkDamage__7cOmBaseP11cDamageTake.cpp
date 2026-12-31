/* 93.4%, same length: only $v0 and $v1 are swapped from `damage *= 2` to the store of m_Hp, and one `beqz` is a `beql` in the game. The padding in front of `div.s` is right.
   Compiles with the present headers. Tried without a change: the hit points as if / else both ways, as ?:, as inline function, with a local for m_HpMax; damage as ?:.
   The limit put into hp first (`if (hp > m_HpMax) hp = m_HpMax; m_Hp = hp;`): 74%.
   Also excluded: setHp() of cGameObj, early returns or nested tests in front, damage as a variable of the whole function, a local for m_HeatMode. The game believes $v0 is still in use behind
   the test of m_DamageFlag bit 0 (`beql`, not `beqz`), so a value in $v0 lives there: a result variable or an inline function around the tests.
   Next: tools/lreg.py on the pseudo of `damage * 2`.
   Seen since: in the game the doubled damage is in $v0 right behind `lui $v0, %hi(g_HeatSys)`. Two temporaries of one block never follow each other in one register (the compiler lengthens
   their lives), so one of the two is not local to the block. 30 forms more excluded: getter for the damage by value and by reference, isHeat(), limit functions, flat returns, a result variable, ?: for the factor.
   31 December 2026, 35 forms more, all 93.4% or worse: g_HeatSys or its member by reference or pointer from above the tests (82 to 87%), the tests of the flags in one inline function (85 to 90%), as nested ifs, with ||, isFlag();
   damage as s16, u32, twice in a local, calculated in an inline function; the limit in inline functions with + and -, minimum by value and by reference.
   What is known: `beql` means that $v0 counts as in use at the start of the block of the damage; `lui $v0, %hi(g_HeatSys + 0x10)` then stands for a value that was made in an earlier block and is made again at its use.
   Next: a second use of the address of m_HeatMode (or of another constant) in a block in front, which the compiler has removed.
   31 December 2026, 489 more texts, not every combination (forms of the three tests, of the doubling and of the limit; labels by goto, do { } while (0), while, switch; helpers with several returns): 93.4% at best, always the same two places.
   Reading of the two places (not proved): both want one label more at `lw $s0, 0x4C($s2)` or between the load of m_HeatMode and `sll`. A label there keeps $v0 "in use" for the delay slot (beql) and ends the block,
   so that the doubled damage may follow in $v0. It has to survive until the delay slots are filled; none of the forms above keeps one. Next: tools/lreg.py on that block.
   31 December 2026, written anew from the game's code: the same text, the same two places; about 260 more forms (sisters' style, 160 of them with the tests in an inline function: a to j x bool/int x sense x == 1).
   The `beql` is EXPLAINED now (dumps of the pass that fills the delay slots, `-da`: dbr, sched2): the pass takes $v0 for in use behind a branch unless the branch carries the note "$v0 dies here" and a label
   follows (ours: the new label behind `lw $s0, 0x4C`). In the game that note is missing on the test of m_DamageFlag bit 0. So the value of that test was used once more behind the branch (a second question about it),
   and this use was taken away late, after the lives were counted, by the combine pass. Proof: `bool b = bitTest(m_DamageFlag, 0); if (!b) return 0; if (b != true) return 0;` gives the `beql` (and one `bnez` too many).
   The same cause fits the other place: a second question about m_HeatMode between its load and `sll` ends the block there, then the doubled damage may use $v0 again.
   Excluded as second question: >0, <0, == 2, switch with 0 / 1 / default (stay in the code or are answered too early), a dead store behind it (removed too early, or its branch stays).
   Next: a second question that only the combine pass can answer (it knows that `x & 1` has one bit, cse does not), in a form that a person would write.
   31 December 2026, a fresh reader; about 1,200 more texts, the same 93.4% at best. The reading of the `beql` above is not the whole rule. A script listed the 32 places of the game
   with `beql` / `bnel` on $v0 whose slot sets $v0 and whose fall-through sets $v0 again; about ten were read (`ckAtkActBtnEnable`, `cManager::free`, `SdeIssIsUse`, `movePrizeTreasure` ...): there, apart from
   branches over one single instruction, the way behind the branch reaches a plain `b` before any other conditional branch, and $v0 is in use at its target. The game also has 396 plain branches of the same shape;
   they were not checked against this rule, and `cMcSave::slotCheck` seems not to follow it. So this is a well supported reading, not a proof. If it holds:
   when the slots were filled there was a plain jump between `lw $s0, 0x4C` and `bnez $v1`, to a place where $v0 is in use, and it went away afterwards. That could happen when what lies between
   the jump and its target is itself taken into a slot: the `$v0 = 0; b end` of this very `return 0`, standing in the middle of the good way.
   Seen to help: a second `return 0` is not joined with the last one when the last comes out of a variable (`int ret; ... else { ret = 0; } return ret;`), 89 to 91%, then the others are in the wrong place.
   The `beql` itself comes out (80%) when the good way is the first arm and `return 0` the `else`, all in an inline function whose result is asked; but then the result needs a register of its own and the vectors are copied otherwise.
   The other place ($v0 / $v1): the doubled damage and `m_HpMax` are given out inside one block; ours takes `m_HpMax` first. Excluded for it: m_Hp or m_HpMax loaded before the doubling, do { } while (0) around each part,
   five ways to double, the load of m_HpMax not shared between test and store (that repairs only the `lhu`).
   Next: a form in which the code from the load of m_HeatMode on stands behind a label that the good way jumps to. */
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
