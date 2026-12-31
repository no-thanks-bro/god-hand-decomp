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

/* a rotation by ang around the axis through pos. GUESS: the name */
void MtxInitRotAxis(cMatrix &mtx, const cVec &axis, const cVec &pos, f32 ang);

extern f32 UnitMtx[4][4]; /* GUESS: the name */

void MtxSetTrans(cMatrix &mtx, const cVec &trans);
void MtxGetTrans(cVec &trans, const cMatrix &mtx);
void MtxGetRotVec(cVec &rot, const cMatrix &mtx, u8 order); /* GUESS: the name; the three angles of a matrix */
void MtxGetScaleVec(cVec &scale, const cMatrix &mtx);

/* for the coordinates of a texture: the upper 3x3 part, with the translation in the third row */
void MtxInitTrans2D(cMatrix &mtx, f32 x, f32 y);
void MtxInitScale2D(cMatrix &mtx, f32 x, f32 y);
void MtxInitRot2D(cMatrix &mtx, f32 ang);

void MtxInitRotY(cMatrix &m, f32 ang);

/* GUESS: the names of these; the game only shows their code */
inline void MtxInitUnit(cMatrix &mtx) { sceVu0UnitMatrix(mtx.m); }
inline void MtxRotVec(cMatrix &mtx, const cVec &rot) { sceVu0RotMatrix(mtx.m, mtx.m, rot.v); }
inline void MtxApply(f32 (&dst)[4], const cMatrix &mtx, const cVec &src) { sceVu0ApplyMatrix(dst, mtx, src); }
inline void MtxApply(f32 (&dst)[4], const f32 (&mtx)[4][4], const f32 (&src)[4]) { sceVu0ApplyMatrix(dst, mtx, src); }
inline void MtxRotX(cMatrix &mtx, f32 ang) { sceVu0RotMatrixX(mtx.m, mtx.m, ang); }
inline void MtxRotY(cMatrix &mtx, f32 ang) { sceVu0RotMatrixY(mtx.m, mtx.m, ang); }
inline void MtxCopyTrans(cMatrix &mtx, const cVec &trans) { sceVu0CopyVector(mtx.m[3], trans.v); }
/* dst /= q. GUESS: the name */
inline void VecDiv(f32 (&dst)[4], f32 q) { sceVu0DivVector(dst, dst, q); }
/* the same for the cross product, for the length of 1 and for dst *= q, dst = src * q. GUESS: the names */
inline void VecCross(f32 (&dst)[4], const cVec &a, const cVec &b) { sceVu0OuterProduct(dst, a, b); }
inline void VecNormalize(f32 (&dst)[4]) { sceVu0Normalize(dst, dst); }
inline void VecScale(f32 (&dst)[4], f32 q) { sceVu0ScaleVector(dst, dst, q); }
inline void VecScale(f32 (&dst)[4], const f32 (&src)[4], f32 q) { sceVu0ScaleVector(dst, src, q); }
inline void MtxInvertRigid(cMatrix &dst, const cMatrix &src) { sceVu0InversMatrix(dst.m, src.m); } /* only for turned and moved, not scaled */
inline void MtxMul(cMatrix &mtx, const cMatrix &o) { sceVu0MulMatrix(mtx.m, mtx.m, o.m); }

inline cVec &cVec::operator*=(const cMatrix &m) {
    sceVu0ApplyMatrix(v, m.m, v);
    return *this;
}
inline cVec operator*(const cMatrix &m, const cVec &v) {
    return cVec(v) *= m;
}

#endif
