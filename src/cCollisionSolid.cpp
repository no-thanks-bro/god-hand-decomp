#include "cCollisionSolid.h"
#include "bit.h"
#include "cSubScr.h"
#include "include_asm.h"
#include "libvu0.h"

cCollisionSolid::cCollisionSolid() : m_Flag(0) {
    m_Type = TYPE_NONE;
    m_pNext = 0;
    bitOn(m_Flag, FLAG_ACTIVE);
}

cCollisionSolid::~cCollisionSolid() {
}

cCollisionSolidSphere::cCollisionSolidSphere(const cMatrix &mtx, const cVec &offset, f32 radius) : m_pMtx(&mtx) {
    m_Type = TYPE_SPHERE;
    m_Offset = offset;
    m_Radius = radius;
}

cCollisionSolidSphere::~cCollisionSolidSphere() {
}

void cCollisionSolidSphere::update() {
    sceVu0ApplyMatrix(m_Pos, *m_pMtx, m_Offset);
    m_Min.x = m_Pos.x - m_Radius;
    m_Min.y = m_Pos.y - m_Radius;
    m_Min.z = m_Pos.z - m_Radius;
    m_Max.x = m_Pos.x + m_Radius;
    m_Max.y = m_Pos.y + m_Radius;
    m_Max.z = m_Pos.z + m_Radius;
    bitOff(m_Flag, FLAG_HIT);
}

void cCollisionSolidSphere::draw(int color) {
    Circle_line2(m_Pos, m_Radius, color, true, 1);
}

cCollisionSolidCapsule::~cCollisionSolidCapsule() {
}

void cCollisionSolidCapsule::update() {
    bitOff(m_Flag, FLAG_HIT);
}

void cCollisionSolidCapsule::draw(int color) {
}

cCollisionSolidBox::~cCollisionSolidBox() {
}

INCLUDE_ASM(update__18cCollisionSolidBox);

void cCollisionSolidBox::draw(int color) {
    cVec line[2];
    line[0] = m_WorldCorner[0];
    line[1] = m_WorldCorner[1];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[1];
    line[1] = m_WorldCorner[2];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[2];
    line[1] = m_WorldCorner[3];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[3];
    line[1] = m_WorldCorner[0];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[4];
    line[1] = m_WorldCorner[5];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[5];
    line[1] = m_WorldCorner[6];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[6];
    line[1] = m_WorldCorner[7];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[7];
    line[1] = m_WorldCorner[4];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[0];
    line[1] = m_WorldCorner[4];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[1];
    line[1] = m_WorldCorner[5];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[2];
    line[1] = m_WorldCorner[6];
    Draw_Line2(line, 2, color, true);
    line[0] = m_WorldCorner[3];
    line[1] = m_WorldCorner[7];
    Draw_Line2(line, 2, color, true);
}
