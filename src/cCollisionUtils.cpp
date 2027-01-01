#include "cCollisionUnit.h"
#include "fpu.h"
#include "motion_math.h"
#include "obb.h"

/* three corners of each face of a box */
static int s_FaceCorner[6][3] = {
    { 0, 2, 1 }, { 4, 5, 6 }, { 2, 6, 3 }, { 0, 1, 4 }, { 1, 3, 5 }, { 2, 0, 6 }
};

bool cCollisionUtils::checkSphereSphere(const cVec &posA, f32 radiusA, const cVec &posB, f32 radiusB) {
    cVec diff;
    diff = posB - posA;
    return diff.magnitudeSq() < (radiusA + radiusB) * (radiusA + radiusB);
}

/* the line in the middle of a capsule, from the center of one round end to that of the other; returns its length. GUESS: the name */
static inline f32 getCapsuleLine(cVec &start, cVec &end, const cMatrix &mtx, f32 radius, f32 height) {
    cVec dir;
    MtxGetTrans(start, mtx);
    end.y = height;
    end = mtx * end;
    dir = end - start;
    dir = dir.normalize();
    dir *= radius;
    start += dir;
    end -= dir;
    return height - (radius + radius);
}

bool cCollisionUtils::checkSphereCapsule(const cVec &pos, f32 radiusA, const cMatrix &mtx, f32 radiusB, f32 height) {
    cVec start;
    cVec end;
    getCapsuleLine(start, end, mtx, radiusB, height);
    return LengthPositionToGivenLine(pos, start, end, 0) <= radiusA + radiusB;
}

bool cCollisionUtils::checkSphereCylinder(const cVec &pos, f32 radiusA, const cMatrix &mtx, f32 radiusB, f32 height) {
    cVec start;
    cVec end(0.0f, height, 0.0f);
    MtxGetTrans(start, mtx);
    end = mtx * end;
    return LengthPositionToGivenLine(pos, start, end, 0) <= radiusA + radiusB;
}

/* so many steps of the size of radius are in length. GUESS: the name */
static inline u32 getStepNum(f32 length, f32 radius) {
    f32 num = length / radius;
    if (num < 0.0f) {
        return 0;
    }
    return ftoi(num);
}

/* GUESS: the names of these three; a cylinder counts as a row of spheres */
static bool isSphereInBox(const cVec &pos, f32 radius, const cVec *pCorner);
static bool isLineHitLine(const cVec &startA, const cVec &endA, f32 radiusA, f32 lengthA, const cVec &startB, const cVec &endB, f32 radiusB, f32 lengthB);
static bool isLineInBox(const cVec &start, const cVec &end, f32 radius, f32 length, const cVec *pCorner);

bool cCollisionUtils::checkSphereBox(const cVec &pos, f32 radius, const cMatrix &mtx, const cVec *pCorner) {
    cVec corner[cCollisionShapeBox::CORNER_NUM];
    for (u32 i = 0; i < cCollisionShapeBox::CORNER_NUM; i++) {
        corner[i] = mtx * pCorner[i];
    }
    return isSphereInBox(pos, radius, corner);
}

/* at a right angle to both, of length 1. GUESS: the names of these two */
static inline void getNormal(cVec &r, const cVec &a, const cVec &b) {
    r = a.cross(b);
    r = r.normalize();
}
/* how far pos stands in front of the face */
static inline f32 getFaceDist(const cVec &pos, const cVec *pFace) {
    cVec normal;
    cVec sideA;
    cVec sideB;
    sideA = pFace[2] - pFace[0];
    sideB = pFace[1] - pFace[0];
    getNormal(normal, sideA, sideB);
    return normal.dot(pos) - normal.dot(pFace[0]);
}

static bool isSphereInBox(const cVec &pos, f32 radius, const cVec *pCorner) {
    cVec face[3];
    for (int i = 0; i < ARRAY_NUM(s_FaceCorner); i++) {
        face[0] = pCorner[s_FaceCorner[i][0]];
        face[1] = pCorner[s_FaceCorner[i][1]];
        face[2] = pCorner[s_FaceCorner[i][2]];
        if (radius < getFaceDist(pos, face)) {
            return false;
        }
    }
    return true;
}

/* GUESS: the name */
static inline void setRectboxCorner(cVec *pCorner, const cVec &size) {
    cVec half(size);
    half *= 0.5f;
    pCorner[0].set(-half.x, 0.0f, -half.z);
    pCorner[1].set(half.x, 0.0f, -half.z);
    pCorner[2].set(-half.x, 0.0f, half.z);
    pCorner[3].set(half.x, 0.0f, half.z);
    pCorner[4].set(-half.x, size.y, -half.z);
    pCorner[5].set(half.x, size.y, -half.z);
    pCorner[6].set(-half.x, size.y, half.z);
    pCorner[7].set(half.x, size.y, half.z);
}

bool cCollisionUtils::checkSphereRectbox(const cVec &pos, f32 radius, const cMatrix &mtx, const cVec &size) {
    cVec corner[cCollisionShapeBox::CORNER_NUM];
    setRectboxCorner(corner, size);
    return checkSphereBox(pos, radius, mtx, corner);
}

bool cCollisionUtils::checkSphereLine(const cVec &pos, f32 radius, const cMatrix &mtx, const cVec &line) {
    cVec start;
    cVec end(line);
    MtxGetTrans(start, mtx);
    end = mtx * end;
    return LengthPositionToGivenLine(pos, start, end, 0) <= radius;
}

bool cCollisionUtils::checkCapsuleCapsule(const cMatrix &mtxA, f32 radiusA, f32 heightA, const cMatrix &mtxB, f32 radiusB, f32 heightB) {
    cVec startA;
    cVec endA;
    cVec startB;
    cVec endB;
    heightA = getCapsuleLine(startA, endA, mtxA, radiusA, heightA);
    heightB = getCapsuleLine(startB, endB, mtxB, radiusB, heightB);
    return isLineHitLine(startA, endA, radiusA, heightA, startB, endB, radiusB, heightB);
}

static bool isLineHitLine(const cVec &startA, const cVec &endA, f32 radiusA, f32 lengthA, const cVec &startB, const cVec &endB, f32 radiusB, f32 lengthB) {
    cVec start;
    cVec end;
    cVec lineStart;
    cVec lineEnd;
    f32 radius;
    f32 length;
    f32 lineRadius;
    if (radiusB < radiusA) {
        start = startA;
        end = endA;
        radius = radiusA;
        length = lengthA;
        lineStart = startB;
        lineEnd = endB;
        lineRadius = radiusB;
    } else {
        start = startB;
        end = endB;
        radius = radiusB;
        length = lengthB;
        lineStart = startA;
        lineEnd = endA;
        lineRadius = radiusA;
    }
    if (LengthPositionToGivenLine(start, lineStart, lineEnd, 0) <= lineRadius + radius) {
        return true;
    }
    if (LengthPositionToGivenLine(end, lineStart, lineEnd, 0) <= lineRadius + radius) {
        return true;
    }
    u32 num = getStepNum(length, radius);
    f32 step = length / (num + 1);
    cVec dir;
    dir = end - start;
    dir = dir.normalize();
    dir *= step;
    for (u32 i = 0; i < num; i++) {
        start += dir;
        if (LengthPositionToGivenLine(start, lineStart, lineEnd, 0) <= lineRadius + radius) {
            return true;
        }
    }
    return false;
}

bool cCollisionUtils::checkCapsuleCylinder(const cMatrix &mtxA, f32 radiusA, f32 heightA, const cMatrix &mtxB, f32 radiusB, f32 heightB) {
    cVec startA;
    cVec endA;
    cVec startB;
    cVec endB;
    heightA = getCapsuleLine(startA, endA, mtxA, radiusA, heightA);
    MtxGetTrans(startB, mtxB);
    endB.y = heightB;
    endB = mtxB * endB;
    return isLineHitLine(startA, endA, radiusA, heightA, startB, endB, radiusB, heightB);
}

bool cCollisionUtils::checkCapsuleBox(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec *pCorner) {
    cVec start;
    cVec end;
    height = getCapsuleLine(start, end, mtxA, radius, height);
    cVec corner[cCollisionShapeBox::CORNER_NUM];
    for (u32 i = 0; i < cCollisionShapeBox::CORNER_NUM; i++) {
        corner[i] = mtxB * pCorner[i];
    }
    return isLineInBox(start, end, radius, height, corner);
}

static bool isLineInBox(const cVec &start, const cVec &end, f32 radius, f32 length, const cVec *pCorner) {
    if (isSphereInBox(start, radius, pCorner) == true) {
        return true;
    }
    if (isSphereInBox(end, radius, pCorner) == true) {
        return true;
    }
    u32 num = getStepNum(length, radius);
    f32 step = length / (num + 1);
    cVec dir;
    dir = end - start;
    dir = dir.normalize();
    dir *= step;
    cVec pos(start);
    for (u32 i = 0; i < num; i++) {
        pos += dir;
        if (isSphereInBox(pos, radius, pCorner) == true) {
            return true;
        }
    }
    return false;
}

bool cCollisionUtils::checkCapsuleRectbox(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec &size) {
    cVec corner[cCollisionShapeBox::CORNER_NUM];
    setRectboxCorner(corner, size);
    return checkCapsuleBox(mtxA, radius, height, mtxB, corner);
}

bool cCollisionUtils::checkCapsuleLine(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec &line) {
    return checkCapsuleCapsule(mtxA, radius, height, mtxB, 0.0f, sqrtf(line.magnitudeSq()));
}

bool cCollisionUtils::checkCapsulePoint(const cMatrix &mtx, f32 radius, f32 height, const cVec &pos) {
    cVec start;
    cVec end;
    getCapsuleLine(start, end, mtx, radius, height);
    return LengthPositionToGivenLine(pos, start, end, 0) <= radius;
}

bool cCollisionUtils::checkCylinderCylinder(const cMatrix &mtxA, f32 radiusA, f32 heightA, const cMatrix &mtxB, f32 radiusB, f32 heightB) {
    cVec startA;
    cVec endA;
    cVec startB;
    cVec endB;
    MtxGetTrans(startA, mtxA);
    endA.y = heightA;
    endA = mtxA * endA;
    MtxGetTrans(startB, mtxB);
    endB.y = heightB;
    endB = mtxB * endB;
    return isLineHitLine(startA, endA, radiusA, heightA, startB, endB, radiusB, heightB);
}

bool cCollisionUtils::checkCylinderBox(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec *pCorner) {
    cVec start;
    cVec end;
    MtxGetTrans(start, mtxA);
    end.y = height;
    end = mtxA * end;
    cVec corner[cCollisionShapeBox::CORNER_NUM];
    for (u32 i = 0; i < cCollisionShapeBox::CORNER_NUM; i++) {
        corner[i] = mtxB * pCorner[i];
    }
    return isLineInBox(start, end, radius, height, corner);
}

bool cCollisionUtils::checkCylinderRectbox(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec &size) {
    cVec corner[cCollisionShapeBox::CORNER_NUM];
    setRectboxCorner(corner, size);
    return checkCylinderBox(mtxA, radius, height, mtxB, corner);
}

bool cCollisionUtils::checkCylinderLine(const cMatrix &mtxA, f32 radius, f32 height, const cMatrix &mtxB, const cVec &line) {
    return checkCylinderCylinder(mtxA, radius, height, mtxB, 0.0f, sqrtf(line.magnitudeSq()));
}

bool cCollisionUtils::checkCylinderPoint(const cMatrix &mtx, f32 radius, f32 height, const cVec &pos) {
    cVec start;
    cVec end(0.0f, height, 0.0f);
    MtxGetTrans(start, mtx);
    end = mtx * end;
    return LengthPositionToGivenLine(pos, start, end, 0) <= radius;
}

/* a corner of one box in the other; two boxes that cross without a corner inside are not found */
bool cCollisionUtils::checkBoxBox(const cMatrix &mtxA, const cVec *pCornerA, const cMatrix &mtxB, const cVec *pCornerB) {
    cVec cornerA[cCollisionShapeBox::CORNER_NUM];
    for (u32 i = 0; i < cCollisionShapeBox::CORNER_NUM; i++) {
        cornerA[i] = mtxA * pCornerA[i];
    }
    cVec cornerB[cCollisionShapeBox::CORNER_NUM];
    for (u32 i = 0; i < cCollisionShapeBox::CORNER_NUM; i++) {
        cornerB[i] = mtxB * pCornerB[i];
    }
    for (u32 i = 0; i < cCollisionShapeBox::CORNER_NUM; i++) {
        if (isSphereInBox(cornerA[i], 0.0f, cornerB) == true) {
            return true;
        }
    }
    for (u32 i = 0; i < cCollisionShapeBox::CORNER_NUM; i++) {
        if (isSphereInBox(cornerB[i], 0.0f, cornerA) == true) {
            return true;
        }
    }
    return false;
}

bool cCollisionUtils::checkBoxRectbox(const cMatrix &mtxA, const cVec *pCorner, const cMatrix &mtxB, const cVec &size) {
    cVec corner[cCollisionShapeBox::CORNER_NUM];
    setRectboxCorner(corner, size);
    return checkBoxBox(mtxA, pCorner, mtxB, corner);
}

/* never tested */
bool cCollisionUtils::checkBoxLine(const cMatrix &mtxA, const cVec *pCorner, const cMatrix &mtxB, const cVec &line) {
    return false;
}

bool cCollisionUtils::checkBoxPoint(const cMatrix &mtx, const cVec *pCorner, const cVec &pos) {
    return checkSphereBox(pos, 0.0f, mtx, pCorner);
}

bool cCollisionUtils::checkRectboxRectbox(const cMatrix &mtxA, const cVec &sizeA, const cMatrix &mtxB, const cVec &sizeB) {
    cObb obbA;
    cObb obbB;
    cVec centerA(0.0f, sizeA.y * 0.5f, 0.0f);
    obbA.m_Center = mtxA * centerA;
    MtxCopy(obbA.m_Rot, mtxA);
    obbA.m_Half = sizeA * 0.5f;
    cVec centerB(0.0f, sizeB.y * 0.5f, 0.0f);
    obbB.m_Center = mtxB * centerB;
    MtxCopy(obbB.m_Rot, mtxB);
    obbB.m_Half = sizeB * 0.5f;
    f32 depth;
    return ObbCheckObb(obbA, obbB, &depth);
}

/* never tested */
bool cCollisionUtils::checkRectboxLine(const cMatrix &mtxA, const cVec &size, const cMatrix &mtxB, const cVec &line) {
    return false;
}

bool cCollisionUtils::checkRectboxPoint(const cMatrix &mtx, const cVec &size, const cVec &pos) {
    cVec corner[cCollisionShapeBox::CORNER_NUM];
    setRectboxCorner(corner, size);
    return checkSphereBox(pos, 0.0f, mtx, corner);
}
