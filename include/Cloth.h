/* A piece of cloth that hangs on an object and moves in the wind; only what other files use so far. */
#ifndef CLOTH_H
#define CLOTH_H

#include "types.h"

class cVec;

class Cloth {
public:
    /* from pos the wind blows into the direction dir; range: how far it is felt */
    void AddWind(const cVec &pos, f32 range, const cVec &dir, f32 power);

    u8 field_0x0000[0x1030]; /* 0x0000 */
    /* size 0x1030 */
};

#endif
