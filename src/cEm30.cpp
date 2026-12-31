#include <new>
#include "cEm30.h"
#include "Sys.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "capVu0.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"
#include "cOmWeapon.h"

static void (cEm30::*R0_tbl[])() = {
    &cEm30::R0_move,
    &cEm30::R0_damage,
    &cEm30::R0_die
};

static void (cEm30::*R1_move_func[])() = {
    &cEm30::R1_move_wait,
    &cEm30::R1_move_sleep,
    &cEm30::R1_move_goWeapon,
    &cEm30::R1_move_takeWeapon,
    &cEm30::R1_move_event
};

cEm30::cEm30() {
    m_pClassName = "cEm30";
}

cEm30::~cEm30() {
    KillMotionEffect(this);
    Release();
}

int cEm30::setup(const SET_EM_DATA *pSet, cEmBase *pParent) {
    m_EmKind = pSet->m_Kind;
    if (!initModel()) {
        return 0;
    }
    cEmBase::setup(pSet, pParent);
    setRno(this, 0, 1, 0, 0);
    SetMotion(this, m_pData[21] + (u32)m_pData, m_pData[22] + (u32)m_pData, 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    g_CollSolidManage.SetActive(this, false);
    setRotationOrder(4);
    initHp(1);
    m_pDamageTake = 0;
    if (m_EmKind != OBJ_ID_EM30) {
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    m_LockOff = 1;
    m_Gravity = 0.02f;
    m_FallSpeed = 0.0f;
    return 1;
}

void cEm30::Release() {
    g_CollSolidManage.ReleaseUnit(this);
}

void cEm30::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    m_TgtDistSq = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
    m_Flag &= ~FLAG_NO_GROUND;
    g_CollSolidManage.SetActive(this, false);
    (this->*R0_tbl[m_Rno0])();
    SetSeqEffect();
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    g_CollSolidManage.ChkHit(this);
    if ((m_Flag & FLAG_NO_GROUND) == 0) {
        cVec hit;
        AK_HIT_INFO *pInfo;
        if (ChkCollScrWall(*this, 0.4f, &hit, 0, &pInfo, 0, 0)) {
            m_pPos->x = hit.x;
            m_pPos->z = hit.z;
        }
        f32 ground = m_pPos->y;
        cVec groundHit;
        if (ChkCollScrGround(*this, 10.0f, &groundHit, 0, &pInfo)) {
            ground = groundHit.y;
        }
        m_FallSpeed -= m_Gravity;
        m_pPos->y += m_FallSpeed;
        if (m_pPos->y < ground) {
            m_pPos->y = ground;
            m_FallSpeed = 0.0f;
        }
    }
    m_PosOld = *m_pPos;
}

void cEm30::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
}

void cEm30::R1_move_wait() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[25] + (u32)m_pData, m_pData[26] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this) && (Rnd() & 1)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        if (moveMotion(this) && (Rnd() & 1)) {
            m_Rno2 = 0;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (searchWeapon(*m_pPos, 10.0f, 0)) {
        setRno(this, 0, 2, 0, 0);
    }
}

void cEm30::R1_move_sleep() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[21] + (u32)m_pData, m_pData[22] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (searchWeapon(*m_pPos, 10.0f, 0)) {
        setRno(this, 0, 2, 0, 0);
    }
}

void cEm30::R1_move_goWeapon() {
    cOmWeapon *pWeapon = searchWeapon(*m_pPos, 15.0f, 0);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[5] + (u32)m_pData, m_pData[6] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (pWeapon) {
            SetTgtTurn(*pWeapon->m_pPos, m_MotionSpeed * (PI / 8.0f));
            if (capVu0MagnitudeSqXZ(*pWeapon->m_pPos, *m_pPos) < 0.25f) {
                setRno(this, 0, 3, 0, 0);
            }
        } else {
            setRno(this, 0, 0, 0, 0);
        }
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm30::R1_move_takeWeapon() {
    cOmWeapon *pWeapon = searchWeapon(*m_pPos, 15.0f, 0);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[23] + (u32)m_pData, m_pData[24] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (pWeapon) {
                pWeapon->dieCommon();
            }
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm30::R1_move_event() {
    m_Flag |= FLAG_NO_GROUND;
    switch (m_Rno2) {
    case 0:
        m_Rot.y = 2.5918138f;
        m_pPos->x = -80.3279f;
        m_pPos->y = -26.4005f;
        m_pPos->z = -22.3136f;
        SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_StateTimer = 60;
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (--m_StateTimer <= 0) {
            m_Rno2++;
        }
        break;
    case 2:
        SetMotion(this, m_pData[27] + (u32)m_pData, m_pData[28] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            setDeadFlag();
            g_EmManage.ReleaseEm(this);
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm30::R0_damage() {
}

void cEm30::R0_die() {
}

bool cEm30::isClip() const {
    if (stopCk(cSys::NOSTOP2_EM)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void cEm30::vfunc_20() {
}

int cEm30::initModel() {
    SetSeqSEBase(this, 0);
    const SCR_HEADER *model = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(model, tex, false, false);
    }
    return 0;
}

void cEm30::setEvent() {
    setRno(this, 0, 4, 0, 0);
}
