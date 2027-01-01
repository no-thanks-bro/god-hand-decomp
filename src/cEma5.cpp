#include <new>
#include "cEma5.h"
#include "Sys.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cOmItem.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "capVu0.h"
#include "espSys.h"
#include "fpu.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"

int GetEm00CharIndex(eObjId fileId, eObjId id);

static void (cEma5::*R0_tbl[])() = {
    &cEma5::R0_move,
    &cEma5::R0_damage,
    &cEma5::R0_die
};

static void (cEma5::*R1_move_func[])() = {
    &cEma5::R1_move_wait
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

cEma5::cEma5() {
    m_pClassName = "cEma5";
}

cEma5::~cEma5() {
    KillMotionEffect(this);
    if (m_pItem) {
        m_pItem->clearParent();
        m_pItem = 0;
    }
    Release();
}

int cEma5::setup(const SET_EM_DATA *pSet, cEmBase *pParent) {
    m_Set = *pSet;
    m_EmKind = pSet->m_Kind;
    if (!initModel()) {
        return 0;
    }
    cEmBase::setup(pSet, pParent);
    m_HpBarOff = 1;
    m_Scale.x = m_Scale.y = m_Scale.z = 1.1f;
    m_RaderMark = 0;
    initHp(500);
    setRno(this, 0, 0, 0, 0);
    if (m_EmKind != OBJ_ID_EMA7 && m_EmKind != OBJ_ID_EMAB) {
        SetMotion(this, m_pData[20] + (u32)m_pData, m_pData[21] + (u32)m_pData, 0, 0.0f, 0, 0);
    } else {
        SetMotion(this, m_pData[30] + (u32)m_pData, m_pData[31] + (u32)m_pData, 0, 0.0f, 0, 0);
    }
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    g_CollSolidManage.SetActive(this, false);
    m_StartPos = *m_pPos;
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
    m_Timer = fRand0_1() * 90.0f + 90.0f;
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
    u32 no = Rnd() & 15;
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
    if ((Rnd() & 7) == 0) {
        m_DropItem = OBJ_ID_ITEM_GOLD_2000;
    }
    if (m_Set.m_Flag & SET_FLAG_NO_THANK) {
        m_EmaFlag |= EMA_NO_THANK;
    }
    return 1;
}

void cEma5::Release() {
    g_CollSolidManage.ReleaseUnit(this);
}

void cEma5::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    m_TgtDistSq = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
    checkDamage();
    m_EmaFlag &= ~(EMA_NO_WALL | EMA_NO_GROUND);
    g_CollSolidManage.SetActive(this, true);
    if (m_Timer > 0.0f) {
        m_Timer -= m_MotionSpeed;
    }
    (this->*R0_tbl[m_Rno0])();
    m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
    if (m_Rno0 != R0_DIE || m_Rno1 != DIE_FADE) {
        if (m_TgtDistSq > 900.0f && (m_EmaFlag & EMA_FAR_FADE) && m_IsFadeOut) {
            if (m_TgtDistSq > 900.0f) {
                fadeOut(this);
            } else {
                fadeIn(this);
            }
        } else {
            fadeIn(this);
        }
    }
    cVec posOld;
    posOld = *m_pPos;
    if (m_TgtDistSq > 900.0f && (m_EmaFlag & EMA_FAR_FADE) && m_IsFadeOut) {
        g_CollSolidManage.SetActive(this, false);
    } else {
        SetSeqEffect();
        calcParts();
        m_IK.InverseKinematics(this);
        calcWorldParts();
        moveHang();
        g_CollSolidManage.ChkHit(this);
        if (!(m_EmaFlag & EMA_NO_WALL)) {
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

void cEma5::checkDamage() {
    if (m_Hp > 0) {
        if (m_pDamageTake && flagTest(m_pDamageTake->m_TakeFlag, 0) && !(m_MutekiTime > 0.0f)) {
            if (m_pDamageTake->m_pHitObj && m_pDamageTake->m_pHitObj->m_Id == OBJ_ID_PL00) {
                if (!g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 10.0f, PI, 0, 1, 0)) {
                    m_EmaFlag |= EMA_NO_THANK;
                }
            }
            int hp = m_Hp;
            hp -= m_pDamageTake->m_Damage * 5;
            if (hp <= 0) {
                hp = 0;
            }
            setHp(hp);
            Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
            cParts *pParts = getParts(4);
            if (pParts) {
                SetEffectPos((eEffDataType)0x58, (eEffId)0x10, 0, *pParts->m_pPos, 1.0f, -1);
            }
            m_MutekiTime = 3.0f;
            if (hp <= 0) {
                setRno(this, R0_DIE, 0, 0, 0);
            } else {
                setRno(this, R0_DAMAGE, 0, 0, 0);
            }
        }
    }
}

void cEma5::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
    fadeNearCamera(0);
}

void cEma5::R1_move_wait() {
    switch (m_Rno2) {
    case 0:
        if (m_EmKind != OBJ_ID_EMA7 && m_EmKind != OBJ_ID_EMAB) {
            SetMotion(this, m_pData[20] + (u32)m_pData, m_pData[21] + (u32)m_pData, 5, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[30] + (u32)m_pData, m_pData[31] + (u32)m_pData, 5, 0.0f, 0, 0);
        }
        m_WorkVec[0] = *m_pPos;
        m_Rno2++;
    case 1:
        m_pPos->x = m_pPos->x * 0.99f + m_WorkVec[0].x * 0.01f;
        m_pPos->z = m_pPos->z * 0.99f + m_WorkVec[0].z * 0.01f;
        m_EmaFlag |= EMA_FAR_FADE;
        moveMotion(this);
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma5::R0_damage() {
    EM_FUNC R1_damage_func[] = {
        (EM_FUNC)&cEma5::R1_damage_motion
    };
    if (m_Rno1 >= sizeof(R1_damage_func) / sizeof(R1_damage_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_damage_func[m_Rno1])();
}

void cEma5::R1_damage_motion() {
    switch (m_Rno2) {
    case 0:
        u32 motion;
        u32 seq;
        /* the choice has no effect. GUESS: the numbers */
        if (m_EmKind != OBJ_ID_EMA7 && m_EmKind != OBJ_ID_EMAB) {
            if (Rnd() & 1) {
                motion = m_pData[22] + (u32)m_pData;
                seq = m_pData[23] + (u32)m_pData;
            } else {
                motion = m_pData[24] + (u32)m_pData;
                seq = m_pData[25] + (u32)m_pData;
            }
        }
        if (Rnd() & 1) {
            motion = m_pData[32] + (u32)m_pData;
            seq = m_pData[33] + (u32)m_pData;
        } else {
            motion = m_pData[34] + (u32)m_pData;
            seq = m_pData[35] + (u32)m_pData;
        }
        SetMotion(this, motion, seq, 5, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_EM, 0x5C, *this, 0, 0, 0, 0);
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
            setRno(this, R0_MOVE, 0, 0, 0);
        }
        calcNullPart();
        Add_nullspeed(this);
        break;
    }
}

void cEma5::R0_die() {
    EM_FUNC R1_die_func[] = {
        (EM_FUNC)&cEma5::R1_die_motion,
        (EM_FUNC)&cEma5::R1_die_fade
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

void cEma5::R1_die_motion() {
    g_CollSolidManage.SetActive(this, false);
    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        setDeadFlag();
        CoreSave.addKillNpcNum();
        if (m_EmKind != OBJ_ID_EMA7 && m_EmKind != OBJ_ID_EMAB) {
            SetMotion(this, m_pData[28] + (u32)m_pData, m_pData[29] + (u32)m_pData, 5, 0.0f, 0, 0);
        }
        SetMotion(this, m_pData[38] + (u32)m_pData, m_pData[39] + (u32)m_pData, 5, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_EM, 0x5F, *this, 0, 0, 0, 0);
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

void cEma5::R1_die_fade() {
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

bool cEma5::isClip() const {
    if (stopCk(cSys::NOSTOP2_EM)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void cEma5::vfunc_20() {
}

int cEma5::initModel() {
    int no = GetEm00CharIndex((eObjId)m_Id, (eObjId)m_EmKind);
    SetSeqSEBase(this, 0);
    u32 *pModel = SearchData(m_pData, "MD", no);
    u32 *pTex = SearchData(m_pData, "TM3", no);
    switch (m_EmKind) {
    case OBJ_ID_EMA7:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange(pTex, (void *)(m_pData[17] + (u32)m_pData), 0);
        }
        break;
    case OBJ_ID_EMA9:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange(pTex, (void *)(m_pData[18] + (u32)m_pData), 0);
        }
        break;
    case OBJ_ID_EMAB:
        if (m_Set.m_KindFlag & 1) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange(pTex, (void *)(m_pData[19] + (u32)m_pData), 0);
        }
        if (m_Set.m_KindFlag & 2) {
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange(pTex, (void *)(m_pData[19] + (u32)m_pData), 1);
        }
        break;
    }
    if (pTex) {
        return setupModel((const SCR_HEADER *)pModel, (u32)pTex, false, false);
    }
    return 0;
}

/* GUESS: that it is a structure */
static struct { f32 length; } Hang = { 0.015f };

void cEma5::moveHang() {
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
