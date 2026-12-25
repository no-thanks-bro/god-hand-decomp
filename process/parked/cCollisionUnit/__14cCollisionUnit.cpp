/* 82.93%, 41 instructions of 40: one nop too many in the loop over the four entries of cCollisionUserData.
   Proven: cUnit() sets m_Flag to 3, clear() of the user data runs twice (its constructor and this one), Entry::clear() is called and not inlined.
   Next idea: where Entry() and its destructor stand in the class. */
#include "cCollisionUnit.h"

cCollisionUnit::cCollisionUnit() {
    m_ReportFlag = 0;
    m_UserData.clear();
    m_Flag |= FLAG_USED | FLAG_ACTIVE;
}
