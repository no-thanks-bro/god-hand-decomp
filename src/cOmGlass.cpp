#include "cOmGlass.h"
#include "cSnd.h"
#include "include_asm.h"

cOmGlass::cOmGlass() {
}

cOmGlass::~cOmGlass() {
}

INCLUDE_ASM(Initialize__8cOmGlass);

INCLUDE_ASM(Move__8cOmGlass);

INCLUDE_ASM(func_001BFC88);

INCLUDE_ASM(func_001BFCE0);

void cOmGlass::callBreakSe() {
    Snd.SeCall(SE_BLK_2, 10, *this, 0, 0, 0, 0);
}

INCLUDE_ASM(func_001BFD28);

INCLUDE_ASM(func_001BFF48);

INCLUDE_ASM(func_001BFF68);

INCLUDE_ASM(setBreak__8cOmGlass);

