#include <new>
#include "cEm66.h"
#include "Sys.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "capVu0.h"
#include "espSys.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"
#include "include_asm.h"

static void (cEm66::*R0_tbl[])() = {
    &cEm66::R0_move,
    &cEm66::R0_damage,
    &cEm66::R0_die
};

static void (cEm66::*R1_move_func[])() = {
    &cEm66::R1_move_wait,
    &cEm66::R1_move_fall
};


cEm66::cEm66() {
    m_pClassName = "cEm66";
}

cEm66::~cEm66() {
    Release();
}

int cEm66::Initialize() {
    SET_EM_DATA set;
    m_EmKind = OBJ_ID_EM66;
    set.m_Pos.x = 0.0f;
    set.m_Pos.y = 0.0f;
    set.m_Pos.z = 0.0f;
    set.m_AngY = 0.0f;
    if (!initModel()) {
        return 0;
    }
    cEmBase::setup(&set, 0);
    initCloth();
    m_Rno0 = 0;
    m_Rno1 = 0;
    m_Rno2 = 0;
    m_Rno3 = 0;
    m_pParent = 0;
    m_ParentParts = 0;
    SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    m_HpBarOff = 1;
    m_RaderMark = -1;
    g_CollSolidManage.SetActive(this, false);
    setRotationOrder(4);
    initHp(1);
    m_pDamageTake = 0;
    if (m_EmKind != OBJ_ID_EM66) {
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    m_LockOff = 1;
    m_Gravity = 0.02f;
    m_FallSpeed = 0;
    return 1;
}

void cEm66::Release() {
    g_CollSolidManage.ReleaseUnit(this);
}

void cEm66::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    m_MotionSpeed = g_EmManage.GetSpeedRate();
    SetMotionStep(this, m_MotionSpeed);
    m_TgtDistSq = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
    checkDamage();
    ScrollTexture(m_MotionSpeed);
    (this->*R0_tbl[m_Rno0])();
    SetSeqEffect();
    calcParentPos();
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    moveCloth();
    g_CollSolidManage.SetActive(this, false);
    m_PosOld = *m_pPos;
}

void cEm66::checkDamage() {
    if (m_EmKind == OBJ_ID_EM66) {
        return;
    }
    if (m_Hp <= 0) {
        return;
    }
    if (m_pDamageTake == 0) {
        return;
    }
    if (!flagTest(m_pDamageTake->m_TakeFlag, 0)) {
        return;
    }
    if (m_MutekiTime > 0.0f) {
        return;
    }
    Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
    cParts *pParts = getParts(4);
    if (pParts) {
        SetEffectPos((eEffDataType)0x58, (eEffId)0x10, 0, *pParts->m_pPos, 1.0f, -1);
    }
    m_MutekiTime = 3.0f;
    setHp(0);
    m_Rno0 = 2;
    m_Rno1 = 0;
    m_Rno2 = 0;
    m_Rno3 = 0;
}

void cEm66::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
}

void cEm66::R1_move_wait() {
    switch (m_Rno2) {
    case 0:
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm66::R1_move_fall() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[100] + (u32)m_pData, m_pData[101] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm66::R0_damage() {
}

void cEm66::R0_die() {
    EM_FUNC R1_die_func[] = {
        (EM_FUNC)&cEm66::R1_die_motion,
        (EM_FUNC)&cEm66::R1_die_fade
    };
    if (m_Rno1 >= sizeof(R1_die_func) / sizeof(R1_die_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_die_func[m_Rno1])();
}

void cEm66::R1_die_motion() {
}

void cEm66::R1_die_fade() {
}

bool cEm66::isClip() const {
    if (stopCk(cSys::NOSTOP2_EM)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void cEm66::vfunc_20() {
}

int cEm66::initModel() {
    SetSeqSEBase(this, 0);
    const SCR_HEADER *model = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(model, tex, false, false);
    }
    return 0;
}

void cEm66::setParent(cEm00 *pParent, int parts, const cVec &pos, const cVec &rot) {
    cParts *pParentParts = pParent->getParts(parts);
    if (pParentParts) {
        cParts *pRoot = getParts(0);
        if (pRoot) {
            pRoot->m_pParentParts = pParentParts;
            pRoot->m_Rot.x = 0.0f;
            pRoot->m_Rot.y = 0.0f;
            pRoot->m_Rot.z = 0.0f;
            *pRoot->m_pLocalPos = pos;
            pRoot->m_Rot = rot;
            m_ParentParts = parts;
            m_pParent = pParent;
            m_ParentPos = pos;
            m_ParentRot = rot;
            m_Cloth.m_pBody = pParent;
            m_Cloth.m_CollisionNum = 0;
            m_Scale = pParent->m_Scale;
        }
    }
}

void cEm66::setFall(cEm00 *pEm) {
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        if (pEm) {
            cMatrix mtx;
            cVec ofs;
            MtxInitRotY(mtx, pEm->m_Rot.y);
            MtxSetTrans(mtx, *pEm->m_pPos);
            ofs.x = 0.1973f;
            ofs.y = 0.0f;
            ofs.z = -1.6929f;
            *m_pPos = mtx * ofs;
            m_Rot = pEm->m_Rot;
            calcParts();
        }
        setRno(this, 0, MOVE_FALL, 0, 0);
    }
}

void cEm66::calcParentPos() {
    if (m_pParent) {
        cParts *pParts = m_pParent->getParts(m_ParentParts);
        if (pParts) {
            *m_pPos = m_ParentPos;
            *m_pPos *= pParts->m_Mtx;
            m_Rot = m_pParent->m_Rot;
            m_Color.w = m_pParent->m_Color.w;
            if (m_pParent->m_ModelFlag & MODEL_FADE) {
                m_ModelFlag |= MODEL_FADE;
            } else {
                m_ModelFlag &= ~MODEL_FADE;
            }
        }
    }
}

void cEm66::setMotion(int no) {
    u32 motion;
    u32 seq;
    switch (no) {
    case 0:
    default:
        motion = m_pData[3] + (u32)m_pData;
        seq = m_pData[4] + (u32)m_pData;
        break;
    case 1:
        motion = m_pData[5] + (u32)m_pData;
        seq = m_pData[6] + (u32)m_pData;
        break;
    case 2:
        motion = m_pData[5] + (u32)m_pData;
        seq = m_pData[6] + (u32)m_pData;
        break;
    case 3:
        motion = m_pData[20] + (u32)m_pData;
        seq = m_pData[21] + (u32)m_pData;
        break;
    case 4:
        motion = m_pData[7] + (u32)m_pData;
        seq = m_pData[8] + (u32)m_pData;
        break;
    case 5:
        motion = m_pData[7] + (u32)m_pData;
        seq = m_pData[9] + (u32)m_pData;
        break;
    case 6:
        motion = m_pData[10] + (u32)m_pData;
        seq = m_pData[11] + (u32)m_pData;
        break;
    case 7:
        motion = m_pData[26] + (u32)m_pData;
        seq = m_pData[27] + (u32)m_pData;
        break;
    case 8:
        motion = m_pData[26] + (u32)m_pData;
        seq = m_pData[28] + (u32)m_pData;
        break;
    case 9:
        motion = m_pData[38] + (u32)m_pData;
        seq = m_pData[39] + (u32)m_pData;
        break;
    case 10:
        motion = m_pData[38] + (u32)m_pData;
        seq = m_pData[40] + (u32)m_pData;
        break;
    case 11:
        motion = m_pData[41] + (u32)m_pData;
        seq = m_pData[42] + (u32)m_pData;
        break;
    case 12:
        motion = m_pData[41] + (u32)m_pData;
        seq = m_pData[43] + (u32)m_pData;
        break;
    case 13:
        motion = m_pData[44] + (u32)m_pData;
        seq = m_pData[45] + (u32)m_pData;
        break;
    case 14:
        motion = m_pData[44] + (u32)m_pData;
        seq = m_pData[46] + (u32)m_pData;
        break;
    case 15:
        motion = m_pData[53] + (u32)m_pData;
        seq = m_pData[54] + (u32)m_pData;
        break;
    case 16:
        motion = m_pData[53] + (u32)m_pData;
        seq = m_pData[55] + (u32)m_pData;
        break;
    case 17:
        motion = m_pData[16] + (u32)m_pData;
        seq = m_pData[17] + (u32)m_pData;
        break;
    case 18:
        motion = m_pData[29] + (u32)m_pData;
        seq = m_pData[30] + (u32)m_pData;
        break;
    case 19:
        motion = m_pData[29] + (u32)m_pData;
        seq = m_pData[31] + (u32)m_pData;
        break;
    case 20:
        motion = m_pData[32] + (u32)m_pData;
        seq = m_pData[33] + (u32)m_pData;
        break;
    case 21:
        motion = m_pData[34] + (u32)m_pData;
        seq = m_pData[35] + (u32)m_pData;
        break;
    case 22:
        motion = m_pData[36] + (u32)m_pData;
        seq = m_pData[37] + (u32)m_pData;
        break;
    case 23:
        motion = m_pData[18] + (u32)m_pData;
        seq = m_pData[19] + (u32)m_pData;
        break;
    case 24:
        motion = m_pData[92] + (u32)m_pData;
        seq = m_pData[93] + (u32)m_pData;
        break;
    case 25:
        motion = m_pData[94] + (u32)m_pData;
        seq = m_pData[95] + (u32)m_pData;
        break;
    case 26:
        motion = m_pData[96] + (u32)m_pData;
        seq = m_pData[97] + (u32)m_pData;
        break;
    case 27:
        motion = m_pData[98] + (u32)m_pData;
        seq = m_pData[99] + (u32)m_pData;
        break;
    case 28:
        motion = m_pData[12] + (u32)m_pData;
        seq = m_pData[13] + (u32)m_pData;
        break;
    case 29:
        motion = m_pData[14] + (u32)m_pData;
        seq = m_pData[15] + (u32)m_pData;
        break;
    case 30:
        motion = m_pData[82] + (u32)m_pData;
        seq = m_pData[83] + (u32)m_pData;
        break;
    case 31:
        motion = m_pData[84] + (u32)m_pData;
        seq = m_pData[85] + (u32)m_pData;
        break;
    case 32:
        motion = m_pData[86] + (u32)m_pData;
        seq = m_pData[87] + (u32)m_pData;
        break;
    case 33:
        motion = m_pData[88] + (u32)m_pData;
        seq = m_pData[89] + (u32)m_pData;
        break;
    case 34:
        motion = m_pData[90] + (u32)m_pData;
        seq = m_pData[91] + (u32)m_pData;
        break;
    case 35:
        motion = m_pData[56] + (u32)m_pData;
        seq = m_pData[57] + (u32)m_pData;
        break;
    case 36:
        motion = m_pData[58] + (u32)m_pData;
        seq = m_pData[59] + (u32)m_pData;
        break;
    case 37:
        motion = m_pData[60] + (u32)m_pData;
        seq = m_pData[61] + (u32)m_pData;
        break;
    case 38:
        motion = m_pData[62] + (u32)m_pData;
        seq = m_pData[63] + (u32)m_pData;
        break;
    case 39:
        motion = m_pData[64] + (u32)m_pData;
        seq = m_pData[65] + (u32)m_pData;
        break;
    case 40:
        motion = m_pData[66] + (u32)m_pData;
        seq = m_pData[67] + (u32)m_pData;
        break;
    case 41:
        motion = m_pData[68] + (u32)m_pData;
        seq = m_pData[69] + (u32)m_pData;
        break;
    case 42:
        motion = m_pData[70] + (u32)m_pData;
        seq = m_pData[71] + (u32)m_pData;
        break;
    case 43:
        motion = m_pData[72] + (u32)m_pData;
        seq = m_pData[73] + (u32)m_pData;
        break;
    case 44:
        motion = m_pData[74] + (u32)m_pData;
        seq = m_pData[75] + (u32)m_pData;
        break;
    case 45:
        motion = m_pData[76] + (u32)m_pData;
        seq = m_pData[77] + (u32)m_pData;
        break;
    case 46:
        motion = m_pData[78] + (u32)m_pData;
        seq = m_pData[79] + (u32)m_pData;
        break;
    case 47:
        motion = m_pData[80] + (u32)m_pData;
        seq = m_pData[81] + (u32)m_pData;
        break;
    case 48:
        motion = m_pData[22] + (u32)m_pData;
        seq = m_pData[23] + (u32)m_pData;
        break;
    case 49:
        motion = m_pData[24] + (u32)m_pData;
        seq = m_pData[25] + (u32)m_pData;
        break;
    }
    SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
}

void cEm66::initCloth() {
    EmClothInit((eObjId)m_EmKind, this, m_Pen, &m_Cloth);
}

void cEm66::moveCloth() {
    EmClothMove((eObjId)m_EmKind, this, m_Pen, &m_Cloth);
}

