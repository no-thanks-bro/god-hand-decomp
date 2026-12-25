/* 75%, one instruction: `slti v0; daddu a0, v0` against ours `slti a0` (17 forms tried). An access function for m_Id is needed: with the member itself the two comparisons become one.
   cObj needs `int getId() const { return m_Id; }`. */
#include "cOmBase.h"

bool cOmBase::isItem() const {
    return getId() >= 0x3C0 && getId() < 0x400;
}
