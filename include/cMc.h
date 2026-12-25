/* The memory card. */
#ifndef CMC_H
#define CMC_H

#include "types.h"

class cMc {
public:
    u8 field_0x00[8]; /* 0x00 */
    int m_SavePoint;  /* 0x08 eSavePoint, goes into the next saved game */
};

extern cMc Mc;

#endif
