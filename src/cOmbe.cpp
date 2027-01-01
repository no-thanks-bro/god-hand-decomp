#include <new>
#include "cOmbe.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "capVu0.h"
#include "espSys.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"

static void (cOmbe::*R0_tbl[])() = {
    &cOmbe::R0_move,
    &cOmbe::R0_die
};

cOmbe::cOmbe() {
}

cOmbe::~cOmbe() {
    if (g_DmgManage.ReleaseDamageGive(m_pDamageGive)) {
        m_pDamageGive = 0;
        m_DamageCollNo = -1;
    }
    if (g_DmgManage.ReleaseDamageGive(m_pDamageGiveOthers)) {
        m_pDamageGiveOthers = 0;
        m_DamageCollNoOthers = -1;
    }
    KillEffect(this, 0, eEspEraseMode_2);
}

int cOmbe::Initialize() {
    cOmBase::Initialize();

    for (u32 i = 0; i < getMeshNum(); i++) {
        getMeshPtr(i)->m_Flag |= MESH::NO_DISP;
    }
    m_StateVec.x = 0.0f;
    m_StateVec.y = 0.0f;
    m_StateVec.z = 0.0f;
    m_SwingAng = fRand1_1() * 3.1415927f;
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_1, this);
    if (m_pDamageGive) {
        m_DamageCollNo = m_pDamageGive->AddDamageCollBox(m_Mtx, cVec(0.0f, -0.5f, 0.0f), cVec(0.0f, 0.0f, 0.0f), cVec(0.5f, 1.0f, 0.5f));
        m_pDamageGive->SetDamageCollActive(false);
        m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
        m_pDamageGive->m_Damage = 20;
        m_pDamageGive->SetDmgGiveHitVec(ZeroVec);
        m_pDamageGive->clearHandOn();
    }
    m_pDamageGiveOthers = g_DmgManage.CreateDamageGive(DMG_KIND_0, this);
    if (m_pDamageGiveOthers) {
        m_DamageCollNoOthers = m_pDamageGiveOthers->AddDamageCollSphere(getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.4f);
        m_pDamageGiveOthers->SetDamageCollActive(false);
        m_pDamageGiveOthers->setDamageNo(DAMAGE_NO_OBJ_WEAK);
        m_pDamageGiveOthers->m_Damage = 20;
        m_pDamageGiveOthers->SetDmgGiveHitVec(ZeroVec);
        m_pDamageGiveOthers->clearHandOn();
    }
    m_pShooter = 0;
    m_LifeTime = 210.0f;
    return 1;
}

void cOmbe::Move() {
    if (moveBegin()) {
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollActive(false);
        }
        if (m_pDamageGiveOthers) {
            m_pDamageGiveOthers->SetDamageCollActive(false);
        }
        m_MotionSpeed = g_EmManage.GetSpeedRate();
        (this->*R0_tbl[m_Rno0])();
        moveEnd();
    }
}

void cOmbe::R0_move() {
    f32 rate = g_EmManage.GetSpeedRate();
    m_RaderMark = 2;
    if (m_pDamageGive && m_pDamageGive->m_pHitObj) {
        switch (m_Type) {
        default:
        case OMBE_TYPE_0:
        case OMBE_TYPE_1:
            SetEffectPos((eEffDataType)0xA8, (eEffId)0x10, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_2:
            SetEffectPos((eEffDataType)0xB8, (eEffId)0x5, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_3:
            SetEffectPos((eEffDataType)0x58, (eEffId)0x41, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_11:
        case OMBE_TYPE_12:
        case OMBE_TYPE_13:
            SetEffectPos((eEffDataType)0xAA, (eEffId)0x2, 0, *m_pPos, 1.0f, -1);
            if (m_pShooter) {
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(m_pShooter) + 0x2A, *this, m_pShooter, 0, 0, 0);
                Snd.SeCall(SE_BLK_0, 0x133, *this, 0, 0, 0, 0);
            }
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_14:
            SetEffectPos((eEffDataType)0xBC, (eEffId)0x17, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_15:
            SetEffectPos((eEffDataType)0xBC, (eEffId)0x19, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_18:
            SetEffectPos((eEffDataType)0x58, (eEffId)0x41, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_19:
            SetEffectPos((eEffDataType)0x58, (eEffId)0x41, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_25:
            SetEffectPos((eEffDataType)0xAE, (eEffId)0x8, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_32:
            SetEffectPos((eEffDataType)0xAE, (eEffId)0x8, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_20:
        case OMBE_TYPE_21:
        case OMBE_TYPE_22:
        case OMBE_TYPE_23:
            SetEffectPos((eEffDataType)0x6F, (eEffId)0x2, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_5:
        case OMBE_TYPE_6:
        case OMBE_TYPE_7:
        case OMBE_TYPE_8:
        case OMBE_TYPE_9:
        case OMBE_TYPE_10:
            SetEffectPos((eEffDataType)0xC8, (eEffId)0x3, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_30:
            SetEffectPos((eEffDataType)0xC2, (eEffId)0x4, 0, *m_pPos, 1.0f, -1);
            Snd.SeCall(SE_BLK_0, 2, *this, 0, 0, 0, 0);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_24:
            SetEffectPos((eEffDataType)0xAE, (eEffId)0x8, 0, *m_pPos, 1.0f, -1);
            break;
        case OMBE_TYPE_31:
            SetEffectPos((eEffDataType)0xC2, (eEffId)0xE, 0, *m_pPos, 1.0f, -1);
            Snd.SeCall(SE_BLK_0, 2, *this, 0, 0, 0, 0);
            break;
        case OMBE_TYPE_17:
            SetEffectPos((eEffDataType)0xBD, (eEffId)0x3, 0, *m_pPos, 1.0f, -1);
            break;
        case OMBE_TYPE_26:
        case OMBE_TYPE_27:
        case OMBE_TYPE_28:
            SetEffectPos((eEffDataType)0xAE, (eEffId)0x8, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        case OMBE_TYPE_4:
        case OMBE_TYPE_16:
        case OMBE_TYPE_29:
        case OMBE_TYPE_33:
        case OMBE_TYPE_34:
        case OMBE_TYPE_35:
        case OMBE_TYPE_36:
        case OMBE_TYPE_37:
        case OMBE_TYPE_38:
        case OMBE_TYPE_39:
        case OMBE_TYPE_40:
        case OMBE_TYPE_41:
        case OMBE_TYPE_42:
        case OMBE_TYPE_43:
        case OMBE_TYPE_44:
        case OMBE_TYPE_45:
        case OMBE_TYPE_46:
        case OMBE_TYPE_47:
            break;
        }
    }

    int isCheckWall = 1;
    switch (m_Type) {
    default:
    case OMBE_TYPE_0:
    case OMBE_TYPE_2:
    case OMBE_TYPE_3:
    case OMBE_TYPE_5:
    case OMBE_TYPE_6:
    case OMBE_TYPE_7:
    case OMBE_TYPE_8:
    case OMBE_TYPE_9:
    case OMBE_TYPE_10:
    case OMBE_TYPE_13:
    case OMBE_TYPE_15:
    case OMBE_TYPE_18:
    case OMBE_TYPE_19:
    case OMBE_TYPE_20:
    case OMBE_TYPE_21:
    case OMBE_TYPE_22:
    case OMBE_TYPE_25:
        *m_pPos += m_StateVec * rate;
        break;
    case OMBE_TYPE_30:
    case OMBE_TYPE_31:
    case OMBE_TYPE_32:
        *m_pPos += m_StateVec * rate;
        isCheckWall = 0;
        break;
    case OMBE_TYPE_26: {
        if (m_HomingTime > 0.0f) {
            m_HomingTime -= rate;
            m_StateVec.z += rate * 0.005f;
            if (m_StateVec.z > 0.5f) {
                m_StateVec.z = 0.5f;
            }
            if (capVu0MagnitudeSqXZ(*m_pPos, *Getplayer()->m_pPos) > 16.0f && m_HomingTime > 30.0f) {
                SetTgtTurn(*Getplayer()->m_pPos, rate * 0.09817477f);
            } else if (m_HomingTime > 30.0f) {
                m_HomingTime = 30.0f;
            }
            cMatrix mtx;
            cVec speed;
            MtxInitRotY(mtx, m_Rot.y);
            speed = mtx * m_StateVec;
            *m_pPos += speed * rate;
            isCheckWall = 0;
        } else {
            m_Rno0 = R0_DIE;
            return;
        }
        break;
    }
    case OMBE_TYPE_27:
    case OMBE_TYPE_28: {
        if (m_HomingTime > 0.0f) {
            m_HomingTime -= rate;
            m_StateVec.z += rate * 0.005f;
            if (m_StateVec.z > 0.5f) {
                m_StateVec.z = 0.5f;
            }
            if (capVu0MagnitudeSqXZ(*m_pPos, *Getplayer()->m_pPos) > 16.0f && m_HomingTime > 30.0f) {
                SetTgtTurn(*Getplayer()->m_pPos, rate * 0.024543693f);
            } else if (m_HomingTime > 30.0f) {
                m_HomingTime = 30.0f;
            }
            cMatrix mtx;
            cVec speed;
            MtxInitRotY(mtx, m_Rot.y);
            speed = mtx * m_StateVec;
            *m_pPos += speed * rate;
            isCheckWall = 0;
        } else {
            m_Rno0 = R0_DIE;
            return;
        }
        break;
    }
    case OMBE_TYPE_12:
    case OMBE_TYPE_14:
        *m_pPos += m_StateVec * rate;
        m_SwingAng += rate * 0.5235988f;
        m_SwingAng = Adjust_theta(m_SwingAng);
        m_pPos->y += capVu0Sin(m_SwingAng) * 0.02f * rate;
        break;
    case OMBE_TYPE_11: {
        if (m_HomingTime > 0.0f) {
            m_HomingTime -= rate;
            if (capVu0MagnitudeSqXZ(*m_pPos, *Getplayer()->m_pPos) > 9.0f) {
                SetTgtTurn(*Getplayer()->m_pPos, rate * 0.15707964f);
            } else if (m_LifeTime > 60.0f) {
                m_LifeTime = 60.0f;
            }
            cMatrix mtx;
            cVec speed;
            MtxInitRotY(mtx, m_Rot.y);
            speed = mtx * m_StateVec;
            *m_pPos += speed * rate;
            m_SwingAng += rate * 0.2617994f;
            m_SwingAng = Adjust_theta(m_SwingAng);
            m_pPos->y += capVu0Sin(m_SwingAng) * 0.1f * rate;
        } else {
            SetEffectPos((eEffDataType)0xAA, (eEffId)2, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        }
        break;
    }
    case OMBE_TYPE_41:
    case OMBE_TYPE_42:
    case OMBE_TYPE_43:
    case OMBE_TYPE_46:
    case OMBE_TYPE_47:
        *m_pPos += m_StateVec;
        break;
    case OMBE_TYPE_4:
        *m_pPos += m_StateVec * rate;
        m_EffTimer -= rate;
        if (m_EffTimer <= 0.0f) {
            if (m_EffNum) {
                cVec pos;
                pos = *m_pPos;
                pos.y = getGroundHeight(pos);
                SetEffectPos((eEffDataType)0x0, (eEffId)0x36, 0, pos, 1.0f, -1);
                m_EffTimer = 3.0f;
                m_EffNum--;
            } else {
                m_Rno0 = R0_DIE;
            }
        }
        break;
    case OMBE_TYPE_16:
        *m_pPos += m_StateVec * rate;
        m_EffTimer -= rate;
        if (m_EffTimer <= 0.0f) {
            if (m_EffNum) {
                cVec pos;
                pos = *m_pPos;
                pos.y = getGroundHeight(pos);
                SetEffectPos((eEffDataType)0xBC, (eEffId)0x1A, 0, pos, 1.0f, -1);
                m_EffTimer = 3.0f;
                m_EffNum--;
            } else {
                m_Rno0 = R0_DIE;
            }
        }
        break;
    case OMBE_TYPE_24:
        *m_pPos += m_StateVec * rate;
        m_EffTimer -= rate;
        if (m_EffTimer <= 0.0f) {
            if (m_EffNum) {
                cVec pos;
                pos = *m_pPos;
                pos.y = getGroundHeight(pos);
                SetEffectPos((eEffDataType)0xAE, (eEffId)0x7, 0, pos, 1.0f, -1);
                m_EffTimer = 3.0f;
                m_EffNum--;
            } else {
                m_Rno0 = R0_DIE;
            }
        }
        break;
    case OMBE_TYPE_23: {
        *m_pPos += m_StateVec * rate;
        f32 height = getGroundHeight(*m_pPos) + 0.1f;
        if (m_pPos->y - 2.0f < height) {
            m_pPos->y = height;
        }
        m_EffTimer -= rate;
        if (m_EffTimer <= 0.0f) {
            cVec pos;
            pos = *m_pPos;
            pos.y = height - 0.1f;
            SetEffectPos(eEffDataType_0, (eEffId)0x60, 0, pos, 1.0f, -1);
            m_EffTimer = 5.0f;
        }
        break;
    }
    case OMBE_TYPE_29:
        *m_pPos += m_StateVec * rate;
        break;
    case OMBE_TYPE_17:
        m_StateVec.y -= m_Gravity * rate;
        *m_pPos += m_StateVec * rate;
        break;
    case OMBE_TYPE_44:
    case OMBE_TYPE_45:
        *m_pPos += m_StateVec;
        m_EffTimer -= 1.0f;
        if (m_EffTimer <= 0.0f) {
            if (m_EffNum) {
                cVec pos;
                pos = *m_pPos;
                pos.y = getGroundHeight(pos);
                m_EffTimer = 3.0f;
                m_EffNum--;
            } else {
                m_Rno0 = R0_DIE;
            }
        }
        break;
    case OMBE_TYPE_1: {
        if (m_HomingTime > 0.0f) {
            m_HomingTime -= rate;
            m_StateVec.z += rate * 0.005f;
            if (m_StateVec.z > 0.2f) {
                m_StateVec.z = 0.2f;
            }
            if (capVu0MagnitudeSqXZ(*m_pPos, *Getplayer()->m_pPos) > 16.0f) {
                SetTgtTurn(*Getplayer()->m_pPos, rate * 0.07853982f);
            }
            cMatrix mtx;
            cVec speed;
            MtxInitRotY(mtx, m_Rot.y);
            speed = mtx * m_StateVec;
            *m_pPos += speed * rate;
        } else {
            SetEffectPos((eEffDataType)0xA8, (eEffId)0x10, 0, *m_pPos, 1.0f, -1);
            m_Rno0 = R0_DIE;
            return;
        }
        break;
    }
    case OMBE_TYPE_33:
    case OMBE_TYPE_34:
    case OMBE_TYPE_35:
    case OMBE_TYPE_36:
    case OMBE_TYPE_37:
    case OMBE_TYPE_38:
    case OMBE_TYPE_39:
    case OMBE_TYPE_40:
        isCheckWall = 0;
        break;
    }

    if (isCheckWall) {
        cVec hit;
        if (ChkLine(m_PosOld, *m_pPos, &hit, 0, 1, 0x13C, 0, 0, 0, 0, 0, 0, true)) {
            switch (m_Type) {
            default:
            case OMBE_TYPE_0:
                SetEffectPos((eEffDataType)0xA8, (eEffId)0x10, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_2:
                SetEffectPos((eEffDataType)0xB8, (eEffId)0x5, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_1:
                SetEffectPos((eEffDataType)0xA8, (eEffId)0x10, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_3:
                SetEffectPos((eEffDataType)0x58, (eEffId)0x41, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_11:
            case OMBE_TYPE_12:
            case OMBE_TYPE_13:
                SetEffectPos((eEffDataType)0xAA, (eEffId)0x2, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_14:
                SetEffectPos((eEffDataType)0xBC, (eEffId)0x17, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_15:
                SetEffectPos((eEffDataType)0xBC, (eEffId)0x19, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_18:
                SetEffectPos((eEffDataType)0x58, (eEffId)0x41, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_19:
                SetEffectPos((eEffDataType)0x58, (eEffId)0x41, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_25:
                SetEffectPos((eEffDataType)0xAE, (eEffId)0x8, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_20:
            case OMBE_TYPE_21:
            case OMBE_TYPE_22:
            case OMBE_TYPE_23:
                SetEffectPos((eEffDataType)0x6F, (eEffId)0x2, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_5:
            case OMBE_TYPE_6:
            case OMBE_TYPE_7:
            case OMBE_TYPE_8:
            case OMBE_TYPE_9:
            case OMBE_TYPE_10:
                SetEffectPos((eEffDataType)0xC8, (eEffId)0x3, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_17:
                SetEffectPos((eEffDataType)0xBD, (eEffId)0x3, 0, hit, 1.0f, -1);
                break;
            case OMBE_TYPE_26:
            case OMBE_TYPE_27:
            case OMBE_TYPE_28:
                SetEffectPos((eEffDataType)0x0, (eEffId)0x3D, 0, *m_pPos, 1.0f, -1);
                break;
            case OMBE_TYPE_41:
            case OMBE_TYPE_42:
            case OMBE_TYPE_43:
            case OMBE_TYPE_47:
                SetEffectPos((eEffDataType)0x0, (eEffId)0x3D, 0, *m_pPos, 1.0f, -1);
                break;
            case OMBE_TYPE_4:
            case OMBE_TYPE_16:
            case OMBE_TYPE_24:
            case OMBE_TYPE_29:
            case OMBE_TYPE_30:
            case OMBE_TYPE_31:
            case OMBE_TYPE_32:
            case OMBE_TYPE_44:
            case OMBE_TYPE_45:
            case OMBE_TYPE_46:
                break;
            }
            m_Rno0 = R0_DIE;
            return;
        }
    }

    if (m_pDamageGive) {
        cVec ofs;
        cVec size;
        cVec rot;
        ofs.x = 0.0f;
        ofs.y = -0.5f;
        ofs.z = 0.0f;
        size.x = 0.5f;
        size.y = 1.0f;
        size.z = 0.5f;
        m_pDamageGive->SetDamageCollActive(true);
        switch (m_Type) {
        default:
        case OMBE_TYPE_0:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 60;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            ofs.x = 0.0f;
            ofs.y = -1.0f;
            ofs.z = 0.0f;
            size.x = 1.0f;
            size.y = 2.0f;
            size.z = 1.0f;
            break;
        case OMBE_TYPE_2:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 100;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            ofs.x = 0.0f;
            ofs.y = -3.0f;
            ofs.z = 0.0f;
            size.x = 2.0f;
            size.y = 6.0f;
            size.z = 1.0f;
            break;
        case OMBE_TYPE_1:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 60;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            ofs.x = 0.0f;
            ofs.y = -1.0f;
            ofs.z = 0.0f;
            size.x = 1.0f;
            size.y = 2.0f;
            size.z = 1.0f;
            break;
        case OMBE_TYPE_3:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 30;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            ofs.x = 0.0f;
            ofs.y = -0.3f;
            ofs.z = 0.0f;
            size.x = 0.3f;
            size.y = 0.6f;
            size.z = 0.3f;
            break;
        case OMBE_TYPE_13:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 60;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_12:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 40;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_DIZZY);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_15:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 60;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
            break;
        case OMBE_TYPE_14:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 40;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_DIZZY);
            break;
        case OMBE_TYPE_11:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 0;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL03);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            ofs.x = 0.0f;
            ofs.y = -1.0f;
            ofs.z = 0.0f;
            size.x = 0.5f;
            size.y = 2.0f;
            size.z = 2.0f;
            break;
        case OMBE_TYPE_16:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 80;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_18:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 40;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            m_pDamageGive->setHandOn(0, 0xF0);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            ofs.x = 0.0f;
            ofs.y = -0.3f;
            ofs.z = 0.0f;
            size.x = 0.3f;
            size.y = 0.6f;
            size.z = 0.3f;
            break;
        case OMBE_TYPE_19:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 50;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_20:
        case OMBE_TYPE_21:
        case OMBE_TYPE_22:
        case OMBE_TYPE_23:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 50;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_5:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 40;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            ofs.x = 0.0f;
            ofs.y = -0.3f;
            ofs.z = 0.0f;
            size.x = 0.3f;
            size.y = 0.6f;
            size.z = 0.3f;
            break;
        case OMBE_TYPE_6:
        case OMBE_TYPE_7:
        case OMBE_TYPE_8:
        case OMBE_TYPE_9:
        case OMBE_TYPE_10:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 40;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            ofs.x = 0.0f;
            ofs.y = -0.3f;
            ofs.z = 0.0f;
            size.x = 0.3f;
            size.y = 0.6f;
            size.z = 0.3f;
            break;
        case OMBE_TYPE_30:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 70;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            ofs.x = 0.0f;
            ofs.y = -0.3f;
            ofs.z = 0.2f;
            size.x = 0.6f;
            size.y = 0.6f;
            size.z = 0.6f;
            break;
        case OMBE_TYPE_4:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 40;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_24:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 60;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            ofs.x = 0.0f;
            ofs.y = -1.0f;
            ofs.z = 0.0f;
            size.x = 0.5f;
            size.y = 3.0f;
            size.z = 1.0f;
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_31:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 100;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_HEAVY);
            ofs.x = 0.0f;
            ofs.y = -1.0f;
            ofs.z = 0.0f;
            size.x = 0.5f;
            size.y = 3.0f;
            size.z = 1.0f;
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_26:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 120;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            ofs.x = -0.3f;
            ofs.y = -1.0f;
            ofs.z = 0.0f;
            size.x = 2.1f;
            size.y = 2.0f;
            size.z = 0.5f;
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_27:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 180;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            ofs.x = -0.3f;
            ofs.y = -1.0f;
            ofs.z = 0.0f;
            size.x = 2.1f;
            size.y = 2.0f;
            size.z = 0.5f;
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_28:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 180;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            ofs.x = 0.3f;
            ofs.y = -1.0f;
            ofs.z = 0.0f;
            size.x = 2.1f;
            size.y = 2.0f;
            size.z = 0.5f;
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            break;
        case OMBE_TYPE_41:
            m_pDamageGive->setKind(DMG_KIND_0);
            m_pDamageGive->setDamageNo(DAMAGE_NO_LAUNCH_GOD);
            m_pDamageGive->m_Damage = 1500;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            rot = m_Rot;
            if (irand() & 1) {
                rot.y += 0.2617994f;
            } else {
                rot.y -= 0.2617994f;
            }
            rot.y = Adjust_theta(rot.y);
            m_pDamageGive->SetDmgGiveHitVecDir(rot);
            ofs.x = 0.0f;
            ofs.y = -2.0f;
            ofs.z = 0.0f;
            size.x = 2.0f;
            size.y = 4.0f;
            size.z = 2.0f;
            break;
        case OMBE_TYPE_42:
        case OMBE_TYPE_43:
            m_pDamageGive->setKind(DMG_KIND_0);
            m_pDamageGive->setDamageNo(DAMAGE_NO_LAUNCH_GOD);
            m_pDamageGive->m_Damage = 2000;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            rot = m_Rot;
            if (irand() & 1) {
                rot.y += 0.17453292f;
            } else {
                rot.y -= 0.17453292f;
            }
            rot.y = Adjust_theta(rot.y);
            m_pDamageGive->SetDmgGiveHitVecDir(rot);
            ofs.x = 0.0f;
            ofs.y = -2.0f;
            ofs.z = 0.0f;
            size.x = 2.0f;
            size.y = 4.0f;
            size.z = 2.0f;
            break;
        case OMBE_TYPE_47:
            m_pDamageGive->setKind(DMG_KIND_0);
            m_pDamageGive->setDamageNo(DAMAGE_NO_BLOW_BACK_GOD);
            m_pDamageGive->m_Damage = 280;
            rot = m_Rot;
            if (irand() & 1) {
                rot.y += 0.17453292f;
            } else {
                rot.y -= 0.17453292f;
            }
            rot.y = Adjust_theta(rot.y);
            m_pDamageGive->SetDmgGiveHitVecDir(rot);
            ofs.x = 0.0f;
            ofs.y = -2.0f;
            ofs.z = 0.0f;
            size.x = 2.0f;
            size.y = 4.0f;
            size.z = 2.0f;
            break;
        case OMBE_TYPE_44:
            m_pDamageGive->setKind(DMG_KIND_0);
            m_pDamageGive->setDamageNo(DAMAGE_NO_BLOW_BACK_GOD);
            m_pDamageGive->m_Damage = 80;
            rot = m_Rot;
            if (irand() & 1) {
                rot.y += 0.17453292f;
            } else {
                rot.y -= 0.17453292f;
            }
            rot.y = Adjust_theta(rot.y);
            m_pDamageGive->SetDmgGiveHitVecDir(rot);
            ofs.x = 0.0f;
            ofs.y = -1.5f;
            ofs.z = 0.0f;
            size.x = 0.7f;
            size.y = 3.0f;
            size.z = 2.0f;
            break;
        case OMBE_TYPE_45:
            m_pDamageGive->setKind(DMG_KIND_0);
            m_pDamageGive->setDamageNo(DAMAGE_NO_BLOW_BACK_GOD);
            m_pDamageGive->m_Damage = 200;
            rot = m_Rot;
            if (irand() & 1) {
                rot.y += 0.17453292f;
            } else {
                rot.y -= 0.17453292f;
            }
            rot.y = Adjust_theta(rot.y);
            m_pDamageGive->SetDmgGiveHitVecDir(rot);
            ofs.x = 0.0f;
            ofs.y = -1.5f;
            ofs.z = 0.0f;
            size.x = 1.5f;
            size.y = 3.0f;
            size.z = 2.0f;
            break;
        case OMBE_TYPE_46:
            m_pDamageGive->setKind(DMG_KIND_0);
            m_pDamageGive->setDamageNo(DAMAGE_NO_BLOW_BACK_GOD);
            m_pDamageGive->m_Damage = 140;
            rot = m_Rot;
            m_pDamageGive->SetDmgGiveHitVecDir(rot);
            ofs.x = 0.0f;
            ofs.y = -0.5f;
            ofs.z = 0.0f;
            size.x = 6.0f;
            size.y = 1.0f;
            size.z = 2.0f;
            break;
        case OMBE_TYPE_25:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 60;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN1);
            ofs.x = 0.0f;
            ofs.y = -0.3f;
            ofs.z = 0.0f;
            size.x = 5.0f;
            size.y = 0.6f;
            size.z = 1.0f;
            break;
        case OMBE_TYPE_32:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 100;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_HEAVY);
            ofs.x = 0.0f;
            ofs.y = -0.3f;
            ofs.z = 0.0f;
            size.x = 5.0f;
            size.y = 0.6f;
            size.z = 1.0f;
            break;
        case OMBE_TYPE_29:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 40;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_HEAVY);
            if (m_pDamageGiveOthers) {
                m_pDamageGiveOthers->SetDamageCollActive(true);
            }
            size.x = 1.0f;
            size.y = 0.5f;
            size.z = 0.5f;
            break;
        case OMBE_TYPE_17:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 0;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_SCREEN4);
            size.x = 1.0f;
            size.y = 0.5f;
            size.z = 1.0f;
            break;
        case OMBE_TYPE_33:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 200;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.0f;
            size.x = 7.0f;
            size.y = 2.0f;
            size.z = 25.0f;
            break;
        case OMBE_TYPE_34:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 200;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.0f;
            size.x = 7.0f;
            size.y = 2.0f;
            size.z = 55.0f;
            break;
        case OMBE_TYPE_35:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 120;
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.0f;
            size.x = 5.0f;
            size.y = 2.0f;
            size.z = 5.0f;
            break;
        case OMBE_TYPE_36:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 120;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
            ofs.x = 4.0f;
            ofs.y = 0.0f;
            ofs.z = 0.0f;
            size.x = 6.0f;
            size.y = 2.0f;
            size.z = 8.0f;
            break;
        case OMBE_TYPE_37:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 80;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.0f;
            size.x = 3.0f;
            size.y = 2.0f;
            size.z = 3.0f;
            break;
        case OMBE_TYPE_38:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 80;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
            ofs.x = 1.0f;
            ofs.y = 1.0f;
            ofs.z = 0.0f;
            size.x = 4.0f;
            size.y = 2.0f;
            size.z = 4.0f;
            break;
        case OMBE_TYPE_39:
        case OMBE_TYPE_40:
            m_pDamageGive->setKind(DMG_KIND_1);
            m_pDamageGive->m_Damage = 100;
            m_pDamageGive->SetDmgGiveHitVecDir(m_Rot);
            m_pDamageGive->setDamageNo(DAMAGE_NO_PL_DOWN);
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.0f;
            size.x = 8.0f;
            size.y = 2.0f;
            size.z = 10.0f;
            break;
        }
        m_pDamageGive->SetDamageCollOffset(ofs);
        m_pDamageGive->SetDamageCollSize(size);
    }

    m_LifeTime -= rate;
    if (m_LifeTime <= 0.0f) {
        m_Rno0 = R0_DIE;
    }
}

void cOmbe::R0_die() {
    m_RaderMark = -1;
    KillEffect(this, 0, eEspEraseMode_2);
    dieCommon();
}

void cOmbe::SetSpeed(cGameObj *pShooter, const cVec &speed, OMBE_TYPE type) {
    m_StateVec = speed;
    m_pDamageGive->SetDmgGiveHitVec(m_StateVec);
    m_pDamageGiveOthers->SetDmgGiveHitVec(m_StateVec);
    m_Rot.y = capVu0Atan2(speed.x, speed.z);
    m_pShooter = pShooter;
    calcParts();
    m_Type = type;
    switch (type) {
    default:
    case OMBE_TYPE_0:
        SetEffect((eEffDataType)0xA8, (eEffId)0xF, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_2:
        SetEffect((eEffDataType)0xB8, (eEffId)0x4, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_1:
        SetEffect((eEffDataType)0xA8, (eEffId)0x15, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_StateVec.x = 0.0f;
        m_StateVec.y = 0.0f;
        m_StateVec.z = 0.05f;
        m_Rot.y += fRand1_1() * 0.5235988f;
        m_Rot.y = Adjust_theta(m_Rot.y);
        break;
    case OMBE_TYPE_3:
        SetEffect((eEffDataType)0x58, (eEffId)0x40, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_11:
        m_StateVec.x = 0.0f;
        m_StateVec.y = 0.0f;
        m_StateVec.z = 0.2f;
        SetEffect((eEffDataType)0xAA, (eEffId)1, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_LifeTime = 300.0f;
        break;
    case OMBE_TYPE_12:
        SetEffect((eEffDataType)0xAA, (eEffId)0x9, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_13:
        SetEffect((eEffDataType)0xAA, (eEffId)0x9, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_14:
        SetEffect((eEffDataType)0xBC, (eEffId)0x16, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_15:
        SetEffect((eEffDataType)0xBC, (eEffId)0x18, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_18:
        SetEffect((eEffDataType)0x58, (eEffId)0x8E, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_19:
        SetEffect((eEffDataType)0x58, (eEffId)0x40, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_25:
        SetEffect((eEffDataType)0xAE, (eEffId)0x6, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_31:
        SetEffect((eEffDataType)0xC2, (eEffId)0xD, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_LifeTime = 150.0f;
        break;
    case OMBE_TYPE_32:
        SetEffect((eEffDataType)0xAE, (eEffId)0x6, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_LifeTime = 150.0f;
        break;
    case OMBE_TYPE_23:
        SetEffect((eEffDataType)0x6F, (eEffId)0x3, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_EffTimer = 3.0f;
        break;
    case OMBE_TYPE_20:
    case OMBE_TYPE_21:
        SetEffect((eEffDataType)0x6F, (eEffId)0x1, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_22:
        SetEffect((eEffDataType)0x6F, (eEffId)0xD, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_4:
    case OMBE_TYPE_16:
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(pShooter) + 0x23, *this, pShooter, 0, 0, 0);
    case OMBE_TYPE_24:
        m_EffNum = 10;
        m_EffTimer = 3.0f;
        break;
    case OMBE_TYPE_29:
        m_LifeTime = 15.0f;
        break;
    case OMBE_TYPE_17:
        SetEffect((eEffDataType)0xBD, (eEffId)0x2, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_LifeTime = 60.0f;
        m_Gravity = 0.013f;
        break;
    case OMBE_TYPE_5:
        SetEffect((eEffDataType)0xC8, (eEffId)0x1, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_6:
        SetEffect((eEffDataType)0xC8, (eEffId)0x5, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_7:
        SetEffect((eEffDataType)0xC8, (eEffId)0x6, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_8:
        SetEffect((eEffDataType)0xC8, (eEffId)0x8, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_9:
        SetEffect((eEffDataType)0xC8, (eEffId)0x7, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_10:
        SetEffect((eEffDataType)0xC8, (eEffId)0x2, this, 0, 0, (cObj *)0xFFFFFFFF);
        break;
    case OMBE_TYPE_30:
        SetEffect((eEffDataType)0xC2, (eEffId)0x3, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_LifeTime = 90.0f;
        break;
    case OMBE_TYPE_26:
    case OMBE_TYPE_27:
        SetEffect((eEffDataType)0x0, (eEffId)0x3C, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_LifeTime = 150.0f;
        m_StateVec.x = 0.0f;
        m_StateVec.y = 0.0f;
        m_StateVec.z = 0.3f;
        break;
    case OMBE_TYPE_28:
        SetEffect((eEffDataType)0x0, (eEffId)0x37, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_LifeTime = 150.0f;
        m_StateVec.x = 0.0f;
        m_StateVec.y = 0.0f;
        m_StateVec.z = 0.3f;
        break;
    case OMBE_TYPE_33:
    case OMBE_TYPE_34:
    case OMBE_TYPE_35:
    case OMBE_TYPE_36:
    case OMBE_TYPE_37:
    case OMBE_TYPE_38:
    case OMBE_TYPE_39:
    case OMBE_TYPE_40:
        m_LifeTime = 0.0f;
        break;
    case OMBE_TYPE_41:
    case OMBE_TYPE_43:
        SetEffect((eEffDataType)0x0, (eEffId)0x37, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_LifeTime = 150.0f;
        break;
    case OMBE_TYPE_42:
        SetEffect((eEffDataType)0x0, (eEffId)0x3C, this, 0, 0, (cObj *)0xFFFFFFFF);
        m_LifeTime = 150.0f;
        break;
    case OMBE_TYPE_46:
        m_LifeTime = 150.0f;
        break;
    case OMBE_TYPE_47:
        m_LifeTime = 150.0f;
        break;
    case OMBE_TYPE_44:
    case OMBE_TYPE_45:
        m_EffTimer = 3.0f;
        m_EffNum = 20;
        m_LifeTime = 150.0f;
        break;
    }
    switch (CoreSave.getGameLevel()) {
    case GAME_LEVEL_1:
    default:
        m_HomingTime = 150.0f;
        break;
    case GAME_LEVEL_2:
        m_HomingTime = 210.0f;
        break;
    case GAME_LEVEL_3:
        m_HomingTime = 270.0f;
        break;
    case GAME_LEVEL_4:
        m_HomingTime = 270.0f;
        break;
    case GAME_LEVEL_MAX:
        m_HomingTime = 360.0f;
        break;
    }
    if (m_pDamageGiveOthers) {
        m_pDamageGiveOthers->m_pSkipObj = pShooter;
    }
}
