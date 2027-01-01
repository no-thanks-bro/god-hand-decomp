#include <new>
#include "cOmbb.h"
#include "cCoreSave.h"
#include "cEmManage.h"
#include "motion.h"

static void (cOmbb::*R0_func[])() = {
    &cOmbb::R0_move,
    &cOmbb::R0_die
};

cOmbb::cOmbb() {
}

cOmbb::~cOmbb() {
    KillEffect(this, 0, eEspEraseMode_2);
    if (m_SeId) {
        Snd.SeStop(m_SeId);
    }
    m_SeId = (eSndId)0;
}

int cOmbb::Initialize() {
    cOmBase::Initialize();
    m_IsFire = false;
    m_IsBomb = false;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_EmManage.EntryOmbb(this);
    MESH *pMesh = getMeshPtr("SparkD");
    if (pMesh) {
        pMesh->m_Flag |= MESH::NO_DISP;
    }
    m_SeId = (eSndId)0;
    return 1;
}

void cOmbb::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        calcParts();
        m_PosOld = *m_pPos;
        m_RotOld = m_Rot;
    }
}

void cOmbb::R0_move() {
    f32 rate = g_EmManage.GetSpeedRate();
    if (m_WaitTime > 0.0f) {
        m_WaitTime -= rate;
    }
    m_MotionSpeed = rate;
    SetMotionStep(this, rate);
    switch (m_Rno2) {
    case MOVE_INIT:
        SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        moveMotion(this);
        m_MotionMode |= MOTION_NO_LOOP;
        m_Rno2++;
        break;
    case MOVE_STAY:
        break;
    case MOVE_FIRE_INIT:
        m_Rno2++;
    case MOVE_FIRE:
        m_MotionMode |= MOTION_NO_LOOP;
        if (moveMotion(this)) {
            m_IsBomb = true;
        }
        break;
    case MOVE_CLEAR:
        m_Rno2++;
        break;
    case MOVE_END:
        break;
    }
}

void cOmbb::R0_die() {
    KillEffect(this, 0, eEspEraseMode_2);
    dieCommon();
}

void cOmbb::setFire() {
    if (!m_IsFire) {
        m_Rno0 = R0_MOVE;
        m_Rno2 = MOVE_FIRE_INIT;
        KillEffect(this, 0, eEspEraseMode_2);
        SetEffect(eEffDataType_1, eEffId_1, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_SeId = (eSndId)Snd.SeCall(SE_BLK_2, 0x15, *this, 0, 0, 0, 0);
        m_IsFire = true;
    }
}

void cOmbb::clearFire() {
    KillEffect(this, 0, eEspEraseMode_2);
    SetEffect(eEffDataType_1, eEffId_2, this, 0, 0, (cObj *)0xFFFFFFFF);
    if (m_SeId) {
        Snd.SeStop(m_SeId);
    }
    m_SeId = (eSndId)0;
    Snd.SeCall(SE_BLK_2, 0x16, *this, 0, 0, 0, 0);
    switch (CoreSave.getGameLevel()) {
    case GAME_LEVEL_1:
    default:
        m_WaitTime = 450.0f;
        break;
    case GAME_LEVEL_2:
        m_WaitTime = 350.0f;
        break;
    case GAME_LEVEL_3:
        m_WaitTime = 250.0f;
        break;
    case GAME_LEVEL_4:
        m_WaitTime = 250.0f;
        break;
    case GAME_LEVEL_MAX:
        m_WaitTime = 150.0f;
        break;
    }
    m_Rno0 = R0_MOVE;
    m_Rno2 = MOVE_CLEAR;
    m_IsFire = false;
}

bool cOmbb::isFire() {
    return m_IsFire;
}

bool cOmbb::isWait() {
    return m_WaitTime > 0.0f;
}

void cOmbb::setWait() {
    switch (CoreSave.getGameLevel()) {
    case GAME_LEVEL_1:
    default:
        m_WaitTime = 600.0f;
        break;
    case GAME_LEVEL_2:
        m_WaitTime = 500.0f;
        break;
    case GAME_LEVEL_3:
        m_WaitTime = 400.0f;
        break;
    case GAME_LEVEL_4:
        m_WaitTime = 400.0f;
        break;
    case GAME_LEVEL_MAX:
        m_WaitTime = 300.0f;
        break;
    }
}

bool cOmbb::ckBomb() {
    return m_IsBomb;
}

const cVec &cOmbb::getPartsPos() {
    cParts *pParts = getParts(0);
    if (!pParts) {
        return *m_pPos;
    }
    return *pParts->m_pPos;
}
