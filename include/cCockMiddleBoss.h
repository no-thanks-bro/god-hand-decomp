/* The bar with the vitality of the strong enemies of a stage. It is a cCockBase (0x00 to 0x84). */
#ifndef CCOCKMIDDLEBOSS_H
#define CCOCKMIDDLEBOSS_H

#include "types.h"

class cCockMiddleBoss {
public:
    void roomInit(); /* loads its pictures */

    u8 field_0x000[0x390]; /* 0x000 */
};

#endif
