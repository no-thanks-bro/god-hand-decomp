#include <new>
#include "cEm7f.h"
#include "Sys.h"

static u8 ClothParts[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
    21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40
};
static u8 ClothParent[] = {
    0xFF, 1, 2, 3, 4, 0xFF, 6, 7, 8, 9, 0xFF, 11, 12, 13, 14, 0xFF, 16, 17, 18, 19,
    0xFF, 21, 22, 23, 24, 0xFF, 26, 27, 28, 29, 0xFF, 31, 32, 33, 34, 0xFF, 36, 37, 38, 39
};
static u8 ClothChild[] = {
    2, 3, 4, 5, 0xFF, 7, 8, 9, 10, 0xFF, 12, 13, 14, 15, 0xFF, 17, 18, 19, 20, 0xFF,
    22, 23, 24, 25, 0xFF, 27, 28, 29, 30, 0xFF, 32, 33, 34, 35, 0xFF, 37, 38, 39, 40, 0xFF
};
static u8 ClothLinkA[] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 1, 2, 3, 4, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 11, 12, 13, 14, 15,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 21, 22, 23, 24, 25, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 31, 32, 33, 34, 35
};
static u8 ClothLinkB[] = {
    6, 7, 8, 9, 10, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 16, 17, 18, 19, 20, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    26, 27, 28, 29, 30, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 36, 37, 38, 39, 40, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
static f32 ClothAngleLimit[] = {
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f)
};
static f32 ClothWindPhase[] = {
    0.0f, 0.6f, 1.2f, 1.8f, 2.4f,
    0.0f, 0.6f, 1.2f, 1.8f, 2.4f,
    0.0f, 0.6f, 1.2f, 1.8f, 2.4f,
    0.0f, 0.6f, 1.2f, 1.8f, 2.4f,
    2.4f, 3.0f, -2.4f, -1.8f, -1.2f,
    2.4f, 3.0f, -2.4f, -1.8f, -1.2f,
    2.4f, 3.0f, -2.4f, -1.8f, -1.2f,
    2.4f, 3.0f, -2.4f, -1.8f, -1.2f
};
static f32 ClothWindScale[] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};

static CLOTH_COLLISION ClothCollision[] = {
    { 0, 17, 17, 1.0f, 0.15f, cVec(0.0f, -0.2f, 0.0f), cVec(0.0f, -0.2f, 0.0f) },
    { 0, 17, 17, 1.0f, 0.15f, cVec(0.0f, -0.3f, 0.0f), cVec(0.0f, -0.3f, 0.0f) },
    { 0, 18, 18, 1.0f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 18, 19, 0.66f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 18, 19, 0.33f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 19, 19, 1.0f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 19, 20, 0.33f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 22, 22, 1.0f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 22, 23, 0.66f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 22, 23, 0.33f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 23, 23, 1.0f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 23, 24, 0.33f, 0.11f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) }
};

int cEm7f::Initialize() {
    int ret = 0;
    const SCR_HEADER *pModel = (const SCR_HEADER *)DATA(1);
    u32 tex = DATA(2);

    if (setupModel(pModel, tex, false, false)) {
        ret = 1;
        m_ObjFlag |= CLOTH_READY;
        m_RaderMark = -1;
        m_pParentObj = 0;
        m_ModelFlag |= MODEL_CLIP_OFF;
        if (getParts(0)) {
            getParts(0)->m_JointPos = V0001;
            *getParts(0)->m_pLocalPos = V0001;
        }
        calcParts();
        initCloth();
    }
    return ret;
}

bool cEm7f::isClip() const {
    if (Sys.m_StopFlag2 & cSys::STOPFLAG2_EM_DISP) {
        return true;
    }
    if (cModel::isClip()) {
        return true;
    }
    return false;
}

cEm7f::~cEm7f() {
}

void cEm7f::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    switch (m_Rno0) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case R0_SCENARIO:
        R0_scenario();
        break;
    }
    if (m_ObjFlag & CLOTH_FOLLOW) {
        if (m_pParentObj) {
            cVec diff;
            cParts *pRoot = getParts(0);
            cParts *pParent = m_pParentObj->getParts(m_ParentPartsNo);
            if (pRoot) {
                if (pParent) {
                    diff = *pParent->m_pPos - *pRoot->m_pPos;
                    cParts *pParts = m_pNext;
                    for (int i = 0; i < m_PartsNum; i++) {
                        pParts->m_Mtx.m[3][0] += diff.x;
                        pParts->m_Mtx.m[3][1] += diff.y;
                        pParts->m_Mtx.m[3][2] += diff.z;
                        pParts = pParts->m_pNext;
                    }
                    ClothReset(this, &m_Cloth, m_Pen);
                }
            }
        }
    }
    if (m_pParentObj) {
        cParts *pParent = m_pParentObj->getParts(m_ParentPartsNo);
        if (pParent) {
            *m_pPos = *m_pParentObj->m_pPos;
            *getParts(0)->m_pPos = *pParent->m_pPos;
        }
        m_Rot = m_pParentObj->m_Rot;
        m_Color.w = m_pParentObj->m_Color.w;
        m_ModelFlag &= ~MODEL_FADE;
        m_ModelFlag |= m_pParentObj->m_ModelFlag & cObj::MODEL_FADE;
        if (m_pParentObj->m_ModelFlag & cModel::MODEL_CLIP_OFF) {
            m_ModelFlag |= MODEL_CLIP_OFF;
        } else {
            m_ModelFlag &= ~MODEL_CLIP_OFF;
        }
    }
    calcParts();
    moveCloth();
}

void cEm7f::initCloth() {
    m_Cloth.m_Num = CLOTH_NUM;
    m_Cloth.m_pParts = ClothParts;
    m_Cloth.m_pLink[0] = ClothLinkA;
    m_Cloth.m_pLink[1] = ClothLinkB;
    m_Cloth.m_pLink[2] = 0;
    m_Cloth.m_pLink[3] = 0;
    m_Cloth.m_pParent = ClothParent;
    m_Cloth.m_pChild = ClothChild;
    m_Cloth.m_pGravity = 0;
    m_Cloth.m_pDamping = 0;
    m_Cloth.m_pAngleLimit = ClothAngleLimit;
    m_Cloth.m_pWindPhase = ClothWindPhase;
    m_Cloth.m_pWindScale = ClothWindScale;
    m_Cloth.m_pCollision = ClothCollision;
    m_Cloth.m_CollisionNum = 0;
    m_Cloth.m_pBody = 0;
    m_Cloth.m_Gravity = 0.015f;
    m_Cloth.m_Damping = 0.8f;
    m_Cloth.m_LengthLoop = 1;
    m_Cloth.m_WindAng = 0.0f;
    m_Cloth.m_LengthRate = 0.8f;
    m_Cloth.field_0x50 = 0.5f;
    m_Cloth.m_ppParts = 0;
    m_Cloth.m_Flag = CLOTH_INFO::NO_FLOOR;
    m_Cloth.m_Wind = cVec(0.0f, 0.0f, 0.0f);
    m_Cloth.m_WindAngSpeed = PI / 3.0f;
    ClothInit(this, &m_Cloth, m_Pen, 0.1f, 0.0f);
}

void cEm7f::moveCloth() {
    ClothMove(this, &m_Cloth, m_Pen);
}

void cEm7f::SetParent(cObj *pParent, u32 partsNo) {
    if (pParent) {
        cParts *pRoot = getParts(0);
        if (pRoot) {
            cParts *pParts = pParent->getParts(partsNo);
            if (pParts) {
                pRoot->m_pParentParts = pParts;
                m_pParentObj = pParent;
                m_ParentPartsNo = partsNo;
                m_Cloth.m_pBody = pParent;
                m_Cloth.m_CollisionNum = sizeof(ClothCollision) / sizeof(ClothCollision[0]);
            }
        }
    }
}
