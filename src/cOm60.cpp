#include <new>
#include "cOm60.h"
#include "cCollisionScroll.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cParts.h"
#include "capVu0.h"
#include "espSys.h"
#include "turn.h"

static void (cOm60::*R0_func[])() = {
    &cOm60::R0_move,
    &cOm60::R0_damage,
    &cOm60::R0_break,
    &cOm60::R0_die
};

cOm60::cOm60() {
}

cOm60::~cOm60() {
    if (m_SeId) {
        Snd.SeStop(m_SeId);
        m_SeId = SND_ID_0;
    }
    if (g_DmgManage.ReleaseDamageGive(m_pDamage[0])) {
        m_pDamage[0] = 0;
        m_DamageCollNo[0] = -1;
    }
    if (g_DmgManage.ReleaseDamageGive(m_pDamage[1])) {
        m_pDamage[1] = 0;
        m_DamageCollNo[1] = -1;
    }
    KillEffect(this, EFFECT_FUSE, eEspEraseMode_Both);
}

int cOm60::Initialize() {
    cOmBase::Initialize();
    m_pParent = 0;
    m_ParentParts = 0;
    m_Time = OM60_BURN_TIME;
    m_pDamage[0] = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    m_DamageCollNo[0] = m_pDamage[0]->AddDamageCollSphere(getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 3.0f);
    m_pDamage[0]->SetDamageCollActive(false);
    m_pDamage[1] = g_DmgManage.CreateDamageGive(DMG_KIND_ENEMY, this);
    m_DamageCollNo[1] = m_pDamage[1]->AddDamageCollSphere(getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 3.0f);
    m_pDamage[1]->SetDamageCollActive(false);
    m_RotSpeed.x = 0.0f;
    m_RotSpeed.y = 0.0f;
    m_RotSpeed.z = 0.0f;
    if (m_Id == OBJ_ID_OM60) {
        m_Scale.x = 2.0f;
        m_Scale.y = 2.0f;
        m_Scale.z = 2.0f;
    }
    m_SeId = SND_ID_0;
    m_IsFuse = 0;
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    return 1;
}

void cOm60::Move() {
    if (moveBegin()) {
        if (!g_DmgManage.CkHitStop()) {
            clearDamage();
            m_MotionSpeed = g_EmManage.GetSpeedRate();
            (this->*R0_func[m_Rno0])();
            moveFuse();
            moveParent();
            moveEnd();
        }
    }
}

void cOm60::R0_move() {
    m_RaderMark = 2;
    f32 rate = g_EmManage.GetSpeedRate();
    if (m_Time > 0.0f && !m_pParent) {
        if (!g_EmManage.CkPlCatched() && g_EmManage.m_SlotWait <= 0) {
            m_Time -= rate;
        }
        cVec old(*m_pPos);
        cVec hit;
        cVec normal;
        cVec from;
        cVec to;
        *m_pPos += m_Speed * rate;
        m_Speed.y -= 0.026f * rate;
        if (m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z > 0.000025f) {
            m_Rot += m_RotSpeed * rate;
        } else {
            m_Rot *= 1.0f - 0.1f * rate;
        }
        Adjust_theta_vec(m_Rot);
        from = *m_pPos;
        to = *m_pPos;
        from.y = old.y;
        to.y -= 10.5f;
        if (ChkLine(from, to, &hit, &normal, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
            f32 ground = hit.y + 0.2f;
            if (m_pPos->y < ground) {
                m_pPos->y = ground;
                if (absF(m_Speed.y) < 0.104f) {
                    m_Speed.x = 0.0f;
                    m_Speed.z = 0.0f;
                    m_Speed.y = 0.0f;
                } else {
                    m_Speed.x *= 0.4f;
                    m_Speed.z *= 0.4f;
                    m_Speed.y *= -0.5f;
                    m_RotSpeed *= 0.8f;
                    if (!m_IsBounceSe) {
                        m_IsBounceSe = 1;
                        Snd.SeCall(SE_BLK_CORE, 280, *this, 0, 0, 0, 0);
                    }
                }
            }
        }
        from = old;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, &normal, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_FLY, 0, 0, 0, 0, 0, 0, true) == 1) {
            cMatrix mtx;
            calcReflectMtx(mtx, normal);
            m_Speed *= mtx;
            m_RotSpeed *= 0.8f;
        }
        g_EmManage.setOutOfViewMark(*m_pPos);
        g_EmManage.SetDangerPos(*m_pPos, 2);
    }
    if (m_Time <= 0.0f) {
        Snd.SeStop(m_SeId);
        m_SeId = SND_ID_0;
        Snd.SeCall(SE_BLK_CORE, SE_NO_BOMB, *this, 0, 0, 0, 0);
        SetEffectPos(eEffDataType_Em00, eEffId_6, 0, *m_pPos, 1.0f, -1);
        setDamage();
        KillEffect(this, EFFECT_FUSE, eEspEraseMode_Both);
        m_Rno0 = R0_DIE;
    }
}

void cOm60::R0_damage() {
}

void cOm60::R0_break() {
}

void cOm60::R0_die() {
    m_RaderMark = -1;
    dieCommon();
}

void cOm60::setParent(cObj *pParent, int parts, const cVec &pos, const cVec &rot) {
    m_pParent = pParent;
    m_ParentParts = parts;
    m_ParentPos = pos;
    m_ParentRot = rot;
}

int cOm60::ckParent() {
    return m_pParent != 0;
}

void cOm60::moveParent() {
    if (m_pParent) {
        cParts *pParts = m_pParent->getParts(m_ParentParts);
        *m_pPos = m_ParentPos;
        *m_pPos *= pParts->m_Mtx;
        m_Color.w = m_pParent->m_Color.w;
        if (m_pParent->m_ModelFlag & MODEL_FADE) {
            m_ModelFlag |= MODEL_FADE;
        } else {
            m_ModelFlag &= ~MODEL_FADE;
        }
        startFuse();
    }
}

void cOm60::setThrow(const cVec &speed, f32 time) {
    m_pParent = 0;
    m_Speed = speed;
    if (time > 0.0f) {
        m_Time = time;
    }
    m_Rot.y = capVu0Atan2(speed.x, speed.z);
    m_RotSpeed.x = PI / 6.0f;
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_IsBounceSe = 0;
    startFuse();
}

void cOm60::clearDamage() {
    m_pDamage[0]->m_DamageNo = 0;
    m_pDamage[0]->m_Damage = 0;
    m_pDamage[0]->SetDamageCollActive(false);
    m_pDamage[1]->m_DamageNo = 0;
    m_pDamage[1]->m_Damage = 0;
    m_pDamage[1]->SetDamageCollActive(false);
}

void cOm60::setDamage() {
    m_pDamage[0]->m_DamageNo = DAMAGE_NO_OBJ_BOMB;
    m_pDamage[0]->m_Damage = 50;
    m_pDamage[0]->SetDamageCollActive(true);
    m_pDamage[1]->m_DamageNo = DAMAGE_NO_BOMB1;
    m_pDamage[1]->m_Damage = 50;
    m_pDamage[1]->SetDamageCollActive(true);
}

void cOm60::setBounceSe(eSeBlk blk, s16 no) {
    field_0x660 = blk;
    field_0x664 = no;
    m_IsBounceSe = 0;
}

/* the fuse of cOm64 bends while it burns down */
void cOm60::moveFuse() {
    if (m_Id == OBJ_ID_OM64) {
        cParts *pParts = getParts(1);
        if (pParts) {
            f32 rate = m_Time * (1.0f / OM60_BURN_TIME);
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            if (rate < 0.0f) {
                rate = 0.0f;
            }
            pParts->m_Rot.z = (1.0f - rate) * (PI / 2.0f);
        }
    }
}

void cOm60::calcReflectMtx(cMatrix &mtx, const cVec &normal) {
    f32 xy = -2.0f * normal.x * normal.y;
    f32 zx = -2.0f * normal.x * normal.z;
    f32 yz = -2.0f * normal.y * normal.z;
    mtx.m[0][0] = 1.0f - 2.0f * normal.x * normal.x;
    mtx.m[1][0] = xy;
    mtx.m[2][0] = zx;
    mtx.m[3][0] = 0.0f;
    mtx.m[0][1] = xy;
    mtx.m[1][1] = 1.0f - 2.0f * normal.y * normal.y;
    mtx.m[2][1] = yz;
    mtx.m[3][1] = 0.0f;
    mtx.m[0][2] = zx;
    mtx.m[1][2] = yz;
    mtx.m[2][2] = 1.0f - 2.0f * normal.z * normal.z;
    mtx.m[3][2] = 0.0f;
    mtx.m[0][3] = 0.0f;
    mtx.m[1][3] = 0.0f;
    mtx.m[2][3] = 0.0f;
    mtx.m[3][3] = 0.0f;
}

int cOm60::ckTime() {
    f32 rate = g_EmManage.GetSpeedRate();
    if (m_Time > 0.0f) {
        m_Time -= rate;
    }
    return m_Time <= 0.0f;
}
