#include <new>
#include "cOm5c.h"
#include "bit.h"
#include "capVu0.h"
#include "cCoreSave.h"
#include "cEmManage.h"
#include "cOm59.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "turn.h"

#define RAD(deg) ((deg) * (PI / 180.0f))

/* GUESS: the name */
inline f32 addAng(const f32 &ang, const f32 &add) { return Adjust_theta(ang + add); }

static void (cOm5c::*R0_func[])() = {
    &cOm5c::R0_wait,
    &cOm5c::R0_die
};

static void (cOm5c::*R1_func[])() = {
    &cOm5c::R1_attack
};

/* in one frame */
static const f32 TurnSpeed[cOm5c::LEVEL_NUM] = { 0.0f, RAD(0.5f), RAD(0.5f), RAD(0.75f), RAD(0.75f), RAD(1.0f) };
static const f32 SweepSpeed = RAD(6.0f);

cOm5c::cOm5c() {
    m_TurnSe = SND_ID_0;
}

cOm5c::~cOm5c() {
}

int cOm5c::Initialize() {
    cOmBase::Initialize();
    m_ModelFlag |= MODEL_CLIP_OFF;
    m_Flag = 0;
    bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    return 1;
}

void cOm5c::Move() {
    if (moveBegin()) {
        m_MotionSpeed = g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm5c::R0_wait() {
    (this->*R1_func[m_Rno1])();
    calcParts();
    calcWorldParts();
}

void cOm5c::R0_die() {
    dieCommon();
}

void cOm5c::R1_attack() {
    cVec armPos[ARM_NUM];
    cVec armRot;
    f32 ang;

    if (m_TurnSe && (m_Rno2 != ATTACK_TURN || isStop())) {
        Snd.SeStop(m_TurnSe);
        m_TurnSe = SND_ID_0;
    }
    field_0x60c = 0;
    if (Getplayer()->m_Hp <= 0) {
        return;
    }
    if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
        return;
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SUSPEND)) {
        return;
    }
    if (isStop()) {
        return;
    }
    if (!(m_Flag & FLAG_SWEEP) && m_PlDistSq > 90.0f && (m_Flag & FLAG_CAN_SWEEP)) {
        m_Rno2 = ATTACK_SWEEP_INIT;
    }
    if (m_Rno2 < ATTACK_SWEEP_INIT) {
        m_PlDistSq = capVu0MagnitudeSqXZ(Getplayer()->m_pPos->v, m_pPos->v);
        if (m_PlDistSq > 500.0f) {
            m_Rno2 = ATTACK_WAIT;
        } else {
            if (m_pArm[0] && !(m_pArm[0]->m_ArmFlag & cOm59::ARM_BROKEN)) {
                armPos[0] = m_pArm[0]->getParts(1)->getWorldTranslation();
                m_ArmDistSq[0] = capVu0MagnitudeSqXZ(Getplayer()->m_pPos->v, armPos[0].v);
            } else {
                m_ArmDistSq[0] = 5000.0f;
            }
            if (m_pArm[1] && !(m_pArm[1]->m_ArmFlag & cOm59::ARM_BROKEN)) {
                armPos[1] = m_pArm[1]->getParts(1)->getWorldTranslation();
                m_ArmDistSq[1] = capVu0MagnitudeSqXZ(Getplayer()->m_pPos->v, armPos[1].v);
            } else {
                m_ArmDistSq[1] = 5000.0f;
            }
            if (m_ArmDistSq[0] <= m_ArmDistSq[1]) {
                m_ArmNo = 0;
            } else {
                m_ArmNo = 1;
            }
        }
    }
    switch (m_Rno2) {
    case ATTACK_WAIT:
        if (m_PlDistSq < 500.0f) {
            m_ArmNo = 0;
            m_Rno2++;
        }
        break;
    case ATTACK_AIM: {
        armRot = m_pArm[m_ArmNo]->m_Rot;
        ang = Turn_dest(m_pPos->v, armRot.y, Getplayer()->m_pPos->v, PI);
        f32 diff;
        if (ang < 0.0f) {
            diff = -ang;
        } else {
            diff = ang;
        }
        if (diff > RAD(5.0f) || !m_pArm[m_ArmNo]->isReady()) {
            m_Rno2 = ATTACK_TURN;
        } else if (m_pArm[m_ArmNo]->isReady()) {
            m_pArm[m_ArmNo]->setStrike(getReach());
            m_Rno2 = ATTACK_TURN;
        }
        break;
    }
    case ATTACK_TURN: {
        if (m_TurnSe == SND_ID_0) {
            m_TurnSe = (eSndId)Snd.SeCall(SE_BLK_2, 125, *this, 0, 0, 0, 0);
        }
        armRot = m_pArm[m_ArmNo]->m_Rot;
        m_Rot.y = Adjust_theta(m_Rot.y + Turn_dest(m_pPos->v, armRot.y, *Getplayer()->m_pPos, getTurnSpeed()));
        ang = Turn_dest(m_pPos->v, armRot.y, Getplayer()->m_pPos->v, PI);
        f32 diff;
        if (ang < 0.0f) {
            diff = -ang;
        } else {
            diff = ang;
        }
        if (diff < RAD(5.0f) && m_pArm[m_ArmNo]->isReady()) {
            m_pArm[m_ArmNo]->setStrike(getReach());
        }
        break;
    }
    case ATTACK_SWEEP_INIT:
        m_Flag |= FLAG_SWEEP;
        if (m_pArm[m_ArmNo ^ 1] && !(m_pArm[m_ArmNo ^ 1]->m_ArmFlag & cOm59::ARM_BROKEN)) {
            m_pArm[m_ArmNo]->setPullBack();
            m_pArm[m_ArmNo ^ 1]->setSweep();
            m_Rno3 = 0;
            m_ArmNo ^= 1;
            m_Rno2++;
        } else if (m_pArm[m_ArmNo]->isReady()) {
            m_pArm[m_ArmNo]->setSweep();
            m_Rno3 = 0;
            m_Rno2++;
        } else {
            m_pArm[m_ArmNo]->setPullBack();
        }
        break;
    case ATTACK_SWEEP:
        ang = addAng(m_Rot.y, SweepSpeed);
        m_Rot.y = ang;
        if (++m_Rno3 > 60) {
            m_Flag &= ~FLAG_SWEEP;
            m_pArm[m_ArmNo]->setSweepEnd();
            m_Rno2 = ATTACK_AIM;
        }
        break;
    }
}

void cOm5c::setArm(u32 no, cOm59 *arm, cVec pos, cVec rot) {
    if (arm && no < ARM_NUM) {
        arm->m_pPos->set(0.0f, 0.0f, 0.0f);
        arm->m_Rot.set(0.0f, 0.0f, 0.0f);
        arm->setParent(this, -1, pos, rot);
        m_pArm[no] = arm;
    }
}

int cOm5c::isStop() {
    int broken = 0;

    if (m_pArm[0] && !(m_pArm[0]->m_ArmFlag & cOm59::ARM_BROKEN)) {
        if (m_pArm[0]->m_ArmFlag & cOm59::ARM_READY) {
            return 1;
        }
    } else {
        broken++;
    }
    if (m_pArm[1] && !(m_pArm[1]->m_ArmFlag & cOm59::ARM_BROKEN)) {
        if (m_pArm[1]->m_ArmFlag & cOm59::ARM_READY) {
            return 1;
        }
    } else {
        broken++;
    }
    return broken >= ARM_NUM;
}

f32 cOm5c::getTurnSpeed() {
    int level = CoreSave.getGameLevel();
    level = level < LEVEL_NUM ? level : LEVEL_NUM - 1;
    return TurnSpeed[level] * m_MotionSpeed;
}

int cOm5c::getReach() {
    int reach = 0;
    if (m_PlDistSq > 200.0f) {
        reach = 1;
    }
    if (m_PlDistSq > 320.0f) {
        reach = 2;
    }
    return reach;
}
