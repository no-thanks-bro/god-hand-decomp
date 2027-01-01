#include <new>
#include "cEma2.h"
#include "Sys.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cOmItem.h"
#include "cOmWeapon.h"
#include "cOmbb.h"
#include "cSnd.h"
#include "capVu0.h"
#include "dbObj.h"
#include "espSys.h"
#include "fpu.h"
#include "motion.h"
#include "mtx.h"
#include "pl00.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "stageData.h"
#include "turn.h"

static void (cEma2::*R0_tbl[])() = {
    &cEma2::R0_move,
    &cEma2::R0_damage,
    &cEma2::R0_die
};

static void (cEma2::*R1_move_func[])() = {
    &cEma2::R1_move_thank,
    &cEma2::R1_move_stand,
    &cEma2::R1_move_fear,
    &cEma2::R1_move_wait,
    &cEma2::R1_move_escape,
    &cEma2::R1_move_poison,
    &cEma2::R1_move_fire,
    &cEma2::R1_move_switch,
    &cEma2::R1_move_sink,
    &cEma2::R1_move_09,
    &cEma2::R1_move_escapeDie,
    &cEma2::R1_move_waitEnemy,
    &cEma2::R1_move_12
};

/* GUESS: the names of both */
inline void fadeOut(cObj *obj) {
    if (obj->m_Color.w > 1.0f) {
        obj->m_Color.w = 1.0f;
    }
    obj->m_Color.w -= 0.1f;
    obj->m_ModelFlag |= cObj::MODEL_FADE;
    if (obj->m_Color.w <= 0.15f) {
        obj->m_Color.w = 0.0f;
        obj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
        obj->m_ModelFlag &= ~cObj::MODEL_FADE;
    }
}

inline void fadeIn(cObj *obj) {
    obj->m_Color.w += 0.1f;
    if (obj->m_Color.w >= 1.0f) {
        obj->m_Color.w = 1.0f;
        obj->m_ModelFlag &= ~cObj::MODEL_FADE;
    } else {
        obj->m_ModelFlag |= cObj::MODEL_FADE;
    }
}

cEma2::cEma2() {
    m_pClassName = "cEma2";
}

cEma2::~cEma2() {
    KillMotionEffect(this);
    if (m_pItem) {
        m_pItem->clearParent();
        m_pItem = 0;
    }
    Release();
}

int cEma2::setup(const SET_EM_DATA *pSet, cEmBase *pParent) {
    m_Set = *pSet;
    m_EmKind = pSet->m_Kind;
    if (!initModel()) {
        return 0;
    }
    cEmBase::setup(pSet, pParent);
    m_RaderMark = 0;
    m_pWeapon = 0;
    int hp;
    switch (Sys.m_Stage) {
    default:
    case 1:
        hp = 500;
        break;
    case 2:
        hp = 600;
        break;
    case 3:
        hp = 700;
        break;
    case 4:
        hp = 800;
        break;
    case 5:
        hp = 900;
        break;
    case 6:
        hp = 1000;
        break;
    case 7:
        hp = 1100;
        break;
    case 8:
        hp = 1200;
        break;
    }
    m_HpMax = hp;
    setHp(hp);
    switch (m_Set.m_AppPattern) {
    case APP_FEAR:
    default:
        setRno(this, R0_MOVE, MOVE_FEAR, 0, 0);
        setMotionInfo(this, m_pData[DATA_FEAR] + (u32)m_pData, m_pData[DATA_FEAR + 1] + (u32)m_pData, 0, 1.0f, 0.0f, 0);
        break;
    case APP_WAIT:
        setRno(this, R0_MOVE, MOVE_WAIT, 0, 0);
        setMotionInfo(this, m_pData[DATA_WAIT] + (u32)m_pData, m_pData[DATA_WAIT + 1] + (u32)m_pData, 0, 1.0f, 0.0f, 0);
        break;
    case APP_WAIT + 1:
        setRno(this, R0_MOVE, MOVE_WAIT, 0, 1);
        setMotionInfo(this, m_pData[DATA_WAIT_1] + (u32)m_pData, m_pData[DATA_WAIT_1 + 1] + (u32)m_pData, 0, 1.0f, 0.0f, 0);
        break;
    case APP_WAIT + 2:
        setRno(this, R0_MOVE, MOVE_WAIT, 0, 2);
        setMotionInfo(this, m_pData[DATA_WAIT_2] + (u32)m_pData, m_pData[DATA_WAIT_2 + 1] + (u32)m_pData, 0, 1.0f, 0.0f, 0);
        break;
    case APP_WAIT + 3:
        setRno(this, R0_MOVE, MOVE_WAIT, 0, 3);
        setMotionInfo(this, m_pData[DATA_WAIT_3] + (u32)m_pData, m_pData[DATA_WAIT_3 + 1] + (u32)m_pData, 0, 1.0f, 0.0f, 0);
        break;
    case APP_FEAR_STAY:
        setRno(this, R0_MOVE, MOVE_FEAR, 0, 1);
        setMotionInfo(this, m_pData[DATA_FEAR] + (u32)m_pData, m_pData[DATA_FEAR + 1] + (u32)m_pData, 0, 1.0f, 0.0f, 0);
        break;
    case APP_POISON:
        setRno(this, R0_MOVE, MOVE_POISON, 0, 0);
        setMotionInfo(this, m_pData[DATA_POISON] + (u32)m_pData, m_pData[DATA_POISON + 1] + (u32)m_pData, 0, 1.0f, 0.0f, 0);
        break;
    case APP_FIRE:
        setRno(this, R0_MOVE, MOVE_FIRE, 0, 0);
        setMotionInfo(this, m_pData[DATA_FIRE] + (u32)m_pData, m_pData[DATA_FIRE + 1] + (u32)m_pData, 0, 1.0f, 0.0f, 0);
        break;
    case APP_SWITCH:
        initHp(200);
        setRno(this, R0_MOVE, MOVE_SWITCH, 0, 0);
        setMotionInfo(this, m_pData[DATA_STAND] + (u32)m_pData, m_pData[DATA_STAND + 1] + (u32)m_pData, 0, 0.0f, 0.0f, 0);
        MESH *pMesh;
        pMesh = getMeshPtr("z_mask00");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("z_mask01");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case APP_SINK:
        m_WorkTime[1] = m_WorkTime[0] = 30.0f;
        setRno(this, R0_MOVE, MOVE_SINK, 0, 0);
        setMotionInfo(this, m_pData[DATA_SINK] + (u32)m_pData, m_pData[DATA_SINK + 1] + (u32)m_pData, 0, 0.0f, 0.0f, 0);
        m_pWeapon = (cOmWeapon *)CreateObj(OBJ_ID_OMB1, OBJ_ID_NONE);
        if (m_pWeapon) {
            cVec pos;
            cVec rot;
            m_pWeapon->Initialize();
            *m_pWeapon->m_pPos = *m_pPos;
            m_pWeapon->m_PosOld = *m_pPos;
            m_pWeapon->m_Rot.set(0.0f, 0.0f, 0.0f);
            pos.x = -0.1f;
            pos.y = 0.05f;
            pos.z = 0.0f;
            rot.x = 0.0f;
            rot.y = 0.0f;
            rot.z = 0.6f;
            m_pWeapon->setParent(this, 2, pos, rot);
        }
        SetEffect(eEffDataType_1, eEffId_2, this, 0, -1, (cObj *)-1);
        break;
    case APP_WAIT_4:
        setRno(this, R0_MOVE, MOVE_WAIT, 0, 4);
        setMotionInfo(this, m_pData[DATA_WAIT_4] + (u32)m_pData, m_pData[DATA_WAIT_4 + 1] + (u32)m_pData, 0, 0.0f, 0.0f, 0);
        break;
    case APP_09:
        setRno(this, R0_MOVE, MOVE_09, 0, 0);
        setMotionInfo(this, m_pData[DATA_SINK] + (u32)m_pData, m_pData[DATA_SINK + 1] + (u32)m_pData, 0, 0.0f, 0.0f, 0);
        break;
    case APP_ESCAPE_DIE:
        setRno(this, R0_MOVE, MOVE_ESCAPE_DIE, 0, 0);
        setMotionInfo(this, m_pData[DATA_ESCAPE_DIE] + (u32)m_pData, m_pData[DATA_ESCAPE_DIE + 1] + (u32)m_pData, 0, 0.0f, 0.0f, 0);
        break;
    case APP_STAND:
        setRno(this, R0_MOVE, MOVE_STAND, 0, 0);
        setMotionInfo(this, m_pData[DATA_STAND] + (u32)m_pData, m_pData[DATA_STAND + 1] + (u32)m_pData, 0, 0.0f, 0.0f, 0);
        break;
    case APP_WAIT_ENEMY:
        setRno(this, R0_MOVE, MOVE_WAIT_ENEMY, 0, 0);
        setMotionInfo(this, m_pData[DATA_STAND] + (u32)m_pData, m_pData[DATA_STAND + 1] + (u32)m_pData, 0, 0.0f, 0.0f, 0);
        m_EmaFlag |= EMA_NO_THANK;
        break;
    case APP_12:
        setRno(this, R0_MOVE, MOVE_12, 0, 0);
        setMotionInfo(this, m_pData[DATA_STAND] + (u32)m_pData, m_pData[DATA_STAND + 1] + (u32)m_pData, 0, 0.0f, 0.0f, 0);
        break;
    }
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    g_CollSolidManage.SetActive(this, false);
    m_EscPos = *m_pPos;
    setRotationOrder(4);
    KageInit(m_KageWork, HUMAN_SHADOWLIST);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
    m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    m_DamageTakeColl[1] = m_pDamageTake->AddDamageCollSphere(getParts(3)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    m_DamageTakeColl[2] = m_pDamageTake->AddDamageCollSphere(getParts(19)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    m_DamageTakeColl[3] = m_pDamageTake->AddDamageCollSphere(getParts(23)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    m_FallSpeed = 0.0f;
    m_Gravity = 0.02f;
    m_VoiceTime = fRand0_1() * 90.0f + 90.0f;
    m_pHandR[0] = getMeshPtr("RH_00");
    m_pHandR[1] = getMeshPtr("RH_01");
    m_pHandR[2] = getMeshPtr("RH_02");
    m_pHandR[3] = getMeshPtr("RH_03");
    m_pHandL[0] = getMeshPtr("LH_00");
    m_pHandL[1] = getMeshPtr("LH_01");
    m_pHandL[2] = getMeshPtr("LH_02");
    m_pHandL[3] = getMeshPtr("LH_03");
    if (m_pHandR[0]) {
        m_pHandR[0]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandR[1]) {
        m_pHandR[1]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandR[2]) {
        m_pHandR[2]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandR[3]) {
        m_pHandR[3]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[0]) {
        m_pHandL[0]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[1]) {
        m_pHandL[1]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[2]) {
        m_pHandL[2]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandL[3]) {
        m_pHandL[3]->m_Flag |= MESH::NO_DISP;
    }
    if (m_pHandR[0]) {
        m_pHandR[0]->m_Flag &= ~MESH::NO_DISP;
    }
    if (m_pHandL[0]) {
        m_pHandL[0]->m_Flag &= ~MESH::NO_DISP;
    }
    m_IsFadeOut = 1;
    u32 no = irand() & 15;
    m_DropItem = OBJ_ID_ITEM_3C1;
    if (no >= 7) {
        m_DropItem = OBJ_ID_ITEM_LIFE_3C8;
    }
    if (no >= 13) {
        m_DropItem = OBJ_ID_ITEM_3D1;
    }
    if (no >= 15) {
        m_DropItem = OBJ_ID_ITEM_LIFE_3D0;
    }
    if ((irand() & 7) == 0) {
        m_DropItem = OBJ_ID_ITEM_GOLD_2000;
    }
    if (m_Set.m_Flag & SET_FLAG_NO_THANK) {
        m_EmaFlag |= EMA_NO_THANK;
    }
    m_EnemyTime = 150.0f;
    return 1;
}

void cEma2::Release() {
    g_CollSolidManage.ReleaseUnit(this);
    if (m_pWeapon) {
        m_pWeapon->dieCommon();
        m_pWeapon = 0;
    }
}

void cEma2::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    m_TgtDistSq = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
    checkDamage();
    m_EmaFlag &= ~(EMA_SIT | EMA_NO_WALL | EMA_NO_GROUND);
    g_CollSolidManage.SetActive(this, true);
    if (m_VoiceTime > 0.0f) {
        m_VoiceTime -= m_MotionSpeed;
    }
    if (m_EnemyTime > 0.0f) {
        m_EnemyTime -= m_MotionSpeed;
    }
    if (g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 10.0f, PI, 0, 1, 0)) {
        m_EnemyTime = 150.0f;
    }
    m_IKFlag &= ~IK_OFF;
    (this->*R0_tbl[m_Rno0])();
    m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
    if (m_Rno0 != R0_DIE || m_Rno1 != DIE_FADE) {
        if (m_TgtDistSq > 900.0f && (m_EmaFlag & EMA_FAR_FADE) && m_IsFadeOut && !(m_EmaFlag & EMA_NO_FADE)) {
            if (m_TgtDistSq > 900.0f) {
                fadeOut(this);
            } else {
                fadeIn(this);
            }
        } else {
            fadeIn(this);
        }
        if (m_EmaFlag & EMA_NO_FADE) {
            m_Color.w = 1.0f;
            m_ModelFlag &= ~MODEL_FADE;
        }
    }
    if (m_IsNoClipOut) {
        m_ModelFlag |= MODEL_NO_CLIP_OUT;
    }
    cVec posOld;
    posOld = *m_pPos;
    if (m_TgtDistSq > 900.0f && (m_EmaFlag & EMA_FAR_FADE) && m_IsFadeOut && !(m_EmaFlag & EMA_NO_FADE)) {
        g_CollSolidManage.SetActive(this, false);
    } else {
        SetSeqEffect();
        calcParts();
        m_IK.InverseKinematics(this);
        calcWorldParts();
        moveHang();
        g_CollSolidManage.ChkHit(this);
        if (!(m_EmaFlag & (EMA_NO_FADE | EMA_NO_WALL))) {
            cVec hit;
            AK_HIT_INFO *pInfo;
            if (ChkCollScrWall(*this, 0.4f, &hit, 0, &pInfo, 0, 0)) {
                m_pPos->x = hit.x;
                m_pPos->z = hit.z;
            }
        }
        if (!(m_EmaFlag & EMA_NO_GROUND)) {
            f32 ground = m_pPos->y;
            cVec hit;
            AK_HIT_INFO *pInfo;
            if (ChkCollScrGround(*this, 10.0f, &hit, 0, &pInfo)) {
                ground = hit.y;
            }
            m_FallSpeed -= m_Gravity;
            m_pPos->y += m_FallSpeed;
            if (m_pPos->y < ground) {
                m_pPos->y = ground;
                m_FallSpeed = 0.0f;
            }
        }
    }
    m_FramePosDiff = *m_pPos - posOld;
    m_PosOld = *m_pPos;
}

void cEma2::checkDamage() {
    if (m_Hp > 0) {
        if (m_pDamageTake && flagTest(m_pDamageTake->m_TakeFlag, 0) && !(m_MutekiTime > 0.0f)) {
            cGameObj *pHit = m_pDamageTake->m_pHitObj;
            int isPlayer = 0;
            if (pHit) {
                isPlayer = pHit->m_Id == OBJ_ID_PL00;
            }
            m_MutekiTime = 3.0f;
            switch (m_pDamageTake->getDamageNo()) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case DAMAGE_NO_LIGHT:
            case DAMAGE_NO_LAUNCH:
            case DAMAGE_NO_LAUNCH_HIGH:
            case 10:
            case 11:
            case 12:
            case DAMAGE_NO_BLOW_FAR:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case DAMAGE_NO_SLAM:
            case DAMAGE_NO_SLAM_NEXT:
            case DAMAGE_NO_SIDE1:
            case DAMAGE_NO_SIDE2:
            case DAMAGE_NO_SIDE_STRONG1:
            case DAMAGE_NO_SIDE_STRONG2:
            case 25:
            case DAMAGE_NO_RUN:
            case DAMAGE_NO_RUN_SIDE:
            case DAMAGE_NO_LAUNCH_GOD:
            case DAMAGE_NO_BLOW_FAR_GOD:
            case DAMAGE_NO_BLOW_AWAY:
            case DAMAGE_NO_FLOAT:
            case 32:
            case DAMAGE_NO_FLAT:
            case DAMAGE_NO_ESCAPED:
            case DAMAGE_NO_KEEP_UP:
            case DAMAGE_NO_HEAD:
            case DAMAGE_NO_FLOAT_NEXT:
            case DAMAGE_NO_BLOW_BACK_GOD:
            case 41:
            case DAMAGE_NO_PUSH_OFF:
            case DAMAGE_NO_LYING:
            case DAMAGE_NO_MASH:
            case 45:
            case DAMAGE_NO_OBJ_WEAK:
            case DAMAGE_NO_OBJ:
            case DAMAGE_NO_OBJ_BOMB:
            case 49:
            case DAMAGE_NO_WEAPON1:
            case DAMAGE_NO_WEAPON2:
            case 52:
            case 53:
            case DAMAGE_NO_THROWN:
                isPlayer = 1;
                break;
            default:
                m_MutekiTime = 15.0f;
                break;
            }
            if (m_EnemyTime <= 0.0f && isPlayer) {
                m_EmaFlag |= EMA_NO_THANK;
            }
            int hp = m_Hp;
            hp -= m_pDamageTake->m_Damage * 5;
            if (hp <= 0) {
                hp = 0;
            }
            setHp(hp);
            Snd.SeCall(SE_BLK_0, SE_HIT, *this, 0, 0, 0, 0);
            cParts *pParts = getParts(4);
            if (pParts) {
                SetEffectPos((eEffDataType)0x58, (eEffId)0x10, 0, *pParts->m_pPos, 1.0f, -1);
            }
            if (isIdInRange(pHit->m_Id, 0x200, 0x300)) {
                m_MutekiTime = 8.0f;
            }
            if (hp <= 0) {
                if (m_SeqFlag & SEQ_SIT) {
                    setRno(this, R0_DIE, DIE_SIT, 0, 0);
                } else {
                    setRno(this, R0_DIE, DIE_MOTION, 0, 0);
                }
            } else {
                if ((m_EmaFlag & EMA_SIT) || (m_SeqFlag & SEQ_SIT)) {
                    setRno(this, R0_DAMAGE, DAMAGE_SIT, 0, 0);
                } else {
                    setRno(this, R0_DAMAGE, DAMAGE_MOTION, 0, 0);
                }
            }
        }
    }
}

void cEma2::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
    fadeNearCamera(0);
}

void cEma2::R1_move_thank() {
    if (m_Rno2 == THANK_SIT && !(m_EmaFlag & EMA_NO_THANK) && m_TgtDistSq < 100.0f) {
        if (!g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 10.0f, PI, 0, 1, 0)) {
            if (m_EmaFlag & EMA_ITEM_GIVEN) {
                m_Rno2 = THANK_LOOK;
            } else {
                m_Rno2 = THANK_GIVE;
            }
        }
    }
    if (m_pItem && m_pItem->isTaken()) {
        m_pItem = 0;
        setDeadFlag();
    }
    switch (m_Rno2) {
    case THANK_SIT:
        SetMotion(this, m_pData[DATA_SIT_DOWN] + (u32)m_pData, m_pData[DATA_SIT_DOWN + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case THANK_SIT + 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    case THANK_FEAR:
        SetMotion(this, m_pData[DATA_FEAR] + (u32)m_pData, m_pData[DATA_FEAR + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case THANK_FEAR + 1:
        m_EmaFlag |= EMA_FAR_FADE;
        if (m_Color.w > 0.0f) {
            moveMotion(this);
            calcNullPart();
            Add_nullspeed(this);
        }
        if (!(m_EmaFlag & EMA_NO_THANK) && (Sys.m_FrameNo & 7) == (m_NewNo & 7) && m_TgtDistSq < 100.0f) {
            if (!g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 10.0f, PI, 0, 1, 0)) {
                m_Rno2++;
            }
        }
        break;
    case THANK_STAND_UP:
        SetMotion(this, m_pData[DATA_STAND_UP] + (u32)m_pData, m_pData[DATA_STAND_UP + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case THANK_STAND_UP + 1:
        if (!(m_SeqFlag & SEQ_SIT)) {
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 64.0f));
        }
        if (moveMotion(this)) {
            if (m_EmaFlag & EMA_ITEM_GIVEN) {
                m_Rno2 = THANK_LOOK;
            } else {
                m_Rno2 = THANK_GIVE;
            }
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    case THANK_LOOK:
        u32 motion;
        if (m_EmKind != OBJ_ID_EMA7 && m_EmKind != OBJ_ID_EMAB) {
            switch (irand() % 3) {
            case 0:
            default:
                motion = m_pData[DATA_THANK] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[DATA_THANK_2] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[DATA_THANK_3] + (u32)m_pData;
                break;
            }
        } else {
            motion = m_pData[DATA_THANK] + (u32)m_pData;
        }
        Snd.SeCall(SE_BLK_EM, VOICE_THANK, *this, 0, 0, 0, 0);
        SetMotion(this, motion, motion, 10, 0.0f, 0, 0);
        m_Rno2++;
    case THANK_LOOK + 1:
        m_EmaFlag |= EMA_FAR_FADE;
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 64.0f));
        if (m_TgtDistSq > 400.0f) {
            break;
        }
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        break;
    case THANK_GIVE:
        SetMotion(this, m_pData[DATA_GIVE] + (u32)m_pData, m_pData[DATA_GIVE + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case THANK_GIVE + 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 64.0f));
        if (moveMotion(this)) {
            m_Rno2++;
        }
        calcNullPart();
        Add_nullspeed(this);
        if ((m_SeqFlag & SEQ_GIVE) && !m_pItem) {
            m_pItem = (cOmItem *)g_EmManage.CreateItem(*m_pPos, (eObjId)m_DropItem, 0);
            if (m_pItem) {
                cVec pos;
                cVec rot;
                pos.set(0.0f, 0.0f, 0.0f);
                rot.set(0.0f, 0.0f, 0.0f);
                m_pItem->setParent(this, 10, pos, rot);
            }
            m_EmaFlag |= EMA_ITEM_GIVEN;
            setDeadFlag();
        }
        break;
    case THANK_HOLD:
        SetMotion(this, m_pData[DATA_HOLD] + (u32)m_pData, m_pData[DATA_HOLD + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case THANK_HOLD + 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 64.0f));
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        if (!m_pItem) {
            m_Rno2++;
        }
        break;
    case THANK_END:
        SetMotion(this, m_pData[DATA_GIVE_END] + (u32)m_pData, m_pData[DATA_GIVE_END + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case THANK_END + 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 64.0f));
        if (moveMotion(this)) {
            m_Rno2 = THANK_LOOK;
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R1_move_stand() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[DATA_STAND] + (u32)m_pData, m_pData[DATA_STAND + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_WorkVec[0] = *m_pPos;
        m_Rno2++;
    case 1:
        m_pPos->x = m_pPos->x * 0.99f + m_WorkVec[0].x * 0.01f;
        m_pPos->z = m_pPos->z * 0.99f + m_WorkVec[0].z * 0.01f;
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R1_move_fear() {
    int isEnemy = 1;
    if (!g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 10.0f, PI, 0, 1, 0)) {
        isEnemy = 0;
    }
    g_CollSolidManage.SetActive(this, false);
    switch (m_Rno2) {
    case FEAR_SIT:
        m_EmaFlag &= ~EMA_FAR_FADE;
        SetMotion(this, m_pData[DATA_FEAR] + (u32)m_pData, m_pData[DATA_FEAR + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_WorkVec[0] = *m_pPos;
        m_Rno2++;
    case FEAR_SIT + 1:
        m_EmaFlag |= EMA_SIT;
        m_pPos->x = m_pPos->x * 0.99f + m_WorkVec[0].x * 0.01f;
        m_pPos->z = m_pPos->z * 0.99f + m_WorkVec[0].z * 0.01f;
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        if (!(m_EmaFlag & EMA_NO_THANK)) {
            if (m_Set.m_AppPattern != APP_FEAR_STAY) {
                if (m_TgtDistSq < 16.0f && isSeePlayer()) {
                    m_Rno2 = FEAR_STAND_UP;
                }
                if (!isEnemy) {
                    m_Rno2 = FEAR_STAND_UP;
                }
            }
            if (m_EmaFlag & EMA_ESCAPE) {
                m_Rno2 = FEAR_STAND_UP;
            }
            if (m_VoiceTime <= 0.0f) {
                m_VoiceTime = fRand0_1() * 90.0f + 90.0f;
                if (isEnemy) {
                    Snd.SeCall(SE_BLK_EM, VOICE_HELP, *this, 0, 0, 0, 0);
                }
            }
        }
        break;
    case FEAR_STAND_UP:
        SetMotion(this, m_pData[DATA_STAND_UP] + (u32)m_pData, m_pData[DATA_STAND_UP + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Set.m_AppPattern = APP_FEAR;
        m_EmaFlag &= ~EMA_FAR_FADE;
        m_Rno2++;
    case FEAR_STAND_UP + 1:
        if (moveMotion(this)) {
            if (capVu0MagnitudeSqXZ(m_EscPos, *m_pPos) < 1.0f) {
                f32 height = m_EscPos.y - m_pPos->y;
                height = absF(height);
                if (height < 1.0f) {
                    setRno(this, R0_MOVE, MOVE_THANK, 0, 0);
                    break;
                }
            }
            searchRoute(m_EscPos, 1);
            getRoutePos(m_NextPos);
            setRno(this, R0_MOVE, MOVE_ESCAPE, 0, 0);
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R1_move_wait() {
    int isEnemy = 1;
    if (!g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 10.0f, PI, 0, 1, 0)) {
        isEnemy = 0;
    }
    switch (m_Rno2) {
    case 0:
        u32 motion;
        u32 seq;
        m_EmaFlag |= EMA_FAR_FADE;
        switch (m_Rno3) {
        case 0:
        default:
            motion = m_pData[DATA_WAIT] + (u32)m_pData;
            seq = m_pData[DATA_WAIT + 1] + (u32)m_pData;
            break;
        case 1:
            motion = m_pData[DATA_WAIT_1] + (u32)m_pData;
            seq = m_pData[DATA_WAIT_1 + 1] + (u32)m_pData;
            break;
        case 2:
            motion = m_pData[DATA_WAIT_2] + (u32)m_pData;
            seq = m_pData[DATA_WAIT_2 + 1] + (u32)m_pData;
            break;
        case 3:
            motion = m_pData[DATA_WAIT_3] + (u32)m_pData;
            seq = m_pData[DATA_WAIT_3 + 1] + (u32)m_pData;
            break;
        case 4:
            motion = m_pData[DATA_WAIT_4] + (u32)m_pData;
            seq = m_pData[DATA_WAIT_4 + 1] + (u32)m_pData;
            break;
        }
        SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
        m_WorkVec[0] = *m_pPos;
        m_Rno2++;
    case 1:
        m_pPos->x = m_pPos->x * 0.99f + m_WorkVec[0].x * 0.01f;
        m_pPos->z = m_pPos->z * 0.99f + m_WorkVec[0].z * 0.01f;
        if (m_Color.w > 0.0f) {
            moveMotion(this);
            calcNullPart();
            Add_nullspeed(this);
        }
        if ((m_Set.m_AppPattern != APP_FEAR_STAY && ((m_TgtDistSq < 16.0f && isSeePlayer()) || !isEnemy)) || (m_EmaFlag & EMA_ESCAPE)) {
            searchRoute(m_EscPos, 1);
            getRoutePos(m_NextPos);
            setRno(this, R0_MOVE, MOVE_ESCAPE, 0, 0);
        }
        break;
    }
}

/* GUESS: the name */
inline void setRunMotion(cEma2 *em) {
    if (em->m_Hp < em->m_HpMax) {
        if (em->m_EmKind != OBJ_ID_EMA7 && em->m_EmKind != OBJ_ID_EMAB) {
            SetMotion(em, em->m_pData[cEma2::DATA_RUN_HURT] + (u32)em->m_pData, em->m_pData[cEma2::DATA_RUN_HURT + 1] + (u32)em->m_pData, 10, 0.0f, 0, 0);
        } else {
            SetMotion(em, em->m_pData[cEma2::DATA_RUN_2] + (u32)em->m_pData, em->m_pData[cEma2::DATA_RUN_2 + 1] + (u32)em->m_pData, 10, 0.0f, 0, 0);
        }
    } else if (em->m_EmKind != OBJ_ID_EMA7 && em->m_EmKind != OBJ_ID_EMAB) {
        if (irand() & 1) {
            SetMotion(em, em->m_pData[cEma2::DATA_RUN] + (u32)em->m_pData, em->m_pData[cEma2::DATA_RUN + 1] + (u32)em->m_pData, 10, 0.0f, 0, 0);
        } else {
            SetMotion(em, em->m_pData[cEma2::DATA_RUN_2] + (u32)em->m_pData, em->m_pData[cEma2::DATA_RUN_2 + 1] + (u32)em->m_pData, 10, 0.0f, 0, 0);
        }
    } else {
        SetMotion(em, em->m_pData[cEma2::DATA_RUN] + (u32)em->m_pData, em->m_pData[cEma2::DATA_RUN + 1] + (u32)em->m_pData, 10, 0.0f, 0, 0);
    }
}

void cEma2::R1_move_escape() {
    f32 dist = capVu0MagnitudeSqXZ(m_EscPos, *m_pPos);
    m_EmaFlag &= ~EMA_FAR_FADE;
    if ((Sys.m_FrameNo & 7) == (m_NewNo & 7)) {
        searchRoute(m_EscPos, 1);
        getRoutePos(m_NextPos);
    }
    switch (m_Rno2) {
    case ESCAPE_RUN:
        setRunMotion(this);
        Snd.SeCall(SE_BLK_EM, VOICE_HELP, *this, 0, 0, 0, 0);
        m_Rno2++;
    case ESCAPE_RUN + 1:
        SetTgtTurn(m_NextPos, PI / 32.0f);
        if (moveMotion(this) && !(m_EmaFlag & EMA_STUMBLED) && dist > 100.0f) {
            if (m_EmKind != OBJ_ID_EMA7 && m_EmKind != OBJ_ID_EMAB && !(irand() & 7)) {
                m_Rno2 = ESCAPE_STUMBLE;
                m_EmaFlag |= EMA_STUMBLED;
            }
        }
        calcNullPart();
        Add_nullspeed(this);
        if (dist < 1.0f) {
            f32 height = m_EscPos.y - m_pPos->y;
            height = absF(height);
            if (height < 1.0f) {
                setRno(this, R0_MOVE, MOVE_THANK, 0, 0);
            }
        }
        break;
    case ESCAPE_STUMBLE:
        SetMotion(this, m_pData[DATA_STUMBLE] + (u32)m_pData, m_pData[DATA_STUMBLE + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_EM, VOICE_PAIN, *this, 0, 0, 0, 0);
        m_Rno2++;
    case ESCAPE_STUMBLE + 1:
        SetTgtTurn(m_NextPos, PI / 32.0f);
        if (moveMotion(this)) {
            m_Rno2 = ESCAPE_RUN;
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R1_move_poison() {
    g_CollSolidManage.SetActive(this, false);
    switch (m_Rno2) {
    case POISON_LIE:
        m_EmaFlag |= EMA_FAR_FADE;
        SetMotion(this, m_pData[DATA_POISON] + (u32)m_pData, m_pData[DATA_POISON + 1] + (u32)m_pData, 0, 0.0f, 0, 0);
        m_WorkTime[0] = 10.0f;
        m_Rno2++;
    case POISON_LIE + 1:
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            Snd.SeCall(SE_BLK_2, SE2_SUFFER, *this, 0, 0, 0, 0);
            m_WorkTime[0] = fRand0_1() * 60.0f + 90.0f;
        }
        break;
    case POISON_DIE:
        m_Hp = 0;
        SetMotion(this, m_pData[DATA_POISON_DIE] + (u32)m_pData, m_pData[DATA_POISON_DIE + 1] + (u32)m_pData, 0, 0.0f, 0, 0);
        setDeadFlag();
        CoreSave.addKillNpcNum();
        Snd.SeCall(SE_BLK_EM, VOICE_DIE, *this, 0, 0, 0, 0);
        m_Rno2++;
    case POISON_DIE + 1:
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R1_move_fire() {
    g_CollSolidManage.SetActive(this, false);
    switch (m_Rno2) {
    case 0:
        m_EmaFlag |= EMA_NO_FADE;
        SetMotion(this, m_pData[DATA_FIRE] + (u32)m_pData, m_pData[DATA_FIRE + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_WorkTime[0] = 10.0f;
        m_Rno2++;
    case 1:
        m_MutekiTime = 3.0f;
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
    if (isFire()) {
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            Snd.SeCall(SE_BLK_2, SE2_SUFFER, *this, 0, 0, 0, 0);
            m_WorkTime[0] = fRand0_1() * 30.0f + 60.0f;
        }
    } else {
        m_WorkTime[0] = 10.0f;
    }
}

void cEma2::R1_move_switch() {
    cPlBase *pPl = Getplayer();
    g_CollSolidManage.SetActive(this, false);
    m_IsFadeOut = 0;
    m_EscPos = *m_pPos;
    switch (m_Rno2) {
    case SWITCH_WAIT:
        SetMotion(this, m_pData[DATA_STAND] + (u32)m_pData, m_pData[DATA_STAND + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case SWITCH_WAIT + 1:
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        if (m_EmaFlag & EMA_SWITCH) {
            m_Rno2++;
        }
        break;
    case SWITCH_GO:
        setRunMotion(this);
        Snd.SeCall(SE_BLK_EM, VOICE_HELP, *this, 0, 0, 0, 0);
        m_VoiceTime = fRand0_1() * 90.0f + 90.0f;
        m_Rno2++;
    case SWITCH_GO + 1:
        searchRoute(m_SwitchPos, 1);
        getRoutePos(m_NextPos);
        SetTgtTurn(m_NextPos, PI / 32.0f);
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        if (capVu0MagnitudeSqXZ(m_SwitchPos, *m_pPos) < 1.0f) {
            f32 height = m_EscPos.y - m_pPos->y;
            height = absF(height);
            if (height < 1.0f) {
                m_Rno2 = SWITCH_PUSH;
            }
        }
        {
            cObj *pEm = g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 100.0f, PI, 0, 4, 0);
            if (pEm && pEm->m_pPos->x > 0.0f) {
                pEm = 0;
            }
            if (pEm) {
                m_Rno2 = SWITCH_SIT;
            }
        }
        break;
    case SWITCH_PUSH:
        SetMotion(this, m_pData[DATA_PUSH] + (u32)m_pData, m_pData[DATA_PUSH + 1] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case SWITCH_PUSH + 1:
        m_WorkVec[0].x = -9.558f;
        m_WorkVec[0].y = 1.0f;
        m_WorkVec[0].z = 25.228f;
        SetTgtTurn(m_WorkVec[0], PI / 32.0f);
        if (moveMotion(this)) {
            m_EmaFlag &= ~EMA_SWITCH;
            m_Rno2++;
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    case SWITCH_LOOK:
        SetMotion(this, m_pData[DATA_STAND] + (u32)m_pData, m_pData[DATA_STAND + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_WorkTime[0] = 90.0f;
        m_Rno2++;
    case SWITCH_LOOK + 1:
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            m_Rno2++;
        }
        break;
    case SWITCH_RETURN:
        setRunMotion(this);
        Snd.SeCall(SE_BLK_EM, VOICE_HELP, *this, 0, 0, 0, 0);
        m_Rno2++;
    case SWITCH_RETURN + 1:
        searchRoute(*Getplayer()->m_pPos, 1);
        getRoutePos(m_NextPos);
        SetTgtTurn(m_NextPos, PI / 32.0f);
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        if (m_TgtDistSq < 4.0f) {
            f32 height = m_EscPos.y - m_pPos->y;
            height = absF(height);
            if (height < 0.5f && ckCatchPlayer()) {
                ((pl00 *)pPl)->setCatched((cEm00 *)this, 0x28);
                m_Rno2++;
            }
        }
        break;
    case SWITCH_KISS:
        SetMotion(this, m_pData[DATA_KISS] + (u32)m_pData, m_pData[DATA_KISS + 1] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_StateCount = 15;
        m_EmaFlag |= EMA_KISS;
        Snd.SeCall(SE_BLK_2, SE2_KISS, *this, 0, 0, 0, 0);
        m_Rno2++;
    case SWITCH_KISS + 1:
        if (m_StateCount) {
            m_StateCount--;
            *m_pPos += pPl->m_FramePosDiff;
        }
        if (moveMotion(this)) {
            m_Rno2++;
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    case SWITCH_KISS_END:
        SetMotion(this, m_pData[DATA_KISS_END] + (u32)m_pData, m_pData[DATA_KISS_END + 1] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case SWITCH_KISS_END + 1:
        if (moveMotion(this)) {
            m_Rno2++;
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    case SWITCH_END:
        SetMotion(this, m_pData[DATA_THANK] + (u32)m_pData, m_pData[DATA_THANK + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case SWITCH_END + 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 64.0f));
        g_CollSolidManage.SetActive(this, true);
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        break;
    case SWITCH_SIT:
        SetMotion(this, m_pData[DATA_SIT_DOWN] + (u32)m_pData, m_pData[DATA_SIT_DOWN + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case SWITCH_SIT + 1:
        m_MutekiTime = 3.0f;
        m_EmaFlag |= EMA_FAR_FADE;
        if (moveMotion(this)) {
            m_Rno2++;
        }
        calcNullPart();
        Add_nullspeed(this);
        if (m_VoiceTime <= 0.0f) {
            m_VoiceTime = fRand0_1() * 90.0f + 90.0f;
            Snd.SeCall(SE_BLK_EM, VOICE_HELP, *this, 0, 0, 0, 0);
        }
        break;
    case SWITCH_FEAR:
        SetMotion(this, m_pData[DATA_FEAR] + (u32)m_pData, m_pData[DATA_FEAR + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_StateTimer = 15;
        m_Rno2++;
    case SWITCH_FEAR + 1:
        m_MutekiTime = 3.0f;
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        {
            cObj *pEm = g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 100.0f, PI, 0, 4, 0);
            if (pEm && pEm->m_pPos->x > 0.0f) {
                pEm = 0;
            }
            if (!pEm) {
                m_StateTimer--;
                if (m_StateTimer <= 0) {
                    m_Rno2++;
                }
            } else {
                m_StateTimer = 15;
            }
        }
        if (m_VoiceTime <= 0.0f) {
            m_VoiceTime = fRand0_1() * 90.0f + 90.0f;
            Snd.SeCall(SE_BLK_EM, VOICE_HELP, *this, 0, 0, 0, 0);
        }
        break;
    case SWITCH_STAND_UP:
        SetMotion(this, m_pData[DATA_STAND_UP] + (u32)m_pData, m_pData[DATA_STAND_UP + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case SWITCH_STAND_UP + 1:
        if (moveMotion(this)) {
            m_Rno2 = SWITCH_GO;
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R1_move_sink() {
    m_MutekiTime = 3.0f;
    m_EmaFlag |= EMA_NO_GROUND;
    g_CollSolidManage.SetActive(this, false);
    m_IKFlag |= IK_OFF;
    switch (m_Rno2) {
    case SINK_WAIT:
        SetMotion(this, m_pData[DATA_SINK] + (u32)m_pData, m_pData[DATA_SINK + 1] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case SINK_WAIT + 1:
        moveMotion(this);
        break;
    case SINK_HIT:
        SetMotion(this, m_pData[DATA_SINK_HIT] + (u32)m_pData, m_pData[DATA_SINK_HIT + 1] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Hp -= 50;
        m_Rno2++;
    case SINK_HIT + 1:
        if (moveMotion(this)) {
            m_Rno2 = SINK_WAIT;
        }
        break;
    }
    if (m_Hp <= 0) {
        m_pPos->y -= m_MotionSpeed * 0.1f;
        if (m_pPos->y < -5.0f) {
            setRno(this, R0_DIE, DIE_FADE, 0, 0);
        }
    }
    m_WorkTime[0] -= m_MotionSpeed;
    if (m_WorkTime[0] <= 0.0f) {
        Snd.SeCall(SE_BLK_2, SE2_SUFFER, *this, 0, 0, 0, 0);
        m_WorkTime[0] = fRand0_1() * 60.0f + 90.0f;
    }
    m_WorkTime[1] -= m_MotionSpeed;
    if (m_WorkTime[1] <= 0.0f) {
        Snd.SeCall(SE_BLK_2, SE2_SINK, *this, 0, 0, 0, 0);
        m_WorkTime[1] = fRand0_1() * 4.0f + 8.0f;
    }
}

void cEma2::R1_move_09() {
    m_EmaFlag |= EMA_NO_WALL | EMA_NO_GROUND;
    m_MutekiTime = 3.0f;
    g_CollSolidManage.SetActive(this, false);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[DATA_SINK] + (u32)m_pData, m_pData[DATA_SINK + 1] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEma2::R1_move_escapeDie() {
    m_MutekiTime = 3.0f;
    m_EmaFlag |= EMA_NO_WALL | EMA_NO_GROUND;
    g_CollSolidManage.SetActive(this, false);
    switch (m_Rno2) {
    case ESCAPE_DIE_WAIT:
        SetMotion(this, m_pData[DATA_ESCAPE_DIE] + (u32)m_pData, m_pData[DATA_ESCAPE_DIE + 1] + (u32)m_pData, 3, 0.0f, 0, 0);
        m_Rno2++;
    case ESCAPE_DIE_WAIT + 1:
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        if (m_EmaFlag & EMA_ESCAPE) {
            m_Hp = 0;
            m_Rno2 = ESCAPE_DIE_DIE;
        }
        break;
    case ESCAPE_DIE_DIE:
        SetMotion(this, m_pData[DATA_ESCAPE_DIE_END] + (u32)m_pData, m_pData[DATA_ESCAPE_DIE_END + 1] + (u32)m_pData, 3, 0.0f, 0, 0);
        setDeadFlag();
        CoreSave.addKillNpcNum();
        SetMotion(this, m_pData[DATA_DIE] + (u32)m_pData, m_pData[DATA_DIE + 1] + (u32)m_pData, 5, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_EM, VOICE_DIE, *this, 0, 0, 0, 0);
        m_Rno2++;
    case ESCAPE_DIE_DIE + 1:
        if (moveMotion(this)) {
            setRno(this, R0_DIE, DIE_FADE, 0, 0);
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R1_move_waitEnemy() {
    switch (m_Rno2) {
    case WAIT_ENEMY_STAND:
        m_Set.m_AppPattern = APP_FEAR_STAY;
        SetMotion(this, m_pData[DATA_STAND] + (u32)m_pData, m_pData[DATA_STAND + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case WAIT_ENEMY_STAND + 1:
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        if (g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 10.0f, PI, 0, 1, 0)) {
            m_Rno2++;
        }
        break;
    case WAIT_ENEMY_SIT:
        SetMotion(this, m_pData[DATA_SIT_DOWN] + (u32)m_pData, m_pData[DATA_SIT_DOWN + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_EmaFlag |= EMA_SIT;
        m_Rno2++;
    case WAIT_ENEMY_SIT + 1:
        m_EmaFlag |= EMA_FAR_FADE;
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, MOVE_FEAR, 0, 0);
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R1_move_12() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[DATA_WAIT_3] + (u32)m_pData, m_pData[DATA_WAIT_3 + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R0_damage() {
    EM_FUNC R1_damage_func[] = {
        (EM_FUNC)&cEma2::R1_damage_motion,
        (EM_FUNC)&cEma2::R1_damage_sit
    };
    if (m_Rno1 >= sizeof(R1_damage_func) / sizeof(R1_damage_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_damage_func[m_Rno1])();
    fadeNearCamera(0);
}

void cEma2::R1_damage_motion() {
    switch (m_Rno2) {
    case 0:
        u32 motion;
        u32 seq;
        if (irand() & 1) {
            motion = m_pData[DATA_DAMAGE] + (u32)m_pData;
            seq = m_pData[DATA_DAMAGE + 1] + (u32)m_pData;
        } else {
            motion = m_pData[DATA_DAMAGE_2] + (u32)m_pData;
            seq = m_pData[DATA_DAMAGE_2 + 1] + (u32)m_pData;
        }
        Snd.SeCall(SE_BLK_EM, VOICE_PAIN, *this, 0, 0, 0, 0);
        SetMotion(this, motion, seq, 5, 0.0f, 0, 0);
        m_WorkI[0] = 10;
        m_Rno2++;
    case 1:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            if (m_pDamageTake->m_pHitObj) {
                SetTgtTurn(*m_pDamageTake->m_pHitObj->m_pPos, m_MotionSpeed * (PI / 8.0f));
            }
        }
        if (moveMotion(this)) {
            if (m_EmaFlag & EMA_SWITCH) {
                setRno(this, R0_MOVE, MOVE_SWITCH, SWITCH_SIT, 0);
                break;
            }
            setRno(this, R0_MOVE, MOVE_ESCAPE, 0, 0);
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma2::R1_damage_sit() {
    g_CollSolidManage.SetActive(this, false);
    m_EmaFlag |= EMA_SIT;
    switch (m_Rno2) {
    case 0:
        if (irand() & 1) {
            SetMotion(this, m_pData[DATA_DAMAGE_SIT] + (u32)m_pData, m_pData[DATA_DAMAGE_SIT + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[DATA_DAMAGE_SIT_2] + (u32)m_pData, m_pData[DATA_DAMAGE_SIT_2 + 1] + (u32)m_pData, 10, 0.0f, 0, 0);
        }
        if (m_Rno3 == 0) {
            Snd.SeCall(SE_BLK_EM, VOICE_PAIN, *this, 0, 0, 0, 0);
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (m_EmaFlag & EMA_SWITCH) {
                setRno(this, R0_MOVE, MOVE_SWITCH, SWITCH_FEAR, 0);
                break;
            }
            setRno(this, R0_MOVE, MOVE_FEAR, 0, 0);
        }
        calcNullPart();
        break;
    }
}

void cEma2::R0_die() {
    EM_FUNC R1_die_func[] = {
        (EM_FUNC)&cEma2::R1_die_motion,
        (EM_FUNC)&cEma2::R1_die_sit,
        (EM_FUNC)&cEma2::R1_die_fade
    };
    if (m_pItem) {
        if (m_pItem->isTaken()) {
            m_pItem = 0;
        } else {
            m_pItem->clearParent();
        }
        m_pItem = 0;
    }
    if (m_Rno1 >= sizeof(R1_die_func) / sizeof(R1_die_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_die_func[m_Rno1])();
}

void cEma2::R1_die_motion() {
    g_CollSolidManage.SetActive(this, false);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        setDeadFlag();
        CoreSave.addKillNpcNum();
        SetMotion(this, m_pData[DATA_DIE] + (u32)m_pData, m_pData[DATA_DIE + 1] + (u32)m_pData, 5, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_EM, VOICE_DIE, *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_DIE, DIE_FADE, 0, 0);
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
        }
        break;
    }
}

void cEma2::R1_die_sit() {
    g_CollSolidManage.SetActive(this, false);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        setDeadFlag();
        CoreSave.addKillNpcNum();
        SetMotion(this, m_pData[DATA_DIE_SIT] + (u32)m_pData, m_pData[DATA_DIE_SIT + 1] + (u32)m_pData, 5, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_EM, VOICE_DIE, *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_DIE, DIE_FADE, 0, 0);
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
        }
        break;
    }
}

void cEma2::R1_die_fade() {
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        setDeadFlag();
        m_Rno2++;
    case 1:
        m_Color.w -= 0.1f;
        if (m_Color.w <= 0.0f) {
            m_Color.w = 0.0f;
            g_EmManage.ReleaseEm(this);
            m_Rno2++;
        }
        break;
    }
}

bool cEma2::isClip() const {
    if (stopCk(cSys::NOSTOP2_EM)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void cEma2::vfunc_20() {
}

int cEma2::initModel() {
    int seNo;
    switch (m_Id) {
    default:
    case OBJ_ID_EMA2:
        switch (m_EmKind) {
        case OBJ_ID_EMA2:
        default:
            seNo = 0;
            break;
        case OBJ_ID_EMA3:
            seNo = 25;
            break;
        case OBJ_ID_EMA4:
            seNo = 50;
            break;
        }
        break;
    case OBJ_ID_EMA3:
        switch (m_EmKind) {
        case OBJ_ID_EMA5:
        default:
            seNo = 0;
            break;
        case OBJ_ID_EMA6:
            seNo = 25;
            break;
        case OBJ_ID_EMA7:
            seNo = 50;
            break;
        }
        break;
    }
    int no = GetEm00CharIndex((eObjId)m_Id, (eObjId)m_EmKind);
    SetSeqSEBase(this, seNo);
    u32 *pModel = SearchData(m_pData, "MD", no);
    u32 *pTex = SearchData(m_pData, "TM3", no);
    if (m_EmKind == OBJ_ID_EMA7 && (m_Set.m_KindFlag & 1)) {
        m_TransFlag |= TRANS_TEX_EXCHANGE;
        setTextureExchange(pTex, (void *)(m_pData[7] + (u32)m_pData), 0);
    }
    if (pTex) {
        return setupModel((const SCR_HEADER *)pModel, (u32)pTex, false, false);
    }
    return 0;
}

void cEma2::setDamage() {
    cPlBase *pPl = Getplayer();
    if (m_Hp > 0) {
        Snd.SeCall(SE_BLK_0, SE_BLOW, *this, 0, 0, 0, 0);
        if (Sys.m_RoomNo == 0x501) {
            m_Hp -= (int)(((pl00 *)pPl)->m_AttackRate * 10.0f);
        } else {
            m_Hp--;
        }
        if (m_Hp <= 0) {
            if ((m_EmaFlag & EMA_SIT) || (m_SeqFlag & SEQ_SIT)) {
                setRno(this, R0_DIE, DIE_SIT, 0, 0);
            } else {
                setRno(this, R0_DIE, DIE_MOTION, 0, 0);
            }
        } else {
            if ((m_EmaFlag & EMA_SIT) || (m_SeqFlag & SEQ_SIT)) {
                setRno(this, R0_DAMAGE, DAMAGE_SIT, 0, 1);
            } else {
                setRno(this, R0_DAMAGE, DAMAGE_MOTION, 0, 0);
            }
        }
    }
}

void cEma2::StartEscape() {
    m_EmaFlag |= EMA_ESCAPE;
}

void cEma2::SetEscPos(const cVec &pos) {
    m_EscPos = pos;
}

void cEma2::SetPoison() {
    setRno(this, R0_MOVE, MOVE_POISON, 0, 0);
}

void cEma2::SetPoisonDie() {
    setRno(this, R0_MOVE, MOVE_POISON, POISON_DIE, 0);
}

/* GUESS: that it is a structure */
static struct { f32 length; } Hang = { 0.015f };

void cEma2::moveHang() {
    if (m_EmKind == OBJ_ID_EMA7 || m_EmKind == OBJ_ID_EMAB) {
        cParts *pParts = getParts(29);
        if (pParts) {
            cMatrix inv;
            cVec dir;

            dir = *m_pPos - m_PosOld;
            dir.y = 0.0f;
            m_HangPos += dir;
            MtxInverse(inv, pParts->m_Mtx);
            dir = inv * m_HangPos;
            f32 ang = -capVu0Atan2(dir.y, fpuSqrt(dir.x * dir.x + dir.z * dir.z));

            if (ang > PI / 6.0f) {
                ang = PI / 6.0f;
            }
            if (ang < -PI / 6.0f) {
                ang = -PI / 6.0f;
            }
            ang *= 0.5f;
            pParts->m_Rot.x += ang * m_MotionSpeed;
            pParts->m_Rot.x += m_HangSpeed * m_MotionSpeed;
            if (pParts->m_Rot.x > PI / 6.0f) {
                pParts->m_Rot.x = PI / 6.0f;
                m_HangSpeed = 0.0f;
            }
            if (pParts->m_Rot.x < -PI / 6.0f) {
                pParts->m_Rot.x = -PI / 6.0f;
                m_HangSpeed = 0.0f;
            }
            m_HangSpeed *= 1.0f - m_MotionSpeed * 0.2f;
            m_HangSpeed += -pParts->m_Rot.x * 0.5f * m_MotionSpeed;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = Hang.length;
            dir *= pParts->m_Mtx;
            m_HangPos = dir;
        }
    }
}

int cEma2::isSeePlayer() {
    cVec from;
    cVec to;
    from = *m_pPos;
    from.y += 1.0f;
    to = *Getplayer()->m_pPos;
    to.y += 1.0f;
    if (ChkLine(from, to, 0, 0, 1, 0x18, 0, 0, 0, 0, 0, 0, true) != 1) {
        return 1;
    }
    return 0;
}

int cEma2::isFire() {
    for (u32 i = 0; i < 2; i++) {
        cOmbb *pFire = (cOmbb *)g_EmManage.GetOmbb(i);
        if (pFire && pFire->isFire()) {
            return 1;
        }
    }
    return 0;
}

void cEma2::gotoSwitch(const cVec &pos) {
    m_SwitchPos = pos;
    m_EmaFlag |= EMA_SWITCH;
}

int cEma2::ckCatchPlayer() {
    cPlBase *pPl = Getplayer();
    if (pPl->m_MutekiTime > 0.0f) {
        return 0;
    }
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_PL_NO_DAMAGE)) {
        return 0;
    }
    if (pPl->m_Hp > 0) {
        cVec from;
        cVec to;
        from = *m_pPos;
        to = *Getplayer()->m_pPos;
        from.y += 0.5f;
        to.y += 0.5f;
        if (ChkLine(from, to, 0, 0, 1, 0x18, 0, 0, 0, 0, 0, 0, true) != 1) {
            m_MutekiTime = 30.0f;
            g_CollSolidManage.SetActive(this, false);
            return 1;
        }
    }
    return 0;
}

void cEma2::GetPlMotion(int type, f32 blend, f32 frame) {
    SetMotion(Getplayer(), m_pData[DATA_KISS_PL] + (u32)m_pData, m_pData[DATA_KISS_PL + 1] + (u32)m_pData, (u32)blend, frame, 0, 0);
}

int cEma2::ckKiss() {
    return !isFlagClear(m_EmaFlag, EMA_KISS);
}

void cEma2::hitByWeapon() {
    if (m_Rno0 == R0_MOVE) {
        if (m_Rno1 == MOVE_SINK) {
            m_Rno2 = SINK_HIT;
        }
    }
}
