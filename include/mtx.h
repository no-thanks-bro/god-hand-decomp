/* Operations on matrices. */
#ifndef MTX_H
#define MTX_H

#include "types.h"
#include "vec.h"

void MtxCopy(cMatrix &dst, const cMatrix &src);
void MtxMultiply(cMatrix &dst, const cMatrix &a, const cMatrix &b);
void MtxInitRotVec(cMatrix &mtx, const cVec &rot, u8 order);
void MtxMulScaleVec(cMatrix &dst, const cMatrix &src, const cVec &scale);
void MtxSetTrans(cMatrix &mtx, const cVec &trans);
void MtxGetTrans(cVec &trans, const cMatrix &mtx);
void MtxGetRotVec(cVec &rot, const cMatrix &mtx, u8 order); /* GUESS: the name; the three angles of a matrix */

#endif
