#include <new>
#include "cOmb6.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cSnd.h"
#include "espSys.h"
#include "mtx.h"

static void (cOmb6::*R0_func[])() = {
    &cOmb6::R0_move,
    &cOmb6::R0_die
};

cOmb6::cOmb6() {
    m_pDamageGive = 0;
    m_pDamageTake = 0;
}

cOmb6::~cOmb6() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOmb6::Initialize() {
    cOmBase::Initialize();

    cVec ofs[] = {
        cVec(0.0f, 0.0f, 0.5f),
        cVec(0.0f, 0.0f, 0.0f),
        cVec(0.0f, 0.0f, -0.5f)
    };
    cVec dir(0.0f, 0.0f, 1.0f);
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_OBJECT, this);
    if (m_pDamageGive) {
        m_pDamageGive->AddDamageCollSphere(m_Mtx, ofs[0], 0.25f);
        m_pDamageGive->AddDamageCollSphere(m_Mtx, ofs[1], 0.25f);
        m_pDamageGive->AddDamageCollSphere(m_Mtx, ofs[2], 0.25f);
        m_pDamageGive->SetDamageCollActive(false);
        bitOn(m_pDamageGive->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        m_pDamageGive->m_DamageNo = DAMAGE_NO_PL_DOWN1;
        m_pDamageGive->m_Damage = 20;
        m_pDamageGive->setHandOn(0, 240);
        m_pDamageGive->m_HitVec = dir;
    }
    bitOff(m_OmFlag, OM_FLAG_ACTIVE);
    return 1;
}

void cOmb6::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOmb6::R0_move() {
    if (!(m_ShotFlag & (1 << SHOT_FLAG_HIDE))) {
        m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
    }
    switch (m_Rno1) {
    case MOVE_INIT:
        *m_pPos = m_StartPos;
        m_Timer = 40;
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case MOVE_WAIT:
        if (!bitTest(m_OmFlag, OM_FLAG_ACTIVE)) {
            if (m_ShotFlag & (1 << SHOT_FLAG_HIDE)) {
                m_ModelFlag |= MODEL_NO_CLIP_OUT;
            }
            break;
        }
        if (m_Timer <= 0) {
            SetEffectPos(eEffDataType_Room, eEffId_1, 0, m_StartPos, 1.0f, -1);
            SetEffect(eEffDataType_Room, eEffId_2, this, 0, 1, EFF_OWNER_SAME);
            m_Speed.set(0.0f, 0.0f, 1.0f, 1.0f);
            cMatrix mtx;
            MtxInitRotVec(mtx, m_Rot, 0);
            m_Speed *= mtx;
            if (m_pDamageGive) {
                m_pDamageGive->SetDamageCollActive(true);
                m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            }
            Snd.SeCall(SE_BLK_ROOM, 70, *this, 0, 0, 0, 0);
            m_Timer = 90;
            m_Rno1 = MOVE_FLY;
            m_Rno2 = 0;
            m_Rno3 = 0;
        } else {
            m_Timer--;
        }
        break;
    case MOVE_FLY: {
        f32 rate = g_EmManage.GetSpeedRate();
        *m_pPos += m_Speed * rate;
        if (--m_Timer >= 0) {
            cVec hit;
            bool isHit = false;
            bool isWall = false;
            if (ChkLine(m_PosOld, *m_pPos, &hit, 0, AK_HIT_INFO::KIND_ANY, 0, 0, 0, 0, 0, 0, 0, true)) {
                isHit = true;
                isWall = true;
            }
            if (m_pDamageGive && m_pDamageGive->m_pHitObj) {
                isHit = true;
                hit = *m_pDamageGive->m_pHitObj->m_pPos;
                hit.y = m_pPos->y;
            }
            if (isHit == true) {
                KillEffect(this, 1, eEspEraseMode_Both);
                if (isWall) {
                    SetEffectPos(eEffDataType_Room, eEffId_3, 0, hit, 1.0f, -1);
                }
                if (m_pDamageGive) {
                    m_pDamageGive->SetDamageCollActive(false);
                }
                if (m_pDamageTake) {
                    m_pDamageTake->SetDamageCollActive(false);
                }
                m_Rno1 = MOVE_HIT;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        } else {
            m_Rno1 = MOVE_MISS;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    case MOVE_MISS:
        m_Rno1 = MOVE_INIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
        KillEffect(this, 1, eEspEraseMode_Both);
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollActive(false);
        }
        break;
    case MOVE_HIT:
        m_ModelFlag |= MODEL_NO_CLIP_OUT;
        if (--m_Timer < 0) {
            m_Rno1 = MOVE_INIT;
            m_Rno2 = 0;
            m_Rno3 = 0;
            m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
        }
        break;
    }
}

void cOmb6::R0_die() {
    dieCommon();
}
