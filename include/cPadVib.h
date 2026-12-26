/* The sequences of vibration of the pad. */
#ifndef CPADVIB_H
#define CPADVIB_H

#include "types.h"

class cPadVib {
public:
    void systemInit();
    void setSeq(int no, u32 loop, f32 power); /* GUESS: the names of the last two */
    void stopSeq();
};

extern cPadVib PadVib;

#endif
