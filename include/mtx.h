/* Operations on matrices. The order of rotations: 0 x y z, 1 x z y, 2 y x z, 3 y z x, 4 z x y, 5 z y x. */
#ifndef MTX_H
#define MTX_H

#include "types.h"
#include "libvu0.h"
#include "vec.h"

class Quaternion;

void MtxCopy(cMatrix &dst, const cMatrix &src);
void MtxInverse(cMatrix &dst, const cMatrix &src);
void MtxMultiply(cMatrix &dst, const cMatrix &a, const cMatrix &b);

void MtxInitTransVec(cMatrix &mtx, const cVec &trans);
void MtxInitRotVec(cMatrix &mtx, const cVec &rot, u8 order);
void MtxInitRotQuaternion(cMatrix &mtx, const Quaternion &rot);
void MtxInitRotY(cMatrix &mtx, f32 ang);
void MtxInitRotZ(cMatrix &mtx, f32 ang);
void MtxInitScaleVec(cMatrix &mtx, const cVec &scale);
void MtxInitCoord(cMatrix &mtx, const cVec &trans, const cVec &rot, const cVec &scale, u8 order);
void MtxInitCoord(cMatrix &mtx, const cVec &trans, const Quaternion &rot, const cVec &scale);

void MtxMulTransVec(cMatrix &dst, const cMatrix &src, const cVec &trans);
void MtxMulRotVec(cMatrix &dst, const cMatrix &src, const cVec &rot, u8 order);
void MtxMulRotQuaternion(cMatrix &dst, const cMatrix &src, const Quaternion &rot);
void MtxMulScaleVec(cMatrix &dst, const cMatrix &src, const cVec &scale);

void MtxMulVec(cVec &dst, const cMatrix &mtx, const cVec &src); /* GUESS: the name */

void MtxSetTrans(cMatrix &mtx, const cVec &trans);
void MtxGetTrans(cVec &trans, const cMatrix &mtx);
void MtxGetRotVec(cVec &rot, const cMatrix &mtx, u8 order); /* GUESS: the name; the three angles of a matrix */
void MtxGetScaleVec(cVec &scale, const cMatrix &mtx);

/* for the coordinates of a texture: the upper 3x3 part, with the translation in the third row */
void MtxInitTrans2D(cMatrix &mtx, f32 x, f32 y);
void MtxInitScale2D(cMatrix &mtx, f32 x, f32 y);
void MtxInitRot2D(cMatrix &mtx, f32 ang);

void MtxInitRotY(cMatrix &m, f32 ang);

inline cVec &cVec::operator*=(const cMatrix &m) {
    sceVu0ApplyMatrix(v, m, v);
    return *this;
}
inline cVec operator*(const cMatrix &m, const cVec &v) {
    return cVec(v) *= m;
}

#endif
