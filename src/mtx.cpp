#include "fpu.h"
#include "libvu0.h"
#include "math.h"
#include "mtx.h"
#include "Quaternion.h"

void MtxCopy(cMatrix &dst, const cMatrix &src) {
    sceVu0CopyMatrix(dst, src);
}

void MtxMultiply(cMatrix &dst, const cMatrix &a, const cMatrix &b) {
    sceVu0MulMatrix(dst, a, b);
}

void MtxInverse(cMatrix &dst, const cMatrix &src) {
    f32 det = src.m[0][0] * src.m[1][1] * src.m[2][2] + src.m[1][0] * src.m[2][1] * src.m[0][2] + src.m[2][0] * src.m[0][1] * src.m[1][2]
        - src.m[0][2] * src.m[1][1] * src.m[2][0] - src.m[0][1] * src.m[1][0] * src.m[2][2] - src.m[0][0] * src.m[1][2] * src.m[2][1];
    if (det == 0.0f) {
        dst.setUnit();
        return;
    }
    vu0Inverse(dst, src, det);
}

void MtxInitTransVec(cMatrix &mtx, const cVec &trans) {
    mtx.m[0][0] = 1.0f;
    mtx.m[0][1] = 0.0f;
    mtx.m[0][2] = 0.0f;
    mtx.m[0][3] = 0.0f;
    mtx.m[1][0] = 0.0f;
    mtx.m[1][1] = 1.0f;
    mtx.m[1][2] = 0.0f;
    mtx.m[1][3] = 0.0f;
    mtx.m[2][0] = 0.0f;
    mtx.m[2][1] = 0.0f;
    mtx.m[2][2] = 1.0f;
    mtx.m[2][3] = 0.0f;
    mtx.m[3][0] = trans.x;
    mtx.m[3][1] = trans.y;
    mtx.m[3][2] = trans.z;
    mtx.m[3][3] = 1.0f;
}

void MtxInitRotVec(cMatrix &mtx, const cVec &rot, u8 order) {
    mtx.setUnit();
    switch (order) {
    case 0:
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        break;
    case 1:
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        break;
    case 2:
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        break;
    case 3:
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        break;
    case 4:
        sceVu0RotMatrixZ(mtx.m, mtx.m, rot.z);
        sceVu0RotMatrixX(mtx.m, mtx.m, rot.x);
        sceVu0RotMatrixY(mtx.m, mtx.m, rot.y);
        break;
    case 5:
        sceVu0RotMatrix(mtx.m, mtx.m, rot);
        break;
    }
}

void MtxInitRotQuaternion(cMatrix &mtx, const Quaternion &rot) {
    f32 xx = rot.x * rot.x * 2.0f;
    f32 yy = rot.y * rot.y * 2.0f;
    f32 zz = rot.z * rot.z * 2.0f;
    f32 xy = rot.x * rot.y * 2.0f;
    f32 yz = rot.y * rot.z * 2.0f;
    f32 zx = rot.z * rot.x * 2.0f;
    f32 xw = rot.x * rot.w * 2.0f;
    f32 yw = rot.y * rot.w * 2.0f;
    f32 zw = rot.z * rot.w * 2.0f;
    mtx.m[0][0] = 1.0f - yy - zz;
    mtx.m[0][1] = xy + zw;
    mtx.m[0][2] = zx - yw;
    mtx.m[1][0] = xy - zw;
    mtx.m[1][1] = 1.0f - zz - xx;
    mtx.m[1][2] = yz + xw;
    mtx.m[2][0] = zx + yw;
    mtx.m[2][1] = yz - xw;
    mtx.m[2][2] = 1.0f - xx - yy;
    mtx.m[0][3] = mtx.m[1][3] = mtx.m[2][3] = mtx.m[3][0] = mtx.m[3][1] = mtx.m[3][2] = 0.0f;
    mtx.m[3][3] = 1.0f;
}

void MtxInitRotY(cMatrix &mtx, f32 ang) {
    mtx.setUnit();
    sceVu0RotMatrixY(mtx.m, mtx.m, ang);
}

void MtxInitRotZ(cMatrix &mtx, f32 ang) {
    mtx.setUnit();
    sceVu0RotMatrixZ(mtx.m, mtx.m, ang);
}

void MtxInitScaleVec(cMatrix &mtx, const cVec &scale) {
    mtx.setUnit();
    mtx.m[0][0] = scale.x;
    mtx.m[1][1] = scale.y;
    mtx.m[2][2] = scale.z;
}

void MtxInitCoord(cMatrix &mtx, const cVec &trans, const cVec &rot, const cVec &scale, u8 order) {
    MtxInitTransVec(mtx, trans);
    MtxMulRotVec(mtx, mtx, rot, order);
    MtxMulScaleVec(mtx, mtx, scale);
}

void MtxInitCoord(cMatrix &mtx, const cVec &trans, const Quaternion &rot, const cVec &scale) {
    MtxInitTransVec(mtx, trans);
    MtxMulRotQuaternion(mtx, mtx, rot);
    MtxMulScaleVec(mtx, mtx, scale);
}

void MtxMulTransVec(cMatrix &dst, const cMatrix &src, const cVec &trans) {
    cMatrix t;
    MtxInitTransVec(t, trans);
    MtxMultiply(dst, src, t);
}

void MtxMulRotVec(cMatrix &dst, const cMatrix &src, const cVec &rot, u8 order) {
    cMatrix rotMtx;
    MtxInitRotVec(rotMtx, rot, order);
    MtxMultiply(dst, src, rotMtx);
}

void MtxMulRotQuaternion(cMatrix &dst, const cMatrix &src, const Quaternion &rot) {
    cMatrix rotMtx;
    MtxInitRotQuaternion(rotMtx, rot);
    MtxMultiply(dst, src, rotMtx);
}

void MtxMulScaleVec(cMatrix &dst, const cMatrix &src, const cVec &scale) {
    cMatrix s;
    MtxInitScaleVec(s, scale);
    MtxMultiply(dst, src, s);
}

void MtxSetTrans(cMatrix &mtx, const cVec &trans) {
    mtx.m[3][0] = trans.x;
    mtx.m[3][1] = trans.y;
    mtx.m[3][2] = trans.z;
}

void MtxGetTrans(cVec &trans, const cMatrix &mtx) {
    VecSet(trans, mtx.m[3][0], mtx.m[3][1], mtx.m[3][2]);
}

/* the arc sine of a value that can lie a little outside of -1 to 1 */
inline f32 Asin(f32 x) {
    f32 r;
    if (x <= -1.0f) {
        r = -PI / 2.0f;
    } else if (x >= 1.0f) {
        r = PI / 2.0f;
    } else {
        r = asinf(x);
    }
    return r;
}

/* the angle between two elements of a matrix, each with the scale of its row */
inline f32 ElementAngle(f32 y, f32 sy, f32 x, f32 sx) {
    f32 sine = y / sy;
    f32 cosine = x / sx;
    return capVu0Atan2(sine, cosine);
}

void MtxGetRotVec(cVec &rot, const cMatrix &mtx, u8 order) {
    cVec scale;
    f32 x;
    f32 y;
    f32 z;
    MtxGetScaleVec(scale, mtx);
    f32 sx = scale.x;
    f32 sy = scale.y;
    f32 sz = scale.z;
    switch (order) {
    case 0:
    default:
        x = ElementAngle(mtx.m[1][2], sy, mtx.m[2][2], sz);
        y = Asin(-mtx.m[0][2] / sx);
        z = ElementAngle(mtx.m[0][1], sx, mtx.m[0][0], sx);
        break;
    case 1:
        x = ElementAngle(-mtx.m[2][1], sz, mtx.m[1][1], sy);
        y = ElementAngle(-mtx.m[0][2], sx, mtx.m[0][0], sx);
        z = Asin(mtx.m[0][1] / sx);
        break;
    case 2:
        x = Asin(mtx.m[1][2] / sy);
        y = ElementAngle(-mtx.m[0][2], sx, mtx.m[2][2], sz);
        z = ElementAngle(-mtx.m[1][0], sy, mtx.m[1][1], sy);
        break;
    case 3:
        x = ElementAngle(mtx.m[1][2], sy, mtx.m[1][1], sy);
        y = ElementAngle(mtx.m[2][0], sz, mtx.m[0][0], sx);
        z = Asin(-mtx.m[1][0] / sy);
        break;
    case 4:
        x = Asin(-mtx.m[2][1] / sz);
        y = ElementAngle(mtx.m[2][0], sz, mtx.m[2][2], sz);
        z = ElementAngle(mtx.m[0][1], sx, mtx.m[1][1], sy);
        break;
    case 5:
        x = ElementAngle(-mtx.m[2][1], sz, mtx.m[2][2], sz);
        y = Asin(mtx.m[2][0] / sz);
        z = ElementAngle(-mtx.m[1][0], sy, mtx.m[0][0], sx);
        break;
    }
    VecSet(rot, x, y, z);
}

void MtxGetScaleVec(cVec &scale, const cMatrix &mtx) {
    f32 x = fpuSqrt(mtx.m[0][0] * mtx.m[0][0] + mtx.m[0][1] * mtx.m[0][1] + mtx.m[0][2] * mtx.m[0][2]);
    f32 y = fpuSqrt(mtx.m[1][0] * mtx.m[1][0] + mtx.m[1][1] * mtx.m[1][1] + mtx.m[1][2] * mtx.m[1][2]);
    f32 z = fpuSqrt(mtx.m[2][0] * mtx.m[2][0] + mtx.m[2][1] * mtx.m[2][1] + mtx.m[2][2] * mtx.m[2][2]);
    VecSet(scale, x, y, z);
}

void MtxInitTrans2D(cMatrix &mtx, f32 x, f32 y) {
    mtx.m[0][0] = 1.0f;
    mtx.m[0][1] = 0.0f;
    mtx.m[0][2] = 0.0f;
    mtx.m[0][3] = 0.0f;
    mtx.m[1][0] = 0.0f;
    mtx.m[1][1] = 1.0f;
    mtx.m[1][2] = 0.0f;
    mtx.m[1][3] = 0.0f;
    mtx.m[2][0] = x;
    mtx.m[2][1] = y;
    mtx.m[2][2] = 1.0f;
    mtx.m[2][3] = 0.0f;
    mtx.m[3][0] = 0.0f;
    mtx.m[3][1] = 0.0f;
    mtx.m[3][2] = 0.0f;
    mtx.m[3][3] = 0.0f;
}

void MtxInitScale2D(cMatrix &mtx, f32 x, f32 y) {
    mtx.setUnit();
    mtx.m[0][0] = x;
    mtx.m[0][1] = 0.0f;
    mtx.m[0][2] = 0.0f;
    mtx.m[0][3] = 0.0f;
    mtx.m[1][0] = 0.0f;
    mtx.m[1][1] = y;
    mtx.m[1][2] = 0.0f;
    mtx.m[1][3] = 0.0f;
    mtx.m[2][0] = 0.0f;
    mtx.m[2][1] = 0.0f;
    mtx.m[2][2] = 1.0f;
    mtx.m[2][3] = 0.0f;
    mtx.m[3][0] = 0.0f;
    mtx.m[3][1] = 0.0f;
    mtx.m[3][2] = 0.0f;
    mtx.m[3][3] = 0.0f;
}

void MtxInitRot2D(cMatrix &mtx, f32 ang) {
    mtx.m[0][0] = cosf(ang);
    mtx.m[0][1] = -sinf(ang);
    mtx.m[0][2] = 0.0f;
    mtx.m[0][3] = 0.0f;
    mtx.m[1][0] = sinf(ang);
    mtx.m[1][1] = cosf(ang);
    mtx.m[1][2] = 0.0f;
    mtx.m[1][3] = 0.0f;
    mtx.m[2][0] = 0.0f;
    mtx.m[2][1] = 0.0f;
    mtx.m[2][2] = 1.0f;
    mtx.m[2][3] = 0.0f;
    mtx.m[3][0] = 0.0f;
    mtx.m[3][1] = 0.0f;
    mtx.m[3][2] = 0.0f;
    mtx.m[3][3] = 0.0f;
}
