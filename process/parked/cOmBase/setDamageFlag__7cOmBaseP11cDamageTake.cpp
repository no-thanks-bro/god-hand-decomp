/* 97%: only isPlayer() is open: the game has `slti v0; daddu a3, v0` for the second comparison, ours writes the result at once (`slti a3`). The same row is open in isItem().
   cObj needs `int getId() const { return m_Id; }`, `bool isPlayer() const { return getId() >= 0x100 && getId() < 0x1FF; }`. */
#include "cOmBase.h"

void cOmBase::setDamageFlag(cDamageTake *take) {
    s16 type = take->field_0x46;
    switch (type) {
    case 0x2E:
    case 0x2F:
        bitOn(m_DamageFlag, 0);
        break;
    }
    if (type != 7 && type != 8 && type != 0x15 && type != 0x13 && type != 0x18 && type != 0x1C && type != 0x21 && type != 0x22 && type != 0x29 && type != 0x2A &&
        type != 0x2B && type != 0x31) {
        if (take->m_pHitObj && take->m_pHitObj->isPlayer() == true && take->m_Damage > 10) {
            bitOn(m_DamageFlag, 1);
        }
    }
    if ((type >= 8 && type <= 0xB) || type == 0x1C || type == 0x30 || type == 0x52) {
        bitOn(m_DamageFlag, 2);
    }
}
