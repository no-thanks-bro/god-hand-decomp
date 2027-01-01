#include "cArea.h"
#include "cBoundingBox.h"
#include "capVu0.h"
#include "cCamera.h"
#include "classCFILTER_TAG.h"
#include "fpu.h"
#include "motion_math.h"
#include "mtx.h"
#include "obb.h"

/* the angle between -PI and PI: x without the even number of half turns next to it */
f32 Adjust_theta(f32 x) {
    __asm__ __volatile__(
        "lui $9, 0x3EA2\n"
        "lui $8, 0x4049\n"
        "ori $9, $9, 0xF983\n"
        "ori $8, $8, 0x0FDB\n"
        "mtc1 $9, $f2\n"
        "mtc1 $8, $f1\n"
        "mul.s $f3, %0, $f2\n"
        "mfc1 $8, %0\n"
        "cvt.w.s $f3, $f3\n"
        "slt $8, $0, $8\n"
        "mfc1 $9, $f3\n"
        "addiu $10, $0, -2\n"
        "add $9, $9, $8\n"
        "and $9, $9, $10\n"
        "mtc1 $9, $f3\n"
        "cvt.s.w $f3, $f3\n"
        "mul.s $f3, $f3, $f1\n"
        "sub.s %0, %0, $f3"
        : "=f"(x)
        : "0"(x)
        : "$8", "$9", "$10", "$f0", "$f1", "$f2", "$f3");
    return x;
}

/* for Adjust_theta_vec */
struct ADJUST_THETA_TBL {
    f32 m_Rate[4];  /* 0x00 1 / PI, PI */
    int m_One[4];   /* 0x10 */
    int m_Even[4];  /* 0x20 */
};
ADJUST_THETA_TBL AdjustThetaTbl __attribute__((aligned(16))) = { { 1.0f / PI, PI }, { 1, 1, 1, 1 }, { ~1, ~1, ~1, ~1 } };

/* Adjust_theta for three angles */
void Adjust_theta_vec(f32 *v) {
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%0)\n"
        "la $9, %1\n"
        "lqc2 $vf6, 0($9)\n"
        "lq $13, 16($9)\n"
        "vmulx.xyz $vf7, $vf4, $vf6x\n"
        "qmfc2 $8, $vf4\n"
        "lq $10, 32($9)\n"
        "pcgtw $8, $8, $0\n"
        "vftoi0.xyz $vf7, $vf7\n"
        "pand $8, $13, $8\n"
        "qmfc2 $11, $vf7\n"
        "paddw $11, $11, $8\n"
        "pand $11, $11, $10\n"
        "qmtc2 $11, $vf7\n"
        "vitof0.xyz $vf7, $vf7\n"
        "vmuly.xyz $vf7, $vf7, $vf6y\n"
        "vsub.xyz $vf4, $vf4, $vf7\n"
        "sqc2 $vf4, 0(%0)"
        :
        : "r"(v), "i"(&AdjustThetaTbl)
        : "$8", "$9", "$10", "$11", "$13");
}

f32 capVu0Length(const f32 *v) {
    f32 r;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "vmul.xyz $vf4, $vf4, $vf4\n"
        "vaddy.x $vf4, $vf4, $vf4y\n"
        "vaddz.x $vf4, $vf4, $vf4z\n"
        "vsqrt Q, $vf4x\n"
        "vwaitq\n"
        "vaddq.x $vf4, $vf0, Q\n"
        "qmfc2 $2, $vf4\n"
        "mtc1 $2, %0"
        : "=f"(r)
        : "r"(v)
        : "$2");
    return r;
}

f32 capVu0LengthSq(const f32 *v) {
    f32 r;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "vmul.xyz $vf4, $vf4, $vf4\n"
        "vaddy.x $vf4, $vf4, $vf4y\n"
        "vaddz.x $vf4, $vf4, $vf4z\n"
        "qmfc2 $2, $vf4\n"
        "mtc1 $2, %0"
        : "=f"(r)
        : "r"(v)
        : "$2");
    return r;
}

f32 capVu0LengthAB(const f32 *a, const f32 *b) {
    f32 r;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 0(%2)\n"
        "vsub.xyz $vf4, $vf4, $vf5\n"
        "vmul.xyz $vf4, $vf4, $vf4\n"
        "vaddy.x $vf4, $vf4, $vf4y\n"
        "vaddz.x $vf4, $vf4, $vf4z\n"
        "vsqrt Q, $vf4x\n"
        "vwaitq\n"
        "vaddq.x $vf4, $vf0, Q\n"
        "qmfc2 $2, $vf4\n"
        "mtc1 $2, %0"
        : "=f"(r)
        : "r"(a), "r"(b)
        : "$2");
    return r;
}

f32 capVu0MagnitudeXZ(const f32 *a, const f32 *b) {
    f32 r;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 0(%2)\n"
        "vsub.xz $vf4, $vf4, $vf5\n"
        "vmul.xz $vf4, $vf4, $vf4\n"
        "vaddz.x $vf4, $vf4, $vf4z\n"
        "vsqrt Q, $vf4x\n"
        "vwaitq\n"
        "vaddq.x $vf4, $vf0, Q\n"
        "qmfc2 $2, $vf4\n"
        "mtc1 $2, %0"
        : "=f"(r)
        : "r"(a), "r"(b)
        : "$2");
    return r;
}

f32 capVu0MagnitudeSqXZ(const f32 *a, const f32 *b) {
    f32 r;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 0(%2)\n"
        "vsub.xz $vf4, $vf4, $vf5\n"
        "vmul.xz $vf4, $vf4, $vf4\n"
        "vaddz.x $vf4, $vf4, $vf4z\n"
        "qmfc2 $2, $vf4\n"
        "mtc1 $2, %0"
        : "=f"(r)
        : "r"(a), "r"(b)
        : "$2");
    return r;
}

void capVu0AddVectorXYZ(f32 *d, const f32 *a, const f32 *b) {
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 0(%2)\n"
        "vadd.xyz $vf4, $vf4, $vf5\n"
        "sqc2 $vf4, 0(%0)"
        :
        : "r"(d), "r"(a), "r"(b));
}

/* The sine of an angle between -PI and PI: x - x^3 / 6 + x^5 / 120 - ... The eighth turn is not read */
f32 SinTbl[8] __attribute__((aligned(16))) = { 2.601887e-06f, -0.00019807414f, 0.0083330255f, -0.16666657f, PI / 4.0f };

/* The three functions below take the sine of what is left to a quarter turn: that is the cosine; the other one follows from the root of 1 - sin^2. */
f32 capVu0Sin(f32 x) {
    __asm__ __volatile__(
        "li.s $f0, 0.0\n"
        "c.lt.s %0, $f0\n"
        "li.s $f0, 1.57079633\n"
        "bc1f 0f\n"
        "add.s %0, $f0, %0\n"
        "addiu $7, $0, 1\n"
        "j $LSin\n"
        "0:\n"
        "sub.s %0, $f0, %0\n"
        "move $7, $0\n"
        "$LSin:\n"
        "mfc1 $8, %0\n"
        "qmtc2 $8, $vf6\n"
        "la $8, %2\n"
        "lqc2 $vf5, 0($8)\n"
        "vmr32.w $vf6, $vf6\n"
        "vaddx.x $vf4, $vf0, $vf6x\n"
        "vmul.x $vf6, $vf6, $vf6\n"
        "vmulx.yzw $vf4, $vf4, $vf0x\n"
        "vmulw.xyzw $vf8, $vf5, $vf6w\n"
        "vsub.xyzw $vf5, $vf0, $vf0\n"
        "vmulx.xyzw $vf8, $vf8, $vf6x\n"
        "vmulx.xyz $vf8, $vf8, $vf6x\n"
        "vaddw.x $vf4, $vf4, $vf8w\n"
        "vmulx.xy $vf8, $vf8, $vf6x\n"
        "vaddz.x $vf4, $vf4, $vf8z\n"
        "vmulx.x $vf8, $vf8, $vf6x\n"
        "vaddy.x $vf4, $vf4, $vf8y\n"
        "vaddx.x $vf4, $vf4, $vf8x\n"
        "vaddx.xy $vf4, $vf5, $vf4x\n"
        "vmul.x $vf7, $vf4, $vf4\n"
        "vsubx.w $vf7, $vf0, $vf7x\n"
        "vsqrt Q, $vf7w\n"
        "vwaitq\n"
        "vaddq.x $vf7, $vf0, Q\n"
        "bnez $7, 2f\n"
        "vaddx.x $vf4, $vf5, $vf7x\n"
        "b 3f\n"
        "2:\n"
        "vsubx.x $vf4, $vf5, $vf7x\n"
        "3:\n"
        "qmfc2 $9, $vf4\n"
        "mtc1 $9, %0"
        : "=f"(x)
        : "0"(x), "i"(SinTbl)
        : "$7", "$8", "$9", "$f0");
    return x;
}

f32 capVu0Cos(f32 x) {
    __asm__ __volatile__(
        "li.s $f0, 0.0\n"
        "c.lt.s %0, $f0\n"
        "li.s $f0, 1.57079633\n"
        "bc1f 0f\n"
        "add.s %0, $f0, %0\n"
        "addiu $7, $0, 1\n"
        "j $LCos\n"
        "0:\n"
        "sub.s %0, $f0, %0\n"
        "move $7, $0\n"
        "$LCos:\n"
        "mfc1 $8, %0\n"
        "qmtc2 $8, $vf6\n"
        "la $8, %2\n"
        "lqc2 $vf5, 0($8)\n"
        "vmr32.w $vf6, $vf6\n"
        "vaddx.x $vf4, $vf0, $vf6x\n"
        "vmul.x $vf6, $vf6, $vf6\n"
        "vmulx.yzw $vf4, $vf4, $vf0x\n"
        "vmulw.xyzw $vf8, $vf5, $vf6w\n"
        "vsub.xyzw $vf5, $vf0, $vf0\n"
        "vmulx.xyzw $vf8, $vf8, $vf6x\n"
        "vmulx.xyz $vf8, $vf8, $vf6x\n"
        "vaddw.x $vf4, $vf4, $vf8w\n"
        "vmulx.xy $vf8, $vf8, $vf6x\n"
        "vaddz.x $vf4, $vf4, $vf8z\n"
        "vmulx.x $vf8, $vf8, $vf6x\n"
        "vaddy.x $vf4, $vf4, $vf8y\n"
        "vaddx.x $vf4, $vf4, $vf8x\n"
        "vaddx.xy $vf4, $vf5, $vf4x\n"
        "vmul.x $vf7, $vf4, $vf4\n"
        "vsubx.w $vf7, $vf0, $vf7x\n"
        "vsqrt Q, $vf7w\n"
        "vwaitq\n"
        "vaddq.x $vf7, $vf0, Q\n"
        "bnez $7, 2f\n"
        "vaddx.x $vf4, $vf5, $vf7x\n"
        "b 3f\n"
        "2:\n"
        "vsubx.x $vf4, $vf5, $vf7x\n"
        "3:\n"
        "vaddy.x $vf4, $vf5, $vf4y\n"
        "qmfc2 $9, $vf4\n"
        "mtc1 $9, %0"
        : "=f"(x)
        : "0"(x), "i"(SinTbl)
        : "$7", "$8", "$9", "$f0");
    return x;
}

/* d[0] = the sine, d[1] = the cosine */
void capVu0SinCos(f32 *d, f32 x) {
    __asm__ __volatile__(
        "li.s $f0, 0.0\n"
        "c.lt.s %0, $f0\n"
        "li.s $f0, 1.57079633\n"
        "bc1f 0f\n"
        "add.s %0, $f0, %0\n"
        "addiu $7, $0, 1\n"
        "j $LSinCos\n"
        "0:\n"
        "sub.s %0, $f0, %0\n"
        "move $7, $0\n"
        "$LSinCos:\n"
        "mfc1 $8, %0\n"
        "qmtc2 $8, $vf6\n"
        "la $8, %3\n"
        "lqc2 $vf5, 0($8)\n"
        "vmr32.w $vf6, $vf6\n"
        "vaddx.x $vf4, $vf0, $vf6x\n"
        "vmul.x $vf6, $vf6, $vf6\n"
        "vmulx.yzw $vf4, $vf4, $vf0x\n"
        "vmulw.xyzw $vf8, $vf5, $vf6w\n"
        "vsub.xyzw $vf5, $vf0, $vf0\n"
        "vmulx.xyzw $vf8, $vf8, $vf6x\n"
        "vmulx.xyz $vf8, $vf8, $vf6x\n"
        "vaddw.x $vf4, $vf4, $vf8w\n"
        "vmulx.xy $vf8, $vf8, $vf6x\n"
        "vaddz.x $vf4, $vf4, $vf8z\n"
        "vmulx.x $vf8, $vf8, $vf6x\n"
        "vaddy.x $vf4, $vf4, $vf8y\n"
        "vaddx.x $vf4, $vf4, $vf8x\n"
        "vaddx.xy $vf4, $vf5, $vf4x\n"
        "vmul.x $vf7, $vf4, $vf4\n"
        "vsubx.w $vf7, $vf0, $vf7x\n"
        "vsqrt Q, $vf7w\n"
        "vwaitq\n"
        "vaddq.x $vf7, $vf0, Q\n"
        "bnez $7, 2f\n"
        "vaddx.x $vf4, $vf5, $vf7x\n"
        "b 3f\n"
        "2:\n"
        "vsubx.x $vf4, $vf5, $vf7x\n"
        "3:\n"
        "sqc2 $vf4, 0(%2)"
        : "=f"(x)
        : "0"(x), "r"(d), "i"(SinTbl)
        : "$7", "$8", "$f0");
}

f32 capVu0Acos(f32 x) {
    f32 y = fpuSqrt(1.0f - x * x);
    return capVu0Atan2(y, x);
}

f32 capVu0Atan2(f32 y, f32 x) {
    /* the factors of x, x^3, x^5 to x^15 and an eighth turn */
    static const f32 tbl[12] __attribute__((aligned(16))) = { 0.99999934f, -0.33329856f, 0.19946536f, -0.13908534f, 0.09642004f, -0.055909887f, 0.02186123f, -0.004054058f, PI / 4.0f };
    f32 absX = fabsf(x);
    f32 absY = fabsf(y);
    if (absX < 1e-05f) {
        if (absY < 1e-05f) {
            return 0.0f;
        }
        if (y < 0.0f) {
            return -PI / 2.0f;
        }
        return PI / 2.0f;
    }
    if (absY < 1e-05f) {
        if (x < 0.0f) {
            if (y < 0.0f) {
                return -PI;
            }
            return PI;
        }
        return 0.0f;
    }
    f32 ang = vu0Atan(absX, absY, tbl);
    if (x < 0.0f) {
        if (y < 0.0f) {
            ang = ang - PI;
        } else {
            ang = PI - ang;
        }
    } else if (y < 0.0f) {
        ang = -ang;
    }
    return ang;
}

void capVu0ApplyMatrixXYZ(f32 *d, const f32 (*m)[4], const f32 *v) {
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%2)\n"
        "lqc2 $vf5, 0(%1)\n"
        "lqc2 $vf6, 16(%1)\n"
        "lqc2 $vf7, 32(%1)\n"
        "vmulax.xyzw ACC, $vf5, $vf4x\n"
        "vmadday.xyzw ACC, $vf6, $vf4y\n"
        "vmaddz.xyzw $vf8, $vf7, $vf4z\n"
        "sqc2 $vf8, 0(%0)"
        :
        : "r"(d), "r"(m), "r"(v));
}

bool cArea::HitCheck(const cVec &pos) const {
    switch (m_Kind) {
    case KIND_QUAD:
        return hitCheckQuad(pos);
    case KIND_CIRCLE:
        return hitCheckCircle(pos);
    }
    return false;
}

bool cArea::HitCheck(const cVec &pos, f32 scale) const {
    switch (m_Kind) {
    case KIND_QUAD:
        return hitCheckQuad(pos, scale);
    case KIND_CIRCLE:
        return hitCheckCircle(pos, scale);
    }
    return false;
}

bool cArea::hitCheckQuad(const cVec &pos) const {
    cVec a;
    cVec b;
    cVec c;
    cVec d;
    f32 y = pos.y;
    f32 low = m_Y;
    f32 high = low + m_Height;
    if (y < low) {
        return false;
    }
    if (high < y) {
        return false;
    }
    a.set(m_Corner[0].x, 0.0f, m_Corner[0].z);
    b.set(m_Corner[1].x, 0.0f, m_Corner[1].z);
    c.set(m_Corner[2].x, 0.0f, m_Corner[2].z);
    d.set(m_Corner[3].x, 0.0f, m_Corner[3].z);
    return isInsideQuad(pos, a, b, c, d) != 0;
}

bool cArea::hitCheckCircle(const cVec &pos) const {
    f32 y = pos.y;
    f32 low = m_Y;
    f32 high = low + m_Height;
    if (y < low) {
        return false;
    }
    if (high < y) {
        return false;
    }
    f32 dx = pos.x - m_Corner[0].x;
    f32 dz = pos.z - m_Corner[0].z;
    if (fpuSqrt(dx * dx + dz * dz) < m_Radius) {
        return true;
    }
    return false;
}

bool cArea::hitCheckQuad(const cVec &pos, f32 scale) const {
    cVec a;
    cVec b;
    cVec c;
    cVec d;
    cVec center;
    f32 low = m_Y;
    f32 high = m_Height;
    f32 middle = high * 0.5f + low;
    high += low;
    low = (low - middle) * scale + middle;
    high = (high - middle) * scale + middle;
    if (pos.y < low) {
        return false;
    }
    if (high < pos.y) {
        return false;
    }
    f32 x0 = m_Corner[0].x;
    f32 z0 = m_Corner[0].z;
    f32 x1 = m_Corner[1].x;
    f32 z1 = m_Corner[1].z;
    f32 x2 = m_Corner[2].x;
    f32 z2 = m_Corner[2].z;
    f32 x3 = m_Corner[3].x;
    f32 z3 = m_Corner[3].z;
    a.set(x0, 0.0f, z0);
    b.set(x1, 0.0f, z1);
    c.set(x2, 0.0f, z2);
    d.set(x3, 0.0f, z3);
    center = (a + b + c + d) / 4.0f;
    a.set((x0 - center.x) * scale + center.x, 0.0f, (z0 - center.z) * scale + center.z);
    b.set((x1 - center.x) * scale + center.x, 0.0f, (z1 - center.z) * scale + center.z);
    c.set((x2 - center.x) * scale + center.x, 0.0f, (z2 - center.z) * scale + center.z);
    d.set((x3 - center.x) * scale + center.x, 0.0f, (z3 - center.z) * scale + center.z);
    return isInsideQuad(pos, a, b, c, d) != 0;
}

bool cArea::hitCheckCircle(const cVec &pos, f32 scale) const {
    f32 y = pos.y * scale;
    f32 low = m_Y;
    f32 high = low + m_Height;
    if (y < low) {
        return false;
    }
    if (high < y) {
        return false;
    }
    f32 dx = pos.x - m_Corner[0].x * scale;
    f32 dz = pos.z - m_Corner[0].z * scale;
    if (fpuSqrt(dx * dx + dz * dz) < m_Radius) {
        return true;
    }
    return false;
}

void cArea::set(const cVec &pos, f32 width, f32 depth, f32 height, u8 kind) {
    m_IsSet = 1;
    m_Kind = kind;
    field_0x02 = 0;
    switch (kind) {
    case KIND_QUAD: {
        f32 x = width * 0.5f;
        f32 z = depth * 0.5f;
        m_Y = pos.y;
        m_Height = height;
        m_Radius = x;
        m_Corner[0].x = pos.x - x;
        m_Corner[0].z = pos.z - z;
        m_Corner[1].x = pos.x - x;
        m_Corner[1].z = pos.z + z;
        m_Corner[2].x = pos.x + x;
        m_Corner[2].z = pos.z + z;
        m_Corner[3].x = pos.x + x;
        m_Corner[3].z = pos.z - z;
        break;
    }
    case KIND_CIRCLE:
        m_Corner[0].x = pos.x;
        m_Corner[0].z = pos.z;
        m_Y = pos.y;
        m_Height = height;
        m_Radius = width * 0.5f;
        m_Corner[1].x = 0.0f;
        m_Corner[1].z = 0.0f;
        m_Corner[2].x = 0.0f;
        m_Corner[2].z = 0.0f;
        m_Corner[3].x = 0.0f;
        m_Corner[3].z = 0.0f;
        break;
    }
}

void cArea::AreaGetCenterPos(cVec &pos) {
    switch (m_Kind) {
    case KIND_QUAD:
        pos.x = (m_Corner[0].x + m_Corner[1].x + m_Corner[2].x + m_Corner[3].x) * 0.25f;
        pos.y = m_Y;
        pos.z = (m_Corner[0].z + m_Corner[1].z + m_Corner[2].z + m_Corner[3].z) * 0.25f;
        break;
    case KIND_CIRCLE:
        pos.x = m_Corner[0].x;
        pos.y = m_Y;
        pos.z = m_Corner[0].z;
        break;
    }
}

cBoundingBox::cBoundingBox() {
    m_Center[0] = 0.0f;
    m_Center[1] = 0.0f;
    m_Center[2] = 0.0f;
    m_Half[0] = 0.0f;
    m_Half[1] = 0.0f;
    m_Half[2] = 0.0f;
}

cBoundingBox::~cBoundingBox() {
}

void cBoundingBox::set(f32 minX, f32 maxX, f32 minY, f32 maxY, f32 minZ, f32 maxZ) {
    f32 x = (maxX - minX) * 0.5f;
    f32 y = (maxY - minY) * 0.5f;
    f32 z = (maxZ - minZ) * 0.5f;
    m_Center[0] = x + minX;
    m_Center[1] = y + minY;
    m_Center[2] = z + minZ;
    m_Half[0] = x;
    m_Half[1] = y;
    m_Half[2] = z;
}

/* the six bits of ApplyMatrixClip for each of the last four corners */
#define CLIP_ALL(bit) ((bit) | (bit) << 6 | (bit) << 12 | (bit) << 18)

/* the first three rows. GUESS: the name */
static inline void copyRot(cMatrix &dst, const cMatrix &src) {
    sceVu0CopyVector(dst.m[0], src.m[0]);
    sceVu0CopyVector(dst.m[1], src.m[1]);
    sceVu0CopyVector(dst.m[2], src.m[2]);
}

int cBoundingBox::isInView(const cMatrix &mtx) const {
    cVec center(m_Center[0], m_Center[1], m_Center[2]);
    center = mtx * center;
    cMatrix world;
    copyRot(world, mtx);
    world.m[3][0] = center.x;
    world.m[3][1] = center.y;
    world.m[3][2] = center.z;
    world.m[3][3] = 1.0f;
    cVec corner[8] = {
        cVec(-m_Half[0], m_Half[1], -m_Half[2]),
        cVec(m_Half[0], m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], m_Half[1], m_Half[2]),
        cVec(m_Half[0], m_Half[1], m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], m_Half[2]),
        cVec(m_Half[0], -m_Half[1], m_Half[2])
    };
    MtxMultiply(world, CamWork()->m_ClipMtx2, world);
    sceVu0FVECTOR v;
    ApplyMatrixClip(v, world.m, corner[0].v);
    ApplyMatrixClipNext(v, corner[1].v);
    ApplyMatrixClipNext(v, corner[3].v);
    u32 top = ApplyMatrixClipNext(v, corner[2].v);
    ApplyMatrixClipNext(v, corner[4].v);
    ApplyMatrixClipNext(v, corner[5].v);
    ApplyMatrixClipNext(v, corner[7].v);
    u32 bottom = ApplyMatrixClipNext(v, corner[6].v);
    if (((top & CLIP_ALL(0x08)) == CLIP_ALL(0x08) && (bottom & CLIP_ALL(0x08)) == CLIP_ALL(0x08)) ||
        ((top & CLIP_ALL(0x04)) == CLIP_ALL(0x04) && (bottom & CLIP_ALL(0x04)) == CLIP_ALL(0x04)) ||
        ((top & CLIP_ALL(0x02)) == CLIP_ALL(0x02) && (bottom & CLIP_ALL(0x02)) == CLIP_ALL(0x02)) ||
        ((top & CLIP_ALL(0x01)) == CLIP_ALL(0x01) && (bottom & CLIP_ALL(0x01)) == CLIP_ALL(0x01)) ||
        ((top & CLIP_ALL(0x20)) == CLIP_ALL(0x20) && (bottom & CLIP_ALL(0x20)) == CLIP_ALL(0x20)) ||
        ((top & CLIP_ALL(0x10)) == CLIP_ALL(0x10) && (bottom & CLIP_ALL(0x10)) == CLIP_ALL(0x10))) {
        return 0;
    }
    return 1;
}

int cBoundingBox::isNear(const cMatrix &mtx, f32 dist) const {
    cVec center(m_Center[0], m_Center[1], m_Center[2]);
    center = mtx * center;
    cMatrix world;
    MtxCopy(world, mtx);
    world.m[3][0] = world.m[3][1] = world.m[3][2] = 0.0f;
    cVec corner[8] = {
        cVec(-m_Half[0], m_Half[1], -m_Half[2]),
        cVec(m_Half[0], m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], m_Half[1], m_Half[2]),
        cVec(m_Half[0], m_Half[1], m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], m_Half[2]),
        cVec(m_Half[0], -m_Half[1], m_Half[2])
    };
    for (int i = 0; i < ARRAY_NUM(corner); i++) {
        corner[i] *= world;
        corner[i] += center;
        corner[i] *= CamWork()->m_ScreenMtx;
    }
    f32 depth = corner[0].w;
    if (corner[1].w < depth) {
        depth = corner[1].w;
    }
    if (corner[2].w < depth) {
        depth = corner[2].w;
    }
    if (corner[3].w < depth) {
        depth = corner[3].w;
    }
    if (corner[4].w < depth) {
        depth = corner[4].w;
    }
    if (corner[5].w < depth) {
        depth = corner[5].w;
    }
    if (corner[6].w < depth) {
        depth = corner[6].w;
    }
    if (corner[7].w < depth) {
        depth = corner[7].w;
    }
    if (dist < depth) {
        return 0;
    }
    return 1;
}

int isNearBox(const cBoundingBox &box, const cMatrix &mtx, const cVec &pos, f32 x, f32 y, f32 z) {
    cVec center(box.m_Center[0], box.m_Center[1], box.m_Center[2]);
    center = mtx * center;
    f32 sizeX = box.m_Half[0] + x;
    f32 sizeY = box.m_Half[1] + y;
    f32 sizeZ = box.m_Half[2] + z;
    if (pos.y <= center.y + sizeY && pos.y >= center.y - sizeY && pos.x <= center.x + sizeX && pos.x >= center.x - sizeX &&
        pos.z <= center.z + sizeZ && pos.z >= center.z - sizeZ) {
        return 1;
    }
    return 0;
}

cBoundingBox &cBoundingBox::add(const cBoundingBox &box) {
    f32 minX, maxX, minY, maxY, minZ, maxZ;
    f32 a = m_Center[0] - m_Half[0];
    minX = box.m_Center[0] - box.m_Half[0];
    if (a < minX) {
        minX = a;
    }
    a = m_Center[0] + m_Half[0];
    maxX = box.m_Center[0] + box.m_Half[0];
    if (a > maxX) {
        maxX = a;
    }
    a = m_Center[1] - m_Half[1];
    minY = box.m_Center[1] - box.m_Half[1];
    if (a < minY) {
        minY = a;
    }
    a = m_Center[1] + m_Half[1];
    maxY = box.m_Center[1] + box.m_Half[1];
    if (a > maxY) {
        maxY = a;
    }
    a = m_Center[2] - m_Half[2];
    minZ = box.m_Center[2] - box.m_Half[2];
    if (a < minZ) {
        minZ = a;
    }
    a = m_Center[2] + m_Half[2];
    maxZ = box.m_Center[2] + box.m_Half[2];
    if (a > maxZ) {
        maxZ = a;
    }
    set(minX, maxX, minY, maxY, minZ, maxZ);
    return *this;
}

int cBoundingBox::isHitLine(const cMatrix &mtx, const cVec *pLine, int num) const {
    /* the corners of each side */
    static const int side[6][4] = {{4, 5, 1, 0}, {2, 3, 7, 6}, {0, 2, 6, 4}, {5, 7, 3, 1}, {0, 1, 3, 2}, {6, 7, 5, 4}};
    cVec center(m_Center[0], m_Center[1], m_Center[2]);
    center = mtx * center;
    cMatrix world;
    copyRot(world, mtx);
    sceVu0CopyVector(world.m[3], center.v);
    cVec corner[8] = {
        cVec(-m_Half[0], m_Half[1], -m_Half[2]),
        cVec(m_Half[0], m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], m_Half[1], m_Half[2]),
        cVec(m_Half[0], m_Half[1], m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], m_Half[2]),
        cVec(m_Half[0], -m_Half[1], m_Half[2])
    };
    for (u32 i = 0; i < ARRAY_NUM(corner); i++) {
        corner[i] = world * corner[i];
    }
    cVec quad[4];
    cVec hit;
    for (int i = 0; i < ARRAY_NUM(side); i++) {
        for (int j = 0; j < ARRAY_NUM(quad); j++) {
            quad[j] = corner[side[i][j]];
        }
        /* out of the box */
        cVec normal = (quad[0] - quad[1]).normalize().cross((quad[2] - quad[1]).normalize()).normalize();
        for (int j = 0; j < num; j++) {
            if (LineSquare(pLine[j * 2], pLine[j * 2 + 1], quad, normal, &hit)) {
                if ((pLine[j * 2 + 1] - pLine[j * 2]).dot(normal) < 0.0f) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
