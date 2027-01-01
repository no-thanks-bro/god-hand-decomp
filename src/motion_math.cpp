#include <new>
#include "fpu.h"
#include "libvu0.h"
#include "motion_math.h"
#include "mtx.h"
#include "Quaternion.h"
#include "range.h"

static f32 UnitTable[4][4] = {
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f }
};

static const cMatrix UnitMatrix(UnitTable); /* not used */

u16 F32toF16(f32 x) {
    u32 bits = *(u32 *)&x;
    u32 value = bits & 0x7FFFFFFF;
    u32 sign = (bits >> 16) & 0x8000;
    u16 half;
    if (value > 0x47FFEFFF) {
        half = sign | 0x7FFF;
    } else {
        if (value <= 0x387FFFFF) {
            int shift = 0x71 - (value >> 23);
            value = (0x800000 | (value & 0x7FFFFF)) >> shift;
        } else {
            value += 0xC8000000;
        }
        half = sign | ((value + 0xFFF + ((value >> 13) & 1)) >> 13);
    }
    return half;
}

f32 F16toF32(u16 half) {
    u32 mantissa = half & 0x3FF;
    u32 exponent;
    if (half & 0x7C00) {
        exponent = (half >> 10) & 0x1F;
    } else if (mantissa != 0) {
        exponent = 1;
        do {
            exponent--;
            mantissa <<= 1;
        } while (!(mantissa & 0x400));
        mantissa &= 0x3FF;
    } else {
        exponent = -0x70;
    }
    u32 bits = ((half & 0x8000) << 16) | ((exponent + 0x70) << 23) | (mantissa << 13);
    return *(f32 *)&bits;
}

f32 unpackF16(u32 half) {
    f32 r;
    __asm__ __volatile__(
        "sll $7, %1, 14\n"
        "lui $4, 0x1F80\n"
        "lui $5, 0x2800\n"
        "and $4, $4, $7\n"
        "lui $6, 0x7FFF\n"
        "add $4, $4, $5\n"
        "srl $6, $6, 8\n"
        "and $6, $6, $7\n"
        "sll $7, $7, 2\n"
        "or $6, $6, $4\n"
        "lui $4, 0x8000\n"
        "and $4, $4, $7\n"
        "or $7, $6, $4\n"
        "mtc1 $7, %0"
        : "=f"(r)
        : "r"(half)
        : "$4", "$5", "$6", "$7");
    return r;
}

/* for unpackF16x4: the exponent, what is added to it, the mantissa, the sign */
extern const u32 UnpackF16Tbl[4][4] __attribute__((aligned(16))) = {
    { 0x1F800000, 0x1F800000, 0x1F800000, 0x1F800000 },
    { 0x28000000, 0x28000000, 0x28000000, 0x28000000 },
    { 0x007FFFFF, 0x007FFFFF, 0x007FFFFF, 0x007FFFFF },
    { 0x80000000, 0x80000000, 0x80000000, 0x80000000 }
};

void unpackF16x4(F32X4 &dst, const F32X4 &src) {
    __asm__ __volatile__(
        "lq $7, 0(%1)\n"
        "psllw $7, $7, 14\n"
        "lq $4, 0(%2)\n"
        "lq $5, 16(%2)\n"
        "pand $4, $4, $7\n"
        "paddw $4, $4, $5\n"
        "lq $6, 32(%2)\n"
        "pand $6, $6, $7\n"
        "por $6, $6, $4\n"
        "psllw $7, $7, 2\n"
        "lq $4, 48(%2)\n"
        "pand $4, $4, $7\n"
        "por $7, $6, $4\n"
        "sq $7, 0(%0)"
        :
        : "r"(&dst), "r"(&src), "r"(UnpackF16Tbl)
        : "$4", "$5", "$6", "$7");
}

cVec GetDirPointToLine(const cVec &a, const cVec &b, const cVec &c) {
    cVec ab;
    cVec ac;
    ab = b - a;
    ac = c - a;
    return ab.cross(ab.cross(ac));
}

f32 LengthPositionToGivenLine(const cVec &pos, const cVec &start, const cVec &end, LenPosLineReslt *pResult) {
    f32 lengthA = (start - pos).magnitude();
    f32 lengthB = (end - pos).magnitude();
    f32 length = min(lengthA, lengthB);
    f32 reach = sqrtf(capVu0LengthSq(end - start) + length * length);
    cVec dir = GetDirPointToLine(start, end, pos);
    dir = dir.normalize();
    f32 height = dir.dot(start - pos);
    if (reach <= lengthA || reach <= lengthB) {
        if (pResult != 0) {
            *pResult = lengthA < lengthB ? LEN_POS_LINE_START : LEN_POS_LINE_END;
        }
        return length;
    }
    if (pResult != 0) {
        *pResult = LEN_POS_LINE_BETWEEN;
    }
    return height;
}

int chack_point_line(const cVec &a, const cVec &b, const cVec &pos) {
    cVec line;
    cVec to;
    line.x = b.x - a.x;
    line.y = b.y - a.y;
    to.x = pos.x - a.x;
    to.y = pos.y - a.y;
    f32 side = line.x * to.y - line.y * to.x;
    return side > 0.0f ? 1 : (side < 0.0f ? -1 : 0);
}

cVec getLineNormal(const cVec &start, const cVec &end, const cVec &pos) {
    cVec line;
    cVec toPos;
    line = end - start;
    toPos = pos - start;
    return line.cross(line.cross(toPos));
}

f32 GetDistPointToLine(const cVec &a, const cVec &b, const cVec &c) {
    cVec dir = getLineNormal(a, b, c);
    dir = dir.normalize();
    return dir.dot(a - c);
}

cVec getFootOnLine(const cVec &start, const cVec &end, const cVec &pos, const cVec &target) {
    cVec dir;
    f32 length = GetDistPointToLine(start, end, pos);
    dir = target - pos;
    dir = dir.normalize() * length;
    return dir + pos;
}

inline cVec lerp(const cVec &a, const cVec &b, f32 rate) { return a + (b - a) * rate; }

inline void unscale(cMatrix &dst, const cMatrix &src, const cVec &scale) {
    f32 rate;
    rate = 1.0f / scale.x;
    sceVu0ScaleVectorXYZ(dst.m[0], src.m[0], rate);
    rate = 1.0f / scale.y;
    sceVu0ScaleVectorXYZ(dst.m[1], src.m[1], rate);
    rate = 1.0f / scale.z;
    sceVu0ScaleVectorXYZ(dst.m[2], src.m[2], rate);
}

void MtxInterpolate(cMatrix &dst, const cMatrix &a, const cMatrix &b, f32 rate) {
    const cVec &a3 = a.row(3);
    const cVec &b3 = b.row(3);
    cVec trans = lerp(a3, b3, rate);
    const cVec &a0 = a.row(0);
    const cVec &a1 = a.row(1);
    const cVec &a2 = a.row(2);
    const cVec &b0 = b.row(0);
    const cVec &b1 = b.row(1);
    const cVec &b2 = b.row(2);
    cVec scaleA(sqrtf(a0.magnitudeSq()), sqrtf(a1.magnitudeSq()), sqrtf(a2.magnitudeSq()));
    cVec scaleB(sqrtf(b0.magnitudeSq()), sqrtf(b1.magnitudeSq()), sqrtf(b2.magnitudeSq()));
    cMatrix rotA;
    cMatrix rotB;
    unscale(rotA, a, scaleA);
    unscale(rotB, b, scaleB);
    Quaternion q;
    Quaternion qb;
    q.SetRotationMatrix(rotA);
    qb.SetRotationMatrix(rotB);
    q.Interpolate(q, qb, rate);
    MtxInitRotQuaternion(dst, q);
    scaleA = lerp(scaleA, scaleB, rate);
    dst.row(0) *= scaleA.x;
    dst.row(1) *= scaleA.y;
    dst.row(2) *= scaleA.z;
    *(cVec *)dst.m[3] = trans;
}

void GetPointCalcPointLine(const cVec &a, const cVec &b, const cVec &pos, cVec *point) {
    f32 x = b.x - a.x;
    f32 y = b.y - a.y;
    f32 z = b.z - a.z;
    f32 rate = (x * (pos.x - a.x) + y * (pos.y - a.y) + z * (pos.z - a.z)) / (x * x + y * y + z * z);
    point->x = a.x + rate * x;
    point->y = a.y + rate * y;
    point->z = a.z + rate * z;
    point->w = 1.0f;
}

f32 GetDistCalcPointSegment(const cVec &a, const cVec &b, const cVec &pos, cVec *point) {
    cVec to = pos - a;
    cVec line = b - a;
    f32 dot = sceVu0InnerProduct(to, line);
    f32 sq = sceVu0InnerProduct(line, line);
    f32 rate = dot / sq;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    cVec dist = to - line * rate;
    if (point != 0) {
        *point = a + line * rate;
    }
    return dist.magnitude();
}

int isInsideQuad(const cVec &pos, const cVec &a, const cVec &b, const cVec &c, const cVec &d) {
    f32 px = pos.x - a.x;
    f32 pz = pos.z - a.z;
    f32 bx = b.x - a.x;
    f32 bz = b.z - a.z;
    f32 dx = d.x - a.x;
    f32 dz = d.z - a.z;
    if (bz * px < bx * pz || dx * pz < dz * px) {
        return 0;
    }
    f32 cx = c.x - a.x;
    f32 cz = c.z - a.z;
    px -= cx;
    pz -= cz;
    bx -= cx;
    bz -= cz;
    dx -= cx;
    dz -= cz;
    if (bx * pz < bz * px || dx * pz > dz * px) {
        return 0;
    }
    return 1;
}

f32 RoundFloat(f32 x, f32 unit) {
    x *= 1.0f / unit;
    f32 rest = fpuFraction(x);
    f32 whole = fpuTruncate(x);
    if (rest >= 0.5f) {
        return (whole + 1.0f) * unit;
    }
    return whole * unit;
}
