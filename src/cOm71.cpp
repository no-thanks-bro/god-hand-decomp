#include <new>
#include "cOm71.h"
#include "Sys.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "motion.h"

static void (cOm71::*R0_func[])() = {
    &cOm71::R0_init,
    &cOm71::R0_move,
    &cOm71::R0_die
};

cOm71::cOm71() {
    m_Stat = 0;
    m_TexColor = 0;
}

cOm71::~cOm71() {
    g_CollSolidManage.ReleaseUnit(this);
}

int cOm71::Initialize() {
    cOmBase::Initialize();
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)6, 0.1f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.4f);
    m_Rno0 = R0_INIT;
    return 1;
}

void cOm71::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        if (bitTest(m_Stat, STAT_CHK_SOLID)) {
            g_CollSolidManage.ChkHit(this);
        }
        if (bitTest(m_Stat, STAT_CHK_WALL)) {
            cVec pos;
            if (ChkCollScrWall(*this, 0.3f, &pos, 0, 0, 0, 0)) {
                m_pPos->x = pos.x;
                m_pPos->z = pos.z;
            }
        }
        if (bitTest(m_Stat, STAT_CHK_GROUND)) {
            cVec pos;
            if (ChkCollScrGround(*this, 20.0f, &pos, 0, 0)) {
                m_pPos->y = pos.y;
            }
        }
        SetSeqEffect();
        moveEnd();
    }
}

void cOm71::R0_init() {
    SetMotionWait();
    m_Rno0 = R0_MOVE;
}

void cOm71::R0_move() {
    bitOff(m_Stat, STAT_MOTION_END);
    if (moveMotion(this)) {
        if (bitTest(m_Stat, STAT_RUN_NEXT)) {
            bitOff(m_Stat, STAT_RUN_NEXT);
            SetMotionRun();
        }
        bitOn(m_Stat, STAT_MOTION_END);
    }
    addNullSpeed_Rotation(1.0f);
    if (!bitTest(m_Stat, STAT_NO_SPEED)) {
        addNullSpeed(1.0f);
    }
}

void cOm71::R0_die() {
    dieCommon();
}

void cOm71::SetMotionWait() {
    SetMotion(this, m_pData[4] + (u32)m_pData, 0, 5, 0.0f, 0, 0);
    SetMotionStep(this, 1.0f);
}

void cOm71::SetMotionRun() {
    if (Sys.m_RoomNo == 0x305) {
        SetMotion(this, m_pData[5] + (u32)m_pData, 0, 5, 0.0f, 0, 0);
    } else {
        SetMotion(this, m_pData[5] + (u32)m_pData, m_pData[6] + (u32)m_pData, 5, 0.0f, 0, 0);
    }
}

void cOm71::SetMotionTurn() {
    SetMotion(this, m_pData[8] + (u32)m_pData, 0, 5, 0.0f, 0, 0);
}

void cOm71::SetMotion010() {
    SetMotion(this, m_pData[14] + (u32)m_pData, 0, 10, 0.0f, 0, 0);
}

void cOm71::SetMotionKokeru() {
    SetMotion(this, m_pData[19] + (u32)m_pData, m_pData[20] + (u32)m_pData, 5, 0.0f, 0, 0);
    bitOn(m_Stat, STAT_RUN_NEXT);
}

void cOm71::SetMotion100() {
    SetMotion(this, m_pData[18] + (u32)m_pData, 0, 5, 0.0f, 0, 0);
}

void cOm71::SetMotion102() {
    SetMotion(this, m_pData[21] + (u32)m_pData, 0, 5, 0.0f, 0, 0);
}

void cOm71::SetTexColor(u16 color) {
    if (color < COLOR_NUM) {
        m_TexColor = color;
        switch (m_TexColor) {
        case 0:
            break;
        case 1:
            setTexChange(0);
            break;
        case 2:
            setTexChange(1);
            break;
        case 3:
            setTexChange(2);
            break;
        case 4:
            setTexChange(3);
            break;
        }
    }
}
