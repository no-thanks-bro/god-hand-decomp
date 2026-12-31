#include <new>
#include "cOmTrump.h"
#include "objId.h"

cOmTrump::cOmTrump() {
    m_SuitId = SUIT_NONE;
    m_NumberId = NUMBER_NONE;
    field_0x608 = 0;
}

cOmTrump::~cOmTrump() {}

int cOmTrump::Initialize(eNumberId number) {
    cOmBase::Initialize();
    switch (m_Id) {
    case OBJ_ID_OME4:
        m_SuitId = SUIT_JOKER;
        setTexChange(0);
        break;
    case OBJ_ID_OME5:
        m_SuitId = SUIT_0;
        setTexChange(number);
        break;
    case OBJ_ID_OME6:
        m_SuitId = SUIT_1;
        setTexChange(number);
        break;
    case OBJ_ID_OME7:
        m_SuitId = SUIT_2;
        setTexChange(number);
        break;
    case OBJ_ID_OME8:
        m_SuitId = SUIT_3;
        setTexChange(number);
        break;
    default:
        return 0;
    }
    m_NumberId = number;
    return 1;
}

void cOmTrump::Move() {
    if (moveBegin()) {
        moveEnd();
    }
}
