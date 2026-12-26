#include <new>
#include "include_asm.h"
#include "cOmWeapon.h"
#include "bit.h"
#include "capVu0.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEma2.h"
#include "cEmManage.h"
#include "cSnd.h"
#include "dbObj.h"
#include "espSys.h"
#include "fpu.h"
#include "math.h"
#include "motion.h"
#include "mtx.h"
#include "objId.h"
#include "pl00.h"
#include "rnd.h"
#include "turn.h"

static void (cOmWeapon::*R0_func[])() = {
    &cOmWeapon::R0_move,
    &cOmWeapon::R0_die
};

static void (cOmWeapon::*R1_func[])() = {
    &cOmWeapon::R1_fall,
    &cOmWeapon::R1_parent,
    &cOmWeapon::R1_motion,
    &cOmWeapon::R1_throw,
    &cOmWeapon::R1_boomerang,
    &cOmWeapon::R1_throwPL,
    &cOmWeapon::R1_actA,
    &cOmWeapon::R1_actB,
    &cOmWeapon::R1_loop,
    &cOmWeapon::R1_once,
    &cOmWeapon::R1_wing,
    &cOmWeapon::R1_break,
    &cOmWeapon::R1_orbit,
    &cOmWeapon::R1_shot,
    &cOmWeapon::R1_shotAbove,
    &cOmWeapon::R1_follow,
    &cOmWeapon::R1_drop,
    &cOmWeapon::R1_homing,
    &cOmWeapon::R1_homing2,
    &cOmWeapon::R1_fly,
    &cOmWeapon::R1_jump,
    &cOmWeapon::R1_vanish,
    &cOmWeapon::R1_appear,
    &cOmWeapon::R1_leave
};

cOmWeapon::cOmWeapon() {}

cOmWeapon::~cOmWeapon() {
    if (m_pDamageGive) {
        if (g_DmgManage.ReleaseDamageGive(m_pDamageGive)) {
            m_pDamageGive = 0;
            m_DamageCollNo = -1;
        }
    }
    KillEffect(this, 8, eEspEraseMode_2);
    if (m_Id == OBJ_ID_OMAE) {
        EspSys.effDataRelease((eEffDataType)0x206);
    }
    if (m_pSubWeapon) {
        m_pSubWeapon->dieCommon();
        m_pSubWeapon = 0;
    }
}

INCLUDE_ASM(Initialize__9cOmWeapon);

INCLUDE_ASM(Move__9cOmWeapon);

void cOmWeapon::R0_move() { (this->*R1_func[m_Rno1])(); }

INCLUDE_ASM(R1_fall__9cOmWeapon);

INCLUDE_ASM(R1_parent__9cOmWeapon);

INCLUDE_ASM(R1_motion__9cOmWeapon);

void cOmWeapon::R1_throw() {
    f32 rate = g_EmManage.GetSpeedRate();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    switch (m_Rno2) {
    case 0:
        if (m_Id == OBJ_ID_OM7E) {
            SetEffect((eEffDataType)0xBD, (eEffId)0x1F, this, 0, 8, (cObj *)-1);
        } else {
            SetEffect(eEffDataType_58, (eEffId)0x51, this, 0, 8, (cObj *)-1);
            SetEffect(eEffDataType_58, (eEffId)0x53, this, 0, 8, (cObj *)-1);
        }
        m_Rot.x = -capVu0Atan2(m_Speed.y, fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z));
        m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 90.0f;
        field_0x531 = 2;
        m_Rno2++;
    case 1:
        *m_pPos += m_Speed * rate;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            m_Rno2 = 2;
        }
        m_pDamageGive->setKind(DMG_KIND_1);
        m_pDamageGive->setNo46(0x37);
        m_pDamageGive->m_Damage = 10;
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.3f);
        m_pDamageGive->setHandOn(0, 0xFF);
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        g_EmManage.func_00292F70(*m_pPos);
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            m_Rno2 = 2;
        }
        break;
    case 2:
        if (m_Id != OBJ_ID_OMAE) {
            KillEffect(this, 8, eEspEraseMode_2);
        }
        SetEffectPos(eEffDataType_58, (eEffId)0x52, 0, *m_pPos, 1.0f, -1);
        Snd.SeCall(SE_BLK_0, 0x101, *this, 0, 0, 0, 0);
        m_StateTimer = 30;
        m_Rno2++;
    case 3:
        if (--m_StateTimer <= 0) {
            setRno(R0_DIE, 0, 0, 0);
        }
        break;
    }
}

INCLUDE_ASM(R1_boomerang__9cOmWeapon);

void cOmWeapon::R1_actA() {
    f32 speed = g_EmManage.GetSpeedRate();
    if (m_pParent) {
        speed = m_pParent->m_MotionSpeed;
    }
    m_MotionSpeed = speed;
    SetMotionStep(this, speed);
    switch (m_Rno2) {
    case 0:
        m_ModelFlag |= MODEL_40000;
        SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        if (m_Rno3) {
            SetMotion(this, m_pData[5] + (u32)m_pData, m_pData[6] + (u32)m_pData, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x58, (eEffId)0x65, 0, eEspEraseMode_2, 0);
        } else {
            SetMotion(this, m_pData[5] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x58, (eEffId)0x64, 0, eEspEraseMode_2, 0);
        }
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 4:
        if (m_Rno3) {
            SetMotion(this, m_pData[7] + (u32)m_pData, m_pData[8] + (u32)m_pData, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x58, (eEffId)0x63, 0, eEspEraseMode_2, 0);
        } else {
            SetMotion(this, m_pData[7] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x58, (eEffId)0x62, 0, eEspEraseMode_2, 0);
        }
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 6:
        if (m_Rno3) {
            SetMotion(this, m_pData[9] + (u32)m_pData, m_pData[10] + (u32)m_pData, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x58, (eEffId)0x78, 0, eEspEraseMode_2, 0);
        } else {
            SetMotion(this, m_pData[9] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x58, (eEffId)0x77, 0, eEspEraseMode_2, 0);
        }
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 8:
        if (m_Rno3) {
            SetMotion(this, m_pData[13] + (u32)m_pData, m_pData[14] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[13] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 9:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 10:
        SetMotion(this, m_pData[15] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 11:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 12:
        if (m_Rno3) {
            SetMotion(this, m_pData[11] + (u32)m_pData, m_pData[12] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[11] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 13:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 14:
        if (m_Rno3) {
            SetMotion(this, m_pData[16] + (u32)m_pData, m_pData[17] + (u32)m_pData, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x58, (eEffId)0x94, 0, eEspEraseMode_2, 0);
        } else {
            SetMotion(this, m_pData[16] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x58, (eEffId)0x93, 0, eEspEraseMode_2, 0);
        }
        m_Rno2++;
    case 15:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    }
}

void cOmWeapon::R1_actB() {
    f32 speed = g_EmManage.GetSpeedRate();
    if (m_pParent) {
        speed = m_pParent->m_MotionSpeed;
    }
    m_MotionSpeed = speed;
    SetMotionStep(this, speed);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[4] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, m_pData[5] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 6:
        SetMotion(this, m_pData[6] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 7:
        moveMotion(this);
        break;
    case 8:
        SetMotion(this, m_pData[17] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        SetMotionEffect(this, (eEffDataType)0x6F, (eEffId)12, 0, eEspEraseMode_2, 0);
        m_Rno2++;
    case 9:
        moveMotion(this);
        break;
    case 10:
        if (m_Rno3) {
            SetMotion(this, m_pData[7] + (u32)m_pData, m_pData[8] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[7] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 11:
        moveMotion(this);
        break;
    case 12:
        if (m_Rno3) {
            SetMotion(this, m_pData[9] + (u32)m_pData, m_pData[10] + (u32)m_pData, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x6F, (eEffId)11, 0, eEspEraseMode_2, 0);
        } else {
            SetMotion(this, m_pData[9] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x6F, (eEffId)10, 0, eEspEraseMode_2, 0);
        }
        m_Rno2++;
    case 13:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 14:
        if (m_Rno3) {
            SetMotion(this, m_pData[12] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[13] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 15:
        moveMotion(this);
        break;
    case 16:
        SetMotion(this, m_pData[14] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 17:
        moveMotion(this);
        break;
    case 18:
        SetMotion(this, m_pData[15] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 19:
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        break;
    case 20:
        SetMotion(this, m_pData[16] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 21:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 22:
        SetMotion(this, m_pData[11] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 23:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 24:
        SetMotion(this, m_pData[20] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 25:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 26:
        if (m_Rno3) {
            SetMotion(this, m_pData[18] + (u32)m_pData, m_pData[19] + (u32)m_pData, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x6F, (eEffId)15, 0, eEspEraseMode_2, 0);
        } else {
            SetMotion(this, m_pData[18] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0x6F, (eEffId)14, 0, eEspEraseMode_2, 0);
        }
        m_Rno2++;
    case 27:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    case 28:
        SetMotion(this, m_pData[22] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 29:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    }
}

void cOmWeapon::R1_loop() {
    f32 speed = g_EmManage.GetSpeedRate();
    m_MotionSpeed = speed;
    SetMotionStep(this, speed);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cOmWeapon::R1_once() {
    f32 speed = g_EmManage.GetSpeedRate();
    m_MotionSpeed = speed;
    SetMotionStep(this, speed);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        SetEffect((eEffDataType)0x7B, (eEffId)0xB8, this, 0, -1, (cObj *)-1);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(R0_MOVE, R1_PARENT, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_wing() {
    f32 speed = g_EmManage.GetSpeedRate();
    m_MotionSpeed = speed;
    SetMotionStep(this, speed);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

INCLUDE_ASM(R1_throwPL__9cOmWeapon);

INCLUDE_ASM(R1_break__9cOmWeapon);

INCLUDE_ASM(R1_orbit__9cOmWeapon);

void cOmWeapon::R1_shot() {
    f32 rate = g_EmManage.GetSpeedRate();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cParts *pRoot = getParts(0);
    switch (m_Rno2) {
    case 0:
        fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z); /* not used */
        m_Rot.x = 0.0f;
        m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 150.0f;
        m_StateTimer = 1;
        field_0x531 = 2;
        Snd.SeCall(SE_BLK_2, 0xA2, *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        if (pRoot) {
            pRoot->m_Rot.x += rate * (50.0f * PI / 180.0f);
        }
        *m_pPos += m_Speed * rate;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            Snd.SeCall(SE_BLK_2, 0xA0, *this, 0, 0, 0, 0);
            SetEffectPos((eEffDataType)0x69, eEffId_0C, 0, *m_pPos, 1.0f, -1);
            SetBreak();
        }
        if (m_pDamageGive) {
            m_pDamageGive->setKind(DMG_KIND_1);
            switch (m_Id) {
            case OBJ_ID_OMB8:
            default:
                m_pDamageGive->setNo46(0x37);
                m_pDamageGive->m_Damage = 60;
                break;
            case OBJ_ID_OMB9:
                m_pDamageGive->setNo46(0x3E);
                m_pDamageGive->m_Damage = 80;
                break;
            case OBJ_ID_OMBA:
                m_pDamageGive->setNo46(0x3E);
                m_pDamageGive->m_Damage = 100;
                break;
            }
            m_pDamageGive->SetDamageCollActive(true);
            m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.3f);
            m_pDamageGive->clearHandOn();
            m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        }
        if (m_pDamageGive2) {
            m_pDamageGive2->setKind(DMG_KIND_0);
            m_pDamageGive2->setNo46(0x2F);
            m_pDamageGive2->m_Damage = 100;
            m_pDamageGive2->SetDamageCollActive(true);
            m_pDamageGive2->SetDamageCollRadius(m_DamageCollNo, 0.5f);
            m_pDamageGive2->clearHandOn();
            m_pDamageGive2->SetDmgGiveHitVec(m_Speed);
        }
        g_EmManage.func_00292F70(*m_pPos);
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            SetBreak();
            SetEffectPos((eEffDataType)0x69, eEffId_0C, 0, *m_pPos, 1.0f, -1);
        }
        break;
    }
}

void cOmWeapon::R1_shotAbove() {
    f32 rate = g_EmManage.GetSpeedRate();
    cPlBase *pl = Getplayer();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cParts *pRoot = getParts(0);
    cVec dir;
    switch (m_Rno2) {
    case 0:
        fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z); /* not used */
        m_Rot.x = 0.0f;
        m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 500.0f;
        m_Timer = 180.0f;
        m_StateTimer = 1;
        field_0x531 = 2;
        Snd.SeCall(SE_BLK_2, 0xA2, *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1: {
        if (pRoot) {
            pRoot->m_Rot.x += rate * (50.0f * PI / 180.0f);
        }
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_Rno2++;
        }
        dir = *pl->m_pPos - *m_pPos;
        dir.y = 0.0f;
        f32 length = sqrtf(dir.magnitudeSq());
        f32 speed = rate * 0.5f;
        if (length > speed) {
            dir = dir.normalize();
            dir *= speed;
            *m_pPos += dir;
        } else {
            m_pPos->x = pl->m_pPos->x;
            m_pPos->z = pl->m_pPos->z;
        }
        m_pPos->y += rate;
        f32 y = pl->m_pPos->y + 20.0f;
        if (m_pPos->y > y) {
            m_pPos->y = y;
        }
        g_EmManage.func_00292F70(*m_pPos);
        break;
    }
    case 2:
        Snd.SeCall(SE_BLK_2, 0xA2, *this, 0, 0, 0, 0);
        m_Rno2++;
    case 3:
        if (pRoot) {
            pRoot->m_Rot.x += rate * (50.0f * PI / 180.0f);
        }
        m_pPos->y -= rate * 0.5f;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            Snd.SeCall(SE_BLK_2, 0xA0, *this, 0, 0, 0, 0);
            SetEffectPos((eEffDataType)0x69, eEffId_0C, 0, *m_pPos, 1.0f, -1);
            SetBreak();
        }
        if (m_pDamageGive) {
            m_pDamageGive->setKind(DMG_KIND_1);
            switch (m_Id) {
            case OBJ_ID_OMB8:
            default:
                m_pDamageGive->setNo46(0x37);
                m_pDamageGive->m_Damage = 60;
                break;
            case OBJ_ID_OMB9:
                m_pDamageGive->setNo46(0x3E);
                m_pDamageGive->m_Damage = 80;
                break;
            case OBJ_ID_OMBA:
                m_pDamageGive->setNo46(0x3E);
                m_pDamageGive->m_Damage = 100;
                break;
            }
            m_pDamageGive->SetDamageCollActive(true);
            m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.3f);
            m_pDamageGive->clearHandOn();
            m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        }
        if (m_pDamageGive2) {
            m_pDamageGive2->setKind(DMG_KIND_0);
            m_pDamageGive2->setNo46(0x2F);
            m_pDamageGive2->m_Damage = 100;
            m_pDamageGive2->SetDamageCollActive(true);
            m_pDamageGive2->SetDamageCollRadius(m_DamageCollNo, 0.5f);
            m_pDamageGive2->clearHandOn();
            m_pDamageGive2->SetDmgGiveHitVec(m_Speed);
        }
        g_EmManage.func_00292F70(*m_pPos);
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            SetBreak();
            SetEffectPos((eEffDataType)0x69, eEffId_0C, 0, *m_pPos, 1.0f, -1);
        }
        break;
    }
}

void cOmWeapon::R1_follow() {
    if (m_pTarget) {
        *m_pPos = *m_pTarget->m_pPos;
        m_pPos->y -= 0.6f;
    }
}

void cOmWeapon::R1_drop() {
    f32 rate = g_EmManage.GetSpeedRate();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    switch (m_Rno2) {
    case 0:
        m_FallSpeed = 0.065f;
        m_Timer = -m_FallSpeed;
        m_LifeTime = 300.0f;
        m_Rno2++;
    case 1:
        m_pPos->y += m_Timer * rate;
        m_Timer -= m_FallSpeed * rate;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            SetEffectPos((eEffDataType)0x69, eEffId_0C, 0, *m_pPos, 1.0f, -1);
            SetBreak();
        }
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            SetBreak();
            SetEffectPos((eEffDataType)0x69, eEffId_0C, 0, *m_pPos, 1.0f, -1);
        }
        break;
    }
}

INCLUDE_ASM(R1_homing__9cOmWeapon);

INCLUDE_ASM(R1_homing2__9cOmWeapon);

INCLUDE_ASM(R1_fly__9cOmWeapon);

INCLUDE_ASM(R1_jump__9cOmWeapon);

void cOmWeapon::R1_vanish() {
    f32 rate = g_EmManage.GetSpeedRate();
    switch (m_Rno2) {
    case 0:
        m_FallSpeed = 0.013f;
        m_Timer = -m_FallSpeed;
        m_LifeTime = 15.0f;
        m_Rno2++;
    case 1:
        m_pPos->y += m_Timer * rate;
        m_Timer -= m_FallSpeed * rate;
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            setRno(R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_appear() {
    f32 rate = g_EmManage.GetSpeedRate();
    cParts *pParts = getParts(1);
    switch (m_Rno2) {
    case 0:
        m_SeTimer = 0;
        m_Color.w = 0.0f;
        m_Rno2++;
    case 1:
        m_Color.w += rate * 0.1f;
        m_ModelFlag |= MODEL_FADE;
        if (m_Color.w > 1.0f) {
            m_Color.w = 1.0f;
            m_ModelFlag &= ~MODEL_FADE;
            m_Rno2++;
        }
        break;
    case 2:
        m_Timer = 30.0f;
        m_Rno2++;
    case 3:
        if (pParts) {
            pParts->m_pLocalPos->x += rate * 0.05f;
            m_Timer -= rate;
            if (m_Timer <= 0.0f) {
                m_Rno2++;
            }
        } else {
            m_Rno2++;
        }
        break;
    case 4:
        m_Timer = 60.0f;
        m_Rno2++;
    case 5:
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_Rno2++;
        }
        break;
    case 6:
        m_Rno2++;
    case 7:
        m_ModelFlag |= MODEL_FADE;
        m_Color.w -= rate * 0.1f;
        if (m_Color.w < 0.0f) {
            m_Color.w = 0.0f;
            setRno(R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_leave() {
    f32 rate = g_EmManage.GetSpeedRate();
    m_MotionSpeed = rate;
    SetMotionStep(this, rate);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_StateTimer = 0;
        m_Timer = 150.0f;
        m_Rno2++;
    case 1:
        moveMotion(this);
        if (capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos) < 2.0f * 2.0f) {
            m_StateTimer = 1;
        }
        if (m_StateTimer) {
            m_Timer -= rate;
            if (m_Timer <= 0.0f) {
                m_Rno2++;
            }
        }
        break;
    case 2:
        SetMotion(this, m_pData[4] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Timer = 90.0f;
        m_Rno2++;
    case 3:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_ModelFlag |= MODEL_FADE;
            m_Color.w -= rate * 0.1f;
            if (m_Color.w < 0.0f) {
                m_Color.w = 0.0f;
                setRno(R0_DIE, 0, 0, 0);
            }
        }
        break;
    }
}

void cOmWeapon::R0_die() {
    field_0x531 = -1;
    dieCommon();
}

void cOmWeapon::setParent(cGameObj *pParent, u32 parts, const cVec &pos, const cVec &rot) {
    cParts *pParentParts = pParent->getParts(parts);
    if (pParentParts) {
        cParts *pRoot = getParts(0);
        if (pRoot) {
            pRoot->m_pParentParts = pParentParts;
            pRoot->m_Rot.x = 0.0f;
            pRoot->m_Rot.y = 0.0f;
            pRoot->m_Rot.z = 0.0f;
            *pRoot->m_pLocalPos = pos;
            pRoot->m_Rot = rot;
            m_ParentParts = parts;
            m_pParent = pParent;
            m_ParentPos = pos;
            m_ParentRot = rot;
            setRno(R0_MOVE, R1_PARENT, 0, 0);
            m_IsGetEnable = 0;
            calcParentPos();
            calcParts();
            g_CollScr.SetCollEnable(m_ScrName, false);
            if (m_Id == OBJ_ID_OM69 && pParent) {
                if (pParent->field_0x564 == OBJ_ID_EM52) {
                    SetEffect((eEffDataType)0xAA, eEffId_0C, this, 0, 8, (cObj *)-1);
                }
                if (pParent->field_0x564 == OBJ_ID_EM63) {
                    SetEffect((eEffDataType)0xBC, (eEffId)0x1D, this, 0, 8, (cObj *)-1);
                }
            }
        }
    }
}

void cOmWeapon::setMotion() {
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_FallSpeed = 0.0f;
    setRno(R0_MOVE, R1_MOTION, 0, 0);
    g_CollScr.SetCollEnable(m_ScrName, false);
}

void cOmWeapon::calcParentPos() {
    if (m_pParent) {
        cParts *pParts = m_pParent->getParts(m_ParentParts);
        if (pParts) {
            *m_pPos = m_ParentPos;
            *m_pPos *= pParts->m_Mtx;
            m_Rot = m_pParent->m_Rot;
            m_Color.w = m_pParent->m_Color.w;
            if (m_pParent->m_ModelFlag & MODEL_FADE) {
                m_ModelFlag |= MODEL_FADE;
            } else {
                m_ModelFlag &= ~MODEL_FADE;
            }
        }
    }
}

void cOmWeapon::setFall() {
    if (m_pParent) {
        cVec pos;
        cParts *pRoot = getParts(0);
        m_PosOld = *m_pParent->m_pPos;
        pos = *m_pParent->m_pPos;
        if (pRoot) {
            pos.y = pRoot->m_pPos->y;
        } else {
            pos.y = m_pPos->y;
        }
        pos.y += 0.1f;
        cVec from;
        cVec hit;
        from = pos;
        from.y += 0.5f;
        if (ChkLine(from, pos, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, true)) {
            f32 y = hit.y + 0.1f;
            if (pos.y < y) {
                pos.y = y;
            }
        }
        m_PosOld = pos;
        *m_pPos = pos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.065f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        setRno(R0_MOVE, R1_FALL, 0, 0);
    }
}

INCLUDE_ASM(setFly__9cOmWeapon);

void cOmWeapon::setDiscard() {
    if (m_pParent) {
        cVec pos;
        cParts *pRoot = getParts(0);
        m_PosOld = *m_pParent->m_pPos;
        pos = *m_pParent->m_pPos;
        if (pRoot) {
            pos.y = pRoot->m_pPos->y;
        } else {
            pos.y = m_pPos->y;
        }
        m_PosOld = pos;
        *m_pPos = pos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.065f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        setRno(R0_MOVE, R1_FALL, 4, 0);
    }
}

void cOmWeapon::setThrow(const cVec &speed, cGameObj *pTarget) {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        m_Speed = speed;
        m_pTarget = pTarget;
        setRno(R0_MOVE, R1_THROW, 0, 0);
    }
}

void cOmWeapon::setBoomerang(const cVec &speed, cGameObj *pTarget) {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        pRoot->m_pLocalPos->x = 0.0f;
        pRoot->m_pLocalPos->y = 0.0f;
        pRoot->m_pLocalPos->z = 0.0f;
        calcParts();
        m_Speed = speed;
        m_pTarget = pTarget;
        setRno(R0_MOVE, R1_BOOMERANG, 0, 0);
    }
}

void cOmWeapon::setThrowPL(const cVec &speed) {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = fRand1_1() * (PI / 6.0f) + PI / 6.0f;
        calcParts();
        m_Speed = speed;
        setRno(R0_MOVE, R1_THROW_PL, 0, 0);
    }
}

void cOmWeapon::setOrbit(cGameObj *pCenter) {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        m_pCenter = pCenter;
        m_CenterPos.x = 0.0f;
        m_CenterPos.y = fRand0_1() * 2.0f + 2.0f;
        m_CenterPos.z = fRand0_1() * 2.0f + 7.0f;
        m_CenterAng = fRand1_1() * PI;
        setRno(R0_MOVE, R1_ORBIT, 0, 0);
    }
}

INCLUDE_ASM(setShot__9cOmWeaponi);

void cOmWeapon::setFollow(cGameObj *pTarget) {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    m_pTarget = pTarget;
    setRno(R0_MOVE, R1_FOLLOW, 0, 0);
}

void cOmWeapon::setDrop() {
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    setRno(R0_MOVE, R1_DROP, 0, 0);
}

void cOmWeapon::setHoming(const cVec &speed, cGameObj *pTarget) {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        m_pTarget = pTarget;
        m_Speed = speed;
        setRno(R0_MOVE, R1_HOMING, 0, 0);
    }
}

void cOmWeapon::setHoming2(const cVec &speed, cGameObj *pTarget) {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        m_pTarget = pTarget;
        m_Speed = speed;
        setRno(R0_MOVE, R1_HOMING_2, 0, 0);
    }
}

void cOmWeapon::setJump() {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        m_pTarget = 0;
        setRno(R0_MOVE, R1_JUMP, 0, 0);
    }
}

void cOmWeapon::setVanish() {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        m_pTarget = 0;
        setRno(R0_MOVE, R1_VANISH, 0, 0);
    }
}

void cOmWeapon::setActA0() { setRno(R0_MOVE, R1_ACT_A, 0, 0); }

void cOmWeapon::setActA2(u8 isBlend) { setRno(R0_MOVE, R1_ACT_A, 2, isBlend); }

void cOmWeapon::setActA4(u8 isBlend) { setRno(R0_MOVE, R1_ACT_A, 4, isBlend); }

void cOmWeapon::setActA6(u8 isBlend) { setRno(R0_MOVE, R1_ACT_A, 6, isBlend); }

void cOmWeapon::setActA12(u8 isBlend) { setRno(R0_MOVE, R1_ACT_A, 12, isBlend); }

void cOmWeapon::setActA8(u8 isBlend) { setRno(R0_MOVE, R1_ACT_A, 8, isBlend); }

void cOmWeapon::setActA10() { setRno(R0_MOVE, R1_ACT_A, 10, 0); }

void cOmWeapon::setActA14(u8 isBlend) { setRno(R0_MOVE, R1_ACT_A, 14, isBlend); }

void cOmWeapon::setActB0() { setRno(R0_MOVE, R1_ACT_B, 0, 0); }

void cOmWeapon::setActB2() { setRno(R0_MOVE, R1_ACT_B, 2, 0); }

void cOmWeapon::setActB4() { setRno(R0_MOVE, R1_ACT_B, 4, 0); }

void cOmWeapon::setActB6() { setRno(R0_MOVE, R1_ACT_B, 6, 0); }

void cOmWeapon::setActB8() { setRno(R0_MOVE, R1_ACT_B, 8, 0); }

void cOmWeapon::setActB10(u8 isBlend) { setRno(R0_MOVE, R1_ACT_B, 10, isBlend); }

void cOmWeapon::setActB12(u8 isBlend) { setRno(R0_MOVE, R1_ACT_B, 12, isBlend); }

void cOmWeapon::setActB14(u8 isBlend) { setRno(R0_MOVE, R1_ACT_B, 14, isBlend); }

void cOmWeapon::setActB16() { setRno(R0_MOVE, R1_ACT_B, 16, 0); }

void cOmWeapon::setActB18() { setRno(R0_MOVE, R1_ACT_B, 18, 0); }

void cOmWeapon::setActB20() { setRno(R0_MOVE, R1_ACT_B, 20, 0); }

void cOmWeapon::setActB22() { setRno(R0_MOVE, R1_ACT_B, 22, 0); }

void cOmWeapon::setActB24() { setRno(R0_MOVE, R1_ACT_B, 24, 0); }

void cOmWeapon::setActB26(u8 isBlend) { setRno(R0_MOVE, R1_ACT_B, 26, isBlend); }

void cOmWeapon::setActB28() { setRno(R0_MOVE, R1_ACT_B, 28, 0); }

void cOmWeapon::setLoop() { setRno(R0_MOVE, R1_LOOP, 0, 0); }

void cOmWeapon::setOnce() { setRno(R0_MOVE, R1_ONCE, 0, 0); }

void cOmWeapon::setWing() { setRno(R0_MOVE, R1_WING, 0, 0); }

u8 cOmWeapon::ckGetEnable() { return m_IsGetEnable; }

u8 cOmWeapon::isOnGround() { return m_IsOnGround; }

int cOmWeapon::SetDamage(int damage) {
    m_Durability -= damage;
    if (m_Durability <= 0) {
        m_Durability = 0;
        return 1;
    }
    return 0;
}

INCLUDE_ASM(SetBreak__9cOmWeapon);

void cOmWeapon::reserve() { m_ReserveTime = 450.0f; }

bool cOmWeapon::isReserved() {
    if (m_ReserveTime > 0.0f) {
        return true;
    }
    return false;
}

bool cOmWeapon::isBoomerang() {
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    return m_Rno1 == R1_BOOMERANG;
}

void cOmWeapon::setSwingTime(f32 time) { m_SwingTime = time; }

void cOmWeapon::ckWaterSplash() {
    if (!m_IsSplash) {
        cVec hit;
        AK_HIT_INFO *pInfo;
        if (ChkLine(m_PosOld, *m_pPos, &hit, 0, 7, 0, &pInfo, 1, 0, 0, 0, 0, true)) {
            if (pInfo->m_Flag & 0x400) {
                SetEffectPos(eEffDataType_0, (eEffId)0x55, 0, hit, 1.0f, -1);
                Snd.SeCall(SE_BLK_2, 80, *m_pPos, 0, 0);
                m_IsSplash = 1;
            }
        }
    }
}

cOmWeapon *cOmWeapon::getSubWeapon() { return m_pSubWeapon; }

void cOmWeapon::clearSubWeapon() { m_pSubWeapon = 0; }
