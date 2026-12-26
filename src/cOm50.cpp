#include <new>
#include "cOm50.h"
#include "bit.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cSnd.h"
#include "espSys.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"

static void (cOm50::*R0_func[])() = {
    &cOm50::R0_move,
    &cOm50::R0_break,
    &cOm50::R0_die
};

cOm50::cOm50() {
}

cOm50::~cOm50() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOm50::Initialize() {
    cOmBase::Initialize();
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_2, this);
    if (m_pDamageGive) {
        m_pDamageGive->AddDamageCollSphere(getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 2.0f);
        m_pDamageGive->field_0x46 = 0x55;
        m_pDamageGive->m_Damage = 100;
        m_pDamageGive->SetDamageCollActive(false);
    }
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollSphere(getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 2.5f);
        m_pDamageTake->m_Flag |= 1;
        m_pDamageTake->SetDamageCollActive(true);
    }
    initHp(this, 20);
    g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIXED, 0.3f);
    g_CollSolidManage.CreateSphere(this, getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 1.9f);
    setMeshTransFromLayer(LAYER_WHOLE, false);
    setMeshTransFromLayer(LAYER_BROKEN, false);
    m_ModelFlag |= MODEL_CLIP_OFF;
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    setPos(ZeroVec);
    setRot(ZeroVec);
    return 1;
}

void cOm50::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        g_CollSolidManage.ChkHit(this);
        moveEnd();
    }
}

void cOm50::R0_move() {
    m_MotionSpeed = g_EmManage.GetSpeedRate();
    SetMotionStep(this, m_MotionSpeed);
    switch (m_Rno1) {
    case MOVE_INIT:
        setPos(ZeroVec);
        setRot(ZeroVec);
        SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 0, 0.0f, 0, 0);
        SetEffect(eEffDataType_1, eEffId_2, this, 0, -1, (cObj *)0xFFFFFFFF);
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollActive(true);
        }
        m_Timer = 12;
        m_Rno1 = MOVE_HIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case MOVE_HIT:
        moveMotion(this);
        if (--m_Timer < 0) {
            if (m_pDamageGive) {
                m_pDamageGive->SetDamageCollActive(false);
            }
            m_Timer = 58;
            m_Rno1 = MOVE_REST;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case MOVE_REST:
        moveMotion(this);
        if (--m_Timer < 0) {
            if (m_pDamageGive) {
                m_pDamageGive->SetDamageCollActive(true);
            }
            m_Rno1 = MOVE_LAST;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case MOVE_LAST:
        if (moveMotion(this)) {
            m_BreakSpeed.set(0.0f, 0.0f, 10.0f);
            VecRotVec(m_BreakSpeed, m_BreakSpeed, cVec(0.0f, 0.86f, 0.0f), 0);
            m_Rno0 = R0_BREAK;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    if (checkDamage(m_pDamageTake) == 1 && m_Hp <= 0) {
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
    }
}

void cOm50::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        cVec pos;
        pos = *getPos();
        SetEffect(eEffDataType_1, eEffId_3, this, 0, -1, (cObj *)0xFFFFFFFF);
        cParts *pParts = getParts(1);
        Snd.SeCall(SE_BLK_2, 0x95, *this, 0, pParts, 0, 0);
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollActive(false);
        }
        setAllPiece();
        breakCommon();
        m_Timer = 30;
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case BREAK_FLY:
        if (--m_Timer <= 0) {
            m_Timer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_FADE:
        m_Timer--;
        m_Color.w = m_Timer / 15.0f;
        if (m_Timer <= 0) {
            m_Rno1 = BREAK_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_END:
        m_Rno0 = R0_DIE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }

    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move(-1000.0f);
    }
}

void cOm50::R0_die() {
    dieCommon();
}

void cOm50::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);

    cVec spd = speed;
    cVec rot = rotSpeed;
    spd.x += fRand1_1() * 0.2f;
    spd.y += fRand0_1() * 0.2f;
    spd.z += fRand1_1() * 0.2f;
    rot.x += fRand1_1() * 0.1f;
    rot.y += fRand1_1() * 0.1f;
    rot.z += fRand1_1() * 0.1f;

    m_Piece[no].start(&getParts(no)->m_Mtx, spd, rot, -0.02f);
}

void cOm50::setAllPiece() {
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    setMeshDispFromLayer(LAYER_WHOLE, false);
    setMeshDispFromLayer(LAYER_BROKEN, true);
    setMeshTransFromLayer(LAYER_WHOLE, false);
    setMeshTransFromLayer(LAYER_BROKEN, false);
    m_ModelFlag |= MODEL_CLIP_OFF;
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    calcParts();

    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.01f;
    speed.y += 0.02f * 5.0f;
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        setPiece(i, speed, rotSpeed);
    }
}
