#include "include_asm.h"
#include "fpu.h"
#include "math.h"
#include "mtx.h"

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

INCLUDE_ASM(func_00148358);

INCLUDE_ASM(func_001483C8);

INCLUDE_ASM(func_00148420);

INCLUDE_ASM(func_001485A0);

INCLUDE_ASM(func_00148690);

INCLUDE_ASM(func_00148BD8);

INCLUDE_ASM(func_00148D30);

INCLUDE_ASM(func_00148F00);

INCLUDE_ASM(func_00148F28);

INCLUDE_ASM(func_00148F50);

INCLUDE_ASM(func_001490B0);

INCLUDE_ASM(func_001491D0);

INCLUDE_ASM(func_00149220);

INCLUDE_ASM(func_001492C8);

INCLUDE_ASM(func_001492E8);

INCLUDE_ASM(func_00149310);

INCLUDE_ASM(func_00149350);

INCLUDE_ASM(func_00149378);

INCLUDE_ASM(func_00149400);

INCLUDE_ASM(func_00149488);

INCLUDE_ASM(func_001494F8);

INCLUDE_ASM(func_00149550);

INCLUDE_ASM(func_00149580);
