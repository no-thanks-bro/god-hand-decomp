/* 66%: the constant 1 of the three comparisons is one register over the call ($s1). bitTest() gives an s64, canItemDrop() a bool: two constants for the compiler.
   A bitTest() that returns bool or int shares it, but adds `dsll32; dsra32` behind the shift (8 forms tried, moveEnd then no longer matches). The same decision is stuck in dropItem().
   cObj needs `int getId() const { return m_Id; }`. */
#include "cOmBase.h"

bool cOmBase::canTarget() {
    if (bitTest(m_OmStat, OM_STAT_NO_BREAK) == true) {
        return false;
    }
    if (bitTest(m_OmFlag, OM_FLAG_NO_TARGET) == true) {
        return false;
    }
    if (canItemDrop() == true && !((getId() >= 0x3DA && getId() < 0x3DE) || getId() == 0x3EA)) {
        return true;
    }
    if (bitTest(m_OmFlag, OM_FLAG_TARGET)) {
        return true;
    }
    return false;
}
