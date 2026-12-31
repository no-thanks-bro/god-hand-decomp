#include <new>
#include "cEm32.h"
#include "Sys.h"
#include "bit.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "capVu0.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"
#include "turn.h"
#include "include_asm.h"

static void (cEm32::*R0_tbl[])() = {
    &cEm32::R0_move,
    &cEm32::R0_damage,
    &cEm32::R0_die
};

static void (cEm32::*R1_move_func[])() = {
    &cEm32::R1_move_wait,
    &cEm32::R1_move_takeOff,
    &cEm32::R1_move_flyAway,
    &cEm32::R1_move_sit,
    &cEm32::R1_move_land,
    &cEm32::R1_move_flyRound
};

cEm32::cEm32() {
    m_pClassName = "cEm32";
}

cEm32::~cEm32() {
    KillMotionEffect(this);
    Release();
}

int cEm32::setup(const SET_EM_DATA *pSet, cEmBase *pParent) {
    field_0x564 = pSet->field_0x28;
    if (!initModel()) {
        return 0;
    }
    cEmBase::setup(pSet, pParent);
    setRno(this, 0, 0, 0, 0);
    m_pParent = 0;
    m_ParentParts = 0;
    if (field_0x564 == OBJ_ID_EM32) {
        sitDown();
    }
    SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    m_HpBarOff = 1;
    field_0x531 = -1;
    g_CollSolidManage.SetActive(this, false);
    setRotationOrder(4);
    initHp(this, 1);
    m_pDamageTake = 0;
    if (field_0x564 != OBJ_ID_EM32) {
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        m_DamageTakeColl = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    m_pHand0 = getMeshPtr("RH_00");
    m_pHand1 = getMeshPtr("RH_01");
    if (m_pHand0) {
        m_pHand0->m_Flag |= MESH::NO_DISP;
    }
    m_LockOff = 1;
    field_0x1564 = 0.02f;
    field_0x1568 = 0.0f;
    return 1;
}

void cEm32::Release() {
    g_CollSolidManage.ReleaseUnit(this);
}

void cEm32::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    m_TgtDistSq = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
    checkDamage();
    m_Flag &= ~2;
    (this->*R0_tbl[m_Rno0])();
    if (m_SeqFlag & 0x8000) {
        if (m_pHand0) {
            m_pHand0->m_Flag &= ~MESH::NO_DISP;
        }
        if (m_pHand1) {
            m_pHand1->m_Flag |= MESH::NO_DISP;
        }
    } else {
        if (m_pHand0) {
            m_pHand0->m_Flag |= MESH::NO_DISP;
        }
        if (m_pHand1) {
            m_pHand1->m_Flag &= ~MESH::NO_DISP;
        }
    }
    SetSeqEffect();
    calcParentPos();
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    g_CollSolidManage.SetActive(this, false);
    m_PosOld = *m_pPos;
}

void cEm32::checkDamage() {
    if (field_0x564 != OBJ_ID_EM32 && m_Hp > 0) {
        if (m_pDamageTake && flagTest(m_pDamageTake->m_TakeFlag, 0) && !(m_MutekiTime > 0.0f)) {
            setRno(this, 0, 1, 0, 0);
        }
    }
}

void cEm32::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
}

void cEm32::R1_move_wait() {
    switch (m_Rno2) {
    case 0: {
        f32 frame = 0.0f;
        if (m_Rno3 == 0) {
            frame = (int)(Rnd() % 240);
        }
        m_Rno3 = 1;
        SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 5, frame, 0, 0);
        m_Rno2++;
    }
    case 1:
        if (moveMotion(this) && (Rnd() & 1)) {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        SetMotion(this, m_pData[5] + (u32)m_pData, m_pData[6] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this) && (Rnd() & 1)) {
            m_Rno2 = 0;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_TgtDistSq < 225.0f || (m_Flag & FLAG_START)) {
        setRno(this, 0, 1, 0, 0);
    }
}

void cEm32::R1_move_takeOff() {
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[7] + (u32)m_pData, m_pData[8] + (u32)m_pData, 2, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, 0, 2, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm32::R1_move_flyAway() {
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[9] + (u32)m_pData, m_pData[10] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkTime[0] = 1.0f;
        field_0x580.x = 0.0f;
        field_0x580.y = 0.1f;
        field_0x580.z = 0.1f;
        switch (field_0x2fc & 7) {
        case 0:
        default:
            m_WorkTime[1] = 16.0f;
            break;
        case 1:
            m_WorkTime[1] = 12.0f;
            break;
        case 2:
            m_WorkTime[1] = 18.0f;
            break;
        case 3:
            m_WorkTime[1] = 14.0f;
            break;
        case 4:
            m_WorkTime[1] = 11.0f;
            break;
        case 5:
            m_WorkTime[1] = 13.0f;
            break;
        case 6:
            m_WorkTime[1] = 17.0f;
            break;
        case 7:
            m_WorkTime[1] = 15.0f;
            break;
        }
        switch ((u8)(field_0x2fc % 3)) {
        case 0:
        default:
            m_WorkTime[2] = PI / 256.0f;
            break;
        case 1:
            m_WorkTime[2] = 0.016028535f;
            break;
        case 2:
            m_WorkTime[2] = PI / 150.0f;
            break;
        }
        m_Rno2++;
    case 1:
        if (m_TgtDistSq > 900.0f) {
            SetTgtTurn(*Getplayer()->m_pPos, m_WorkTime[2] * m_MotionSpeed);
        }
        SetMotionStep(this, m_MotionSpeed * m_WorkTime[0]);
        moveMotion(this);
        if (m_pPos->y - Getplayer()->m_pPos->y > m_WorkTime[1]) {
            field_0x580.y = 0.0f;
        } else {
            field_0x580.y = 0.1f;
        }
        m_MotionPosDiff = field_0x580 * (m_MotionSpeed * m_WorkTime[0]);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm32::R1_move_sit() {
    cEm00 *pSeat = g_EmManage.field_0x58c;
    switch (m_Rno2) {
    case 0: {
        f32 frame = 0.0f;
        if (m_Rno3 == 0) {
            frame = (int)(Rnd() % 240);
        }
        m_Rno3 = 1;
        SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 5, frame, 0, 0);
        m_Rno2++;
    }
    case 1:
        if (moveMotion(this) && (Rnd() & 1)) {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        SetMotion(this, m_pData[5] + (u32)m_pData, m_pData[6] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this) && (Rnd() & 1)) {
            m_Rno2 = 0;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (pSeat && pSeat->m_Rno0 == 1) {
        flyUp();
        setRno(this, 0, 5, 0, 0);
    }
}

void cEm32::R1_move_flyRound() {
    f32 dist = 1e16f;
    cEm00 *pSeat = g_EmManage.field_0x58c;
    if (pSeat) {
        dist = capVu0MagnitudeSqXZ(*pSeat->m_pPos, *m_pPos);
    }
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[7] + (u32)m_pData, m_pData[8] + (u32)m_pData, 2, 0.0f, 0, 0);
        m_WorkTime[2] = 30.0f;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        SetMotion(this, m_pData[9] + (u32)m_pData, m_pData[10] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkTime[0] = 1.0f;
        field_0x580.x = 0.0f;
        field_0x580.y = 0.0f;
        field_0x580.z = 0.1f;
        m_WorkTime[1] = 450.0f;
        m_Rno2++;
    case 3:
        if (pSeat) {
            if (dist > 16.0f) {
                SetTgtTurn(*pSeat->m_pPos, m_MotionSpeed * (PI / 128.0f));
            }
            if (m_pPos->y < pSeat->m_pPos->y + 2.5f) {
                m_pPos->y += m_MotionSpeed * 0.05f;
            }
        }
        moveMotion(this);
        m_MotionPosDiff = field_0x580 * m_MotionSpeed;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_WorkTime[1] -= m_MotionSpeed;
        if (m_WorkTime[1] <= 0.0f) {
            m_Rno2++;
        }
        break;
    case 4:
        SetMotion(this, m_pData[9] + (u32)m_pData, m_pData[10] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkTime[0] = 1.0f;
        m_Rno2++;
    case 5:
        if (pSeat) {
            if (dist > 4.0f) {
                SetTgtTurn(*pSeat->m_pPos, m_MotionSpeed * (PI / 32.0f));
            }
            if (m_pPos->y > pSeat->m_pPos->y + 2.0f) {
                m_pPos->y -= m_MotionSpeed * 0.05f;
            }
        }
        moveMotion(this);
        m_MotionPosDiff = field_0x580 * m_MotionSpeed;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (dist < 0.25f) {
            setRno(this, 0, 4, 0, 0);
        }
        if (pSeat && pSeat->m_Rno0 == 1) {
            m_Rno2 = 2;
        }
        break;
    }
    m_WorkTime[2] -= m_MotionSpeed;
    if (m_WorkTime[2] <= 0.0f) {
        m_WorkTime[2] = fRand1_1() * 150.0f + 150.0f;
        switch ((u8)(Rnd() % 6)) {
        case 0:
        default:
            Snd.SeCall(SE_BLK_EM, 0, *this, 0, 0, 0, 0);
            break;
        case 1:
            Snd.SeCall(SE_BLK_EM, 1, *this, 0, 0, 0, 0);
            break;
        case 2:
            Snd.SeCall(SE_BLK_EM, 2, *this, 0, 0, 0, 0);
            break;
        case 3:
            Snd.SeCall(SE_BLK_EM, 3, *this, 0, 0, 0, 0);
            break;
        case 4:
            Snd.SeCall(SE_BLK_EM, 4, *this, 0, 0, 0, 0);
            break;
        case 5:
            Snd.SeCall(SE_BLK_EM, 5, *this, 0, 0, 0, 0);
            break;
        }
    }
}

void cEm32::R1_move_land() {
    cEm00 *pSeat = g_EmManage.field_0x58c;
    cVec target;
    cVec speed;
    target = *m_pPos;
    if (pSeat) {
        cVec ofs(-0.04f, 0.08f, 0.0f);
        cParts *pParts = pSeat->getParts(SEAT_PARTS);
        if (pParts) {
            target = pParts->m_Mtx * ofs;
        }
    }
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[13] + (u32)m_pData, m_pData[14] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (pSeat) {
            speed = target - *m_pPos;
            *m_pPos += speed * 0.1f * m_MotionSpeed;
            m_Rot.y += Turn_dest_dir(m_Rot.y, pSeat->m_Rot.y, m_MotionSpeed * (PI / 32.0f));
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            sitDown();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (pSeat) {
        if (pSeat->m_Rno0 == 1 || capVu0MagnitudeSqXZ(*m_pPos, target) > 1.0f) {
            setRno(this, 0, 5, 0, 0);
        }
    }
}

void cEm32::R0_damage() {
}

void cEm32::R0_die() {
    EM_FUNC R1_die_func[] = {
        (EM_FUNC)&cEm32::R1_die_motion,
        (EM_FUNC)&cEm32::R1_die_fade
    };
    if (m_Rno1 >= sizeof(R1_die_func) / sizeof(R1_die_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_die_func[m_Rno1])();
}

void cEm32::R1_die_motion() {
    g_CollSolidManage.SetActive(this, false);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, 2, 1, 0, 0);
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cEm32::R1_die_fade() {
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_Rno2++;
    case 1:
        m_Color.w -= 0.1f;
        if (m_Color.w <= 0.0f) {
            m_Color.w = 0.0f;
            g_EmManage.ReleaseEm(this);
            m_Rno2++;
        }
        break;
    }
}

bool cEm32::isClip() const {
    if (stopCk(1)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, 9);
}

void cEm32::vfunc_20() {
}

int cEm32::initModel() {
    SetSeqSEBase(this, 0);
    const SCR_HEADER *model = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(model, tex, false, false);
    }
    return 0;
}

void cEm32::sitDown() {
    cVec pos(-0.04f, 0.08f, 0.0f);
    cVec rot(0.0f, -0.2f, -0.2f);
    int no = SEAT_PARTS;
    cEm00 *pSeat = g_EmManage.field_0x58c;
    cParts *pSeatParts = pSeat->getParts(no);
    if (pSeatParts) {
        cParts *pParts = getParts(0);
        if (pParts) {
            pParts->m_pParentParts = pSeatParts;
            pParts->m_Rot.x = 0.0f;
            pParts->m_Rot.y = 0.0f;
            pParts->m_Rot.z = 0.0f;
            *pParts->m_pLocalPos = pos;
            pParts->m_Rot = rot;
            m_pParent = pSeat;
            m_ParentParts = no;
            m_ParentPos = pos;
            m_ParentRot = rot;
            setRno(this, 0, 3, 0, 0);
        }
    }
}

void cEm32::calcParentPos() {
    if (m_pParent) {
        cParts *pParts = m_pParent->getParts(m_ParentParts);
        if (pParts) {
            *m_pPos = m_ParentPos;
            *m_pPos *= pParts->m_Mtx;
            m_Rot = m_pParent->m_Rot;
            m_Color.w = m_pParent->m_Color.w;
            if (m_pParent->m_ModelFlag & 0x10) {
                m_ModelFlag |= 0x10;
            } else {
                m_ModelFlag &= ~0x10;
            }
        }
    }
}

void cEm32::flyUp() {
    cParts *pParts = getParts(0);
    if (pParts) {
        pParts->m_pParentParts = this;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~0x10;
    m_pParent = 0;
    calcParts();
}

void cEm32::StartAction() {
    m_Flag |= FLAG_START;
}
