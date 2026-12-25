#include "include_asm.h"
#include "cArea.h"
#include "cBoundingBox.h"
#include "capVu0.h"
#include "fpu.h"
#include "motion_math.h"

INCLUDE_ASM(Adjust_theta__Ff);

INCLUDE_ASM(Adjust_theta_vec__FPf);

INCLUDE_ASM(capVu0Length__FPCf);

INCLUDE_ASM(capVu0LengthSq__FPCf);

INCLUDE_ASM(capVu0LengthAB__FPCfT0);

INCLUDE_ASM(capVu0MagnitudeXZ__FPCfT0);

INCLUDE_ASM(capVu0MagnitudeSqXZ__FPCfT0);

INCLUDE_ASM(capVu0AddVectorXYZ__FPfPCfT1);

INCLUDE_ASM(capVu0Sin__Ff);

INCLUDE_ASM(capVu0Cos__Ff);

INCLUDE_ASM(capVu0SinCos__FPff);

f32 capVu0Acos(f32 x) {
    f32 y = fpuSqrt(1.0f - x * x);
    return capVu0Atan2(y, x);
}

INCLUDE_ASM(capVu0Atan2__Fff);

INCLUDE_ASM(capVu0ApplyMatrixXYZ__FPfPA3_CfPCf);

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

INCLUDE_ASM(hitCheckQuad__C5cAreaRC4cVecf);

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

void cArea::set(const cVec &pos, u8 kind, f32 width, f32 depth, f32 height) {
    field_0x00 = 1;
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

INCLUDE_ASM(isInView__C12cBoundingBoxRC7cMatrix);

INCLUDE_ASM(func_001F8DF8);

INCLUDE_ASM(func_001F9070);

INCLUDE_ASM(add__12cBoundingBoxRC12cBoundingBox);

INCLUDE_ASM(func_001F92C0);
