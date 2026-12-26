/* 87.2%, one instruction short: ours joins the end of the joker's case (call of setTexChange, store of m_NumberId) with that of the others; the game keeps
   its own `jal; b; sw`, the other four share theirs. Excluded: return 1 in the joker's case or in all, the store in front of the call, default first, an inline setter
   for the four. Next: what makes the jump at the end of the joker's case another one than the four `break`s (jump.c, find_cross_jump). */
#include "objId.h"
int cOmTrump::Initialize(eNumberId number) {
    cOmBase::Initialize();
    switch (m_Id) {
    case OBJ_ID_OME4:
        m_SuitId = SUIT_JOKER;
        setTexChange(0);
        m_NumberId = number;
        break;
    case OBJ_ID_OME5:
        m_SuitId = SUIT_0;
        setTexChange(number);
        m_NumberId = number;
        break;
    case OBJ_ID_OME6:
        m_SuitId = SUIT_1;
        setTexChange(number);
        m_NumberId = number;
        break;
    case OBJ_ID_OME7:
        m_SuitId = SUIT_2;
        setTexChange(number);
        m_NumberId = number;
        break;
    case OBJ_ID_OME8:
        m_SuitId = SUIT_3;
        setTexChange(number);
        m_NumberId = number;
        break;
    default:
        return 0;
    }
    return 1;
}
