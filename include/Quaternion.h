/* Rotations. */
#ifndef QUATERNION_H
#define QUATERNION_H

#include "types.h"
#include "vec.h"

class Quaternion {
public:
    Quaternion() {}
    Quaternion(const cVec &axis, f32 ang) { SetRotationAxis(axis, ang); }

    void SetRotationAxis(const cVec &axis, f32 ang);
    void AddRotationAxis(const cVec &axis, f32 ang);
    void GetEulerXYZ(cVec &rot) const;
    void SetEulerXYZ(const cVec &rot);
    void SetVectorRotation(const cVec &from, const cVec &to);
    void SetCoordinateRotationZ(const cVec &, const cVec &);
    void SetRotationMatrix(const cMatrix &mtx); /* GUESS: the name */

    f32 x; /* 0x0 */
    f32 y; /* 0x4 */
    f32 z; /* 0x8 */
    f32 w; /* 0xC */
} __attribute__((aligned(16)));

#endif
