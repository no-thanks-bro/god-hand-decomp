/* An object without a class of its own: only a model with its motions. */
#include <new>
#include "cObjSimple.h"
#include "bit.h"
#include "cEvent.h"
#include "capVu0.h"
#include "fpu.h"
#include "manParts.h"
#include "mtx.h"
#include "stageData.h"

enum { LIST_END = 0xFFFF };

/* which shadow an object has */
static int getShadowType(int id) {
    /* objects without a shadow, and those with the two larger lists of parts */
    static const int noShadowId[] = { OBJ_ID_EM63, OBJ_ID_EM66, OBJ_ID_EM6A, OBJ_ID_EM6B, OBJ_ID_EM6C, LIST_END };
    static const int humanShadowId[] = {
        OBJ_ID_PL00, OBJ_ID_EL, 0x605, 0x60A, 0x610, 0x615, 0x620, 0x625, 0x629, 0x630, 0x631, 0x632, 0x633,
        0x634, 0x636, 0x637, 0x638, 0x639, 0x63A, 0x63B, 0x63C, 0x641, 0x646, 0x64A, 0x64D, 0x67A, 0x67B, 0x67C,
        0x67D, 0x690, 0x693, 0x696, 0x6F0, 0x6F2, 0x6F4, 0x6F6,
        LIST_END
    };
    static const int plShadowId[] = { OBJ_ID_PL03, OBJ_ID_EM30, OBJ_ID_EM31, OBJ_ID_EM32, OBJ_ID_EM35, OBJ_ID_EMAD, 0x640, LIST_END };
    int i;

    if (id == OBJ_ID_EM64) {
        return cObjSimple::SHADOW_EM64;
    }
    if (id >= OBJ_ID_OM && id < OBJ_ID_EF) {
        return cObjSimple::SHADOW_NONE;
    }
    for (i = 0; noShadowId[i] != LIST_END; i++) {
        if (id == noShadowId[i]) {
            return cObjSimple::SHADOW_NONE;
        }
    }
    for (i = 0; humanShadowId[i] != LIST_END; i++) {
        if (id == humanShadowId[i]) {
            return cObjSimple::SHADOW_HUMAN2;
        }
    }
    for (i = 0; plShadowId[i] != LIST_END; i++) {
        if (id == plShadowId[i]) {
            return cObjSimple::SHADOW_PL;
        }
    }
    if (id >= OBJ_ID_EM && id < OBJ_ID_OM) {
        return cObjSimple::SHADOW_HUMAN2;
    }
    return cObjSimple::SHADOW_NONE;
}

inline void cObjSimple::SetOneBodyFlag(bool on) {
    m_IsOneBody = on;
    if (on) {
        setMeshDisplay("HD_01", false);
        switch (m_Id) {
        case OBJ_ID_EM04:
        case OBJ_ID_EM2B:
            setMeshDisplay("eyeP2", false);
            break;
        case OBJ_ID_EM4A:
            setMeshDisplay("visor", false);
            setMeshDisplay("visor_mip", false);
            /* fall through */
        case OBJ_ID_EM40:
            setMeshDisplay("visor_cut", false);
            break;
        case OBJ_ID_EM01:
        case OBJ_ID_EM28:
            setMeshDisplay("MOHI_01", false);
            break;
        case OBJ_ID_EM42:
            setMeshDisplay("ben_00", false);
            setMeshDisplay("ben_mip", false);
            /* fall through */
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            setMeshDisplay("ben_01", false);
            break;
        case OBJ_ID_EM51:
            setMeshDisplay("eye", false);
            break;
        }
        setMeshDisplay("z_hana", false);
        setMeshDisplay("z_hana_m", false);
    }
}

inline void cObjSimple::SetRingFlag(bool on) {
    m_IsRing = on;
}

inline void cObjSimple::SetBustFlag(bool on) {
    m_IsBust = on;
}

inline void cObjSimple::SetPendulum(eObjId id, cObj *pParent) {
    m_PendulumId = id;
    m_IsPendulum = 1;
    EmClothInit(id, this, m_Pen, &m_Cloth);
    if (pParent) {
        EmClothSetBody(pParent, &m_Cloth);
    }
}

inline void cObjSimple::SetPackIndex(int no) {
    if (no >= 0) {
        m_PackNo = no;
        m_IsPack = 1;
    }
}

inline void cObjSimple::SetParentInfo(cObjBase *pParent, int partsNo, cVec pos, cVec rot) {
    if (!pParent) {
        return;
    }
    if (partsNo != -1 && !pParent->getParts(partsNo)) {
        return;
    }
    m_pParent = pParent;
    m_ParentPartsNo = partsNo;
    m_ParentPos = pos;
    m_ParentRot = rot;
    m_IsParent = 1;
}

inline void cObjSimple::SetTexChange(int no) {
    u32 *pTex;
    const void *pTable;

    if (!m_IsPack) {
        pTex = SearchData(m_pData, "TM3", 0);
        if (!pTex) {
            pTex = SearchData(m_pData, "T32", 0);
        }
    } else {
        pTex = SearchData(m_pData, "TM3", m_PackNo);
        if (!pTex) {
            pTex = SearchData(m_pData, "T32", m_PackNo);
        }
    }
    switch (m_Id) {
    case OBJ_ID_EM27:
        pTable = (void *)DATA(17);
        break;
    case OBJ_ID_EM28:
        pTable = (void *)DATA(18);
        break;
    case OBJ_ID_EM29:
        pTable = (void *)DATA(19);
        break;
    case OBJ_ID_EM2A:
        pTable = (void *)DATA(20);
        break;
    case OBJ_ID_EM2B:
        pTable = (void *)DATA(21);
        break;
    case OBJ_ID_EM2C:
        pTable = (void *)DATA(22);
        break;
    case OBJ_ID_EM2D:
        pTable = (void *)DATA(30);
        break;
    case OBJ_ID_EM2E:
        pTable = (void *)DATA(28);
        break;
    case OBJ_ID_EM43:
        pTable = (void *)DATA(32);
        break;
    case OBJ_ID_EM4A:
        pTable = (void *)DATA(25);
        break;
    case OBJ_ID_EM4B:
        pTable = (void *)DATA(27);
        break;
    case OBJ_ID_EM4C:
        pTable = (void *)DATA(29);
        break;
    case OBJ_ID_EM4D:
        pTable = (void *)DATA(31);
        break;
    case OBJ_ID_EM4E:
        pTable = (void *)DATA(34);
        break;
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
        pTable = (void *)DATA(23);
        break;
    default:
        pTable = 0;
        break;
    }
    if (pTex && pTable) {
        m_TransFlag |= TRANS_TEX_EXCHANGE;
        setTextureExchange(pTex, pTable, no);
    }
}

int cObjSimple::Initialize() {
    u32 *pModel;
    u32 *pTex;

    if (!m_IsPack) {
        pModel = SearchData(m_pData, "MD", 0);
        pTex = SearchData(m_pData, "TM3", 0);
        if (!pTex) {
            pTex = SearchData(m_pData, "T32", 0);
        }
    } else {
        pModel = SearchData(m_pData, "MD", m_PackNo);
        pTex = SearchData(m_pData, "TM3", m_PackNo);
        if (!pTex) {
            pTex = SearchData(m_pData, "T32", m_PackNo);
        }
    }
    m_ShadowType = getShadowType(m_Id);
    switch (m_ShadowType) {
    case SHADOW_NONE:
        break;
    case SHADOW_HUMAN:
        KageInit(m_Kage, HUMAN_SHADOWLIST);
        break;
    case SHADOW_PL:
        KageInit(m_Kage, PlShadowList);
        m_BaseFlag |= BASE_SHADOW_PL;
        break;
    case SHADOW_HUMAN2:
        KageInit(m_Kage, HUMAN_SHADOWLIST);
        m_BaseFlag |= BASE_SHADOW_PARTS;
        break;
    case SHADOW_EM64:
        KageInit(m_Kage, Em64ShadowList);
        break;
    }
    m_TransFlag |= TRANS_LIGHT;
    if (!pModel) {
        return 0;
    }
    return setupModel((const SCR_HEADER *)pModel, (u32)pTex, false, false);
}

void cObjSimple::R0_Init() {
    setRno(this, 1, 0, 0, 0);
}

void cObjSimple::Move() {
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
    ScrollTexture(1.0f);
    if (m_IsParent) {
        moveParent();
    }
    calcParts();
    if (m_ShadowType) {
        KageDraw();
    }
    if (m_IsPendulum) {
        EmClothMove((eObjId)m_PendulumId, this, m_Pen, &m_Cloth);
    }
    if (m_IsBust) {
        moveBust();
    }
    if (m_IsRing) {
        moveRing();
    }
    if (m_IsOneBody) {
        moveHands();
    }
    m_PosOld = *m_pPos;
}

/* The part that hangs at the breast swings with the way of the first part */
void cObjSimple::moveBust() {
    cParts *pRoot = getParts(0);
    cParts *pParts = getParts(MAN_BUST);
    if (pParts) {
        cMatrix inv;
        cVec dir;
        f32 speed = 1.0f;

        m_RootPos = pRoot->getWorldTranslation();
        dir = m_RootPos - m_RootPosOld;
        dir.y = 0.0f;
        m_BustPos += dir;
        MtxInverse(inv, pParts->m_Mtx);
        dir = inv * m_BustPos;
        f32 ang = -capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z));

        if (ang > PI / 6.0f) {
            ang = PI / 6.0f;
        }
        if (ang < -PI / 6.0f) {
            ang = -PI / 6.0f;
        }
        ang *= 0.5f;
        pParts->m_Rot.x += ang;
        pParts->m_Rot.x += m_BustSpeed;
        if (Event.getCutFrame() == 0.0f || (m_ObjFlag & CLOTH_RESET)) {
            pParts->m_Rot.x = 0.0f;
            m_BustSpeed = 0.0f;
        }
        if (pParts->m_Rot.x > PI / 6.0f) {
            pParts->m_Rot.x = PI / 6.0f;
            m_BustSpeed = 0.0f;
        }
        if (pParts->m_Rot.x < -PI / 6.0f) {
            pParts->m_Rot.x = -PI / 6.0f;
            m_BustSpeed = 0.0f;
        }
        m_BustSpeed *= 1.0f - speed * 0.2f;
        m_BustSpeed += -pParts->m_Rot.x * 0.5f * speed;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.03f;
        dir *= pParts->m_Mtx;
        m_BustPos = dir;
        m_RootPosOld = m_RootPos;
    }
}

/* This part is not a joint: its angles, in steps of 10 degrees, are the numbers of the two hands that are shown */
void cObjSimple::moveHands() {
    cParts *pParts = getParts(MAN_CAMERA_EYE);
    if (pParts) {
        f32 right = pParts->m_Rot.x;
        f32 left = pParts->m_Rot.z;
        f32 step = RAD(10.0f);

        setMeshDisplay("RH_00", false);
        setMeshDisplay("RH_01", false);
        setMeshDisplay("RH_02", false);
        switch ((int)(right / step)) {
        case 0:
        default:
            setMeshDisplay("RH_00", true);
            break;
        case 1:
            setMeshDisplay("RH_01", true);
            break;
        case 2:
            setMeshDisplay("RH_02", true);
            break;
        }
        setMeshDisplay("LH_00", false);
        setMeshDisplay("LH_01", false);
        setMeshDisplay("LH_02", false);
        switch ((int)(left / step)) {
        case 0:
        default:
            setMeshDisplay("LH_00", true);
            break;
        case 1:
            setMeshDisplay("LH_01", true);
            break;
        case 2:
            setMeshDisplay("LH_02", true);
            break;
        }
    } else {
        setMeshDisplay("RH_00", true);
        setMeshDisplay("RH_01", false);
        setMeshDisplay("RH_02", false);
        setMeshDisplay("LH_00", true);
        setMeshDisplay("LH_01", false);
        setMeshDisplay("LH_02", false);
    }
}

/* It goes with its parent; by the kind of the parent the first parts stay at their places */
void cObjSimple::moveParent() {
    if (m_ParentPartsNo != -1) {
        cParts *pParts = m_pParent->getParts(m_ParentPartsNo);
        *m_pPos = m_ParentPos;
        *m_pPos *= pParts->m_Mtx;
    } else {
        *m_pPos = m_ParentPos;
        *m_pPos *= m_pParent->m_Mtx;
    }
    m_Rot = m_pParent->m_Rot;
    switch (m_ParentType) {
    case PARENT_NONE:
        break;
    case PARENT_HANDS:
        *getParts(HANDS_FOREARM_L)->m_pLocalPos = V0001;
        *getParts(HANDS_HAND_L)->m_pLocalPos = V0001;
        getParts(HANDS_FOREARM_L)->m_JointPos = V0001;
        getParts(HANDS_HAND_L)->m_JointPos = V0001;
        *getParts(HANDS_FOREARM_R)->m_pLocalPos = V0001;
        *getParts(HANDS_HAND_R)->m_pLocalPos = V0001;
        getParts(HANDS_FOREARM_R)->m_JointPos = V0001;
        getParts(HANDS_HAND_R)->m_JointPos = V0001;
        break;
    case PARENT_HEAD:
        *getParts(HEAD_CHEST)->m_pLocalPos = V0001;
        *getParts(HEAD_NECK)->m_pLocalPos = V0001;
        *getParts(HEAD_HEAD)->m_pLocalPos = V0001;
        getParts(HEAD_CHEST)->m_JointPos = V0001;
        getParts(HEAD_NECK)->m_JointPos = V0001;
        getParts(HEAD_HEAD)->m_JointPos = V0001;
        break;
    case PARENT_HAND_R:
        *getParts(HAND_R_FOREARM)->m_pLocalPos = V0001;
        *getParts(HAND_R_HAND)->m_pLocalPos = V0001;
        getParts(HAND_R_FOREARM)->m_JointPos = V0001;
        getParts(HAND_R_HAND)->m_JointPos = V0001;
        m_pParent->setMeshDisplay("RH_00", false);
        m_pParent->setMeshDisplay("RH_01", false);
        m_pParent->setMeshDisplay("RH_02", false);
        break;
    case PARENT_SHOULDERS:
        *getParts(SHOULDERS_CHEST)->m_pLocalPos = V0001;
        *getParts(SHOULDERS_COLLAR_R)->m_pLocalPos = V0001;
        *getParts(SHOULDERS_COLLAR_R_2)->m_pLocalPos = V0001;
        *getParts(SHOULDERS_SHOULDER_R)->m_pLocalPos = V0001;
        *getParts(SHOULDERS_COLLAR_L)->m_pLocalPos = V0001;
        *getParts(SHOULDERS_COLLAR_L_2)->m_pLocalPos = V0001;
        *getParts(SHOULDERS_SHOULDER_L)->m_pLocalPos = V0001;
        getParts(SHOULDERS_CHEST)->m_JointPos = V0001;
        getParts(SHOULDERS_COLLAR_R)->m_JointPos = V0001;
        getParts(SHOULDERS_COLLAR_R_2)->m_JointPos = V0001;
        getParts(SHOULDERS_SHOULDER_R)->m_JointPos = V0001;
        getParts(SHOULDERS_COLLAR_L)->m_JointPos = V0001;
        getParts(SHOULDERS_COLLAR_L_2)->m_JointPos = V0001;
        getParts(SHOULDERS_SHOULDER_L)->m_JointPos = V0001;
        break;
    case PARENT_WHOLE:
        break;
    }
    m_Color = m_pParent->m_Color;
    m_Color.w = m_pParent->m_Color.w;
    if (m_pParent->m_ModelFlag & MODEL_FADE) {
        m_ModelFlag |= MODEL_FADE;
    } else {
        m_ModelFlag &= ~MODEL_FADE;
    }
}

/* The parts that hang between two others swing: by the angle between those, and by the way they made */
void cObjSimple::moveRing() {
    f32 length[2];
    f32 swing;
    f32 pull;

    {
        swing = pull = 0.0f;
        cParts *pFrom = getParts(MAN_ELBOW_R);
        cParts *pTo = getParts(MAN_HAND_R);
        if (pFrom && pTo) {
            cVec dir;

            dir = pTo->getWorldTranslation() - pFrom->getWorldTranslation();
            swing = capVu0Sin(-capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z))) * 0.03f;
            length[0] = capVu0MagnitudeXZ(pTo->getWorldTranslation(), m_RingPosOld[0][0]);
            length[1] = capVu0MagnitudeXZ(pFrom->getWorldTranslation(), m_RingPosOld[0][1]);
            cVec move;
            dir = m_RingPosOld[0][0] - m_RingPosOld[0][1];
            move = pTo->getWorldTranslation() - m_RingPosOld[0][0];
            f32 rate = dir.dot(move);
            rate -= 0.5f;
            rate *= 2.0f;
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            if (rate < -1.0f) {
                rate = -1.0f;
            }
            pull = -rate * (length[0] * 0.1f);
            m_RingPosOld[0][0] = pTo->getWorldTranslation();
            m_RingPosOld[0][1] = pFrom->getWorldTranslation();
        }
        swing *= 0.5f;
        pull *= 0.5f;
        swingRing(0, swing, pull);
        swingRing(1, swing, pull);
        swingRing(2, swing, pull);
    }
    {
        swing = pull = 0.0f;
        cParts *pFrom = getParts(MAN_ELBOW_L);
        cParts *pTo = getParts(MAN_HAND_L);
        if (pFrom && pTo) {
            cVec dir;

            dir = pTo->getWorldTranslation() - pFrom->getWorldTranslation();
            swing = capVu0Sin(-capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z))) * 0.03f;
            length[0] = capVu0MagnitudeXZ(pTo->getWorldTranslation(), m_RingPosOld[1][0]);
            length[1] = capVu0MagnitudeXZ(pFrom->getWorldTranslation(), m_RingPosOld[1][1]);
            cVec move;
            dir = m_RingPosOld[1][0] - m_RingPosOld[1][1];
            move = pTo->getWorldTranslation() - m_RingPosOld[1][0];
            f32 rate = dir.dot(move);
            rate -= 0.5f;
            rate *= 2.0f;
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            if (rate < -1.0f) {
                rate = -1.0f;
            }
            pull = -rate * (length[0] * 0.1f);
            m_RingPosOld[1][0] = pTo->getWorldTranslation();
            m_RingPosOld[1][1] = pFrom->getWorldTranslation();
        }
        swing *= 0.5f;
        pull *= 0.5f;
        swingRing(3, swing, pull);
        swingRing(4, swing, pull);
        swingRing(5, swing, pull);
    }
    m_RingAdd = 0.0f;
}

static int RingPartsNo[8] = { 30, 31, 32, 33, 34, 35, 40, 41 };
static f32 RingRatePlus[8] = { -0.5f, -0.75f, -1.0f, 0.5f, 0.75f, 1.0f, -0.5f, 0.5f };
static f32 RingRateMinus[8] = { -1.0f, -0.75f, -0.5f, 1.0f, 0.75f, 0.5f, -1.0f, 1.0f };
static f32 RingMin[8] = { -0.175f, -0.225f, -0.275f, 0.1f, 0.15f, 0.2f, -0.2f, 0.05f };
static f32 RingMax[8] = { -0.1f, -0.15f, -0.2f, 0.175f, 0.225f, 0.275f, -0.05f, 0.2f };

void cObjSimple::swingRing(int no, f32 swing, f32 pull) {
    cVec pos;

    if ((u32)no < 8) {
        cParts *pParts = getParts(RingPartsNo[no]);
        if (pParts) {
            if (Event.getCutFrame() == 0.0f || (m_ObjFlag & CLOTH_RESET)) {
                swing = 0.0f;
                pull = 0.0f;
                m_RingAdd = 0.0f;
                m_RingSpeed[no] = 0.0f;
            }
            bitOn(pParts->m_PartsFlag, cParts::PARTS_NO_MOTION_POS);
            bitOn(pParts->m_PartsFlag, cParts::PARTS_NO_BLEND);
            swing += m_RingAdd;
            f32 speed;
            if (swing > 0.0f) {
                speed = swing * RingRatePlus[no];
            } else {
                speed = swing * RingRateMinus[no];
            }
            m_RingSpeed[no] += speed;
            if (pull > 0.0f) {
                speed = pull * RingRatePlus[no];
            } else {
                speed = pull * RingRateMinus[no];
            }
            m_RingSpeed[no] += speed;
            pos = pParts->getLocalTranslation();
            pos.x += m_RingSpeed[no];
            if (pos.x < RingMin[no]) {
                pos.x = RingMin[no];
                m_RingSpeed[no] = 0.0f;
            }
            if (pos.x > RingMax[no]) {
                pos.x = RingMax[no];
                m_RingSpeed[no] = 0.0f;
            }
            *pParts->m_pLocalPos = pos;
        }
    }
}
