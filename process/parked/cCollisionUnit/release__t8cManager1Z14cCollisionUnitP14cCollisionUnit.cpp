/* 92.06%, only two branches differ: bnez in place of bnel in front of the walk through the list and of the switch.
   With the one-byte bool isUsed() in the game's form is open: try it as int, or the test written out. The body belongs into include/cManager.h. */
#include "cCollisionUnit.h"

template <class T>
void cManager<T>::release(T *pUnit) {
    if (!pUnit) {
        return;
    }
    if (pUnit->isUsed()) {
        unlink(pUnit);
    }
    switch (m_ReleaseMode) {
    case RELEASE_AT_ONCE:
        if (pUnit->isUsed()) {
            delete pUnit;
            pUnit->m_Flag = 0;
        }
        break;
    case RELEASE_NEXT:
        pUnit->m_Flag |= cUnit::FLAG_RELEASE | cUnit::FLAG_RELEASE_NEXT;
        break;
    case RELEASE_LATER:
        pUnit->m_Flag |= cUnit::FLAG_RELEASE;
        break;
    }
}
