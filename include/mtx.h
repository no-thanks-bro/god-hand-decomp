/* Operations on matrices. */
#ifndef MTX_H
#define MTX_H

#include "types.h"
#include "libvu0.h"
#include "vec.h"

class Quaternion;

void MtxCopy(cMatrix &dst, const cMatrix &src);
void MtxInverse(cMatrix &dst, const cMatrix &src);
void MtxMultiply(cMatrix &dst, const cMatrix &a, const cMatrix &b);
void MtxInitCoord(cMatrix &mtx, const cVec &trans, const cVec &rot, const cVec &scale, u8 order);
void MtxInitTransVec(cMatrix &mtx, const cVec &trans);
void MtxInitRotVec(cMatrix &mtx, const cVec &rot, u8 order);
void MtxMulTransVec(cMatrix &dst, const cMatrix &src, const cVec &trans);
void MtxMulRotVec(cMatrix &dst, const cMatrix &src, const cVec &rot, u8 order);
void MtxInitRotQuaternion(cMatrix &mtx, const Quaternion &q);
void MtxMulScaleVec(cMatrix &dst, const cMatrix &src, const cVec &scale);
void MtxSetTrans(cMatrix &mtx, const cVec &trans);
void MtxGetTrans(cVec &trans, const cMatrix &mtx);
void MtxGetScaleVec(cVec &scale, const cMatrix &mtx);
void MtxGetRotVec(cVec &rot, const cMatrix &mtx, u8 order); /* GUESS: the name; the three angles of a matrix */

inline cVec &cVec::operator*=(const cMatrix &m) {
    sceVu0ApplyMatrix(v, m, v);
    return *this;
}
inline cVec operator*(const cMatrix &m, const cVec &v) {
    return cVec(v) *= m;
}

#endif
