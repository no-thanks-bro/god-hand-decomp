#include <new>
#include "cOl0c.h"
#include "include_asm.h"
#include "mtx.h"

/* the first joint of each column that has joints */
static const u8 ColumnParts[] = { 0, 7, 14, 21, 28 };
static const f32 ClothMass = 5.0f;
static const u32 ClothMassSum = 212;

static const CLOTH_POINT_DATA PointData[cOl0c::POINT_NUM] = {
    { 0, 0, 3, 1 }, { 4, 0, 3, 1 }, { 0, 6, 3, 0 }, { 4, 6, 3, 0 }, { 0, 1, 5, 0 }, { 0, 2, 5, 0 }, { 0, 3, 5, 0 }, { 0, 4, 5, 0 },
    { 0, 5, 5, 0 }, { 4, 1, 5, 0 }, { 4, 2, 5, 0 }, { 4, 3, 5, 0 }, { 4, 4, 5, 0 }, { 4, 5, 5, 0 }, { 1, 0, 5, 1 }, { 2, 0, 5, 1 },
    { 3, 0, 5, 1 }, { 1, 6, 5, 0 }, { 2, 6, 5, 0 }, { 3, 6, 5, 0 }, { 1, 1, 8, 0 }, { 1, 2, 8, 0 }, { 1, 3, 8, 0 }, { 1, 4, 8, 0 },
    { 1, 5, 8, 0 }, { 2, 1, 8, 0 }, { 2, 2, 8, 0 }, { 2, 3, 8, 0 }, { 2, 4, 8, 0 }, { 2, 5, 8, 0 }, { 3, 1, 8, 0 }, { 3, 2, 8, 0 },
    { 3, 3, 8, 0 }, { 3, 4, 8, 0 }, { 3, 5, 8, 0 }
};

static const CLOTH_SPRING_DATA SpringData[cOl0c::SPRING_NUM] = {
    { 0, 0, 0, 1, 0 }, { 0, 1, 0, 2, 0 }, { 0, 2, 0, 3, 0 }, { 0, 3, 0, 4, 0 }, { 0, 4, 0, 5, 0 }, { 0, 5, 0, 6, 0 },
    { 1, 0, 1, 1, 0 }, { 1, 1, 1, 2, 0 }, { 1, 2, 1, 3, 0 }, { 1, 3, 1, 4, 0 }, { 1, 4, 1, 5, 0 }, { 1, 5, 1, 6, 0 },
    { 2, 0, 2, 1, 0 }, { 2, 1, 2, 2, 0 }, { 2, 2, 2, 3, 0 }, { 2, 3, 2, 4, 0 }, { 2, 4, 2, 5, 0 }, { 2, 5, 2, 6, 0 },
    { 3, 0, 3, 1, 0 }, { 3, 1, 3, 2, 0 }, { 3, 2, 3, 3, 0 }, { 3, 3, 3, 4, 0 }, { 3, 4, 3, 5, 0 }, { 3, 5, 3, 6, 0 },
    { 4, 0, 4, 1, 0 }, { 4, 1, 4, 2, 0 }, { 4, 2, 4, 3, 0 }, { 4, 3, 4, 4, 0 }, { 4, 4, 4, 5, 0 }, { 4, 5, 4, 6, 0 },
    { 0, 0, 1, 0, 0 }, { 0, 1, 1, 1, 0 }, { 0, 2, 1, 2, 0 }, { 0, 3, 1, 3, 0 }, { 0, 4, 1, 4, 0 }, { 0, 5, 1, 5, 0 },
    { 0, 6, 1, 6, 0 }, { 1, 0, 2, 0, 0 }, { 1, 1, 2, 1, 0 }, { 1, 2, 2, 2, 0 }, { 1, 3, 2, 3, 0 }, { 1, 4, 2, 4, 0 },
    { 1, 5, 2, 5, 0 }, { 1, 6, 2, 6, 0 }, { 2, 0, 3, 0, 0 }, { 2, 1, 3, 1, 0 }, { 2, 2, 3, 2, 0 }, { 2, 3, 3, 3, 0 },
    { 2, 4, 3, 4, 0 }, { 2, 5, 3, 5, 0 }, { 2, 6, 3, 6, 0 }, { 3, 0, 4, 0, 0 }, { 3, 1, 4, 1, 0 }, { 3, 2, 4, 2, 0 },
    { 3, 3, 4, 3, 0 }, { 3, 4, 4, 4, 0 }, { 3, 5, 4, 5, 0 }, { 3, 6, 4, 6, 0 }, { 0, 0, 1, 1, 0 }, { 0, 1, 1, 2, 0 },
    { 0, 2, 1, 3, 0 }, { 0, 3, 1, 4, 0 }, { 0, 4, 1, 5, 0 }, { 0, 5, 1, 6, 0 }, { 1, 0, 0, 1, 0 }, { 1, 1, 0, 2, 0 },
    { 1, 2, 0, 3, 0 }, { 1, 3, 0, 4, 0 }, { 1, 4, 0, 5, 0 }, { 1, 5, 0, 6, 0 }, { 1, 0, 2, 1, 0 }, { 1, 1, 2, 2, 0 },
    { 1, 2, 2, 3, 0 }, { 1, 3, 2, 4, 0 }, { 1, 4, 2, 5, 0 }, { 1, 5, 2, 6, 0 }, { 2, 0, 1, 1, 0 }, { 2, 1, 1, 2, 0 },
    { 2, 2, 1, 3, 0 }, { 2, 3, 1, 4, 0 }, { 2, 4, 1, 5, 0 }, { 2, 5, 1, 6, 0 }, { 2, 0, 3, 1, 0 }, { 2, 1, 3, 2, 0 },
    { 2, 2, 3, 3, 0 }, { 2, 3, 3, 4, 0 }, { 2, 4, 3, 5, 0 }, { 2, 5, 3, 6, 0 }, { 3, 0, 2, 1, 0 }, { 3, 1, 2, 2, 0 },
    { 3, 2, 2, 3, 0 }, { 3, 3, 2, 4, 0 }, { 3, 4, 2, 5, 0 }, { 3, 5, 2, 6, 0 }, { 3, 0, 4, 1, 0 }, { 3, 1, 4, 2, 0 },
    { 3, 2, 4, 3, 0 }, { 3, 3, 4, 4, 0 }, { 3, 4, 4, 5, 0 }, { 3, 5, 4, 6, 0 }, { 4, 0, 3, 1, 0 }, { 4, 1, 3, 2, 0 },
    { 4, 2, 3, 3, 0 }, { 4, 3, 3, 4, 0 }, { 4, 4, 3, 5, 0 }, { 4, 5, 3, 6, 0 }
};

/* the joints of the grid before and behind the point no; every step-th point is one */
static inline int getPrev(const int &no, const int &step) { return no - no % step; }
static inline int getNext(const int &no, const int &step) { return no + (step - no % step) % step; }

static void (cOl0c::*R0_func[])() = {
    &cOl0c::R0_wait,
    &cOl0c::R0_die
};

cOl0c::cOl0c() : m_Cloth(GRID_X - 1, GRID_Y - 1, m_Point, m_Spring, SPRING_NUM) {
}

cOl0c::~cOl0c() {
}

int cOl0c::Initialize() {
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

void cOl0c::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

INCLUDE_ASM(R0_wait__5cOl0c);

void cOl0c::R0_die() {
    dieCommon();
}

void cOl0c::SetInitialPosition(const cVec &pos, const cVec &rot) {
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

void cOl0c::setPos(const cVec &pos) {
    cGameObj::setPos(pos);
    SetInitialPosition(*m_pPos, m_Rot);
}

void cOl0c::setRot(const cVec &rot) {
    cGameObj::setRot(rot);
    SetInitialPosition(*m_pPos, m_Rot);
}
