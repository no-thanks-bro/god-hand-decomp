#include <new>
#include "cEm53.h"
#include "Sys.h"

static u8 ClothParts[] = {
    2, 3, 4, 5, 7, 8, 9, 11, 12, 13, 15, 16, 17, 19, 20, 21, 23, 24, 25, 26
};
static u8 ClothParent[] = {
    0xFF, 2, 3, 4, 0xFF, 7, 8, 0xFF, 11, 12, 0xFF, 15, 16, 0xFF, 19, 20, 0xFF, 23, 24, 25
};
static u8 ClothChild[] = {
    3, 4, 5, 0xFF, 8, 9, 0xFF, 12, 13, 0xFF, 16, 17, 0xFF, 20, 21, 0xFF, 24, 25, 26, 0xFF
};
static u8 ClothLink[] = {
    7, 8, 9, 0xFF, 11, 12, 13, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 15, 16, 17, 19, 20, 21, 0xFF
};
static f32 ClothAngleLimit[] = {
    0.08726646f, 0.13962634f, 0.2617994f, 0.34906584f,
    0.08726646f, 0.13962634f, 0.2617994f,
    0.08726646f, 0.13962634f, 0.2617994f,
    0.08726646f, 0.13962634f, 0.2617994f,
    0.08726646f, 0.13962634f, 0.2617994f,
    0.08726646f, 0.13962634f, 0.2617994f, 0.34906584f
};
static f32 ClothWindPhase[] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.4f, 0.4f, 0.4f, 0.8f, 0.8f, 0.8f,
    1.2f, 1.2f, 1.2f, 1.6f, 1.6f, 1.6f, 2.0f, 2.0f, 2.0f, 2.0f
};
static f32 ClothWindScale[] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};

static CLOTH_COLLISION ClothCollision[] = {
    { 0, 17, 17, 1.0f, 0.15f, cVec(0.0f, -0.2f, 0.0f), cVec(0.0f, -0.2f, 0.0f) },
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

int cEm53::Initialize() {
    int ret = 0;
    const SCR_HEADER *model = (const SCR_HEADER *)(m_pData[1] + (u32)m_pData);
    u32 tex = m_pData[2] + (u32)m_pData;

    if (setupModel(model, tex, false, false)) {
        ret = 1;
        m_ObjFlag |= CLOTH_READY;
        m_RaderMark = -1;
        m_pParentObj = 0;
        m_ModelFlag |= 0x10000;
        if (getParts(0)) {
            getParts(0)->m_JointPos = V0001;
            *getParts(0)->m_pLocalPos = V0001;
        }
        calcParts();
        initCloth();
    }
    return ret;
}

bool cEm53::isClip() const {
    if (Sys.m_StopFlag2 & cSys::STOPFLAG2_EM_DISP) {
        return true;
    }
    if (cModel::isClip()) {
        return true;
    }
    return false;
}

cEm53::~cEm53() {
}

void cEm53::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    switch (m_Rno0) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        R0_scenario();
        break;
    }
    if (m_ObjFlag & CLOTH_FOLLOW) {
        if (m_pParentObj) {
            cVec diff;
            cParts *root = getParts(0);
            cParts *parent = m_pParentObj->getParts(m_ParentPartsNo);
            if (root) {
                if (parent) {
                    diff = *parent->m_pPos - *root->m_pPos;
                    cParts *parts = m_pNext;
                    for (int i = 0; i < m_PartsNum; i++) {
                        parts->m_Mtx.m[3][0] += diff.x;
                        parts->m_Mtx.m[3][1] += diff.y;
                        parts->m_Mtx.m[3][2] += diff.z;
                        parts = parts->m_pNext;
                    }
                    ClothReset(this, &m_Cloth, m_Pen);
                }
            }
        }
    }
    if (m_pParentObj) {
        cParts *parent = m_pParentObj->getParts(m_ParentPartsNo);
        *m_pPos = *m_pParentObj->m_pPos;
        if (parent) {
            *getParts(0)->m_pPos = *parent->m_pPos;
        }
        m_Rot = parent->m_Rot;
        m_Color.w = m_pParentObj->m_Color.w;
        m_ModelFlag &= ~MODEL_FADE;
        m_ModelFlag |= m_pParentObj->m_ModelFlag & MODEL_FADE;
        if (m_pParentObj->m_ModelFlag & MODEL_CLIP_OFF) {
            m_ModelFlag |= MODEL_CLIP_OFF;
        } else {
            m_ModelFlag &= ~MODEL_CLIP_OFF;
        }
    }
    calcParts();
    moveCloth();
}

void cEm53::initCloth() {
    m_Cloth.m_Num = CLOTH_NUM;
    m_Cloth.m_pParts = ClothParts;
    m_Cloth.m_pLink[0] = ClothLink;
    m_Cloth.m_pLink[1] = 0;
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
    m_Cloth.m_LengthRate = 0.5f;
    m_Cloth.field_0x50 = 0.5f;
    m_Cloth.m_ppParts = 0;
    m_Cloth.m_Flag = CLOTH_INFO::NO_FLOOR;
    m_Cloth.m_Wind = cVec(0.0f, 0.0f, 0.0f);
    m_Cloth.m_WindAngSpeed = 1.0471976f;
    ClothInit(this, &m_Cloth, m_Pen, 0.1f, 0.0f);
}

void cEm53::moveCloth() {
    ClothMove(this, &m_Cloth, m_Pen);
}

void cEm53::SetParent(cObj *parent, u32 partsNo) {
    if (parent) {
        cParts *root = getParts(0);
        if (root) {
            cParts *parts = parent->getParts(partsNo);
            if (parts) {
                root->m_pParentParts = parts;
                m_pParentObj = parent;
                m_ParentPartsNo = partsNo;
                m_Cloth.m_pBody = parent;
                m_Cloth.m_CollisionNum = sizeof(ClothCollision) / sizeof(ClothCollision[0]);
            }
        }
    }
}
