#include <new>
#include "cOmb0.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cParts.h"
#include "capVu0.h"
#include "math.h"
#include "Quaternion.h"
#include "range.h"

#define RADIUS 1.75f /* of the ball */

static void (cOmb0::*R0_func[])() = {
    &cOmb0::R0_wait,
    &cOmb0::R0_die
};

static void (cOmb0::*R1_func[])() = {
    &cOmb0::R1_roll,
    &cOmb0::R1_open,
    &cOmb0::R1_stay
};

cOmb0::cOmb0() {
}

cOmb0::~cOmb0() {
}

int cOmb0::Initialize() {
    cOmBase::Initialize();
    m_pDamage = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
    if (m_pDamage) {
        m_pDamage->AddDamageCollSphere(getParts(0)->m_Mtx, cVec(*(const cVec *)V0001), 2.25f);
        bitOn(m_pDamage->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
    }
    initHp(1000);
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    m_SpeedMax = 1.8f;
    m_BounceRate = 0.0f;
    m_BrakeRate = 0.036f;
    m_IsColl = 0;
    m_Rno1 = R1_ROLL;
    setLayerDisplay(LAYER_CLOSED, true);
    setLayerDisplay(LAYER_OPEN, false);
    m_IsRollSe = 0;
    return 1;
}

void cOmb0::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOmb0::R0_wait() {
    (this->*R1_func[m_Rno1])();
}

void cOmb0::R1_roll() {
    f32 rate = g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
    if (m_pDamage && m_IsColl && checkDamage(m_pDamage) == 1) {
        setHp(1000);
        if (m_pDamage->getDamageNo() == DAMAGE_NO_RUN || m_pDamage->getDamageNo() == DAMAGE_NO_RUN_SIDE) {
            m_MutekiTime = 30.0f;
        } else {
            m_MutekiTime = 3.0f;
        }
        f32 damage = m_pDamage->m_Damage;
        if (damage < 30.0f) {
            Snd.SeCall(SE_BLK_ROOM, 110, *this, 0, 0, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_ROOM, 111, *this, 0, 0, 0, 0);
        }
        /* a strong blow counts more for each point */
        f32 power = 0.0f;
        power += limit2(damage - 0.0f, 0.0f, 10.0f) * 0.015f;
        power += limit2(damage - 10.0f, 0.0f, 10.0f) * 0.016f;
        power += limit2(damage - 20.0f, 0.0f, 10.0f) * 0.02f;
        power += limit2(damage - 30.0f, 0.0f, 30.0f) * 0.03f;
        power += limit2(damage - 60.0f, 0.0f, 440.0f) * 0.04f;
        cVec vec(m_pDamage->m_HitVec);
        m_Speed += vec * power;
    }
    {
        cVec hit;
        cVec normal;
        if (ChkLine(*m_pPos + cVec(0.0f, 1.0f, 0.0f), *m_pPos - cVec(0.0f, 0.01f, 0.0f), &hit, &normal,
                    AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true)) {
            m_pPos->y = hit.y - 0.0f;
            /* down the slope */
            cVec side(normal.cross(cVec(*(const cVec *)V0101)).normalize());
            cVec dir(side.cross(normal).normalize());
            dir *= maxF(cVec(0.0f, 1.0f, 0.0f).dot(normal), 0.0f) * -0.02f * 0.3f;
            m_Speed += dir * rate;
        } else {
            m_Speed.y += -0.02f * rate;
        }
    }
    if (m_Speed.magnitudeSq() > m_SpeedMax * m_SpeedMax) {
        m_Speed *= m_SpeedMax / sqrtf(m_Speed.magnitudeSq());
    }
    *m_pPos += m_Speed * rate;
    m_Speed -= m_Speed * m_BrakeRate * rate;
    cVec hit;
    if (ChkCollScrWall(*this, RADIUS, &hit, 0, 0, 0, 0)) {
        f32 speed = sqrtf(m_Speed.magnitudeSq());
        if (speed > 1.1920929e-7f) {
            cVec dir(m_Speed / speed);
            cVec ofs(dir * RADIUS * 2.0f);
            cVec normal;
            if (ChkLine(m_PosOld + cVec(0.0f, RADIUS, 0.0f), m_PosOld + ofs + cVec(0.0f, RADIUS, 0.0f), 0, &normal,
                        AK_HIT_INFO::KIND_WALL, 0, 0, 0, 0, 0, 0, 0, true)) {
                f32 dot = dir.dot(cVec(-normal.x, -normal.y, -normal.z));
                if (dot < capVu0Cos(PI / 6.0f)) {
                    dir = dir - normal * 2.0f * dot;
                    m_Speed = dir * speed * m_BounceRate;
                }
            }
        }
        m_pPos->x = hit.x;
        m_pPos->z = hit.z;
    }
    cVec move(*m_pPos - m_PosOld);
    f32 length = move.magnitudeXZ();
    Quaternion q;
    q.SetEulerXYZ(getParts(0)->m_Rot);
    move.y = 0.0f;
    cVec axis(move.normalize().cross(cVec(*(const cVec *)V0101)).normalize());
    q.AddRotationAxis(axis, -length / RADIUS);
    q.GetEulerXYZ(getParts(0)->m_Rot);
    if (m_IsRollSe) {
        if (m_Speed.magnitudeSq() < 0.1f * 0.1f) {
            Snd.SeFadeOut(m_RollSeId, 30);
            m_IsRollSe = 0;
        }
    } else {
        if (m_Speed.magnitudeSq() >= 0.1f * 0.1f) {
            m_RollSeId = (eSndId)Snd.SeCall(SE_BLK_ROOM, 113, *this, 0, 0, 0, 0);
            m_IsRollSe = 1;
        }
    }
    fadeNearCamera(0);
}

void cOmb0::R1_open() {
    cParts *pParts = getParts(2);
    f32 end = PI;
    pParts->m_Rot.x = end + (pParts->m_Rot.x - end) * 0.9f;
    if (pParts->m_Rot.x >= RAD(175.0f)) {
        pParts->m_Rot.x = PI;
        m_Rno1 = R1_STAY;
    }
}

void cOmb0::R1_stay() {
}

void cOmb0::SetCollision() {
    m_IsColl = 1;
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, RADIUS, 0.0f), RADIUS);
}

void cOmb0::ReleaseCollision() {
    m_IsColl = 0;
    g_CollSolidManage.ReleaseUnit(this);
}

void cOmb0::R0_die() {
    dieCommon();
}
