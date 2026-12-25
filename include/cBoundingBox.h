#ifndef CBOUNDINGBOX_H
#define CBOUNDINGBOX_H

#include "types.h"

class cBoundingBox {
public:
    cBoundingBox();
    ~cBoundingBox();

    f32 m_Min[3]; /* 0x00 GUESS: which of the two is the lower corner */
    f32 m_Max[3]; /* 0x0C */
    /* size 0x18 */
};

#endif
