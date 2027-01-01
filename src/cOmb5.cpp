#include <new>
#include "cOmb5.h"
#include "cOmb6.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "dbObj.h"
#include "espSys.h"
#include "rnd.h"

static void (cOmb5::*R0_func[])() = {
    &cOmb5::R0_wait,
    &cOmb5::R0_break,
    &cOmb5::R0_die
};

cOmb5::cOmb5() {
    m_pShot1 = 0;
    m_pShot0 = 0;
    m_pDamageTake = 0;
}

cOmb5::~cOmb5() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pShot0) {
        m_pShot0->m_Rno0 = cOmb6::R0_DIE;
    }
    if (m_pShot1) {
        m_pShot1->m_Rno0 = cOmb6::R0_DIE;
    }
}

int cOmb5::Initialize() {
    cOmBase::Initialize();

    m_pShot0 = (cOmb6 *)CreateObj(OBJ_ID_OMB6, OBJ_ID_NONE);
    m_pShot1 = (cOmb6 *)CreateObj(OBJ_ID_OMB6, OBJ_ID_NONE);
    if (m_pShot0) {
        m_pShot0->Initialize();
        bitOff(m_pShot0->m_ShotFlag, cOmb6::SHOT_FLAG_HIDE);
    }
    if (m_pShot1) {
        m_pShot1->Initialize();
        bitOff(m_pShot1->m_ShotFlag, cOmb6::SHOT_FLAG_HIDE);
    }

    cVec size(1.0f, 2.0f, 1.0f);
    {
        cVec box(size.x, size.y, size.z);
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            m_pDamageTake->SetDamageCollActive(true);
        }
    }
    initHp(10);
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    bitOff(m_OmFlag, OM_FLAG_ACTIVE);
    bitOn(m_OmFlag, 7);
    return 1;
}

void cOmb5::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        calcParts();
        calcWorldParts();
        moveEnd();
    }
}

void cOmb5::R0_wait() {
    if (checkDamage(m_pDamageTake) == 1) {
        if (m_Hp <= 0) {
            m_Rno0 = R0_BREAK;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            bitOn(m_OmStat, OM_STAT_BREAK);
            return;
        }
        Snd.SeCall(SE_BLK_2, 140, *this, 0, 0, 0, 0);
    }

    cVec pos;
    switch (m_Rno1) {
    case WAIT_OFF:
        if (m_Rno3 == 0) {
            cVec ofs[] = {
                cVec(-0.17f, 1.48261f, 0.0f),
                cVec(0.17f, 1.48261f, 0.0f)
            };
            if (m_pShot0) {
                pos = ofs[0] + cVec(m_Mtx.m[3][0], m_Mtx.m[3][1], m_Mtx.m[3][2]);
                pos.z += 0.5f;
                m_pShot0->setRot(m_Rot);
                m_pShot0->setStartPos(pos);
            }
            if (m_pShot1) {
                pos = ofs[1] + cVec(m_Mtx.m[3][0], m_Mtx.m[3][1], m_Mtx.m[3][2]);
                pos.z += 0.5f;
                m_pShot1->setRot(m_Rot);
                m_pShot1->setStartPos(pos);
            }
            m_Rno3 = 1;
        }
        if (bitTest(m_OmFlag, OM_FLAG_ACTIVE)) {
            m_Rno1++;
        }
        break;
    case WAIT_START:
        if (m_pShot0) {
            bitOn(m_pShot0->m_OmFlag, OM_FLAG_ACTIVE);
        }
        if (m_pShot1) {
            bitOn(m_pShot1->m_OmFlag, OM_FLAG_ACTIVE);
        }
        m_Rno1++;
    case WAIT_ON:
        if (!bitTest(m_OmFlag, OM_FLAG_ACTIVE)) {
            if (m_pShot0) {
                bitOff(m_pShot0->m_OmFlag, OM_FLAG_ACTIVE);
            }
            if (m_pShot1) {
                bitOff(m_pShot1->m_OmFlag, OM_FLAG_ACTIVE);
            }
            m_Rno1 = WAIT_OFF;
        }
        break;
    }
}

void cOmb5::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        if (m_pShot0) {
            bitOn(m_pShot0->m_ShotFlag, cOmb6::SHOT_FLAG_HIDE);
            bitOff(m_pShot0->m_OmFlag, OM_FLAG_ACTIVE);
        }
        if (m_pShot1) {
            bitOn(m_pShot1->m_ShotFlag, cOmb6::SHOT_FLAG_HIDE);
            bitOff(m_pShot1->m_OmFlag, OM_FLAG_ACTIVE);
        }
        cVec pos;
        pos = *getPos();
        SetEffectPos(eEffDataType_Core, eEffId_11, 0, pos, 1.0f, -1);
        Snd.SeCall(SE_BLK_2, 135, *this, 0, 0, 0, 0);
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
        m_Piece[i].move();
    }
}

void cOmb5::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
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

void cOmb5::setAllPiece() {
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

void cOmb5::R0_die() {
    dieCommon();
}

void cOmb5::setActive(bool on) {
    if (on) {
        bitOn(m_OmFlag, OM_FLAG_ACTIVE);
    } else {
        bitOff(m_OmFlag, OM_FLAG_ACTIVE);
    }
}
