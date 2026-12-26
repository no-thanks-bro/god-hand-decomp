/* The vector library of the console. */
#ifndef LIBVU0_H
#define LIBVU0_H

#include "types.h"

typedef f32 sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

extern "C" {
void sceVu0CopyVector(f32 *dst, const f32 *src);
f32 sceVu0InnerProduct(const f32 *a, const f32 *b);
void sceVu0ScaleVector(f32 *dst, const f32 *src, f32 s);
void sceVu0ScaleVectorXYZ(f32 *dst, const f32 *src, f32 s); /* w is copied */
void sceVu0ApplyMatrix(f32 *dst, const f32 (*mtx)[4], const f32 *src);
void sceVu0MulMatrix(f32 (*dst)[4], const f32 (*a)[4], const f32 (*b)[4]);
void sceVu0UnitMatrix(f32 (*dst)[4]);
void sceVu0CopyMatrix(f32 (*dst)[4], const f32 (*src)[4]);
void sceVu0RotMatrix(f32 (*dst)[4], const f32 (*src)[4], const f32 *rot);
void sceVu0RotMatrixX(f32 (*dst)[4], const f32 (*src)[4], f32 rx);
void sceVu0RotMatrixY(f32 (*dst)[4], const f32 (*src)[4], f32 ry);
void sceVu0RotMatrixZ(f32 (*dst)[4], const f32 (*src)[4], f32 rz);
void sceVu0SubVector(f32 *dst, const f32 *a, const f32 *b);
void sceVu0Normalize(f32 *dst, const f32 *src);
void sceVu0OuterProduct(f32 *dst, const f32 *a, const f32 *b);
void sceVu0DivVector(f32 *dst, const f32 *src, f32 q);
void sceVu0FTOI4Vector(int *dst, const f32 *src); /* 4 bits behind the point */
}

#endif
