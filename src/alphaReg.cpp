#include "alphaReg.h"
#include "packet.h"

void putAlphaReg(u64 *&p, u8 mode) {
    switch (mode) {
    case 0:
        *p++ = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
        break;
    case 1:
        *p++ = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0x80);
        break;
    case 2:
        *p++ = SCE_GS_SET_ALPHA(1, 2, 2, 2, 0x80);
        break;
    case 3:
        *p++ = SCE_GS_SET_ALPHA(1, 0, 0, 1, 0x80);
        break;
    case 4:
        *p++ = SCE_GS_SET_ALPHA(1, 2, 0, 1, 0x80);
        break;
    case 5:
        *p++ = SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80);
        break;
    case 6:
        *p++ = SCE_GS_SET_ALPHA(1, 2, 0, 0, 0x80);
        break;
    case 7:
        *p++ = SCE_GS_SET_ALPHA(2, 1, 0, 1, 0x80);
        break;
    case 8:
        *p++ = SCE_GS_SET_ALPHA(0, 1, 2, 2, 0x80);
        break;
    case 9:
        *p++ = SCE_GS_SET_ALPHA(2, 0, 0, 1, 0x80);
        break;
    case 10:
        *p++ = SCE_GS_SET_ALPHA(2, 1, 0, 0, 0x80);
        break;
    }
    *p++ = SCE_GS_ALPHA_1;
}
