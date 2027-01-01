#include <new>
#include "cEm63.h"
#include "cOmbe.h"
#include "Sys.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEm00.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEmManage.h"
#include "dbObj.h"
#include "cHeatSys.h"
#include "fpu.h"
#include "cOmWeapon.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "capVu0.h"
#include "espSys.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"
#include "turn.h"

static void (cEm63::*R0_tbl[])() = {
    &cEm63::R0_move,
    &cEm63::R0_damage,
    &cEm63::R0_die
};

static void (cEm63::*R1_move_func[])() = {
    &cEm63::R1_move_stand,
    &cEm63::R1_move_shoot,
    &cEm63::R1_move_taunt,
    &cEm63::R1_move_catch21,
    &cEm63::R1_move_damage,
    &cEm63::R1_move_damageBlowBack,
    &cEm63::R1_move_damageBlowFar,
    &cEm63::R1_move_dizzy,
    &cEm63::R1_move_catched37,
    &cEm63::R1_move_damageFloat,
    &cEm63::R1_move_damageDown
};


cEm63::cEm63() {
    m_pClassName = "cEm63";
}

cEm63::~cEm63() {
    KillMotionEffect(this);
    Release();
}

int cEm63::Initialize() {
    SET_EM_DATA set;
    m_EmKind = OBJ_ID_EM63;
    set.m_Pos.x = 0.0f;
    set.m_Pos.y = 0.0f;
    set.m_Pos.z = 0.0f;
    set.m_AngY = 0.0f;
    if (!initModel()) {
        return 0;
    }
    cEmBase::setup(&set, 0);
    m_Rno0 = R0_MOVE;
    m_Rno1 = MOVE_STAND;
    m_Rno2 = 0;
    m_Rno3 = 0;
    m_pParent = 0;
    m_ParentParts = 0;
    SetMotion(this, m_pData[4] + (u32)m_pData, m_pData[5] + (u32)m_pData, 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    m_HpBarOff = 1;
    g_CollSolidManage.SetActive(this, false);
    setRotationOrder(4);
    initHp(1);
    m_pDamageTake = 0;
    if (m_EmKind != OBJ_ID_EM63) {
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    g_EmdManager.setData(OBJ_ID_OM69, (void *)(m_pData[3] + (u32)m_pData));
    m_pWeapon = (cOmWeapon *)CreateObj(OBJ_ID_OM69, OBJ_ID_NONE);
    if (m_pWeapon) {
        cVec pos;
        cVec rot;
        m_pWeapon->Initialize();
        *m_pWeapon->m_pPos = *m_pPos;
        m_pWeapon->m_PosOld = *m_pPos;
        m_pWeapon->m_Rot.set(0.0f, 0.0f, 0.0f);
        pos.set(0.0f, 0.0f, 0.0f);
        rot.set(0.0f, 0.0f, 0.0f);
        m_pWeapon->setParent(this, 18, pos, rot);
        m_pWeapon->setLoop();
    }
    m_RaderMark = -1;
    m_LockOff = 1;
    m_ShootWait = 0.0f;
    m_FallSpeed = 0;
    m_Gravity = 0.02f;
    m_TurnAng = 0.0f;
    return 1;
}

void cEm63::Release() {
    g_CollSolidManage.ReleaseUnit(this);
    if (m_pWeapon) {
        m_pWeapon->dieCommon();
        m_pWeapon = 0;
    }
}

void cEm63::Move() {
    cEm00 *pEm = m_pParent;
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    if (pEm) {
        m_MotionSpeed = pEm->m_MotionSpeed;
    } else {
        m_MotionSpeed = g_EmManage.GetSpeedRate();
    }
    SetMotionStep(this, m_MotionSpeed);
    m_TgtDistSq = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
    checkDamage();
    m_Flag &= ~(FLAG_SHOOT | FLAG_TURN);
    if (m_ShootWait > 0.0f) {
        m_ShootWait -= m_MotionSpeed;
    }
    (this->*R0_tbl[m_Rno0])();
    SetSeqEffect();
    cParts *pParts = getParts(0);
    if (pParts && pEm) {
        f32 ang;
        if (m_Flag & FLAG_TURN) {
            ang = Turn_dest(*pEm->m_pPos, pEm->m_Rot.y, *Getplayer()->m_pPos, PI);
        } else {
            ang = 0.0f;
        }
        m_TurnAng += Turn_dest_dir(m_TurnAng, ang, m_MotionSpeed * (PI / 64.0f));
        m_TurnAng = Adjust_theta(m_TurnAng);
        pParts->m_Rot.y = m_TurnAng;
    }
    calcParentPos();
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    moveSwing();
    g_CollSolidManage.SetActive(this, false);
    m_PosOld = *m_pPos;
}

void cEm63::checkDamage() {
    if (m_EmKind == OBJ_ID_EM63) {
        return;
    }
    if (m_Hp <= 0) {
        return;
    }
    if (m_pDamageTake == 0) {
        return;
    }
    if (!flagTest(m_pDamageTake->m_TakeFlag, 0)) {
        return;
    }
    if (m_MutekiTime > 0.0f) {
        return;
    }
    Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
    cParts *pParts = getParts(4);
    if (pParts) {
        SetEffectPos((eEffDataType)0x58, (eEffId)0x10, 0, *pParts->m_pPos, 1.0f, -1);
    }
    m_MutekiTime = 3.0f;
    setHp(0);
    m_Rno0 = R0_DIE;
    m_Rno1 = DIE_MOTION;
    m_Rno2 = 0;
    m_Rno3 = 0;
}

void cEm63::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
}

void cEm63::R1_move_stand() {
    cPlBase *pPl = Getplayer();
    cEm00 *pEm = m_pParent;
    m_Flag |= FLAG_TURN;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[4] + (u32)m_pData, m_pData[5] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (!moveMotion(this)) {
            break;
        }
        if (pPl->m_Hp <= 0) {
            break;
        }
        if (m_ShootWait > 0.0f) {
            break;
        }
        if (pEm && pEm->m_Hp > 0) {
            int isShoot = 0;
            if (pEm->m_TgtDistSq > 36.0f) {
                isShoot = 1;
            }
            if (pEm->m_PlayerAngAbs > PI / 6.0f) {
                isShoot = 1;
            }
            if (CoreSave.getGameLevel() >= GAME_LEVEL_3 && pEm->m_Hp <= pEm->m_HpMax / 2) {
                isShoot = 1;
            }
            if (CoreSave.getGameLevel() >= GAME_LEVEL_MAX) {
                isShoot = 1;
            }
            if (isShoot) {
                cParts *pParts = getParts(0);
                if (pParts) {
                    cVec dir;
                    dir.x = 0.0f;
                    dir.y = 0.0f;
                    dir.z = 1.0f;
                    dir *= pParts->m_Mtx;
                    dir -= *pParts->m_pPos;
                    f32 ang = capVu0Atan2(dir.x, dir.z);
                    f32 turn = Turn_dest(*pParts->m_pPos, ang, *Getplayer()->m_pPos, PI);
                    turn = absF(turn);
                    if (turn < PI / 6.0f) {
                        if ((pEm->m_TgtDistSq > 100.0f && (irand() & 1) && CoreSave.getGameLevel() < GAME_LEVEL_3) || CoreSave.getGameLevel() == GAME_LEVEL_1) {
                            setRno(this, R0_MOVE, MOVE_TAUNT, 0, 0);
                        } else {
                            setRno(this, R0_MOVE, MOVE_SHOOT, 0, 0);
                            m_ShootWait = 450.0f;
                        }
                    }
                }
            }
        }
        break;
    }
}

void cEm63::R1_move_shoot() {
    m_Flag |= FLAG_SHOOT | FLAG_TURN;
    switch (m_Rno2) {
    case 0:
        m_Rno3 = irand() & 1;
        if (m_Rno3) {
            SetMotion(this, m_pData[6] + (u32)m_pData, m_pData[7] + (u32)m_pData, 5, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0xBC, (eEffId)30, 0, eEspEraseMode_2, m_pWeapon);
        } else {
            SetMotion(this, m_pData[8] + (u32)m_pData, m_pData[9] + (u32)m_pData, 5, 0.0f, 0, 0);
            SetMotionEffect(this, (eEffDataType)0xBC, (eEffId)31, 0, eEspEraseMode_2, m_pWeapon);
        }
        m_WorkI[0] = 1;
        m_WorkTime[0] = 0.0f;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    if (m_SeqFlag & SEQ_BLOW1) {
        if (m_Rno3) {
            m_WorkTime[0] -= m_MotionSpeed;
            if (m_WorkTime[0] <= 0.0f) {
                m_WorkTime[0] = 6.0f;
                shoot(m_Rno3, 0);
            }
        } else {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                shoot(m_Rno3, 0);
            }
        }
    } else {
        m_WorkI[0] = 1;
    }
}

void cEm63::R1_move_taunt() {
    m_Flag |= FLAG_SHOOT | FLAG_TURN;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[48] + (u32)m_pData, m_pData[49] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_WorkTime[0] = 15.0f;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            if (m_WorkTime[0] <= 0.0f) {
                switch (irand() % 5) {
                case 0:
                default:
                    Snd.SeCall(SE_BLK_EM, 10, *this, 0, 0, 0, 0);
                    break;
                case 1:
                    Snd.SeCall(SE_BLK_EM, 11, *this, 0, 0, 0, 0);
                    break;
                case 2:
                    Snd.SeCall(SE_BLK_EM, 14, *this, 0, 0, 0, 0);
                    break;
                case 3:
                    Snd.SeCall(SE_BLK_EM, 15, *this, 0, 0, 0, 0);
                    break;
                case 4:
                    Snd.SeCall(SE_BLK_EM, 16, *this, 0, 0, 0, 0);
                    break;
                }
            }
        }
        break;
    }
}

void cEm63::R1_move_catch21() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[10] + (u32)m_pData, m_pData[11] + (u32)m_pData, 5, 0.0f, 0, 0);
        SetMotionEffect(this, (eEffDataType)0xBC, (eEffId)28, 0, eEspEraseMode_2, m_pWeapon);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm63::R1_move_damage() {
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_EM, 0, *this, 0, 0, 0, 0);
        SetMotion(this, m_pData[12] + (u32)m_pData, m_pData[13] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm63::R1_move_damageBlowBack() {
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_EM, 12, *this, 0, 0, 0, 0);
        if (m_Rno3) {
            SetMotion(this, m_pData[16] + (u32)m_pData, m_pData[17] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[14] + (u32)m_pData, m_pData[15] + (u32)m_pData, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm63::R1_move_damageBlowFar() {
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_EM, 12, *this, 0, 0, 0, 0);
        if (m_Rno3) {
            SetMotion(this, m_pData[24] + (u32)m_pData, m_pData[25] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[18] + (u32)m_pData, m_pData[19] + (u32)m_pData, 0, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        if (m_Rno3) {
            SetMotion(this, m_pData[26] + (u32)m_pData, m_pData[27] + (u32)m_pData, 3, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[20] + (u32)m_pData, m_pData[21] + (u32)m_pData, 3, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        if (m_Rno3) {
            SetMotion(this, m_pData[28] + (u32)m_pData, m_pData[29] + (u32)m_pData, 3, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[22] + (u32)m_pData, m_pData[23] + (u32)m_pData, 3, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm63::R1_move_dizzy() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[36] + (u32)m_pData, m_pData[37] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[38] + (u32)m_pData, m_pData[39] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, m_pData[40] + (u32)m_pData, m_pData[41] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm63::R1_move_catched37() {
    cEm00 *pEm = m_pParent;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[50] + (u32)m_pData, m_pData[51] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_TurnAng = 0.0f;
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[52] + (u32)m_pData, m_pData[53] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, m_pData[54] + (u32)m_pData, m_pData[55] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this) && pEm && pEm->m_Hp > 0) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case 6:
        SetMotion(this, m_pData[42] + (u32)m_pData, m_pData[43] + (u32)m_pData, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    if (m_SeqFlag & SEQ_BLOW) {
        if (m_SeTimer) {
            cParts *pParts = getParts(6);
            if (pParts) {
                cVec pos;
                pos.x = fRand1_1() * 0.1f;
                pos.y = fRand1_1() * 0.1f + 0.1f;
                pos.z = fRand0_1() * 0.1f + 0.2f;
                pos *= pParts->m_Mtx;
                SetEffectPos((eEffDataType)0, (eEffId)0x4F, 0, pos, 1.0f, -1);
            }
        }
        if (pEm) {
            cPlBase *pPl = Getplayer();
            if (m_SeqFlag & SEQ_BLOW1) {
                pEm->decHp(10, pPl, 0, 0);
                g_HeatSys.AddHeatGage(0.5f, 0);
            }
            if (m_SeqFlag & SEQ_BLOW2) {
                pEm->decHp(30, pPl, 0, 0);
                g_HeatSys.AddHeatGage(0.5f, 0);
            }
        }
        m_SeTimer = 0;
    } else {
        m_SeTimer = 1;
    }
}

void cEm63::R1_move_damageFloat() {
    switch (m_Rno2) {
    case 0:
        switch (m_Rno3) {
        case 0:
        default:
            SetMotion(this, m_pData[30] + (u32)m_pData, m_pData[31] + (u32)m_pData, 0, 0.0f, 0, 0);
            break;
        case 1:
            SetMotion(this, m_pData[30] + (u32)m_pData, m_pData[31] + (u32)m_pData, 0, 0.0f, 0, 0);
            break;
        case 2:
            SetMotion(this, m_pData[30] + (u32)m_pData, m_pData[31] + (u32)m_pData, 0, 0.0f, 0, 0);
            break;
        }
        m_TurnAng = 0.0f;
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm63::R1_move_damageDown() {
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            SetMotion(this, m_pData[44] + (u32)m_pData, m_pData[45] + (u32)m_pData, 3, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[46] + (u32)m_pData, m_pData[47] + (u32)m_pData, 3, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm63::R0_damage() {
}

void cEm63::R0_die() {
    EM_FUNC R1_die_func[] = {
        (EM_FUNC)&cEm63::R1_die_motion,
        (EM_FUNC)&cEm63::R1_die_fade
    };
    if (m_Rno1 >= sizeof(R1_die_func) / sizeof(R1_die_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_die_func[m_Rno1])();
}

void cEm63::R1_die_motion() {
}

void cEm63::R1_die_fade() {
}

bool cEm63::isClip() const {
    if (stopCk(cSys::NOSTOP2_EM)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void cEm63::vfunc_20() {
}

int cEm63::initModel() {
    SetSeqSEBase(this, 0);
    const SCR_HEADER *model = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(model, tex, false, false);
    }
    return 0;
}

void cEm63::setParent(cEm00 *pParent, int parts, const cVec &pos, const cVec &rot) {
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
            m_Scale = pParent->m_Scale;
        }
    }
}

void cEm63::calcParentPos() {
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

void cEm63::moveSwing() {
    cParts *pParts = getParts(19);
    if (pParts) {
        cMatrix inv;
        cVec v;
        v = *m_pPos - m_PosOld;
        v.y = 0.0f;
        m_SwingPos += v;
        MtxInverse(inv, pParts->m_Mtx);
        v = inv * m_SwingPos;
        f32 ang = -capVu0Atan2(v.y, fpuSqrt(v.x * v.x + v.z * v.z));
        if (ang > PI / 6.0f) {
            ang = PI / 6.0f;
        }
        if (ang < -PI / 6.0f) {
            ang = -PI / 6.0f;
        }
        ang *= 0.5f;
        pParts->m_Rot.x += ang * m_MotionSpeed;
        pParts->m_Rot.x += m_SwingSpeed * m_MotionSpeed;
        if (pParts->m_Rot.x > PI / 6.0f) {
            pParts->m_Rot.x = PI / 6.0f;
            m_SwingSpeed = 0.0f;
        }
        if (pParts->m_Rot.x < -PI / 6.0f) {
            pParts->m_Rot.x = -PI / 6.0f;
            m_SwingSpeed = 0.0f;
        }
        m_SwingSpeed *= 1.0f - m_MotionSpeed * 0.2f;
        m_SwingSpeed += -pParts->m_Rot.x * 0.5f * m_MotionSpeed;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.03f;
        v *= pParts->m_Mtx;
        m_SwingPos = v;
    }
}

void cEm63::shoot(int type, int no) {
    cOmbe *pObj = (cOmbe *)CreateObj(OBJ_ID_OMBE, OBJ_ID_NONE);
    if (pObj) {
        cVec pos;
        cVec speed;
        cVec dir;
        cVec target;
        target = *Getplayer()->m_pPos;
        target.y += 1.3f;
        speed.x = 0.0f;
        speed.y = 0.0f;
        OMBE_TYPE kind;
        switch (type) {
        case 0:
        default:
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.3f;
            pos *= m_Mtx;
            if (m_pWeapon) {
                cParts *pParts = m_pWeapon->getParts(0);
                if (pParts) {
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.8f;
                    pos *= pParts->m_Mtx;
                }
            }
            dir = target - pos;
            speed = dir.normalize();
            if (CoreSave.getGameLevel() == GAME_LEVEL_MAX) {
                speed *= 1.3f;
            } else {
                speed *= 1.0f;
            }
            kind = (OMBE_TYPE)15;
            break;
        case 1:
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.3f;
            pos *= m_Mtx;
            if (m_pWeapon) {
                cParts *pParts = m_pWeapon->getParts(0);
                if (pParts) {
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.8f;
                    pos *= pParts->m_Mtx;
                }
            }
            target.x += fRand1_1();
            target.y += fRand1_1();
            target.z += fRand1_1();
            dir = target - pos;
            speed = dir.normalize();
            if (CoreSave.getGameLevel() == GAME_LEVEL_MAX) {
                speed *= 0.8f;
            } else {
                speed *= 0.6f;
            }
            kind = (OMBE_TYPE)14;
            break;
        }
        pObj->Initialize();
        *pObj->m_pPos = pos;
        pObj->m_PosOld = *pObj->m_pPos;
        pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
        pObj->SetSpeed(this, speed, kind);
    }
}

void cEm63::setMoveTaunt() {
    setRno(this, R0_MOVE, MOVE_TAUNT, 0, 0);
}

void cEm63::setMoveDamage() {
    setRno(this, R0_MOVE, MOVE_DAMAGE, 0, 0);
}

void cEm63::setMoveDamageBlowBack(u32 type) {
    switch (type) {
    case 0:
    default:
        setRno(this, R0_MOVE, MOVE_DAMAGE_BLOW_BACK, 0, 0);
        break;
    case 1:
        setRno(this, R0_MOVE, MOVE_DAMAGE_BLOW_BACK, 0, 1);
        break;
    }
}

void cEm63::setMoveDamageBlowFar(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, R0_MOVE, MOVE_DAMAGE_BLOW_FAR, 0, 0);
        break;
    case 1:
        setRno(this, R0_MOVE, MOVE_DAMAGE_BLOW_FAR, 2, 0);
        break;
    case 2:
        setRno(this, R0_MOVE, MOVE_DAMAGE_BLOW_FAR, 4, 0);
        break;
    case 3:
        setRno(this, R0_MOVE, MOVE_DAMAGE_BLOW_FAR, 0, 1);
        break;
    case 4:
        setRno(this, R0_MOVE, MOVE_DAMAGE_BLOW_FAR, 2, 1);
        break;
    case 5:
        setRno(this, R0_MOVE, MOVE_DAMAGE_BLOW_FAR, 4, 1);
        break;
    }
}

void cEm63::setMoveDizzy(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, R0_MOVE, MOVE_DIZZY, 0, 0);
        break;
    case 1:
        setRno(this, R0_MOVE, MOVE_DIZZY, 2, 0);
        break;
    case 2:
        setRno(this, R0_MOVE, MOVE_DIZZY, 4, 0);
        break;
    }
}

void cEm63::setMoveCatched37(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, R0_MOVE, MOVE_CATCHED37, 0, 0);
        break;
    case 1:
        setRno(this, R0_MOVE, MOVE_CATCHED37, 2, 0);
        break;
    case 2:
        setRno(this, R0_MOVE, MOVE_CATCHED37, 4, 0);
        break;
    case 3:
        setRno(this, R0_MOVE, MOVE_CATCHED37, 6, 0);
        break;
    }
}

void cEm63::setMoveDamageFloat(u8 type) {
    setRno(this, R0_MOVE, MOVE_DAMAGE_FLOAT, 0, type);
}

void cEm63::setMoveDamageDown(u8 type) {
    setRno(this, R0_MOVE, MOVE_DAMAGE_DOWN, 0, type);
}

void cEm63::setMoveCatch21() {
    setRno(this, R0_MOVE, MOVE_CATCH21, 0, 0);
}

u32 cEm63::isShoot() {
    return m_Flag & FLAG_SHOOT;
}

void cEm63::setShootWait(f32 time) {
    if (m_ShootWait < time) {
        m_ShootWait = time;
    }
}

