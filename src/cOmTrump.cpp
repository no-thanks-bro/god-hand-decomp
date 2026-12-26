#include <new>
#include "cOmTrump.h"
#include "include_asm.h"

cOmTrump::cOmTrump() {
    m_SuitId = SUIT_NONE;
    m_NumberId = NUMBER_NONE;
    field_0x608 = 0;
}

cOmTrump::~cOmTrump() {}

INCLUDE_ASM(Initialize__8cOmTrumpQ28cOmTrump9eNumberId);

void cOmTrump::Move() {
    if (moveBegin()) {
        moveEnd();
    }
}
