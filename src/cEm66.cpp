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
#include "stageData.h"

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
    setRno(this, R0_MOVE, MOVE_WAIT, 0, 0);
    m_pParent = 0;
    m_ParentParts = 0;
    SetMotion(this, DATA(3), 0, 0, 0.0f, 0, 0);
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
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
        m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(PARTS_TAIL_1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIGURE, 0.2f);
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
    if (!flagTest(m_pDamageTake->m_TakeFlag, cDamageTake::TAKE_HIT)) {
        return;
    }
    if (m_MutekiTime > 0.0f) {
        return;
    }
    Snd.SeCall(SE_BLK_CORE, SE_NO_HIT, *this, 0, 0, 0, 0);
    cParts *pParts = getParts(PARTS_TAIL_4);
    if (pParts) {
        SetEffectPos(eEffDataType_Em00, eEffId_10, 0, *pParts->m_pPos, 1.0f, -1);
    }
    m_MutekiTime = 3.0f;
    setHp(0);
    setRno(this, R0_DIE, DIE_MOTION, 0, 0);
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
        SetMotion(this, DATA(100), DATA(101), 0, 0.0f, 0, 0);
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
    const SCR_HEADER *pModel = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(pModel, tex, false, false);
    }
    return 0;
}

void cEm66::setParent(cEm00 *pParent, int parts, const cVec &pos, const cVec &rot) {
    cParts *pParentParts = pParent->getParts(parts);
    if (pParentParts) {
        cParts *pRoot = getParts(PARTS_ROOT);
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
    cParts *pRoot = getParts(PARTS_ROOT);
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
        setRno(this, R0_MOVE, MOVE_FALL, 0, 0);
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
        motion = DATA(3);
        seq = DATA(4);
        break;
    case 1:
        motion = DATA(5);
        seq = DATA(6);
        break;
    case 2:
        motion = DATA(5);
        seq = DATA(6);
        break;
    case 3:
        motion = DATA(20);
        seq = DATA(21);
        break;
    case 4:
        motion = DATA(7);
        seq = DATA(8);
        break;
    case 5:
        motion = DATA(7);
        seq = DATA(9);
        break;
    case 6:
        motion = DATA(10);
        seq = DATA(11);
        break;
    case 7:
        motion = DATA(26);
        seq = DATA(27);
        break;
    case 8:
        motion = DATA(26);
        seq = DATA(28);
        break;
    case 9:
        motion = DATA(38);
        seq = DATA(39);
        break;
    case 10:
        motion = DATA(38);
        seq = DATA(40);
        break;
    case 11:
        motion = DATA(41);
        seq = DATA(42);
        break;
    case 12:
        motion = DATA(41);
        seq = DATA(43);
        break;
    case 13:
        motion = DATA(44);
        seq = DATA(45);
        break;
    case 14:
        motion = DATA(44);
        seq = DATA(46);
        break;
    case 15:
        motion = DATA(53);
        seq = DATA(54);
        break;
    case 16:
        motion = DATA(53);
        seq = DATA(55);
        break;
    case 17:
        motion = DATA(16);
        seq = DATA(17);
        break;
    case 18:
        motion = DATA(29);
        seq = DATA(30);
        break;
    case 19:
        motion = DATA(29);
        seq = DATA(31);
        break;
    case 20:
        motion = DATA(32);
        seq = DATA(33);
        break;
    case 21:
        motion = DATA(34);
        seq = DATA(35);
        break;
    case 22:
        motion = DATA(36);
        seq = DATA(37);
        break;
    case 23:
        motion = DATA(18);
        seq = DATA(19);
        break;
    case 24:
        motion = DATA(92);
        seq = DATA(93);
        break;
    case 25:
        motion = DATA(94);
        seq = DATA(95);
        break;
    case 26:
        motion = DATA(96);
        seq = DATA(97);
        break;
    case 27:
        motion = DATA(98);
        seq = DATA(99);
        break;
    case 28:
        motion = DATA(12);
        seq = DATA(13);
        break;
    case 29:
        motion = DATA(14);
        seq = DATA(15);
        break;
    case 30:
        motion = DATA(82);
        seq = DATA(83);
        break;
    case 31:
        motion = DATA(84);
        seq = DATA(85);
        break;
    case 32:
        motion = DATA(86);
        seq = DATA(87);
        break;
    case 33:
        motion = DATA(88);
        seq = DATA(89);
        break;
    case 34:
        motion = DATA(90);
        seq = DATA(91);
        break;
    case 35:
        motion = DATA(56);
        seq = DATA(57);
        break;
    case 36:
        motion = DATA(58);
        seq = DATA(59);
        break;
    case 37:
        motion = DATA(60);
        seq = DATA(61);
        break;
    case 38:
        motion = DATA(62);
        seq = DATA(63);
        break;
    case 39:
        motion = DATA(64);
        seq = DATA(65);
        break;
    case 40:
        motion = DATA(66);
        seq = DATA(67);
        break;
    case 41:
        motion = DATA(68);
        seq = DATA(69);
        break;
    case 42:
        motion = DATA(70);
        seq = DATA(71);
        break;
    case 43:
        motion = DATA(72);
        seq = DATA(73);
        break;
    case 44:
        motion = DATA(74);
        seq = DATA(75);
        break;
    case 45:
        motion = DATA(76);
        seq = DATA(77);
        break;
    case 46:
        motion = DATA(78);
        seq = DATA(79);
        break;
    case 47:
        motion = DATA(80);
        seq = DATA(81);
        break;
    case 48:
        motion = DATA(22);
        seq = DATA(23);
        break;
    case 49:
        motion = DATA(24);
        seq = DATA(25);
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

