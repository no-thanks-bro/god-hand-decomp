/* The vector library of the console. */
#ifndef LIBVU0_H
#define LIBVU0_H

#include "types.h"

extern "C" {
void sceVu0ApplyMatrix(f32 *dst, const f32 (*mtx)[4], const f32 *src);
}

#endif
