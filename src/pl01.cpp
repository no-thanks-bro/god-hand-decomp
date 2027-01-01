#include <new>
#include "pl01.h"
#include "Sys.h"
#include "cCoreSave.h"
#include "mtx.h"
#include "pl00.h"

/* Four hairs, one for each two costumes; the number is that of the first one. */
static u8 Cloth0Parts[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
    11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
    21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
    31, 32, 33, 34, 35, 36, 37, 38, 39, 40
};
static u8 Cloth0Parent[] = {
    0xFF, 1, 2, 3, 4, 0xFF, 6, 7, 8, 9,
    0xFF, 11, 12, 13, 14, 0xFF, 16, 17, 18, 19,
    0xFF, 21, 22, 23, 24, 0xFF, 26, 27, 28, 29,
    0xFF, 31, 32, 33, 34, 0xFF, 36, 37, 38, 39
};
static u8 Cloth0Child[] = {
    2, 3, 4, 5, 0xFF, 7, 8, 9, 10, 0xFF,
    12, 13, 14, 15, 0xFF, 17, 18, 19, 20, 0xFF,
    22, 23, 24, 25, 0xFF, 27, 28, 29, 30, 0xFF,
    32, 33, 34, 35, 0xFF, 37, 38, 39, 40, 0xFF
};
static u8 Cloth0Link[] = {
    6, 7, 8, 9, 10, 1, 2, 3, 4, 5,
    16, 17, 18, 19, 20, 11, 12, 13, 14, 15,
    26, 27, 28, 29, 30, 21, 22, 23, 24, 25,
    36, 37, 38, 39, 40, 31, 32, 33, 34, 35
};
static f32 Cloth0AngleLimit[] = {
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f), RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f), RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f), RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f), RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f)
};
static f32 Cloth0WindPhase[] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    2.0f, 2.0f, 2.0f, 2.0f, 2.0f, 3.0f, 3.0f, 3.0f, 3.0f, 3.0f,
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 1.5f, 1.5f, 1.5f, 1.5f, 1.5f,
    2.5f, 2.5f, 2.5f, 2.5f, 2.5f, 3.5f, 3.5f, 3.5f, 3.5f, 3.5f
};
static f32 Cloth0WindScale[] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};
static CLOTH_COLLISION Cloth0Collision[] = {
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

static u8 Cloth2Parts[] = {
    1, 2, 3, 4, 5, 6, 7, 8,
    9, 10, 11, 12, 13, 14, 15, 16,
    17, 18, 19, 20, 21, 22, 23, 24
};
static u8 Cloth2Parent[] = {
    0xFF, 1, 0xFF, 3, 4, 5, 0xFF, 7,
    0xFF, 9, 10, 11, 0xFF, 13, 0xFF, 15,
    16, 17, 0xFF, 19, 0xFF, 21, 22, 23
};
static u8 Cloth2Child[] = {
    2, 0xFF, 4, 5, 6, 0xFF, 8, 0xFF,
    10, 11, 12, 0xFF, 14, 0xFF, 16, 17,
    18, 0xFF, 20, 0xFF, 22, 23, 24, 0xFF
};
static u8 Cloth2Link[] = {
    3, 4, 7, 8, 0xFF, 0xFF, 9, 0xFF,
    21, 0xFF, 0xFF, 0xFF, 15, 16, 19, 20,
    0xFF, 0xFF, 21, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
static f32 Cloth2AngleLimit[] = {
    RAD(30.0f), RAD(40.0f), RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(30.0f), RAD(40.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(50.0f), RAD(30.0f), RAD(40.0f), RAD(30.0f), RAD(40.0f),
    RAD(50.0f), RAD(60.0f), RAD(30.0f), RAD(40.0f), RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(50.0f)
};
static f32 Cloth2WindPhase[] = {
    0.0f, 0.0f, 0.4f, 0.4f, 0.4f, 0.4f, 0.8f, 0.8f,
    1.2f, 1.2f, 1.2f, 1.2f, 1.6f, 1.6f, 2.0f, 2.0f,
    2.0f, 2.0f, 2.4f, 2.4f, 2.8f, 2.8f, 2.8f, 2.8f
};
static f32 Cloth2WindScale[] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};
static CLOTH_COLLISION Cloth2Collision[] = {
    { 0, 17, 17, 1.0f, 0.17f, cVec(0.0f, -0.18f, 0.0f), cVec(0.0f, -0.18f, 0.0f) },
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

static u8 Cloth4Parts[] = {
    1, 2, 3, 4, 5, 6, 28, 29, 30,
    7, 8, 9, 25, 26, 27, 10, 11, 12,
    31, 32, 33, 13, 14, 15, 16, 17, 18,
    19, 20, 21, 22, 23, 24
};
static u8 Cloth4Parent[] = {
    0xFF, 1, 2, 0xFF, 4, 5, 0xFF, 28, 29,
    0xFF, 7, 8, 0xFF, 25, 26, 0xFF, 10, 11,
    0xFF, 31, 32, 0xFF, 13, 14, 0xFF, 16, 17,
    0xFF, 19, 20, 0xFF, 22, 23
};
static u8 Cloth4Child[] = {
    2, 3, 0xFF, 5, 6, 0xFF, 29, 30, 0xFF,
    8, 9, 0xFF, 26, 27, 0xFF, 11, 12, 0xFF,
    32, 33, 0xFF, 14, 15, 0xFF, 17, 18, 0xFF,
    20, 21, 0xFF, 23, 24, 0xFF
};
static u8 Cloth4Link[] = {
    16, 17, 18, 28, 29, 30, 7, 8, 9,
    25, 26, 27, 10, 11, 12, 31, 32, 33,
    13, 14, 15, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
static u8 Cloth4Link2[] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};
static f32 Cloth4AngleLimit[] = {
    RAD(10.0f), RAD(30.0f), RAD(50.0f), RAD(10.0f), RAD(30.0f), RAD(50.0f), RAD(10.0f), RAD(30.0f), RAD(50.0f),
    RAD(10.0f), RAD(30.0f), RAD(50.0f), RAD(10.0f), RAD(30.0f), RAD(50.0f), RAD(10.0f), RAD(30.0f), RAD(50.0f),
    RAD(10.0f), RAD(30.0f), RAD(50.0f), RAD(10.0f), RAD(30.0f), RAD(50.0f), RAD(10.0f), RAD(30.0f), RAD(50.0f),
    RAD(10.0f), RAD(30.0f), RAD(50.0f), RAD(10.0f), RAD(30.0f), RAD(50.0f)
};
static f32 Cloth4WindPhase[] = {
    0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 2.0f, 2.0f, 2.0f,
    3.0f, 3.0f, 3.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    2.0f, 2.0f, 2.0f, 3.0f, 3.0f, 3.0f, 0.0f, 0.0f, 0.0f,
    1.0f, 1.0f, 1.0f, 2.0f, 2.0f, 2.0f
};
static f32 Cloth4WindScale[] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};
static CLOTH_COLLISION Cloth4Collision[] = {
    { 0, 17, 17, 1.0f, 0.15f, cVec(0.0f, -0.15f, 0.0f), cVec(0.0f, -0.15f, 0.0f) },
    { 0, 18, 18, 1.0f, 0.115f, cVec(0.02f, 0.04f, 0.0f), cVec(0.02f, 0.04f, 0.0f) },
    { 0, 18, 18, 1.0f, 0.12f, cVec(0.02f, 0.04f, -0.05f), cVec(0.02f, 0.04f, -0.05f) },
    { 0, 18, 19, 0.1f, 0.1f, cVec(0.01f, 0.0f, 0.0f), cVec(0.01f, 0.0f, 0.0f) },
    { 0, 22, 22, 1.0f, 0.115f, cVec(-0.02f, 0.04f, 0.0f), cVec(-0.02f, 0.04f, 0.0f) },
    { 0, 22, 22, 1.0f, 0.115f, cVec(-0.02f, 0.04f, -0.05f), cVec(-0.02f, 0.04f, -0.05f) },
    { 0, 22, 23, 0.1f, 0.1f, cVec(-0.01f, 0.0f, 0.0f), cVec(-0.01f, 0.0f, 0.0f) }
};

static u8 Cloth6Parts[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
    11, 12, 13, 14, 15, 16, 17, 18, 19, 20
};
static u8 Cloth6Parent[] = {
    0xFF, 1, 2, 3, 4, 0xFF, 6, 7, 8, 9,
    0xFF, 11, 12, 13, 14, 0xFF, 16, 17, 18, 19
};
static u8 Cloth6Child[] = {
    2, 3, 4, 5, 0xFF, 7, 8, 9, 10, 0xFF,
    12, 13, 14, 15, 0xFF, 17, 18, 19, 20, 0xFF
};
static u8 Cloth6Link[] = {
    6, 7, 8, 9, 10, 1, 2, 3, 4, 5,
    16, 17, 18, 19, 20, 11, 12, 13, 14, 15
};
static f32 Cloth6AngleLimit[] = {
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f), RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f),
    RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f), RAD(30.0f), RAD(40.0f), RAD(50.0f), RAD(60.0f), RAD(60.0f)
};
static f32 Cloth6WindPhase[] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 2.0f, 2.0f, 2.0f, 2.0f, 2.0f
};
static f32 Cloth6WindScale[] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};
static CLOTH_COLLISION Cloth6Collision[] = {
    { 0, 17, 17, 1.0f, 0.18f, cVec(0.0f, -0.15f, 0.0f), cVec(0.0f, -0.15f, 0.0f) },
    { 0, 17, 17, 1.0f, 0.15f, cVec(0.0f, -0.3f, 0.0f), cVec(0.0f, -0.3f, 0.0f) },
    { 0, 18, 18, 1.0f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 18, 19, 0.66f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 18, 19, 0.33f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 19, 19, 1.0f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 19, 20, 0.33f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 22, 22, 1.0f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 22, 23, 0.66f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 22, 23, 0.33f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 23, 23, 1.0f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) },
    { 0, 23, 24, 0.33f, 0.15f, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f) }
};

/* the wind that blows the hair back while he runs */
static f32 WindX = 0.5f;
static f32 WindY = 0.0f;
static f32 WindZ = -1.0f;
static f32 WindPower = 0.1f;
static f32 WindAng = 0.0f;
static f32 WindAngSpeed = 0.8f;

int pl01::Initialize() {
    int ret = 0;
    const SCR_HEADER *pModel = (const SCR_HEADER *)DATA(1);
    u32 tex = DATA(2);

    if (setupModel(pModel, tex, false, false)) {
        ret = 1;
        m_ObjFlag |= 0x80;
        m_ModelFlag |= MODEL_CLIP_OFF;
        m_pParentObj = 0;
        if (getParts(0)) {
            getParts(0)->m_JointPos = V0001;
            *getParts(0)->m_pLocalPos = V0001;
        }
        calcParts();
        initCloth();
        Sys.m_pHair = this;
    }
    m_TransFlag |= TRANS_LIGHT;
    m_ObjFlag |= CLOTH_RESET;
    return ret;
}

bool pl01::isClip() const {
    if (Sys.m_StopFlag2 & cSys::STOPFLAG2_PL01_DISP) {
        return true;
    }
    if (cModel::isClip()) {
        return true;
    }
    return false;
}

pl01::~pl01() {
}

void pl01::Move() {
    if ((m_Id != OBJ_ID_PL01 && !(Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE)) ||
        (m_Id == OBJ_ID_PL01 && !(bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_PL) && !bitCkTop(Sys.m_Flag5e4, cSys::NO5E4_EVENT)))) {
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
        if (m_Id == OBJ_ID_PL01) {
            pl00 *pl = (pl00 *)Getplayer();
            pl->m_FloorMove.x = 0.0f;
            pl->m_FloorMove.y = 0.0f;
            pl->m_FloorMove.z = 0.0f;
        }
    }
}

void pl01::initCloth() {
    switch (CoreSave.getCostumeNo()) {
    default:
    case COSTUME_ORIGINAL:
    case COSTUME_ORIGINAL_END:
        m_Cloth.m_Num = sizeof(Cloth0Parts) / sizeof(Cloth0Parts[0]);
        m_Cloth.m_pParts = Cloth0Parts;
        m_Cloth.m_pLink[0] = Cloth0Link;
        m_Cloth.m_pLink[1] = 0;
        m_Cloth.m_pLink[2] = 0;
        m_Cloth.m_pLink[3] = 0;
        m_Cloth.m_pParent = Cloth0Parent;
        m_Cloth.m_pChild = Cloth0Child;
        m_Cloth.m_pGravity = 0;
        m_Cloth.m_pDamping = 0;
        m_Cloth.m_pAngleLimit = Cloth0AngleLimit;
        m_Cloth.m_pWindPhase = Cloth0WindPhase;
        m_Cloth.m_pWindScale = Cloth0WindScale;
        m_Cloth.m_pCollision = Cloth0Collision;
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
        break;
    case COSTUME_DEVIL_HAND:
    case COSTUME_DEVIL_HAND_END:
        m_Cloth.m_Num = sizeof(Cloth2Parts) / sizeof(Cloth2Parts[0]);
        m_Cloth.m_pParts = Cloth2Parts;
        m_Cloth.m_pLink[0] = Cloth2Link;
        m_Cloth.m_pLink[1] = 0;
        m_Cloth.m_pLink[2] = 0;
        m_Cloth.m_pLink[3] = 0;
        m_Cloth.m_pParent = Cloth2Parent;
        m_Cloth.m_pChild = Cloth2Child;
        m_Cloth.m_pGravity = 0;
        m_Cloth.m_pDamping = 0;
        m_Cloth.m_pAngleLimit = Cloth2AngleLimit;
        m_Cloth.m_pWindPhase = Cloth2WindPhase;
        m_Cloth.m_pWindScale = Cloth2WindScale;
        m_Cloth.m_pCollision = Cloth2Collision;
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
        break;
    case COSTUME_KARATE:
    case COSTUME_KARATE_END:
        m_Cloth.m_Num = sizeof(Cloth4Parts) / sizeof(Cloth4Parts[0]);
        m_Cloth.m_pParts = Cloth4Parts;
        m_Cloth.m_pLink[0] = Cloth4Link;
        m_Cloth.m_pLink[1] = Cloth4Link2;
        m_Cloth.m_pLink[2] = 0;
        m_Cloth.m_pLink[3] = 0;
        m_Cloth.m_pParent = Cloth4Parent;
        m_Cloth.m_pChild = Cloth4Child;
        m_Cloth.m_pGravity = 0;
        m_Cloth.m_pDamping = 0;
        m_Cloth.m_pAngleLimit = Cloth4AngleLimit;
        m_Cloth.m_pWindPhase = Cloth4WindPhase;
        m_Cloth.m_pWindScale = Cloth4WindScale;
        m_Cloth.m_pCollision = Cloth4Collision;
        m_Cloth.m_CollisionNum = 0;
        m_Cloth.m_pBody = 0;
        m_Cloth.m_Gravity = 0.015f;
        m_Cloth.m_Damping = 0.5f;
        m_Cloth.m_LengthLoop = 1;
        m_Cloth.m_WindAng = 0.0f;
        m_Cloth.m_LengthRate = 1.0f;
        m_Cloth.field_0x50 = 0.5f;
        m_Cloth.m_ppParts = 0;
        m_Cloth.m_Flag = CLOTH_INFO::NO_FLOOR;
        m_Cloth.m_Wind = cVec(0.0f, 0.0f, 0.0f);
        m_Cloth.m_WindAngSpeed = PI / 3.0f;
        ClothInit(this, &m_Cloth, m_Pen, 0.1f, 0.0f);
        break;
    case COSTUME_CARNIVAL:
    case COSTUME_CARNIVAL_END:
        m_Cloth.m_Num = sizeof(Cloth6Parts) / sizeof(Cloth6Parts[0]);
        m_Cloth.m_pParts = Cloth6Parts;
        m_Cloth.m_pLink[0] = Cloth6Link;
        m_Cloth.m_pLink[1] = 0;
        m_Cloth.m_pLink[2] = 0;
        m_Cloth.m_pLink[3] = 0;
        m_Cloth.m_pParent = Cloth6Parent;
        m_Cloth.m_pChild = Cloth6Child;
        m_Cloth.m_pGravity = 0;
        m_Cloth.m_pDamping = 0;
        m_Cloth.m_pAngleLimit = Cloth6AngleLimit;
        m_Cloth.m_pWindPhase = Cloth6WindPhase;
        m_Cloth.m_pWindScale = Cloth6WindScale;
        m_Cloth.m_pCollision = Cloth6Collision;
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
        break;
    }
}

void pl01::moveCloth() {
    if (m_Id == OBJ_ID_PL01) {
        m_Cloth.m_Flag &= ~CLOTH_INFO::OWN_WIND;
        if (m_pParentObj && m_pParentObj->m_Id == OBJ_ID_PL00) {
            cPlBase *pPl = Getplayer();
            if (pPl->m_SeqFlag & pl00::SEQ_WIND) {
                cMatrix mtx;
                cVec wind;
                MtxInitRotY(mtx, pPl->m_Rot.y);
                wind.x = WindX;
                wind.y = WindY;
                wind.z = WindZ;
                wind *= mtx;
                wind = wind.normalize();
                f32 power = (capVu0Sin(WindAng) + 1.0f) * 0.5f * WindPower;
                WindAng += WindAngSpeed;
                WindAng = Adjust_theta(WindAng);
                wind *= power;
                m_Cloth.m_Wind = wind;
                m_Cloth.m_Flag |= CLOTH_INFO::OWN_WIND;
            }
        }
    }
    ClothMove(this, &m_Cloth, m_Pen);
}

void pl01::SetParent(cObj *pParent, u32 partsNo) {
    if (pParent) {
        cParts *pRoot = getParts(0);
        if (pRoot) {
            cParts *pParts = pParent->getParts(partsNo);
            if (pParts) {
                pRoot->m_pParentParts = pParts;
                m_ParentPartsNo = partsNo;
                m_pParentObj = pParent;
                m_Cloth.m_pBody = pParent;
                switch (CoreSave.getCostumeNo()) {
                default:
                case COSTUME_ORIGINAL:
                case COSTUME_ORIGINAL_END:
                    m_Cloth.m_CollisionNum = sizeof(Cloth0Collision) / sizeof(Cloth0Collision[0]);
                    break;
                case COSTUME_DEVIL_HAND:
                case COSTUME_DEVIL_HAND_END:
                    m_Cloth.m_CollisionNum = sizeof(Cloth2Collision) / sizeof(Cloth2Collision[0]);
                    break;
                case COSTUME_KARATE:
                case COSTUME_KARATE_END:
                    m_Cloth.m_CollisionNum = sizeof(Cloth4Collision) / sizeof(Cloth4Collision[0]);
                    break;
                case COSTUME_CARNIVAL:
                case COSTUME_CARNIVAL_END:
                    m_Cloth.m_CollisionNum = sizeof(Cloth6Collision) / sizeof(Cloth6Collision[0]);
                    break;
                }
            }
        }
    }
}
