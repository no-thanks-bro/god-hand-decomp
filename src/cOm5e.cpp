#include <new>
#include "cOm5e.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "espSys.h"
#include "math.h"

static void (cOm5e::*R0_func[])() = {
    &cOm5e::R0_wait,
    &cOm5e::R0_stop,
    &cOm5e::R0_die
};

static void (cOm5e::*R1_func[])() = {
    &cOm5e::R1_stay,
    &cOm5e::R1_hit
};

cOm5e::cOm5e() {
}

cOm5e::~cOm5e() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOm5e::Initialize() {
    cOmBase::Initialize();
    cVec ofs(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
    if (m_pDamageTake) {
        m_pDamageTake->AddDamageCollSphere(getParts(0)->m_Mtx, ofs, 1.5f);
        bitOn(m_pDamageTake->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
    }
    initHp(1000);
    g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_1, 0.3f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 1.5f, 0.0f), 1.5f);
    m_EffTimer = 0;
    m_IsAir = 0;
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    return 1;
}

void cOm5e::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        g_CollSolidManage.ChkHit(this);
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm5e::moveSlide() {
    cVec speed(m_Speed);
    speed.y = 0.0f;
    if (sqrtf(speed.magnitudeSq()) < 0.03f) {
        m_IsMove = 0;
    }
    if (m_IsMove == 1 || m_IsAir == 1) {
        *m_pPos += m_Speed;
        f32 rate = 0.7f;
        if (m_IsAir == 1) {
            rate = 0.95f;
        }
        m_Speed *= rate;
    }
    m_Speed.y += -0.02f;
    {
        cVec pos;
        if (ChkCollScrWall(*this, 2.2f, &pos, 0, 0, 0, 0)) {
            m_pPos->x = pos.x;
            m_pPos->z = pos.z;
        }
    }
    {
        cVec pos;
        if (ChkCollScrGround(*this, 10.0f, &pos, 0, 0)) {
            if (m_IsAir == 1) {
                if (m_pPos->y < pos.y) {
                    m_IsAir = 0;
                    m_Speed.x *= 0.5f;
                    m_Speed.z *= 0.5f;
                    m_EffTimer = 0;
                    if (m_pDamageTake) {
                        m_pDamageTake->SetDamageCollActive(true);
                    }
                    Snd.SeCall(SE_BLK_ROOM, 145, -1, -1, 0, 0);
                    Snd.SeCall(SE_BLK_ROOM, 146, -1, -1, 0, 0);
                }
            } else {
                m_pPos->y = pos.y - 0.0f;
            }
        }
    }
    if (m_IsAir == 0 && m_IsMove == 1) {
        m_pPos->y += (u32)(Sys.m_FrameNo & 1) * 0.01f; /* it shakes */
        if (m_EffTimer > 0) {
            m_EffTimer--;
        } else {
            SetEffect(eEffDataType_Room, eEffId_1, this, 0, -1, EFF_OWNER_SAME);
            m_EffTimer = 10;
        }
    }
}

void cOm5e::R0_wait() {
    if (checkDamage(m_pDamageTake) == 1) {
        setHp(1000);
        m_MutekiTime = 5.0f;
        Snd.SeCall(SE_BLK_ROOM, 45, *this, 0, 0, 0, 0);
        m_Rno1 = R1_HIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    (this->*R1_func[m_Rno1])();
    moveSlide();
    setPickUpButton(2.5f);
}

void cOm5e::R1_stay() {
}

void cOm5e::R1_hit() {
    switch (m_Rno2) {
    case 0: {
        m_Speed = m_BreakSpeed;
        m_Speed *= 0.08f;
        bool isAir = bitTest(m_DamageFlag, 2);
        if (isAir == true) {
            m_Speed.y = sqrtf(m_Speed.magnitudeSq()) * 0.1f;
            m_Speed.x *= 0.1f;
            m_Speed.z *= 0.1f;
            m_IsAir = isAir;
            if (m_pDamageTake) {
                m_pDamageTake->SetDamageCollActive(false);
            }
        }
        m_EffTimer = 0;
        m_IsMove = 1;
        Snd.SeCall(SE_BLK_ROOM, 48, *this, 0, 0, 0, 0);
        m_Rno2 = 1;
        m_Rno3 = 0;
    }
    case 1:
        m_Rno1 = R1_STAY;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
}

void cOm5e::R0_stop() {
}

void cOm5e::R0_die() {
    dieCommon();
}

void cOm5e::setStop() {
    setRno(this, R0_STOP, 0, 0, 0);
}
