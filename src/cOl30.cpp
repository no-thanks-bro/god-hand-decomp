#include <new>
#include "cOl30.h"
#include "include_asm.h"
#include "mtx.h"

/* the first joint of each column that has joints */
static const u8 ColumnParts[] = { 1, 3, 5, 7, 9, 11, 13 };
static const f32 ClothMass = 5.0f;
static const u32 ClothMassSum = 14;

static const CLOTH_POINT_DATA PointData[cOl30::POINT_NUM] = {
    { 0, 0, 1, 1 }, { 1, 0, 1, 1 }, { 2, 0, 1, 1 }, { 3, 0, 1, 1 }, { 4, 0, 1, 1 }, { 5, 0, 1, 1 }, { 6, 0, 1, 1 }, { 0, 1, 1, 0 },
    { 1, 1, 1, 0 }, { 2, 1, 1, 0 }, { 3, 1, 1, 0 }, { 4, 1, 1, 0 }, { 5, 1, 1, 0 }, { 6, 1, 1, 0 }
};

static const CLOTH_SPRING_DATA SpringData[cOl30::SPRING_NUM] = {
    { 0, 0, 0, 1, 0 }, { 1, 0, 1, 1, 0 }, { 2, 0, 2, 1, 0 }, { 3, 0, 3, 1, 0 }, { 4, 0, 4, 1, 0 }, { 5, 0, 5, 1, 0 },
    { 6, 0, 6, 1, 0 }
};

/* the joints of the grid before and behind the point no; every step-th point is one */
static inline int getPrev(const int &no, const int &step) { return no - no % step; }
static inline int getNext(const int &no, const int &step) { return no + (step - no % step) % step; }

static void (cOl30::*R0_func[])() = {
    &cOl30::R0_wait,
    &cOl30::R0_die
};

cOl30::cOl30() : m_Cloth(GRID_X - 1, GRID_Y - 1, m_Point, m_Spring, SPRING_NUM) {
}

cOl30::~cOl30() {
}

int cOl30::Initialize() {
    cOmBase::Initialize();
    SetInitialPosition(*m_pPos, m_Rot);
    for (int x = 0; x < GRID_X; x++) {
        for (int y = 1; y < GRID_Y; y++) {
            if (x == x / STEP_X * STEP_X && y == y / STEP_Y * STEP_Y) {
                cParts *parts = getParts(ColumnParts[x / STEP_X] + y / STEP_Y - 1);
                bitOn(parts->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
                bitOn(parts->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
            }
        }
    }
    return 1;
}

void cOl30::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

INCLUDE_ASM(R0_wait__5cOl30);

void cOl30::R0_die() {
    dieCommon();
}

void cOl30::SetInitialPosition(const cVec &pos, const cVec &rot) {
    *m_pPos = pos;
    m_Rot = rot;
    calcNullPart();
    for (int y = 0; y < GRID_Y; y++) {
        for (int x = 0; x < GRID_X; x++) {
            if (x == x / STEP_X * STEP_X && y == y / STEP_Y * STEP_Y) {
                cParts *parts = getParts(ColumnParts[x / STEP_X] + y / STEP_Y);
                parts->calcLocalMtx();
                parts->calcWorldMtx(m_ModelFlag);
                m_Cloth.getPoint(x, y).m_Pos = parts->getWorldTranslation();
            }
        }
    }
    /* the points between two joints lie on a line */
    for (int y = 0; y < GRID_Y; y++) {
        for (int x = 0; x < GRID_X; x++) {
            if (y != y / STEP_Y * STEP_Y) {
                cVec &prev = m_Cloth.getPoint(x, getPrev(y, STEP_Y)).m_Pos;
                cVec &next = m_Cloth.getPoint(x, getNext(y, STEP_Y)).m_Pos;
                f32 rate = (f32)(y - y / STEP_Y * STEP_Y) / STEP_Y;
                m_Cloth.getPoint(x, y).m_Pos = prev + (next - prev) * rate;
            }
        }
    }
    for (int y = 0; y < GRID_Y; y++) {
        for (int x = 0; x < GRID_X; x++) {
            if (x != x / STEP_X * STEP_X) {
                cVec &prev = m_Cloth.getPoint(getPrev(x, STEP_X), y).m_Pos;
                cVec &next = m_Cloth.getPoint(getNext(x, STEP_X), y).m_Pos;
                f32 rate = (f32)(x - x / STEP_X * STEP_X) / STEP_X;
                m_Cloth.getPoint(x, y).m_Pos = prev + (next - prev) * rate;
            }
        }
    }
    m_Cloth.init(ClothMassSum, PointData, POINT_NUM, SpringData, SPRING_NUM, ClothMass);
}

void cOl30::setPos(const cVec &pos) {
    cGameObj::setPos(pos);
    SetInitialPosition(*m_pPos, m_Rot);
}

void cOl30::setRot(const cVec &rot) {
    cGameObj::setRot(rot);
    SetInitialPosition(*m_pPos, m_Rot);
}
