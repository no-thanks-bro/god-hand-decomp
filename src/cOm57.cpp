#include "cOm57.h"
#include "cObjBaseArray.h"
#include "mtx.h"
#include "objId.h"

const u8 cOm57::ColumnParts[2] = { 0, 5 };
const f32 cOm57::ClothMass = 5.0f;
const u32 cOm57::ClothMassSum = 76;

const CLOTH_POINT_DATA cOm57::PointData[POINT_NUM] = {
    { 0, 0, 3, 1 }, { 2, 0, 3, 1 }, { 0, 4, 3, 0 }, { 2, 4, 3, 0 }, { 0, 1, 5, 0 }, { 0, 2, 5, 0 }, { 0, 3, 5, 0 }, { 2, 1, 5, 0 },
    { 2, 2, 5, 0 }, { 2, 3, 5, 0 }, { 1, 0, 5, 1 }, { 1, 4, 5, 0 }, { 1, 1, 8, 0 }, { 1, 2, 8, 0 }, { 1, 3, 8, 0 }
};

const CLOTH_SPRING_DATA cOm57::SpringData[SPRING_NUM] = {
    { 0, 0, 0, 1, 0 }, { 0, 1, 0, 2, 0 }, { 0, 2, 0, 3, 0 }, { 0, 3, 0, 4, 0 }, { 1, 0, 1, 1, 0 }, { 1, 1, 1, 2, 0 },
    { 1, 2, 1, 3, 0 }, { 1, 3, 1, 4, 0 }, { 2, 0, 2, 1, 0 }, { 2, 1, 2, 2, 0 }, { 2, 2, 2, 3, 0 }, { 2, 3, 2, 4, 0 },
    { 0, 0, 1, 0, 1 }, { 0, 1, 1, 1, 1 }, { 0, 2, 1, 2, 1 }, { 0, 3, 1, 3, 1 }, { 0, 4, 1, 4, 1 }, { 1, 0, 2, 0, 1 },
    { 1, 1, 2, 1, 1 }, { 1, 2, 2, 2, 1 }, { 1, 3, 2, 3, 1 }, { 1, 4, 2, 4, 1 }, { 0, 0, 1, 1, 0 }, { 0, 1, 1, 2, 0 },
    { 0, 2, 1, 3, 0 }, { 0, 3, 1, 4, 0 }, { 0, 1, 1, 0, 0 }, { 0, 2, 1, 1, 0 }, { 0, 3, 1, 2, 0 }, { 0, 4, 1, 3, 0 },
    { 1, 0, 2, 1, 0 }, { 1, 1, 2, 2, 0 }, { 1, 2, 2, 3, 0 }, { 1, 3, 2, 4, 0 }, { 1, 1, 2, 0, 0 }, { 1, 2, 2, 1, 0 },
    { 1, 3, 2, 2, 0 }, { 1, 4, 2, 3, 0 }
};

/* the joints of the grid before and behind the point no; every step-th point is one */
static inline int getPrev(const int &no, const int &step) { return no - no % step; }
static inline int getNext(const int &no, const int &step) { return no + (step - no % step) % step; }

static void (cOm57::*R0_func[])() = {
    &cOm57::R0_wait,
    &cOm57::R0_die
};
static u8 s_IsReset = 0; /* 1: hang the cloth up anew. GUESS: the name */

cOm57::cOm57() : m_Cloth(GRID_X - 1, GRID_Y - 1, m_Point, m_Spring, SPRING_NUM) {
}

cOm57::~cOm57() {
}

int cOm57::Initialize() {
    cOmBase::Initialize();
    SetInitialPosition(*m_pPos, m_Rot);
    for (int x = 0; x < GRID_X; x++) {
        for (int y = 1; y < GRID_Y; y++) {
            int restX = x - x / STEP_X * STEP_X;
            int restY = y - y / STEP_Y * STEP_Y;
            if (restX == 0 && restY == 0) {
                cParts *pParts = getParts(ColumnParts[x / STEP_X] + y / STEP_Y - 1);
                bitOn(pParts->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
                bitOn(pParts->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
            }
        }
    }
    bitOn(m_GameObjFlag, GAMEOBJ_HIDE);
    return 1;
}

void cOm57::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm57::R0_wait() {
    calcNullPart();
    for (int x = 0; x < GRID_X; x++) {
        if (x == x / STEP_X * STEP_X) {
            cParts *pParts = getParts(ColumnParts[x / STEP_X]);
            pParts->calcLocalMtx();
            pParts->calcWorldMtx(m_ModelFlag);
            m_Cloth.getPoint(x, 0).m_Pos = pParts->getWorldTranslation();
        }
    }
    /* men stand in it as columns, other objects as balls */
    for (cObjBase **p = objbaseArray.begin(); p < objbaseArray.end(); p++) {
        if (isIdInRange((*p)->m_Id, OBJ_ID_EM, OBJ_ID_OM) || isIdInRange((*p)->m_Id, OBJ_ID_PL, OBJ_ID_EM - 1)) {
            cVec diff = *(*p)->m_pPos - *m_pPos;
            if (diff.magnitudeSqXZ() < 1.5f * 1.5f) {
                m_Cloth.hitCapsule(*(*p)->m_pPos, 0.35f, 1.8f);
                m_Cloth.moveOut();
            }
        } else if (isIdInRange((*p)->m_Id, OBJ_ID_OM, OBJ_ID_EF) && !(*p)->isId(OBJ_ID_OM57)) {
            cVec diff = *(*p)->m_pPos - *m_pPos;
            if (diff.magnitudeSqXZ() < 1.5f * 1.5f) {
                m_Cloth.hitBall(*(*p)->m_pPos, (*p)->m_Box.m_Half[0] * 0.5f);
                m_Cloth.moveOut();
            }
        }
    }
    m_Cloth.move(1.0f / 30.0f);
    if (s_IsReset) {
        s_IsReset = 0;
        SetInitialPosition(*m_pPos, m_Rot);
    }

    /* each joint points to the next one of its column */
    for (int x = 0; x < GRID_X; x++) {
        for (int y = 0; y < GRID_Y; y++) {
            int restX = x - x / STEP_X * STEP_X;
            int restY = y - y / STEP_Y * STEP_Y;
            if (restX == 0 && restY == 0) {
                cParts *pParts = getParts(ColumnParts[x / STEP_X] + y / STEP_Y);
                cVec dir = m_Cloth.getPoint(x, y + STEP_Y).m_Pos - m_Cloth.getPoint(x, y).m_Pos;
                Quaternion parentRot;
                parentRot.SetRotationMatrix(pParts->m_pParentParts->m_Mtx);
                Quaternion rot;
                rot.SetVectorRotation(cVec(0.0f, -1.0f, 0.0f), dir.normalize());
                rot = parentRot.Inverse() * rot;
                MtxInitTransVec(pParts->m_LocalMtx, *pParts->m_pLocalPos);
                MtxMulRotQuaternion(pParts->m_LocalMtx, pParts->m_LocalMtx, rot);
                pParts->calcWorldMtx(m_ModelFlag);
            }
        }
    }
    for (int x = 0; x < GRID_X; x++) {
        if (x == x / STEP_X * STEP_X) {
            cParts *pParts = getParts(ColumnParts[x / STEP_X] + (GRID_Y - 1) / STEP_Y);
            MtxInitTransVec(pParts->m_LocalMtx, *pParts->m_pLocalPos);
            pParts->calcWorldMtx(m_ModelFlag);
        }
    }
}

void cOm57::R0_die() {
    dieCommon();
}

void cOm57::SetInitialPosition(const cVec &pos, const cVec &rot) {
    *m_pPos = pos;
    m_Rot = rot;
    calcNullPart();
    for (int y = 0; y < GRID_Y; y++) {
        for (int x = 0; x < GRID_X; x++) {
            if (x == x / STEP_X * STEP_X && y == y / STEP_Y * STEP_Y) {
                cParts *pParts = getParts(ColumnParts[x / STEP_X] + y / STEP_Y);
                pParts->calcLocalMtx();
                pParts->calcWorldMtx(m_ModelFlag);
                m_Cloth.getPoint(x, y).m_Pos = pParts->getWorldTranslation();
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

void cOm57::setPos(const cVec &pos) {
    cGameObj::setPos(pos);
    SetInitialPosition(*m_pPos, m_Rot);
}

void cOm57::setRot(const cVec &rot) {
    cGameObj::setRot(rot);
    SetInitialPosition(*m_pPos, m_Rot);
}
