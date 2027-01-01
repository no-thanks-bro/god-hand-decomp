#include <new>
#include "cOmThrow.h"
#include "bit.h"
#include "capVu0.h"
#include "cCollisionScroll.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cSnd.h"
#include "espSys.h"
#include "fpu.h"
#include "motion.h"
#include "objId.h"
#include "pl00.h"
#include "rnd.h"

static void (cOmThrow::*R1_func[])() = {
    &cOmThrow::R1_carry,
    &cOmThrow::R1_throw,
    &cOmThrow::R1_fall,
    &cOmThrow::R1_discard
};

/* how far the model moves in the hands: two kinds of objects */
static f32 CarryOfsX = -0.1f;
static f32 CarryOfsY = 0.1f;
static f32 CarryOfsZ = 0.2f;
static f32 CarryOfs2X = 0.0f;
static f32 CarryOfs2Y = -0.07f;
static f32 CarryOfs2Z = 0.1f;

cOmThrow::cOmThrow() { bitOn(m_OmStat, OM_STAT_CARRY); }

cOmThrow::~cOmThrow() {}

int cOmThrow::Initialize() {
    setRno(this, R0_MOVE, R1_CARRY, 0, 0);
    bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    return 1;
}

void cOmThrow::Move() {
    if (moveBegin()) {
        if (m_pDamageGive) {
            m_pDamageGive->setDamageNo(0);
            m_pDamageGive->m_Damage = 0;
            m_pDamageGive->SetDamageCollActive(false);
        }
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOmThrow::R0_move
        };
        (this->*R0_func[m_Rno0])();
        calcParts();
        m_PosOld = *m_pPos;
        m_RotOld = m_Rot;
    }
}

void cOmThrow::R0_move() { (this->*R1_func[m_Rno1])(); }

void cOmThrow::R1_carry() {
    cParts *pRoot = getParts(0);
    if (m_pParent) {
        *m_pPos = *m_pParent->m_pPos;
        m_Rot = m_pParent->m_Rot;
        m_MotionSpeed = m_pParent->m_MotionSpeed;
        SetMotionStep(this, m_MotionSpeed);
        moveMotion(this);
        if (pRoot) {
            switch (m_Id) {
            case OBJ_ID_OM0A:
            case OBJ_ID_OM25:
            case OBJ_ID_OM3F:
            case OBJ_ID_OL11:
            case OBJ_ID_OL1A:
                (*pRoot->m_pLocalPos)[0] += CarryOfsX * m_CarryRate;
                (*pRoot->m_pLocalPos)[1] += CarryOfsY * m_CarryRate;
                (*pRoot->m_pLocalPos)[2] += CarryOfsZ * m_CarryRate;
                break;
            case OBJ_ID_OM01:
            case OBJ_ID_OM0B:
            case OBJ_ID_OM0C:
            case OBJ_ID_OM32:
            case OBJ_ID_OL10:
            case OBJ_ID_OL19:
            case OBJ_ID_OL1F:
            case OBJ_ID_OL2E:
                (*pRoot->m_pLocalPos)[0] += CarryOfs2X * m_CarryRate;
                (*pRoot->m_pLocalPos)[1] += CarryOfs2Y * m_CarryRate;
                (*pRoot->m_pLocalPos)[2] += CarryOfs2Z * m_CarryRate;
                break;
            }
            m_CarryRate += 0.05f;
            if (m_CarryRate > 1.0f) {
                m_CarryRate = 1.0f;
            }
        }
    }
}

void cOmThrow::R1_throw() {
    pl00 *pl = (pl00 *)Getplayer();
    f32 rate = g_EmManage.GetSpeedRate();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cParts *pRoot = getParts(0);
    bool isHit = false;
    if (m_pDamageGive) {
        isHit = m_pDamageGive->m_pHitObj != 0;
    }
    switch (m_Rno2) {
    case 0:
        m_Rot.x = -capVu0Atan2(m_ThrowSpeed.y, fpuSqrt(m_ThrowSpeed.x * m_ThrowSpeed.x + m_ThrowSpeed.z * m_ThrowSpeed.z));
        m_Rot.y = capVu0Atan2(m_ThrowSpeed.x, m_ThrowSpeed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 90.0f;
        m_StraightTime = 10.0f;
        m_Rno2++;
    case 1:
        if (pRoot) {
            pRoot->m_Rot.x += rate * RAD(50.0f);
        }
        *m_pPos += m_ThrowSpeed * rate;
        if (m_StraightTime > 0.0f) {
            m_StraightTime -= rate;
        } else {
            m_ThrowSpeed.y -= rate * 0.013f;
        }
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            cVec dir;
            dir = m_ThrowSpeed * -1.0f;
            dir = dir.normalize();
            dir *= 0.3f;
            *m_pPos = hit + dir;
            endThrow();
            break;
        }
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 1.0f);
        m_pDamageGive->SetDamageCollActive(true);
        if (m_Id != OBJ_ID_OM10) {
            m_pDamageGive->setDamageNo(DAMAGE_NO_THROWN);
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 30.0f);
        } else {
            m_pDamageGive->setDamageNo(DAMAGE_NO_OBJ_BOMB);
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 80.0f);
        }
        m_pDamageGive->clearHandOn();
        m_pDamageGive->SetDmgGiveHitVec(m_ThrowSpeed);
        if (isHit) {
            if (m_LifeTime > 2.0f) {
                m_LifeTime = 2.0f;
            }
        }
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            endThrow();
        }
        ckWaterSplash();
        break;
    }
}

void cOmThrow::R1_fall() {
    f32 rate = g_EmManage.GetSpeedRate();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cParts *pRoot = getParts(0);
    switch (m_Rno2) {
    case 0:
        m_Rot.x = -capVu0Atan2(m_ThrowSpeed.y, fpuSqrt(m_ThrowSpeed.x * m_ThrowSpeed.x + m_ThrowSpeed.z * m_ThrowSpeed.z));
        m_Rot.y = capVu0Atan2(m_ThrowSpeed.x, m_ThrowSpeed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 90.0f;
        m_Rno2++;
    case 1:
        if (pRoot) {
            pRoot->m_Rot.x += rate * RAD(50.0f);
        }
        *m_pPos += m_ThrowSpeed * rate;
        m_ThrowSpeed.y -= rate * 0.013f;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            m_pPos->y += 0.3f;
            endThrow();
            break;
        }
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            endThrow();
        }
        ckWaterSplash();
        break;
    }
}

void cOmThrow::R1_discard() {
    f32 rate = g_EmManage.GetSpeedRate();
    cParts *pRoot = getParts(0);
    switch (m_Rno2) {
    case 0:
        m_Rot.x = -capVu0Atan2(m_ThrowSpeed.y, fpuSqrt(m_ThrowSpeed.x * m_ThrowSpeed.x + m_ThrowSpeed.z * m_ThrowSpeed.z));
        m_Rot.y = capVu0Atan2(m_ThrowSpeed.x, m_ThrowSpeed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 15.0f;
        m_Rno2++;
    case 1:
        if (pRoot) {
            pRoot->m_Rot.x += rate * RAD(50.0f);
        }
        *m_pPos += m_ThrowSpeed * rate;
        m_ThrowSpeed.y -= rate * 0.013f;
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            endThrow();
            dieCommon();
        }
        break;
    }
}

void cOmThrow::SetParent(cGameObj *pParent) {
    setCarry();
    g_CollScr.SetCollEnable(m_ScrName, false);
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    m_DamageCollNo = m_pDamageGive->AddDamageCollSphere(getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.5f);
    m_pDamageGive->SetDamageCollActive(false);
    m_pParent = pParent;
    setRno(this, R0_MOVE, R1_CARRY, 0, 0);
    cParts *pRoot = getParts(0);
    if (pRoot) {
        m_CarryPos = *pRoot->m_pLocalPos;
        m_CarryRate = 0.0f;
        m_IsSplash = 0;
    }
}

void cOmThrow::SetThrow(const cVec &speed) {
    setRno(this, R0_MOVE, R1_THROW, 0, 0);
    m_ThrowSpeed = speed;
    m_pParent = 0;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        *pRoot->m_pLocalPos = m_CarryPos;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = fRand1_1() * (PI / 6.0f) + PI / 6.0f;
        m_IsSplash = 0;
    }
}

void cOmThrow::SetFall() {
    setRno(this, R0_MOVE, R1_FALL, 0, 0);
    m_ThrowSpeed.x = 0.0f;
    m_ThrowSpeed.y = 0.065f;
    m_ThrowSpeed.z = 0.0f;
    m_pParent = 0;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        *pRoot->m_pLocalPos = m_CarryPos;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
    }
}

void cOmThrow::SetDiscard() {
    setRno(this, R0_MOVE, R1_DISCARD, 0, 0);
    m_ThrowSpeed.x = 0.0f;
    m_ThrowSpeed.y = 0.065f;
    m_ThrowSpeed.z = 0.0f;
    m_pParent = 0;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        *pRoot->m_pLocalPos = m_CarryPos;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
    }
}

void cOmThrow::endThrow() {
    if (m_pDamageGive) {
        if (g_DmgManage.ReleaseDamageGive(m_pDamageGive)) {
            m_pDamageGive = 0;
            m_DamageCollNo = -1;
        }
    }
    if (m_IsSplash) {
        dieCommon();
    } else {
        setBreak();
    }
}

void cOmThrow::ckWaterSplash() {
    if (!m_IsSplash) {
        cVec hit;
        AK_HIT_INFO *pInfo;
        if (ChkLine(m_PosOld, *m_pPos, &hit, 0, AK_HIT_INFO::KIND_ANY, 0, &pInfo, 1, 0, 0, 0, 0, true)) {
            if (pInfo->m_Flag & AK_HIT_INFO::FLAG_WATER) {
                SetEffectPos(eEffDataType_Core, eEffId_55, 0, hit, 1.0f, -1);
                Snd.SeCall(SE_BLK_ROOM, SE_ROOM_SPLASH, *m_pPos, 0, 0);
                m_IsSplash = 1;
            }
        }
    }
}
