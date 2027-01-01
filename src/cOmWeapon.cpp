#include <new>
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
    KillEffect(this, 8, eEspEraseMode_Both);
    if (m_Id == OBJ_ID_OMAE) {
        EspSys.effDataRelease(eEffDataType_Omae);
    }
    if (m_pSubWeapon) {
        m_pSubWeapon->dieCommon();
        m_pSubWeapon = 0;
    }
}

int cOmWeapon::Initialize() {
    if (!cOmBase::Initialize()) {
        return 0;
    }
    m_pParent = 0;
    m_ParentParts = 0;
    m_FallSpeed = 0.0f;
    switch (m_Id) {
    default:
        m_Durability = 100;
        break;
    case OBJ_ID_OM61:
        m_Durability = 120;
        break;
    case OBJ_ID_OM62:
        m_Durability = 90;
        break;
    case OBJ_ID_OM63:
        m_Durability = 60;
        break;
    case OBJ_ID_OM68:
        m_Durability = 150;
        break;
    case OBJ_ID_OMB7:
        m_Durability = 40;
        break;
    case OBJ_ID_OMB4:
        m_Durability = 60;
        break;
    case OBJ_ID_OMAD:
        m_Durability = 60;
        break;
    case OBJ_ID_OMAE:
        m_Durability = 60;
        break;
    case OBJ_ID_OMAA:
        m_Durability = 60;
        break;
    case OBJ_ID_OMAB:
        m_Durability = 60;
        break;
    case OBJ_ID_OMAF:
        m_Durability = 1;
        break;
    case OBJ_ID_OM6D:
        m_Durability = 80;
        break;
    case OBJ_ID_OMA9:
        m_Durability = 90;
        break;
    case OBJ_ID_OMA8:
        m_Durability = 90;
        break;
    case OBJ_ID_OM79:
        m_Durability = 90;
        break;
    case OBJ_ID_OM75:
        m_Durability = 100;
        break;
    case OBJ_ID_OM77:
        m_Durability = 100;
        break;
    case OBJ_ID_OM78:
        m_Durability = 100;
        break;
    case OBJ_ID_OM7B:
        m_Durability = 90;
        break;
    case OBJ_ID_OM80:
        m_Durability = 150;
        break;
    case OBJ_ID_OM90:
        m_Durability = 999;
        break;
    }
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_ENEMY, this);
    m_DamageCollNo = m_pDamageGive->AddDamageCollSphere(getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.3f);
    m_pDamageGive->SetDamageCollActive(false);
    m_pDamageGive2 = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    if (m_pDamageGive2) {
        m_DamageCollNo2 = m_pDamageGive2->AddDamageCollSphere(getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.4f);
        m_pDamageGive2->SetDamageCollActive(false);
        m_pDamageGive2->setDamageNo(DAMAGE_NO_OBJ);
        m_pDamageGive2->m_Damage = 50;
        m_pDamageGive2->SetDmgGiveHitVec(ZeroVec);
        m_pDamageGive2->clearHandOn();
    }
    if (m_Id == OBJ_ID_OMB7) {
        SetEffect(eEffDataType_Em00, eEffId_8D, this, 0, 8, EFF_OWNER_SAME);
    }
    switch (m_Id) {
    case OBJ_ID_OM69:
        break;
    case OBJ_ID_OMAE:
        EspSys.effDataRegist(eEffDataType_Omae, (void *)DATA(DATA_EFFECT));
        SetEffect(eEffDataType_Omae, eEffId_1, this, 0, 8, EFF_OWNER_SAME);
        break;
    case OBJ_ID_OMB7:
        SetEffect(eEffDataType_Em00, eEffId_8D, this, 0, 8, EFF_OWNER_SAME);
        break;
    case OBJ_ID_OMB8:
        SetEffect(eEffDataType_Em11, eEffId_4, this, 0, 8, EFF_OWNER_SAME);
        SetEffect(eEffDataType_Em11, eEffId_9, this, 0, -1, EFF_OWNER_SAME);
        break;
    case OBJ_ID_OMB9:
        SetEffect(eEffDataType_Em11, eEffId_5, this, 0, 8, EFF_OWNER_SAME);
        SetEffect(eEffDataType_Em11, eEffId_0A, this, 0, -1, EFF_OWNER_SAME);
        break;
    case OBJ_ID_OMBA:
        SetEffect(eEffDataType_Em11, eEffId_6, this, 0, 8, EFF_OWNER_SAME);
        SetEffect(eEffDataType_Em11, eEffId_0B, this, 0, -1, EFF_OWNER_SAME);
        break;
    }
    setMeshDispFromLayer(LAYER_BROKEN, false);
    switch (m_Id) {
    default:
        setRno(this, R0_MOVE, R1_FALL, FALL_GROUND, 0);
        break;
    case OBJ_ID_OMA8:
    case OBJ_ID_OMA9:
    case OBJ_ID_OMAA:
    case OBJ_ID_OMAB:
    case OBJ_ID_OMAD:
    case OBJ_ID_OMAE:
    case OBJ_ID_OMB4:
        setRno(this, R0_MOVE, R1_FALL, FALL_LAID, 0);
        break;
    case OBJ_ID_OM6A:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.3f;
        break;
    case OBJ_ID_OM82:
        setRno(this, R0_MOVE, R1_LEAVE, LEAVE_WAIT, 0);
        break;
    case OBJ_ID_OL2A:
        setRno(this, R0_MOVE, R1_APPEAR, APPEAR_FADE_IN, 0);
        break;
    }
    if (m_Id == OBJ_ID_OL2A) {
        bitOn(m_OmFlag, OM_FLAG_NO_SUSPEND);
    } else {
        bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    }
    m_IsSplash = 0;
    m_pSubWeapon = 0;
    if (m_Id == OBJ_ID_OM7B || m_Id == OBJ_ID_OM90) {
        m_pSubWeapon = (cOmWeapon *)CreateObj(OBJ_ID_OM7C, OBJ_ID_NONE);
        if (m_pSubWeapon) {
            cVec pos;
            cVec rot;
            m_pSubWeapon->Initialize();
            *m_pSubWeapon->m_pPos = *m_pPos;
            m_pSubWeapon->m_PosOld = *m_pPos;
            m_pSubWeapon->m_Rot.set(0.0f, 0.0f, 0.0f);
            pos.set(0.0f, 0.0f, 0.0f);
            rot.set(0.0f, 0.0f, 0.0f);
            m_pSubWeapon->setParent(this, 2, pos, rot);
        }
    }
    if (m_Id == OBJ_ID_OM76) {
        m_IdFlag &= ~ID_FLAG_OM;
        m_IdFlag |= ID_FLAG_PL;
    }
    return 1;
}

void cOmWeapon::Move() {
    if (moveBegin()) {
        if (m_pDamageGive) {
            m_pDamageGive->setDamageNo(0);
            m_pDamageGive->m_Damage = 0;
            m_pDamageGive->SetDamageCollActive(false);
        }
        if (m_pDamageGive2) {
            m_pDamageGive2->setDamageNo(0);
            m_pDamageGive2->m_Damage = 0;
            m_pDamageGive2->SetDamageCollActive(false);
        }
        m_MotionSpeed = g_EmManage.GetSpeedRate();
        if (m_ReserveTime > 0.0f) {
            m_ReserveTime -= m_MotionSpeed;
        }
        m_IsOnGround = 0;
        m_IsGetEnable = 0;
        (this->*R0_func[m_Rno0])();
        ScrollTexture(m_MotionSpeed);
        calcParentPos();
        calcParts();
        m_PosOld = *m_pPos;
        m_RotOld = m_Rot;
        if (!m_pParent && m_pPos->y < -1000.0f) {
            dieCommon();
        }
        if (m_Id == OBJ_ID_OM90) {
            m_Durability = 999;
        }
    }
}

void cOmWeapon::R0_move() { (this->*R1_func[m_Rno1])(); }

void cOmWeapon::R1_fall() {
    f32 rate = g_EmManage.GetSpeedRate();
    cParts *pRoot = getParts(0);
    if (m_pParent) {
        return;
    }
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    switch (m_Rno2) {
    case FALL_AIR:
        m_RaderMark = 2;
        m_Timer = 450.0f;
        m_SeTimer = 0;
        m_Rno2++;
    case FALL_AIR + 1:
        if (pRoot) {
            pRoot->m_Rot.x += rate * (PI / 6.0f);
        }
        m_pPos->y += m_FallSpeed * rate;
        m_FallSpeed -= rate * 0.013f;
        if (m_FallSpeed < -1.95f) {
            setRno(this, R0_DIE, 0, 0, 0);
            break;
        }
        to = *m_pPos;
        to.y -= 1.0f;
        from.y += 0.5f;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            f32 y = hit.y + 0.15f;
            if (m_pPos->y < y) {
                m_pPos->y = y;
                m_FallSpeed = 0.0f;
                switch (m_Id) {
                case OBJ_ID_OM61:
                default:
                    Snd.SeCall(SE_BLK_CORE, SE_GROUND, *this, 0, 0, 0, 0);
                    break;
                case OBJ_ID_OM62:
                case OBJ_ID_OM6D:
                case OBJ_ID_OM75:
                case OBJ_ID_OM77:
                case OBJ_ID_OM78:
                case OBJ_ID_OMA8:
                case OBJ_ID_OMA9:
                case OBJ_ID_OMAA:
                case OBJ_ID_OMAB:
                case OBJ_ID_OMAD:
                case OBJ_ID_OMAE:
                case OBJ_ID_OMB4:
                    Snd.SeCall(SE_BLK_CORE, SE_GROUND_2, *this, 0, 0, 0, 0);
                    break;
                case OBJ_ID_OM63:
                    Snd.SeCall(SE_BLK_CORE, SE_GROUND_OM63, *this, 0, 0, 0, 0);
                    break;
                case OBJ_ID_OM80:
                    Snd.SeCall(SE_BLK_CORE, SE_HIT_OM80, *this, 0, 0, 0, 0);
                    break;
                case OBJ_ID_OMB7:
                    Snd.SeCall(SE_BLK_ROOM, SE2_GROUND_OMB7, *this, 0, 0, 0, 0);
                    break;
                case OBJ_ID_OMAF:
                    Snd.SeCall(SE_BLK_ROOM, SE2_GROUND_OMAF, *this, 0, 0, 0, 0);
                    break;
                }
                SetEffect(eEffDataType_Core, eEffId_2D, this, 0, -1, EFF_OWNER_SAME);
                m_Rno2++;
                if (pRoot) {
                    pRoot->m_Rot.x = 0.0f;
                    pRoot->m_Rot.y = 0.0f;
                    pRoot->m_Rot.z = 0.0f;
                }
            }
        }
        ckWaterSplash();
        break;
    case FALL_GROUND:
        if (--m_SeTimer <= 0) {
            m_SeTimer = 60;
            SetEffectPos(eEffDataType_Core, eEffId_1B, 0, *m_pPos, 1.0f, -1);
        }
        m_IsGetEnable = 1;
        m_pPos->y += m_FallSpeed * rate;
        m_FallSpeed -= rate * 0.013f;
        if (m_FallSpeed < -1.95f) {
            setRno(this, R0_DIE, 0, 0, 0);
            break;
        }
        to = *m_pPos;
        to.y -= 1.0f;
        from.y += 0.5f;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            f32 y = hit.y + 0.15f;
            if (m_pPos->y < y) {
                m_pPos->y = y;
                m_FallSpeed = 0.0f;
            }
        }
        if (m_Id == OBJ_ID_OMAF) {
            m_Timer -= rate;
            if (m_Timer <= 0.0f) {
                setRno(this, R0_DIE, 0, 0, 0);
            }
        }
        break;
    case FALL_LAID:
        m_IsOnGround = 1;
        m_IsGetEnable = 1;
        break;
    case FALL_DISCARD:
        m_RaderMark = -1;
        m_Timer = 15.0f;
        m_SeTimer = 0;
        m_Rno2++;
    case FALL_DISCARD + 1:
        if (pRoot) {
            pRoot->m_Rot.x += rate * (PI / 6.0f);
        }
        m_pPos->y += m_FallSpeed * rate;
        m_FallSpeed -= rate * 0.013f;
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_parent() {
    f32 rate = g_EmManage.GetSpeedRate();
    if (getId() == OBJ_ID_OMAA || getId() == OBJ_ID_OMAB) {
        cParts *pParts = getParts(5);
        if (pParts) {
            pParts->m_Scale.x -= 0.05f;
            if (pParts->m_Scale.x < 0.05f) {
                pParts->m_Scale.x = 0.05f;
            }
            pParts->m_Scale.y = pParts->m_Scale.z = pParts->m_Scale.x;
        }
    }
    if (m_Rno2 == 0) {
        m_RaderMark = -1;
        if (m_Id != OBJ_ID_OMAE && m_Id != OBJ_ID_OMB7) {
            KillEffect(this, 8, eEspEraseMode_Both);
        }
        m_Rno2++;
    }
    if (m_SwingTime > 0.0f) {
        m_SwingTime -= rate;
        cParts *pRoot = getParts(0);
        if (pRoot) {
            if (m_SwingTime > 0.0f) {
                pRoot->m_Rot.y += rate * (PI / 6.0f);
                pRoot->m_Rot.y = Adjust_theta(pRoot->m_Rot.y);
            } else {
                pRoot->setRot(m_ParentRot);
            }
        }
    }
}

void cOmWeapon::R1_motion() {
    switch (m_Rno2) {
    case 0:
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cOmWeapon::R1_throw() {
    f32 rate = g_EmManage.GetSpeedRate();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    switch (m_Rno2) {
    case THROW_FLY:
        if (m_Id == OBJ_ID_OM7E) {
            SetEffect(eEffDataType_Em65, eEffId_1F, this, 0, 8, EFF_OWNER_SAME);
        } else {
            SetEffect(eEffDataType_Em00, eEffId_51, this, 0, 8, EFF_OWNER_SAME);
            SetEffect(eEffDataType_Em00, eEffId_53, this, 0, 8, EFF_OWNER_SAME);
        }
        m_Rot.x = -capVu0Atan2(m_Speed.y, fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z));
        m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 90.0f;
        m_RaderMark = 2;
        m_Rno2++;
    case THROW_FLY + 1:
        *m_pPos += m_Speed * rate;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            m_Rno2 = THROW_BURST;
        }
        m_pDamageGive->setKind(DMG_KIND_ENEMY);
        m_pDamageGive->setDamageNo(DAMAGE_NO_PL_HEAVY);
        m_pDamageGive->m_Damage = 10;
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.3f);
        m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_THROW);
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        g_EmManage.setOutOfViewMark(*m_pPos);
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            m_Rno2 = THROW_BURST;
        }
        break;
    case THROW_BURST:
        if (m_Id != OBJ_ID_OMAE) {
            KillEffect(this, 8, eEspEraseMode_Both);
        }
        SetEffectPos(eEffDataType_Em00, eEffId_52, 0, *m_pPos, 1.0f, -1);
        Snd.SeCall(SE_BLK_CORE, SE_THROW_BURST, *this, 0, 0, 0, 0);
        m_StateTimer = 30;
        m_Rno2++;
    case THROW_BURST + 1:
        if (--m_StateTimer <= 0) {
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_boomerang() {
    f32 rate = g_EmManage.GetSpeedRate();
    cVec goal;
    cVec dir;
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cParts *pRoot = getParts(0);
    switch (m_Rno2) {
    case BOOMERANG_FLY:
        m_Timer = 60.0f;
        m_Timer2 = 1.0f;
        m_RaderMark = 2;
        m_Rot.x = 0.0f;
        m_Rot.y = 0.0f;
        m_Rot.z = 0.0f;
        switch (m_Id) {
        case OBJ_ID_OM67:
            SetEffect(eEffDataType_Em0b, eEffId_0B, this, 0, 8, EFF_OWNER_SAME);
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            SetEffect(eEffDataType_Em00, eEffId_A0, this, 0, 8, EFF_OWNER_SAME);
            break;
        }
        m_Rno2++;
    case BOOMERANG_FLY + 1:
        if (pRoot) {
            pRoot->m_Rot.y += rate * (PI / 3.0f);
            pRoot->m_Rot.y = Adjust_theta(pRoot->m_Rot.y);
        }
        *m_pPos += m_Speed * rate;
        m_pDamageGive->setKind(DMG_KIND_ENEMY);
        m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
        switch (m_Id) {
        case OBJ_ID_OM67:
        default:
            m_pDamageGive->m_Damage = 20;
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            m_pDamageGive->m_Damage = 20;
            break;
        }
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.5f);
        m_pDamageGive->clearHandOn();
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        g_EmManage.setOutOfViewMark(*m_pPos);
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            m_Rno2 = BOOMERANG_AIM;
        }
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_Rno2 = BOOMERANG_AIM;
        }
        break;
    case BOOMERANG_AIM:
        m_TargetDist = 0.0f;
        if (m_pTarget) {
            m_TargetDist = capVu0MagnitudeXZ(*m_pPos, *m_pTarget->m_pPos);
        }
        m_Timer = 25.0f;
        m_Rno2++;
    case BOOMERANG_AIM + 1:
        if (pRoot) {
            pRoot->m_Rot.y += rate * (PI / 3.0f);
            pRoot->m_Rot.y = Adjust_theta(pRoot->m_Rot.y);
        }
        if (m_pTarget && m_Id == OBJ_ID_OM67) {
            dir = *Getplayer()->m_pPos - *m_pTarget->m_pPos;
            dir.y = 0.0f;
            dir = dir.normalize();
            dir *= m_TargetDist;
            goal = dir + *m_pTarget->m_pPos;
            goal.y = m_pTarget->m_pPos->y + 1.5f;
            f32 speed;
            switch (CoreSave.getGameLevel()) {
            case GAME_LEVEL_1:
            default:
                speed = 0.2f;
                break;
            case GAME_LEVEL_2:
                speed = 0.3f;
                break;
            case GAME_LEVEL_3:
            case GAME_LEVEL_4:
                speed = 0.4f;
                break;
            case GAME_LEVEL_MAX:
                speed = 0.5f;
                break;
            }
            dir = goal - *m_pPos;
            if (dir.magnitudeSq() > (speed * rate) * (speed * rate)) {
                dir = dir.normalize();
                dir *= speed * rate;
                *m_pPos += dir;
            } else {
                *m_pPos = goal;
            }
        }
        m_pDamageGive->setKind(DMG_KIND_ENEMY);
        m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
        switch (m_Id) {
        case OBJ_ID_OM67:
        default:
            m_pDamageGive->m_Damage = 20;
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            m_pDamageGive->m_Damage = 20;
            break;
        }
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.5f);
        m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_STRONG);
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        g_EmManage.setOutOfViewMark(*m_pPos);
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_Rno2++;
        }
        break;
    case BOOMERANG_RETURN:
        m_Rno2++;
    case BOOMERANG_RETURN + 1:
        if (pRoot) {
            pRoot->m_Rot.y += rate * (PI / 3.0f);
            pRoot->m_Rot.y = Adjust_theta(pRoot->m_Rot.y);
        }
        if (m_pTarget) {
            cVec goal;
            cVec dir;
            goal = *m_pTarget->m_pPos;
            goal.y += 1.5f;
            dir = goal - *m_pPos;
            f32 distSq = dir.magnitudeSq();
            f32 speed = rate * 0.5f;
            if (distSq > speed * speed) {
                dir = dir.normalize();
                dir *= speed;
                *m_pPos += dir;
            } else {
                *m_pPos = goal;
            }
        }
        m_pDamageGive->setKind(DMG_KIND_ENEMY);
        m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN4);
        switch (m_Id) {
        case OBJ_ID_OM67:
        default:
            m_pDamageGive->m_Damage = 20;
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            m_pDamageGive->m_Damage = 20;
            break;
        }
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.5f);
        m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_STRONG);
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        g_EmManage.setOutOfViewMark(*m_pPos);
        break;
    }
    m_Timer2 -= rate;
    if (m_Timer2 <= 0.0f) {
        m_Timer2 = 4.0f;
        switch (m_Id) {
        case OBJ_ID_OM67:
            Snd.SeCall(SE_BLK_EM, 30, *this, m_pTarget, 0, 0, 0);
            break;
        case OBJ_ID_OM6C:
        case OBJ_ID_OM70:
            Snd.SeCall(SE_BLK_CORE, SE_BOOMERANG, *this, 0, 0, 0, 0);
            break;
        }
    }
}

void cOmWeapon::R1_actA() {
    f32 speed = g_EmManage.GetSpeedRate();
    if (m_pParent) {
        speed = m_pParent->m_MotionSpeed;
    }
    m_MotionSpeed = speed;
    SetMotionStep(this, speed);
    switch (m_Rno2) {
    case ACT_A_IDLE:
        m_ModelFlag |= MODEL_40000;
        SetMotion(this, DATA(DATA_A_IDLE), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_A_IDLE + 1:
        moveMotion(this);
        break;
    case ACT_A_ATTACK_0:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_A_ATTACK_0), DATA(DATA_A_ATTACK_0_SEQ), 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em00, eEffId_65, 0, eEspEraseMode_Both, 0);
        } else {
            SetMotion(this, DATA(DATA_A_ATTACK_0), 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em00, eEffId_64, 0, eEspEraseMode_Both, 0);
        }
        m_Rno2++;
    case ACT_A_ATTACK_0 + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_A_IDLE;
        }
        break;
    case ACT_A_COMBO:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_A_COMBO), DATA(DATA_A_COMBO_SEQ), 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em00, eEffId_63, 0, eEspEraseMode_Both, 0);
        } else {
            SetMotion(this, DATA(DATA_A_COMBO), 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em00, eEffId_62, 0, eEspEraseMode_Both, 0);
        }
        m_Rno2++;
    case ACT_A_COMBO + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_A_IDLE;
        }
        break;
    case ACT_A_ATTACK_1:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_A_ATTACK_1), DATA(DATA_A_ATTACK_1_SEQ), 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em00, eEffId_78, 0, eEspEraseMode_Both, 0);
        } else {
            SetMotion(this, DATA(DATA_A_ATTACK_1), 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em00, eEffId_77, 0, eEspEraseMode_Both, 0);
        }
        m_Rno2++;
    case ACT_A_ATTACK_1 + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_A_IDLE;
        }
        break;
    case ACT_A_REACH:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_A_REACH), DATA(DATA_A_REACH_SEQ), 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, DATA(DATA_A_REACH), 0, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case ACT_A_REACH + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_A_IDLE;
        }
        break;
    case ACT_A_CATCH:
        SetMotion(this, DATA(DATA_A_CATCH), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_A_CATCH + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_A_IDLE;
        }
        break;
    case ACT_A_ATTACK_3:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_A_ATTACK_3), DATA(DATA_A_ATTACK_3_SEQ), 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, DATA(DATA_A_ATTACK_3), 0, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case ACT_A_ATTACK_3 + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_A_IDLE;
        }
        break;
    case ACT_A_ATTACK_2:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_A_ATTACK_2), DATA(DATA_A_ATTACK_2_SEQ), 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em00, eEffId_94, 0, eEspEraseMode_Both, 0);
        } else {
            SetMotion(this, DATA(DATA_A_ATTACK_2), 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em00, eEffId_93, 0, eEspEraseMode_Both, 0);
        }
        m_Rno2++;
    case ACT_A_ATTACK_2 + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_A_IDLE;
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
    case ACT_B_IDLE:
        SetMotion(this, DATA(DATA_B_IDLE), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_IDLE + 1:
        moveMotion(this);
        break;
    case ACT_B_SHOOT_READY:
        SetMotion(this, DATA(DATA_B_SHOOT_READY), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_SHOOT_READY + 1:
        moveMotion(this);
        break;
    case ACT_B_SHOOT_END:
        SetMotion(this, DATA(DATA_B_SHOOT_END), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_SHOOT_END + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_B_IDLE;
        }
        break;
    case ACT_B_SHOOT_0:
        SetMotion(this, DATA(DATA_B_SHOOT_0), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_SHOOT_0 + 1:
        moveMotion(this);
        break;
    case ACT_B_SHOOT_VOICE:
        SetMotion(this, DATA(DATA_B_SHOOT_VOICE), 0, 0, 0.0f, 0, 0);
        SetMotionEffect(this, eEffDataType_Em17, eEffId_0C, 0, eEspEraseMode_Both, 0);
        m_Rno2++;
    case ACT_B_SHOOT_VOICE + 1:
        moveMotion(this);
        break;
    case ACT_B_SHOOT_1:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_B_SHOOT_1), DATA(DATA_B_SHOOT_1_SEQ), 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, DATA(DATA_B_SHOOT_1), 0, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case ACT_B_SHOOT_1 + 1:
        moveMotion(this);
        break;
    case ACT_B_ATTACK:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_B_ATTACK), DATA(DATA_B_ATTACK_SEQ), 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em17, eEffId_0B, 0, eEspEraseMode_Both, 0);
        } else {
            SetMotion(this, DATA(DATA_B_ATTACK), 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em17, eEffId_0A, 0, eEspEraseMode_Both, 0);
        }
        m_Rno2++;
    case ACT_B_ATTACK + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_B_IDLE;
        }
        break;
    case ACT_B_DAMAGE:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_B_DAMAGE_1), 0, 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, DATA(DATA_B_DAMAGE_0), 0, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case ACT_B_DAMAGE + 1:
        moveMotion(this);
        break;
    case ACT_B_RECOVER_SHOOT:
        SetMotion(this, DATA(DATA_B_RECOVER_SHOOT), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_RECOVER_SHOOT + 1:
        moveMotion(this);
        break;
    case ACT_B_RECOVER_END:
        SetMotion(this, DATA(DATA_B_RECOVER_END), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_RECOVER_END + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_B_SHOOT_READY;
        }
        break;
    case ACT_B_RECOVER:
        SetMotion(this, DATA(DATA_B_RECOVER), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_RECOVER + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_B_IDLE;
        }
        break;
    case ACT_B_CALL_PARTNER:
        SetMotion(this, DATA(DATA_B_CALL_PARTNER), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_CALL_PARTNER + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_B_IDLE;
        }
        break;
    case ACT_B_TAUNT:
        SetMotion(this, DATA(DATA_B_TAUNT), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_TAUNT + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_B_IDLE;
        }
        break;
    case ACT_B_COMBO:
        if (m_Rno3) {
            SetMotion(this, DATA(DATA_B_COMBO), DATA(DATA_B_COMBO_SEQ), 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em17, eEffId_0F, 0, eEspEraseMode_Both, 0);
        } else {
            SetMotion(this, DATA(DATA_B_COMBO), 0, 0, 0.0f, 0, 0);
            SetMotionEffect(this, eEffDataType_Em17, eEffId_0E, 0, eEspEraseMode_Both, 0);
        }
        m_Rno2++;
    case ACT_B_COMBO + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_B_IDLE;
        }
        break;
    case ACT_B_APPEAR:
        SetMotion(this, DATA(DATA_B_APPEAR), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case ACT_B_APPEAR + 1:
        if (moveMotion(this)) {
            m_Rno2 = ACT_B_IDLE;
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
        SetMotion(this, DATA(DATA_MOTION), 0, 0, 0.0f, 0, 0);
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
        SetMotion(this, DATA(DATA_MOTION), 0, 0, 0.0f, 0, 0);
        SetEffect(eEffDataType_Em23, eEffId_B8, this, 0, -1, EFF_OWNER_SAME);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_PARENT, 0, 0);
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
        SetMotion(this, DATA(DATA_MOTION), 0, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cOmWeapon::R1_throwPL() {
    pl00 *pl = (pl00 *)Getplayer();
    f32 rate = g_EmManage.GetSpeedRate();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cParts *pRoot = getParts(0);
    cVec dir;
    switch (m_Rno2) {
    case THROW_PL_FLY: {
        m_Timer = 10.0f;
        if (m_Id == OBJ_ID_OMAF) {
            m_Timer = 0.0f;
        }
        f32 length = fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z);
        switch (m_Id) {
        default:
            m_Rot.x = 0.0f;
            m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
            m_Rot.z = 0.0f;
            m_Rno3 = THROW_PL_TUMBLE;
            break;
        case OBJ_ID_OM6D:
        case OBJ_ID_OM77:
        case OBJ_ID_OM78:
        case OBJ_ID_OMAA:
        case OBJ_ID_OMAB:
            m_Rot.x = -capVu0Atan2(m_Speed.y, length);
            m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
            m_Rot.z = 0.0f;
            m_Speed *= 1.5f;
            m_Rno3 = THROW_PL_STRAIGHT;
            m_Timer = 999.0f;
            break;
        case OBJ_ID_OM7C:
            m_Rot.x = -capVu0Atan2(m_Speed.y, length);
            m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
            m_Rot.z = 0.0f;
            m_Rno3 = THROW_PL_STRAIGHT;
            m_Timer = 999.0f;
            SetEffect(eEffDataType_Core, eEffId_68, this, 0, 8, EFF_OWNER_SAME);
            break;
        }
        m_StateTimer = 1;
        m_LifeTime = 90.0f;
        m_RaderMark = 2;
        m_Rno2++;
    }
    case THROW_PL_FLY + 1:
        if (m_StateTimer > 0) {
            m_StateTimer--;
        } else {
            if (m_Rno3 == THROW_PL_TUMBLE) {
                m_StateTimer = 4;
            } else {
                m_StateTimer = 9999;
            }
            switch (m_Id) {
            case OBJ_ID_OM61:
            default:
                Snd.SeCall(SE_BLK_CORE, SE_SPIN, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OM62:
            case OBJ_ID_OM75:
            case OBJ_ID_OMA8:
            case OBJ_ID_OMA9:
            case OBJ_ID_OMAD:
            case OBJ_ID_OMAE:
            case OBJ_ID_OMB4:
                Snd.SeCall(SE_BLK_CORE, SE_SPIN_2, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OMB7:
                Snd.SeCall(SE_BLK_ROOM, SE2_SPIN_OMB7, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OMAF:
                Snd.SeCall(SE_BLK_ROOM, SE2_SPIN_OMAF, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OM6D:
            case OBJ_ID_OM77:
            case OBJ_ID_OM78:
            case OBJ_ID_OMAA:
            case OBJ_ID_OMAB:
                Snd.SeCall(SE_BLK_CORE, SE_SPIN, *this, 0, 0, 0, 0);
                Snd.SeCall(SE_BLK_CORE, SE_SPIN_LONG, *this, 0, 0, 0, 0);
                break;
            }
        }
        if (m_Rno3 == THROW_PL_TUMBLE) {
            if (pRoot) {
                pRoot->m_Rot.x += rate * RAD(50.0f);
                pRoot->m_Rot.x = Adjust_theta(pRoot->m_Rot.x);
            }
        } else {
            switch (m_Id) {
            case OBJ_ID_OM6D:
            case OBJ_ID_OM77:
            case OBJ_ID_OM78:
            case OBJ_ID_OMAA:
            case OBJ_ID_OMAB:
                if (pRoot) {
                    pRoot->m_Rot.z += rate * RAD(50.0f);
                    pRoot->m_Rot.z = Adjust_theta(pRoot->m_Rot.z);
                }
                break;
            }
        }
        *m_pPos += m_Speed * rate;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            int isCeiling = 0;
            dir = m_Speed * -1.0f;
            dir = dir.normalize();
            dir *= 0.8f;
            *m_pPos = hit + dir;
            to = *m_pPos;
            from = *m_pPos;
            from.y -= 0.5f;
            to.y += 0.5f;
            if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
                isCeiling = 1;
                m_pPos->y = hit.y - 0.5f;
            }
            to = *m_pPos;
            from = *m_pPos;
            from.y += 0.5f;
            to.y -= 0.5f;
            if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
                f32 y = hit.y + 0.3f;
                if (m_pPos->y < y) {
                    m_pPos->y = y;
                }
            }
            switch (m_Id) {
            case OBJ_ID_OM61:
            default:
                Snd.SeCall(SE_BLK_CORE, SE_GROUND, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OM62:
            case OBJ_ID_OM6D:
            case OBJ_ID_OM75:
            case OBJ_ID_OM77:
            case OBJ_ID_OM78:
            case OBJ_ID_OMA8:
            case OBJ_ID_OMA9:
            case OBJ_ID_OMAA:
            case OBJ_ID_OMAB:
            case OBJ_ID_OMAD:
            case OBJ_ID_OMAE:
            case OBJ_ID_OMB4:
                Snd.SeCall(SE_BLK_CORE, SE_GROUND_2, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OM63:
                Snd.SeCall(SE_BLK_CORE, SE_GROUND_OM63, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OM80:
                Snd.SeCall(SE_BLK_CORE, SE_HIT_OM80, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OMAF:
                Snd.SeCall(SE_BLK_ROOM, SE2_GROUND_OMAF, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OMB7:
                Snd.SeCall(SE_BLK_ROOM, SE2_GROUND_OMB7, *this, 0, 0, 0, 0);
                break;
            case OBJ_ID_OM7C:
                Snd.SeCall(SE_BLK_CORE, SE_NO_BOMB, *this, 0, 0, 0, 0);
                m_Rno2 = THROW_PL_BURST;
                SetEffectPos(eEffDataType_Core, eEffId_12, 0, *m_pPos, 1.0f, -1);
                return;
            }
            setFall();
            if (isCeiling) {
                m_FallSpeed = -0.013f;
            }
            return;
        }
        ckWaterSplash();
        if (m_Timer > 0.0f) {
            m_Timer -= rate;
        } else {
            m_Speed.y -= rate * 0.013f;
        }
        if (m_pDamageGive->m_pHitObj) {
            if (m_Id == OBJ_ID_OM63 || m_Id == OBJ_ID_OMB7) {
                Snd.SeCall(SE_BLK_CORE, SE_NO_HIT_OM63, *this, 0, 0, 0, 0);
            }
            if (m_Id != OBJ_ID_OM7C) {
                SetBreak();
                return;
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_BOMB, *this, 0, 0, 0, 0);
            m_Rno2 = THROW_PL_BURST;
            SetEffectPos(eEffDataType_Core, eEffId_12, 0, *m_pPos, 1.0f, -1);
            return;
        }
        m_pDamageGive->setKind(DMG_KIND_PLAYER);
        m_pDamageGive->setDamageNo(DAMAGE_NO_WEAPON2);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.8f);
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->clearHandOn();
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        switch (m_Id) {
        case OBJ_ID_OM61:
        default:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 70.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON);
            break;
        case OBJ_ID_OM62:
        case OBJ_ID_OM7B:
        case OBJ_ID_OM90:
        case OBJ_ID_OMA9:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 53.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_2);
            break;
        case OBJ_ID_OMA8:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 105.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_2);
            break;
        case OBJ_ID_OMAD:
        case OBJ_ID_OMAE:
        case OBJ_ID_OMB4:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 105.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_2);
            break;
        case OBJ_ID_OMAA:
        case OBJ_ID_OMAB:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 70.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_STRONG);
            break;
        case OBJ_ID_OM6D:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 175.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_STRONG);
            break;
        case OBJ_ID_OM75:
        case OBJ_ID_OM77:
        case OBJ_ID_OM78:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 175.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_STRONG);
            break;
        case OBJ_ID_OM63:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 88.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_BLADE);
            break;
        case OBJ_ID_OMB7:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 70.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_BLADE);
            break;
        case OBJ_ID_OM80:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 14.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_BLADE);
            break;
        case OBJ_ID_OM68:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 105.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON);
            break;
        case OBJ_ID_OM79:
            m_pDamageGive->setDamageNo(DAMAGE_NO_WEAPON2_SHOCK);
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 105.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_OM79);
            break;
        case OBJ_ID_OMAF:
            m_pDamageGive->setDamageNo(DAMAGE_NO_WEAPON1);
            m_pDamageGive->m_Damage = 3;
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_BLADE);
            break;
        case OBJ_ID_OM7C:
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 500.0f);
            m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_BURST);
            break;
        }
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    case THROW_PL_BURST:
        m_LifeTime = 2.0f;
        m_Rno2++;
    case THROW_PL_BURST + 1:
        m_pDamageGive->setKind(DMG_KIND_PLAYER);
        m_pDamageGive->setDamageNo(DAMAGE_NO_WEAPON2);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 8.0f);
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->clearHandOn();
        m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 80.0f);
        m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_BURST);
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_break() {
    f32 rate = g_EmManage.GetSpeedRate();
    switch (m_Rno2) {
    case 0:
        KillEffect(this, 8, eEspEraseMode_Both);
        m_Rno2++;
    case 1:
        switch (m_Id) {
        case OBJ_ID_OM61:
        case OBJ_ID_OM62:
        case OBJ_ID_OM63:
        case OBJ_ID_OM68:
        case OBJ_ID_OM6D:
        case OBJ_ID_OM75:
        case OBJ_ID_OM77:
        case OBJ_ID_OM78:
        case OBJ_ID_OM79:
        case OBJ_ID_OM7B:
        case OBJ_ID_OM80:
        case OBJ_ID_OM90:
        case OBJ_ID_OMA8:
        case OBJ_ID_OMA9:
        case OBJ_ID_OMAA:
        case OBJ_ID_OMAB:
        case OBJ_ID_OMAD:
        case OBJ_ID_OMAE:
        case OBJ_ID_OMAF:
        case OBJ_ID_OMB4:
        case OBJ_ID_OMB7: {
            cParts *pParts = getParts(1);
            if (pParts) {
                pParts->m_Rot.x += rate * RAD(50.0f);
                pParts->m_pLocalPos->z += rate * 0.05f;
                pParts->m_pLocalPos->x += rate * 0.02f;
            }
            pParts = getParts(2);
            if (pParts) {
                pParts->m_Rot.x += rate * -RAD(50.0f);
                pParts->m_pLocalPos->z -= rate * 0.05f;
                pParts->m_pLocalPos->x += rate * 0.02f;
            }
            m_pPos->y += m_FallSpeed;
            m_FallSpeed -= 0.013f;
            break;
        }
        default: {
            cParts *pRoot = getParts(0);
            if (pRoot) {
                pRoot->m_Rot.x += rate * RAD(50.0f);
            }
            m_pPos->y += m_FallSpeed;
            m_FallSpeed -= 0.013f;
            break;
        }
        case OBJ_ID_OMB8:
        case OBJ_ID_OMB9:
        case OBJ_ID_OMBA:
            for (u32 i = 0; i < PIECE_NUM; i++) {
                cParts *pParts = getParts(i + 1);
                if (!pParts) {
                    break;
                }
                PIECE *pPiece = &m_Piece[i];
                pParts->m_Rot += pPiece->m_RotSpeed * rate;
                Adjust_theta_vec(pParts->m_Rot);
                *pParts->m_pLocalPos += pPiece->m_Speed * rate;
                pPiece->m_Speed.y -= rate * 0.013f;
            }
            break;
        }
        m_Color.w -= 0.02f;
        m_ModelFlag |= MODEL_FADE;
        if (m_Color.w <= 0.0f) {
            m_Color.w = 0.0f;
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_orbit() {
    f32 rate = g_EmManage.GetSpeedRate();
    cGameObj *pCenter = m_pCenter;
    cMatrix mtx;
    cVec goal;
    cVec dir;
    switch (m_Rno2) {
    case ORBIT_RISE:
        m_RaderMark = 2;
        m_Timer = 300.0f;
        m_Timer2 = 0.005f;
        m_Rno2++;
    case ORBIT_RISE + 1:
        if (pCenter) {
            m_pPos->y += m_Timer2 * rate;
            if (m_pPos->y > pCenter->m_pPos->y + 2.0f) {
                m_Timer2 -= rate * 0.01f;
                if (m_Timer2 <= 0.0f) {
                    m_Rno2++;
                }
            } else {
                m_Timer2 += rate * 0.002f;
                if (m_Timer2 > 0.15f) {
                    m_Timer2 = 0.15f;
                }
            }
        }
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            SetBreak();
        }
        break;
    case ORBIT_TURN:
        if (pCenter) {
            cVec ofs;
            ofs = *m_pPos - *pCenter->m_pPos;
            m_CenterAng = capVu0Atan2(ofs.x, ofs.z);
            m_CenterPos.x = 0.0f;
            m_CenterPos.y = ofs.y;
            f32 lengthSq = ofs.x * ofs.x + ofs.z * ofs.z;
            m_CenterPos.z = sqrtf(lengthSq);
        }
        m_RaderMark = 2;
        m_Timer = 300.0f;
        m_Timer2 = PI / 180.0f;
        m_Rno2++;
    case ORBIT_TURN + 1: {
        g_EmManage.callSe();
        MtxInitRotY(mtx, m_CenterAng);
        if (pCenter) {
            MtxSetTrans(mtx, *pCenter->m_pPos);
        }
        goal = mtx * m_CenterPos;
        m_CenterAng += m_Timer2 * rate;
        m_CenterAng = Adjust_theta(m_CenterAng);
        m_Timer2 += PI / 180.0f;
        if (m_Timer2 > RAD(20.0f)) {
            m_Timer2 = RAD(20.0f);
        }
        dir = goal - *m_pPos;
        dir *= rate * 0.2f;
        *m_pPos += dir;
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            SetBreak();
        }
        break;
    }
    }
}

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
        m_RaderMark = 2;
        Snd.SeCall(SE_BLK_ROOM, SE2_SHOT, *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        if (pRoot) {
            pRoot->m_Rot.x += rate * RAD(50.0f);
        }
        *m_pPos += m_Speed * rate;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            Snd.SeCall(SE_BLK_ROOM, SE2_SHOT_HIT, *this, 0, 0, 0, 0);
            SetEffectPos(eEffDataType_Em11, eEffId_0C, 0, *m_pPos, 1.0f, -1);
            SetBreak();
        }
        if (m_pDamageGive) {
            m_pDamageGive->setKind(DMG_KIND_ENEMY);
            switch (m_Id) {
            case OBJ_ID_OMB8:
            default:
                m_pDamageGive->setDamageNo(DAMAGE_NO_PL_HEAVY);
                m_pDamageGive->m_Damage = 60;
                break;
            case OBJ_ID_OMB9:
                m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
                m_pDamageGive->m_Damage = 80;
                break;
            case OBJ_ID_OMBA:
                m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
                m_pDamageGive->m_Damage = 100;
                break;
            }
            m_pDamageGive->SetDamageCollActive(true);
            m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.3f);
            m_pDamageGive->clearHandOn();
            m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        }
        if (m_pDamageGive2) {
            m_pDamageGive2->setKind(DMG_KIND_PLAYER);
            m_pDamageGive2->setDamageNo(DAMAGE_NO_OBJ);
            m_pDamageGive2->m_Damage = 100;
            m_pDamageGive2->SetDamageCollActive(true);
            m_pDamageGive2->SetDamageCollRadius(m_DamageCollNo, 0.5f);
            m_pDamageGive2->clearHandOn();
            m_pDamageGive2->SetDmgGiveHitVec(m_Speed);
        }
        g_EmManage.setOutOfViewMark(*m_pPos);
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            SetBreak();
            SetEffectPos(eEffDataType_Em11, eEffId_0C, 0, *m_pPos, 1.0f, -1);
        }
        break;
    }
}

void cOmWeapon::R1_shotAbove() {
    f32 rate = g_EmManage.GetSpeedRate();
    cPlBase *pPl = Getplayer();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cParts *pRoot = getParts(0);
    cVec dir;
    switch (m_Rno2) {
    case SHOT_ABOVE_FOLLOW:
        fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z); /* not used */
        m_Rot.x = 0.0f;
        m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 500.0f;
        m_Timer = 180.0f;
        m_StateTimer = 1;
        m_RaderMark = 2;
        Snd.SeCall(SE_BLK_ROOM, SE2_SHOT, *this, 0, 0, 0, 0);
        m_Rno2++;
    case SHOT_ABOVE_FOLLOW + 1: {
        if (pRoot) {
            pRoot->m_Rot.x += rate * RAD(50.0f);
        }
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_Rno2++;
        }
        dir = *pPl->m_pPos - *m_pPos;
        dir.y = 0.0f;
        f32 length = sqrtf(dir.magnitudeSq());
        f32 speed = rate * 0.5f;
        if (length > speed) {
            dir = dir.normalize();
            dir *= speed;
            *m_pPos += dir;
        } else {
            m_pPos->x = pPl->m_pPos->x;
            m_pPos->z = pPl->m_pPos->z;
        }
        m_pPos->y += rate;
        f32 y = pPl->m_pPos->y + 20.0f;
        if (m_pPos->y > y) {
            m_pPos->y = y;
        }
        g_EmManage.setOutOfViewMark(*m_pPos);
        break;
    }
    case SHOT_ABOVE_FALL:
        Snd.SeCall(SE_BLK_ROOM, SE2_SHOT, *this, 0, 0, 0, 0);
        m_Rno2++;
    case SHOT_ABOVE_FALL + 1:
        if (pRoot) {
            pRoot->m_Rot.x += rate * RAD(50.0f);
        }
        m_pPos->y -= rate * 0.5f;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            Snd.SeCall(SE_BLK_ROOM, SE2_SHOT_HIT, *this, 0, 0, 0, 0);
            SetEffectPos(eEffDataType_Em11, eEffId_0C, 0, *m_pPos, 1.0f, -1);
            SetBreak();
        }
        if (m_pDamageGive) {
            m_pDamageGive->setKind(DMG_KIND_ENEMY);
            switch (m_Id) {
            case OBJ_ID_OMB8:
            default:
                m_pDamageGive->setDamageNo(DAMAGE_NO_PL_HEAVY);
                m_pDamageGive->m_Damage = 60;
                break;
            case OBJ_ID_OMB9:
                m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
                m_pDamageGive->m_Damage = 80;
                break;
            case OBJ_ID_OMBA:
                m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
                m_pDamageGive->m_Damage = 100;
                break;
            }
            m_pDamageGive->SetDamageCollActive(true);
            m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.3f);
            m_pDamageGive->clearHandOn();
            m_pDamageGive->SetDmgGiveHitVec(m_Speed);
        }
        if (m_pDamageGive2) {
            m_pDamageGive2->setKind(DMG_KIND_PLAYER);
            m_pDamageGive2->setDamageNo(DAMAGE_NO_OBJ);
            m_pDamageGive2->m_Damage = 100;
            m_pDamageGive2->SetDamageCollActive(true);
            m_pDamageGive2->SetDamageCollRadius(m_DamageCollNo, 0.5f);
            m_pDamageGive2->clearHandOn();
            m_pDamageGive2->SetDmgGiveHitVec(m_Speed);
        }
        g_EmManage.setOutOfViewMark(*m_pPos);
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            SetBreak();
            SetEffectPos(eEffDataType_Em11, eEffId_0C, 0, *m_pPos, 1.0f, -1);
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
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            SetEffectPos(eEffDataType_Em11, eEffId_0C, 0, *m_pPos, 1.0f, -1);
            SetBreak();
        }
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            SetBreak();
            SetEffectPos(eEffDataType_Em11, eEffId_0C, 0, *m_pPos, 1.0f, -1);
        }
        break;
    }
}

void cOmWeapon::R1_homing() {
    cPlBase *pPl = Getplayer();
    f32 rate = g_EmManage.GetSpeedRate();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cMatrix mtx;
    cVec goal;
    cVec dir;
    goal = *pPl->m_pPos;
    goal.y += 1.6f;
    f32 dist = capVu0MagnitudeSqXZ(*m_pPos, *pPl->m_pPos);
    f32 length;
    switch (m_Rno2) {
    case HOMING_FLY:
        SetEffect(eEffDataType_Em75, eEffId_19, this, 0, 8, EFF_OWNER_SAME);
        length = fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z);
        m_Rot.x = -capVu0Atan2(m_Speed.y, length);
        m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 300.0f;
        m_RaderMark = 2;
        m_Timer = 20.0f;
        if (g_EmManage.getSerialNo() & 1) {
            m_Timer2 = PI / 180.0f;
        } else {
            m_Timer2 = -(PI / 180.0f);
        }
        m_TurnSpeed = PI / 180.0f;
        m_Speed.x = 0.0f;
        m_Speed.y = 0.0f;
        m_Speed.z = 0.3f;
        m_Rno2++;
    case HOMING_FLY + 1: {
        if (m_Timer > 0.0f) {
            m_Timer -= rate;
            if (m_Timer <= 13.0f) {
                m_Rot.x -= rate * RAD(24.0f);
                m_Rot.x = Adjust_theta(m_Rot.x);
                m_pPos->y += rate * 0.13f;
            }
            m_Rot.y += m_Timer2 * rate;
            m_Rot.y = Adjust_theta(m_Rot.y);
        } else {
            m_TurnSpeed += rate * RAD(0.1f);
            if (m_TurnSpeed > RAD(4.5f)) {
                m_TurnSpeed = RAD(4.5f);
            }
            if (dist > 9.0f) {
                SetTgtTurn(goal, m_TurnSpeed * rate);
            }
            if (dist > 0.25f) {
                dir = goal - *m_pPos;
                length = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
                m_Rot.x += Turn_dest_dir(m_Rot.x, -capVu0Atan2(dir.y, length), m_TurnSpeed * rate);
                m_Rot.x = Adjust_theta(m_Rot.x);
            }
            m_Speed.z += rate * 0.005f;
            if (CoreSave.getGameLevel() == GAME_LEVEL_MAX) {
                if (m_Speed.z > 1.0f) {
                    m_Speed.z = 1.0f;
                }
            } else {
                if (m_Speed.z > 0.5f) {
                    m_Speed.z = 0.5f;
                }
            }
        }
        MtxInitRotVec(mtx, m_Rot, 0);
        dir = mtx * m_Speed;
        *m_pPos += dir * rate;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            m_Rno2 = HOMING_BURST;
            break;
        }
        m_pDamageGive->setKind(DMG_KIND_ENEMY);
        m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
        m_pDamageGive->m_Damage = 60;
        if (m_pTarget) {
            switch (m_pTarget->m_EmKind) {
            case OBJ_ID_EM75:
            default:
                m_pDamageGive->m_Damage = 60;
                break;
            case OBJ_ID_EM76:
                m_pDamageGive->m_Damage = 120;
                break;
            }
        }
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.3f);
        m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON_BURST);
        m_pDamageGive->SetDmgGiveHitVec(dir);
        g_EmManage.setOutOfViewMark(*m_pPos);
        if (m_pDamageGive->m_pHitObj) {
            m_Rno2 = HOMING_BURST;
            break;
        }
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            m_Rno2 = HOMING_BURST;
        }
        break;
    }
    case HOMING_BURST:
        KillEffect(this, 8, eEspEraseMode_Both);
        SetEffectPos(eEffDataType_Em75, eEffId_13, 0, *m_pPos, 1.0f, -1);
        Snd.SeCall(SE_BLK_CORE, SE_NO_BOMB, *this, 0, 0, 0, 0);
        m_StateTimer = 2;
        m_Rno2++;
    case HOMING_BURST + 1:
        if (--m_StateTimer <= 0) {
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_homing2() {
    cPlBase *pPl = Getplayer();
    f32 rate = g_EmManage.GetSpeedRate();
    cVec to;
    cVec from = *m_pPos;
    cVec hit;
    cMatrix mtx;
    cVec goal;
    cVec dir;
    goal = *pPl->m_pPos;
    goal.y += 1.8f;
    f32 length;
    switch (m_Rno2) {
    case HOMING_FLY:
        SetEffect(eEffDataType_Em75, eEffId_1A, this, 0, 8, EFF_OWNER_SAME);
        length = fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z);
        m_Rot.x = -capVu0Atan2(m_Speed.y, length);
        m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
        m_Rot.z = 0.0f;
        m_LifeTime = 300.0f;
        m_RaderMark = 2;
        m_Timer = 30.0f;
        m_TurnSpeed = 0.0f;
        if (irand() & 1) {
            m_Timer2 = RAD(0.2f);
        } else {
            m_Timer2 = -RAD(0.2f);
        }
        m_Speed.x = 0.0f;
        m_Speed.y = 0.0f;
        m_Speed.z = 0.05f;
        m_Rno2++;
    case HOMING_FLY + 1: {
        dir.x = capVu0Cos(m_TurnSpeed) * rate * 0.1f;
        dir.y = capVu0Sin(m_TurnSpeed) * rate * 0.1f;
        dir.z = 0.0f;
        MtxInitRotVec(mtx, m_Rot, 0);
        m_TurnSpeed += rate * RAD(30.0f);
        m_TurnSpeed = Adjust_theta(m_TurnSpeed);
        *m_pPos += dir;
        if (m_Timer > 0.0f) {
            m_Timer -= rate;
            f32 turn = rate * RAD(6.0f);
            SetTgtTurn(goal, turn);
            dir = goal - *m_pPos;
            length = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
            m_Rot.x += Turn_dest_dir(m_Rot.x, -capVu0Atan2(dir.y, length), turn);
            m_Rot.x = Adjust_theta(m_Rot.x);
        } else {
            m_Speed.z += rate * 0.25f;
            if (CoreSave.getGameLevel() == GAME_LEVEL_MAX) {
                if (m_Speed.z > 2.0f) {
                    m_Speed.z = 2.0f;
                }
            } else {
                if (m_Speed.z > 1.5f) {
                    m_Speed.z = 1.5f;
                }
            }
        }
        MtxInitRotVec(mtx, m_Rot, 0);
        dir = mtx * m_Speed;
        m_Speed.z += rate * 0.005f;
        if (m_Speed.z > 0.2f) {
            m_Speed.z = 0.2f;
        }
        *m_pPos += dir * rate;
        to = *m_pPos;
        if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
            *m_pPos = hit;
            m_Rno2 = HOMING_BURST;
        }
        m_pDamageGive->setKind(DMG_KIND_ENEMY);
        m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
        m_pDamageGive->m_Damage = 60;
        if (m_pTarget) {
            switch (m_pTarget->m_EmKind) {
            case OBJ_ID_EM75:
            default:
                m_pDamageGive->m_Damage = 60;
                break;
            case OBJ_ID_EM76:
                m_pDamageGive->m_Damage = 120;
                break;
            }
        }
        m_pDamageGive->SetDamageCollActive(true);
        m_pDamageGive->SetDamageCollRadius(m_DamageCollNo, 0.3f);
        m_pDamageGive->setHandOn(SE_BLK_CORE, SE_HAND_ON);
        m_pDamageGive->SetDmgGiveHitVec(dir);
        g_EmManage.setOutOfViewMark(*m_pPos);
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            m_Rno2 = HOMING_BURST;
        }
        break;
    }
    case HOMING_BURST:
        KillEffect(this, 8, eEspEraseMode_Both);
        SetEffectPos(eEffDataType_Em75, eEffId_13, 0, *m_pPos, 1.0f, -1);
        Snd.SeCall(SE_BLK_CORE, SE_NO_BOMB, *this, 0, 0, 0, 0);
        m_StateTimer = 2;
        m_Rno2++;
    case HOMING_BURST + 1:
        if (--m_StateTimer <= 0) {
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_fly() {
    f32 rate = g_EmManage.GetSpeedRate();
    cMatrix mtx;
    cVec up;
    switch (m_Rno2) {
    case 0:
        m_LifeTime = 30.0f;
        m_Rno2++;
    case 1: {
        m_Rot.x += rate * RAD(10.0f);
        m_Rot.x = Adjust_theta(m_Rot.x);
        MtxInitRotVec(mtx, m_Rot, 0);
        up.x = 0.0f;
        up.y = -0.1f;
        up.z = 0.0f;
        up *= mtx;
        *m_pPos += up * rate;
        *m_pPos += m_Speed * rate;
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            m_Color.w -= rate * 0.1f;
            if (m_Color.w <= 0.0f) {
                setRno(this, R0_DIE, 0, 0, 0);
            }
        }
        break;
    }
    }
}

void cOmWeapon::R1_jump() {
    f32 rate = g_EmManage.GetSpeedRate();
    cParts *pRoot = getParts(0);
    switch (m_Rno2) {
    case 0: {
        m_Speed.x = 0.0f;
        m_Speed.y = 0.0f;
        m_Speed.z = 0.1f;
        m_FallSpeed = 0.013f;
        cEmBase *pEm = g_EmManage.SearchEma2(*m_pPos, 10.0f);
        m_LifeTime = 30.0f;
        if (pEm) {
            cVec goal;
            goal = *pEm->m_pPos;
            goal.y += 1.8f;
            m_Speed = goal - *m_pPos;
            f32 length = fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z);
            f32 height = m_Speed.y;
            if (height < 0.0f) {
                height = -height;
            }
            f32 time = fpuSqrt(height / m_FallSpeed) + 20.0f;
            m_Speed.y = 0.0f;
            m_Speed = m_Speed.normalize() * (length / time);
            m_Speed.y = m_FallSpeed * 10.0f;
            m_LifeTime = time - 2.0f;
        }
        fpuSqrt(m_Speed.x * m_Speed.x + m_Speed.z * m_Speed.z); /* not used */
        m_Rot.x = RAD(-10.0f);
        m_Rot.y = capVu0Atan2(m_Speed.x, m_Speed.z);
        m_Rot.z = 0.0f;
        m_StateTimer = 1;
        m_RaderMark = 2;
        m_Rno2++;
    }
    case 1:
        if (pRoot) {
            pRoot->m_Rot.y += rate * (PI / 6.0f);
        }
        *m_pPos += m_Speed * rate;
        m_Speed.y -= m_FallSpeed * rate;
        g_EmManage.setOutOfViewMark(*m_pPos);
        m_LifeTime -= rate;
        if (m_LifeTime <= 0.0f) {
            cEma2 *pEm = (cEma2 *)g_EmManage.SearchEma2(*m_pPos, 10.0f);
            if (pEm) {
                pEm->hitByWeapon();
            }
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    }
}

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
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_appear() {
    f32 rate = g_EmManage.GetSpeedRate();
    cParts *pParts = getParts(1);
    switch (m_Rno2) {
    case APPEAR_FADE_IN:
        m_SeTimer = 0;
        m_Color.w = 0.0f;
        m_Rno2++;
    case APPEAR_FADE_IN + 1:
        m_Color.w += rate * 0.1f;
        m_ModelFlag |= MODEL_FADE;
        if (m_Color.w > 1.0f) {
            m_Color.w = 1.0f;
            m_ModelFlag &= ~MODEL_FADE;
            m_Rno2++;
        }
        break;
    case APPEAR_MOVE:
        m_Timer = 30.0f;
        m_Rno2++;
    case APPEAR_MOVE + 1:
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
    case APPEAR_WAIT:
        m_Timer = 60.0f;
        m_Rno2++;
    case APPEAR_WAIT + 1:
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_Rno2++;
        }
        break;
    case APPEAR_FADE_OUT:
        m_Rno2++;
    case APPEAR_FADE_OUT + 1:
        m_ModelFlag |= MODEL_FADE;
        m_Color.w -= rate * 0.1f;
        if (m_Color.w < 0.0f) {
            m_Color.w = 0.0f;
            setRno(this, R0_DIE, 0, 0, 0);
        }
        break;
    }
}

void cOmWeapon::R1_leave() {
    f32 rate = g_EmManage.GetSpeedRate();
    m_MotionSpeed = rate;
    SetMotionStep(this, rate);
    switch (m_Rno2) {
    case LEAVE_WAIT:
        SetMotion(this, DATA(DATA_LEAVE_WAIT), 0, 0, 0.0f, 0, 0);
        m_StateTimer = 0;
        m_Timer = 150.0f;
        m_Rno2++;
    case LEAVE_WAIT + 1:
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
    case LEAVE_GO:
        SetMotion(this, DATA(DATA_LEAVE_GO), 0, 0, 0.0f, 0, 0);
        m_Timer = 90.0f;
        m_Rno2++;
    case LEAVE_GO + 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_ModelFlag |= MODEL_FADE;
            m_Color.w -= rate * 0.1f;
            if (m_Color.w < 0.0f) {
                m_Color.w = 0.0f;
                setRno(this, R0_DIE, 0, 0, 0);
            }
        }
        break;
    }
}

void cOmWeapon::R0_die() {
    m_RaderMark = -1;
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
            setRno(this, R0_MOVE, R1_PARENT, 0, 0);
            m_IsGetEnable = 0;
            calcParentPos();
            calcParts();
            g_CollScr.SetCollEnable(m_ScrName, false);
            if (m_Id == OBJ_ID_OM69 && pParent) {
                if (pParent->m_EmKind == OBJ_ID_EM52) {
                    SetEffect(eEffDataType_Em52, eEffId_0C, this, 0, 8, EFF_OWNER_SAME);
                }
                if (pParent->m_EmKind == OBJ_ID_EM63) {
                    SetEffect(eEffDataType_Em64, eEffId_1D, this, 0, 8, EFF_OWNER_SAME);
                }
            }
        }
    }
}

void cOmWeapon::setMotion() {
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_FallSpeed = 0.0f;
    setRno(this, R0_MOVE, R1_MOTION, 0, 0);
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
        if (ChkLine(from, pos, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::PASS_WEAPON, 0, 0, 0, 0, 0, 0, true)) {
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
        setRno(this, R0_MOVE, R1_FALL, FALL_AIR, 0);
    }
}

void cOmWeapon::setFly() {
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
    cMatrix mtx;
    MtxInitRotY(mtx, Getplayer()->m_Rot.y);
    m_Speed.x = 0.1f;
    m_Speed.y = 0.05f;
    m_Speed.z = -0.1f;
    m_Speed *= mtx;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        setRno(this, R0_MOVE, R1_FLY, 0, 0);
    }
}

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
        setRno(this, R0_MOVE, R1_FALL, FALL_DISCARD, 0);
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
        setRno(this, R0_MOVE, R1_THROW, THROW_FLY, 0);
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
        setRno(this, R0_MOVE, R1_BOOMERANG, BOOMERANG_FLY, 0);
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
        setRno(this, R0_MOVE, R1_THROW_PL, THROW_PL_FLY, 0);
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
        setRno(this, R0_MOVE, R1_ORBIT, ORBIT_RISE, 0);
    }
}

void cOmWeapon::setShot(int isAbove) {
    cPlBase *pPl = Getplayer();
    cVec speed;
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
        speed = *pPl->m_pPos - *m_pPos;
        speed = speed.normalize();
        speed *= 1.0f;
        m_Speed = speed;
        if (!isAbove) {
            setRno(this, R0_MOVE, R1_SHOT, 0, 0);
        } else {
            setRno(this, R0_MOVE, R1_SHOT_ABOVE, SHOT_ABOVE_FOLLOW, 0);
        }
    }
}

void cOmWeapon::setFollow(cGameObj *pTarget) {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.0f;
    m_pTarget = pTarget;
    setRno(this, R0_MOVE, R1_FOLLOW, 0, 0);
}

void cOmWeapon::setDrop() {
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    setRno(this, R0_MOVE, R1_DROP, 0, 0);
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
        setRno(this, R0_MOVE, R1_HOMING, HOMING_FLY, 0);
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
        setRno(this, R0_MOVE, R1_HOMING_2, HOMING_FLY, 0);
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
        setRno(this, R0_MOVE, R1_JUMP, 0, 0);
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
        setRno(this, R0_MOVE, R1_VANISH, 0, 0);
    }
}

void cOmWeapon::setActA0() { setRno(this, R0_MOVE, R1_ACT_A, ACT_A_IDLE, 0); }

void cOmWeapon::setActA2(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_A, ACT_A_ATTACK_0, isBlend); }

void cOmWeapon::setActA4(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_A, ACT_A_COMBO, isBlend); }

void cOmWeapon::setActA6(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_A, ACT_A_ATTACK_1, isBlend); }

void cOmWeapon::setActA12(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_A, ACT_A_ATTACK_3, isBlend); }

void cOmWeapon::setActA8(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_A, ACT_A_REACH, isBlend); }

void cOmWeapon::setActA10() { setRno(this, R0_MOVE, R1_ACT_A, ACT_A_CATCH, 0); }

void cOmWeapon::setActA14(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_A, ACT_A_ATTACK_2, isBlend); }

void cOmWeapon::setActB0() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_IDLE, 0); }

void cOmWeapon::setActB2() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_SHOOT_READY, 0); }

void cOmWeapon::setActB4() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_SHOOT_END, 0); }

void cOmWeapon::setActB6() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_SHOOT_0, 0); }

void cOmWeapon::setActB8() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_SHOOT_VOICE, 0); }

void cOmWeapon::setActB10(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_SHOOT_1, isBlend); }

void cOmWeapon::setActB12(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_ATTACK, isBlend); }

void cOmWeapon::setActB14(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_DAMAGE, isBlend); }

void cOmWeapon::setActB16() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_RECOVER_SHOOT, 0); }

void cOmWeapon::setActB18() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_RECOVER_END, 0); }

void cOmWeapon::setActB20() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_RECOVER, 0); }

void cOmWeapon::setActB22() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_CALL_PARTNER, 0); }

void cOmWeapon::setActB24() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_TAUNT, 0); }

void cOmWeapon::setActB26(u8 isBlend) { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_COMBO, isBlend); }

void cOmWeapon::setActB28() { setRno(this, R0_MOVE, R1_ACT_B, ACT_B_APPEAR, 0); }

void cOmWeapon::setLoop() { setRno(this, R0_MOVE, R1_LOOP, 0, 0); }

void cOmWeapon::setOnce() { setRno(this, R0_MOVE, R1_ONCE, 0, 0); }

void cOmWeapon::setWing() { setRno(this, R0_MOVE, R1_WING, 0, 0); }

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

void cOmWeapon::SetBreak() {
    if (m_pParent) {
        m_PosOld = *m_pParent->m_pPos;
    }
    m_Color.w = 1.0f;
    m_ModelFlag &= ~MODEL_FADE;
    m_pParent = 0;
    m_FallSpeed = 0.013f * 7.0f;
    cParts *pRoot = getParts(0);
    if (pRoot) {
        pRoot->m_pParentParts = this;
        pRoot->m_Rot.x = 0.0f;
        pRoot->m_Rot.y = 0.0f;
        pRoot->m_Rot.z = 0.0f;
        calcParts();
        setRno(this, R0_MOVE, R1_BREAK, 0, 0);
        setMeshDispFromLayer(LAYER_WHOLE, false);
        setMeshDispFromLayer(LAYER_BROKEN, true);
        switch (m_Id) {
        case OBJ_ID_OM61:
        default:
            Snd.SeCall(SE_BLK_CORE, SE_GROUND, *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_OM62:
        case OBJ_ID_OM6D:
        case OBJ_ID_OM75:
        case OBJ_ID_OM77:
        case OBJ_ID_OM78:
        case OBJ_ID_OMA8:
        case OBJ_ID_OMA9:
        case OBJ_ID_OMAA:
        case OBJ_ID_OMAB:
        case OBJ_ID_OMAD:
        case OBJ_ID_OMAE:
        case OBJ_ID_OMB4:
            Snd.SeCall(SE_BLK_CORE, SE_GROUND_2, *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_OM63:
        case OBJ_ID_OM80:
        case OBJ_ID_OMB7:
            Snd.SeCall(SE_BLK_CORE, SE_HAND_ON_BLADE, *this, 0, 0, 0, 0);
            break;
        case OBJ_ID_OMAF:
            Snd.SeCall(SE_BLK_ROOM, SE2_GROUND_OMAF, *this, 0, 0, 0, 0);
        case OBJ_ID_OMB8:
        case OBJ_ID_OMB9:
        case OBJ_ID_OMBA:
            Snd.SeCall(SE_BLK_CORE, SE_SHOT_GONE, *this, 0, 0, 0, 0);
            break;
        }
        for (u32 i = 0; i < PIECE_NUM; i++) {
            if (!getParts(i + 1)) {
                break;
            }
            PIECE *pPiece = &m_Piece[i];
            pPiece->m_Speed.x = fRand1_1() * 0.3f;
            pPiece->m_Speed.y = fRand0_1() * 0.6f;
            pPiece->m_Speed.z = fRand1_1() * 0.3f;
            pPiece->m_RotSpeed.x = fRand1_1() * (PI / 6.0f);
            pPiece->m_RotSpeed.y = fRand1_1() * (PI / 6.0f);
            pPiece->m_RotSpeed.z = fRand1_1() * (PI / 6.0f);
        }
    }
}

void cOmWeapon::reserve() { m_ReserveTime = 450.0f; }

bool cOmWeapon::isReserved() {
    return m_ReserveTime > 0.0f;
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
        if (ChkLine(m_PosOld, *m_pPos, &hit, 0, AK_HIT_INFO::KIND_ANY, 0, &pInfo, 1, 0, 0, 0, 0, true)) {
            if (pInfo->m_Flag & AK_HIT_INFO::FLAG_WATER) {
                SetEffectPos(eEffDataType_Core, eEffId_55, 0, hit, 1.0f, -1);
                Snd.SeCall(SE_BLK_ROOM, SE2_WATER, *m_pPos, 0, 0);
                m_IsSplash = 1;
            }
        }
    }
}

cOmWeapon *cOmWeapon::getSubWeapon() { return m_pSubWeapon; }

void cOmWeapon::clearSubWeapon() { m_pSubWeapon = 0; }
