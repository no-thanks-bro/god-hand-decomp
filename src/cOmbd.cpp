#include <new>
#include "cOmbd.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "espSys.h"
#include "objId.h"
#include "rnd.h"
#include "turn.h"

static void (cOmbd::*R0_func[])() = {
    &cOmbd::R0_move,
    &cOmbd::R0_die
};

cOmbd::cOmbd() {
    m_IsStarted = false;
    m_pDamageGive = 0;
}

cOmbd::~cOmbd() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOmbd::Initialize() {
    cOmBase::Initialize();

    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_ALL, this);
    if (m_pDamageGive) {
        m_pDamageGive->AddDamageCollSphere(ZeroMat, cVec(0.0f, 0.0f, 0.0f), 2.5f);
        m_pDamageGive->m_DamageNo = DAMAGE_NO_BOMB2;
        m_pDamageGive->m_Damage = 20;
        m_pDamageGive->SetDamageCollActive(false);
        bitOn(m_pDamageGive->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
    }
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollSphere(m_Mtx, cVec(0.0f, 0.0f, 3.0f), 1.5f);
        m_pDamageTake->SetDamageCollActive(false);
    }
    bitOff(m_OmFlag, OM_FLAG_ACTIVE);
    return 1;
}

void cOmbd::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOmbd::R0_move() {
    switch (m_Rno1) {
    case MOVE_INIT:
        SetEffect(eEffDataType_Core, eEffId_13, this, 0, 0, EFF_OWNER_SAME);
        m_StartPos = *m_pPos;
        if (m_IsStarted) {
            m_Timer = 180;
        } else {
            m_IsStarted = true;
            m_Timer = 90;
        }
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case MOVE_WAIT:
        if (m_Timer <= 0) {
            if (bitTest(m_OmFlag, OM_FLAG_ACTIVE)) {
                m_SeId = (eSndId)Snd.SeCall(SE_BLK_ROOM, 26, *this, 0, 0, 0, 0);
                cVec target(0.0f, 0.0f, 4.0f);
                VecRotY(target, target, Getplayer()->m_Rot.y);
                target += *Getplayer()->m_pPos;
                target.x += fRand1_1() * 8.0f;
                target.z += fRand1_1() * 8.0f;
                m_Rot.y += getTurnAng(*m_pPos, m_Rot.y, target);
                calcParabolaVector(m_Speed, *m_pPos, target, 1.0f, -0.01f);
                if (m_pDamageTake) {
                    m_pDamageTake->SetDamageCollActive(true);
                }
                m_Timer = 15;
                m_Rno1 = MOVE_FLY;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        } else {
            m_Timer--;
        }
        break;
    case MOVE_FLY: {
        if (checkDamage(m_pDamageTake) == 1) {
            m_Speed = m_BreakSpeed * 0.08f;
            m_Speed.y += 0.01f * 10.0f;
            m_pDamageTake->SetDamageCollActive(false);
        }
        f32 rate = g_EmManage.GetSpeedRate();
        *m_pPos += m_Speed * rate;
        m_Speed.y += rate * -0.01f;
        if (m_Timer <= 0) {
            cVec hit;
            int isHit;
            if (ChkLine(m_PosOld, *m_pPos, &hit, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
                isHit = 1;
            } else {
                isHit = 0;
            }
            if (Getplayer()->m_pPos->y - 10.0f > m_pPos->y) {
                hit = *m_pPos;
                isHit = 1;
            }
            if (isHit == 1) {
                Snd.SeStop(m_SeId);
                KillEffect(this, 0, eEspEraseMode_Both);
                if (m_pDamageGive) {
                    m_pDamageGive->SetDamageCollOffset(hit);
                    m_pDamageGive->SetDamageCollActive(true);
                }
                Snd.SeCall(SE_BLK_CORE, SE_NO_CRASH, *getPos(), 0, 0);
                Snd.SeCall(SE_BLK_ROOM, 23, *getPos(), 0, 0);
                SetEffectPos(eEffDataType_Core, eEffId_14, 0, hit, 1.0f, -1);
                if (m_pDamageTake) {
                    m_pDamageTake->SetDamageCollActive(false);
                }
                *m_pPos = m_StartPos;
                m_Rno1 = MOVE_EXPLODE;
                m_Rno2 = 0;
                m_Rno3 = 0;
                m_Timer = 2;
            }
        } else {
            m_Timer--;
        }
        break;
    }
    case MOVE_EXPLODE:
        if (m_Timer <= 0) {
            m_Rno1 = MOVE_INIT;
            m_Rno2 = 0;
            m_Rno3 = 0;
            if (m_pDamageGive) {
                m_pDamageGive->SetDamageCollActive(false);
            }
        }
        m_Timer--;
        break;
    }
}

void cOmbd::R0_die() {
    dieCommon();
}
