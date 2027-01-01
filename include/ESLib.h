/* Curves through points. */
#ifndef ESLIB_H
#define ESLIB_H

#include "types.h"
#include "vec.h"

class ESLib {
public:
    /* t: 0 to 1 */
    static f32 ESHermite(f32 t, f32 from, f32 to, f32 fromSpeed, f32 toSpeed);
    static f32 ESCatMullRom(f32 t, f32 before, f32 from, f32 to, f32 after);
};

cVec ESHermiteVec(cVec &dst, const cVec &from, const cVec &to, f32 t, f32 fromSpeed, f32 toSpeed); /* GUESS: the name; the speeds are not used */

#endif
