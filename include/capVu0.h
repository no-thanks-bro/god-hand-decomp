/* Mathematics on the vector unit and angles. A vector is four numbers aligned to 16 bytes, an angle is in radians. */
#ifndef CAPVU0_H
#define CAPVU0_H

#include "types.h"

f32 Adjust_theta(f32 theta);   /* into the range of -PI to PI */
void Adjust_theta_vec(f32 *v); /* three angles, each into the range of -PI to PI */

/* w never counts; Sq: the square, AB: of b - a, XZ: of b - a without the height */
f32 capVu0Length(const f32 *v);
f32 capVu0LengthSq(const f32 *v);
f32 capVu0LengthAB(const f32 *a, const f32 *b);
f32 capVu0MagnitudeXZ(const f32 *a, const f32 *b);
f32 capVu0MagnitudeSqXZ(const f32 *a, const f32 *b);
void capVu0AddVectorXYZ(f32 *dst, const f32 *a, const f32 *b);
void capVu0ApplyMatrixXYZ(f32 *dst, const f32 (*mtx)[4], const f32 *src); /* rotates and scales, does not move */

f32 capVu0Sin(f32 ang);
f32 capVu0Cos(f32 ang);
void capVu0SinCos(f32 *dst, f32 ang); /* {sine, cosine, 0, 0}. GUESS: the name */
f32 capVu0Acos(f32 x);
f32 capVu0Atan2(f32 y, f32 x);

#endif
