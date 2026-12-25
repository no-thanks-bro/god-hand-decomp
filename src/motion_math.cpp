#include "include_asm.h"
#include "libvu0.h"
#include "motion_math.h"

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

INCLUDE_ASM(func_00156508);

INCLUDE_ASM(func_00156550);

cVec GetDirPointToLine(const cVec &a, const cVec &b, const cVec &c) {
    cVec ab;
    cVec ac;
    ab = b - a;
    ac = c - a;
    return ab.cross(ab.cross(ac));
}

INCLUDE_ASM(LengthPositionToGivenLine__FRC4cVecN20P15LenPosLineReslt);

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

cVec getLineNormal(const cVec &a, const cVec &b, const cVec &c) {
    cVec ab;
    cVec ac;
    ab = b - a;
    ac = c - a;
    return ab.cross(ab.cross(ac));
}

f32 GetDistPointToLine(const cVec &a, const cVec &b, const cVec &c) {
    cVec dir = getLineNormal(a, b, c);
    dir = dir.normalize();
    return dir.dot(a - c);
}

cVec getFootOnLine(const cVec &a, const cVec &b, const cVec &pos, const cVec &to) {
    cVec dir;
    f32 length = GetDistPointToLine(a, b, pos);
    dir = to - pos;
    dir = dir.normalize() * length;
    return dir + pos;
}

INCLUDE_ASM(MtxInterpolate__FR7cMatrixRC7cMatrixT1f);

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
    if (point != NULL) {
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

INCLUDE_ASM(RoundFloat__Fff);
