#include <new>
#include "cEm7a.h"
#include "manParts.h"
#include "Sys.h"
#include "mtx.h"

static u8 ClothParts[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
    21
};
static u8 ClothParent[] = {
    0xFF, 1, 2, 0xFF, 4, 5, 0xFF, 7, 8, 0xFF, 10, 11, 0xFF, 13, 14, 0xFF, 16, 17, 0xFF, 19,
    20
};
static u8 ClothChild[] = {
    2, 3, 0xFF, 5, 6, 0xFF, 8, 9, 0xFF, 11, 12, 0xFF, 14, 15, 0xFF, 17, 18, 0xFF, 20, 21,
    0xFF
};
static u8 ClothLink[] = {
    4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 0xFF, 0xFF,
    0xFF
};
static f32 ClothAngleLimit[] = {
    1.5707964f, 1.5707964f, 1.5707964f,
    1.5707964f, 1.5707964f, 1.5707964f,
    1.5707964f, 1.5707964f, 1.5707964f,
    1.5707964f, 1.5707964f, 1.5707964f,
    1.5707964f, 1.5707964f, 1.5707964f,
    1.5707964f, 1.5707964f, 1.5707964f,
    1.5707964f, 1.5707964f, 1.5707964f
};
static f32 ClothWindPhase[] = {
    0.0f, 0.0f, 0.0f,
    0.4f, 0.4f, 0.4f,
    0.8f, 0.8f, 0.8f,
    1.2f, 1.2f, 1.2f,
    1.6f, 1.6f, 1.6f,
    2.0f, 2.0f, 2.0f,
    2.4f, 2.4f, 2.4f
};
static f32 ClothWindScale[] = {
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f
};

static CLOTH_COLLISION ClothCollision[] = {
    { 0, 2, 2, 1.0f, 0.3f, cVec(-0.08f, 0.1f, 0.055f), cVec(-0.08f, 0.1f, 0.055f) },
    { 0, 2, 2, 1.0f, 0.3f, cVec(0.08f, 0.1f, 0.055f), cVec(0.08f, 0.1f, 0.055f) },
    { 0, 2, 2, 1.0f, 0.3f, cVec(-0.08f, 0.0f, 0.055f), cVec(-0.08f, 0.0f, 0.055f) },
    { 0, 2, 2, 1.0f, 0.3f, cVec(0.08f, 0.0f, 0.055f), cVec(0.08f, 0.0f, 0.055f) }
};

int cEm7a::Initialize() {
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

bool cEm7a::isClip() const {
    if (Sys.m_StopFlag2 & cSys::STOPFLAG2_EM_DISP) {
        return true;
    }
    if (cModel::isClip()) {
        return true;
    }
    return false;
}

cEm7a::~cEm7a() {
}

void cEm7a::Move() {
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
        *m_pPos = *m_pParentObj->m_pPos;
        if (pParent) {
            *getParts(0)->m_pPos = *pParent->m_pPos;
        }
        m_Rot = pParent->m_Rot;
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

void cEm7a::initCloth() {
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
    m_Cloth.m_LengthRate = 0.8f;
    m_Cloth.field_0x50 = 0.5f;
    m_Cloth.m_ppParts = 0;
    m_Cloth.m_Flag = CLOTH_INFO::NO_FLOOR;
    m_Cloth.m_Wind = cVec(0.0f, 0.0f, 0.0f);
    m_Cloth.m_WindAngSpeed = 0.0f;
    ClothInit(this, &m_Cloth, m_Pen, 0.1f, 0.0f);
}

/* on a living body the cloth is blown up and to the back */
void cEm7a::moveCloth() {
    m_Cloth.m_Flag = CLOTH_INFO::NO_FLOOR;
    cGameObj *body = m_pParentObj;
    if (body && body->m_Hp > 0) {
        cMatrix mtx;
        cVec wind;
        f32 ang;
        cParts *pParts = body->getParts(MAN_CHEST);
        if (pParts) {
            wind.x = 0.0f;
            wind.y = 0.0f;
            wind.z = 1.0f;
            wind *= pParts->m_Mtx;
            wind -= *pParts->m_pPos;
            ang = capVu0Atan2(wind.x, wind.z);
        } else {
            ang = body->m_Rot.y;
        }
        MtxInitRotY(mtx, ang);
        wind.x = 0.0f;
        wind.y = 0.01f;
        wind.z = -0.01f;
        wind *= mtx;
        m_Cloth.m_Wind = wind;
        m_Cloth.m_Flag = CLOTH_INFO::NO_FLOOR | CLOTH_INFO::OWN_WIND;
    }
    ClothMove(this, &m_Cloth, m_Pen);
}

void cEm7a::SetParent(cObj *pParent, u32 partsNo) {
    if (pParent) {
        cParts *pRoot = getParts(0);
        if (pRoot) {
            cParts *pParts = pParent->getParts(partsNo);
            if (pParts) {
                pRoot->m_pParentParts = pParts;
                m_pParentObj = (cGameObj *)pParent;
                m_ParentPartsNo = partsNo;
                m_Cloth.m_pBody = pParent;
                m_Cloth.m_CollisionNum = sizeof(ClothCollision) / sizeof(ClothCollision[0]);
            }
        }
    }
}
