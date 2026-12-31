#include <new>
#include "cOm5d.h"
#include "Sys.h"
#include "bit.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "espSys.h"
#include "fpu.h"
#include "motion.h"
#include "rnd.h"
#include "turn.h"

static void (cOm5d::*R0_func[])() = {
    &cOm5d::R0_wait,
    &cOm5d::R0_break,
    &cOm5d::R0_die
};

static void (cOm5d::*R1_func[])() = {
    &cOm5d::R1_hide,
    &cOm5d::R1_stay,
    &cOm5d::R1_sink
};

cOm5d::cOm5d() {
}

cOm5d::~cOm5d() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

/* GUESS: the name; the later the stage, the more it stands */
static inline f32 getStageRate() {
    f32 rate;
    switch (Sys.m_Stage) {
    default:
    case 1:
        rate = 1.0f;
        break;
    case 2:
        rate = 1.3f;
        break;
    case 3:
        rate = 1.6f;
        break;
    case 4:
        rate = 2.0f;
        break;
    case 5:
        rate = 2.3f;
        break;
    case 6:
        rate = 2.6f;
        break;
    case 7:
        rate = 3.0f;
        break;
    case 8:
        rate = 3.3f;
        break;
    }
    return rate;
}

int cOm5d::Initialize() {
    cOmBase::Initialize();

    f32 radius = 0.5f;
    {
        cVec ofs(0.0f, -1.0f, 0.0f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollCylinder(getParts(0)->m_Mtx, ofs, ZeroVec, 2.2f - radius, 0.5f);
            m_pDamageTake->m_Flag |= 1;
            m_pDamageTake->SetDamageCollActive(false);
        }
        int hp = (u32)(getStageRate() * 140.0f);
        m_HpMax = hp;
        setHp(hp);
        g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)1, 0.3f);
        g_CollSolidManage.CreateSphere(this, getParts(0)->m_Mtx, cVec(0.0f, radius + ofs.y, 0.0f), 0.5f);
    }
    setMeshDispFromLayer(LAYER_WHOLE_0, true);
    setMeshDispFromLayer(LAYER_WHOLE_1, true);
    setMeshDispFromLayer(LAYER_WHOLE_2, true);
    setMeshDispFromLayer(LAYER_WHOLE_3, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    for (int i = PIECE_BEGIN; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    bitOn(m_OmFlag, 7);
    bitOn(m_OmFlag, OM_FLAG_TARGET);
    bitOn(m_OmFlag, 12);
    bitOn(m_OmFlag, OM_FLAG_NO_TARGET);
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    m_WaitType = WAIT_TYPE_NONE;
    m_IsUp = 0;
    if (getParts(1)) {
        m_PartsY = getParts(1)->m_pLocalPos->y;
        getParts(1)->m_pLocalPos->y -= 0.4f;
    }
    if (getParts(0)) {
        getParts(0)->m_pLocalPos->y -= 2.4f;
    }
    m_MoveSe = 0;
    m_ModelFlag |= MODEL_NO_CLIP_OUT;
    return 1;
}

void cOm5d::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        m_MotionSpeed = g_EmManage.GetSpeedRate();
        ScrollTexture(m_MotionSpeed);
        g_CollSolidManage.ChkHit(this);
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm5d::startShake(s16 time) {
    m_ShakeTime = time;
    if (m_Rno1 == R1_STAY) {
        if (irand() & 1) {
            SetMotion(this, m_pData[5] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[6] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        }
    }
}

void cOm5d::moveShake() {
    if (m_ShakeTime > 0) {
        if (--m_ShakeTime) {
            setRot(cVec(getRot()->x, getRot()->y, m_ShakeAng + fRand1_1() * (2.0f * PI / 180.0f)));
        } else {
            setRot(cVec(getRot()->x, getRot()->y, m_ShakeAng));
        }
    }
}

void cOm5d::R0_wait() {
    m_MotionSpeed = g_EmManage.GetSpeedRate();
    SetMotionStep(this, m_MotionSpeed);
    (this->*R1_func[m_Rno1])();
    if (checkDamage(m_pDamageTake) == 1) {
        if (m_Hp <= 0) {
            m_Rno0 = R0_BREAK;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            bitOn(m_OmStat, OM_STAT_BREAK);
        } else {
            startShake(8);
            Snd.SeCall(SE_BLK_2, 0x55, *this, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
        }
    }
    setDamageLook();
    if (m_IsUp == 1) {
        setPickUpButton(2.0f);
    }
    moveShake();
}

void cOm5d::R1_hide() {
    cVec dir = *getPos();
    dir -= *Getplayer()->getPos();
    switch (m_Rno2) {
    case HIDE_INIT:
        m_Rno2 = HIDE_SEARCH;
        m_Rno3 = 0;
    case HIDE_SEARCH:
        if (fpuAbs(dir.y) < 1.5f && dir.x * dir.x + dir.z * dir.z < 25.0f) {
            if (m_WaitType == WAIT_TYPE_NONE) {
                f32 rnd = fRand0_1();
                if (rnd <= 0.33f) {
                    m_WaitType = WAIT_TYPE_NO;
                } else if (rnd <= 0.66f) {
                    m_WaitType = WAIT_TYPE_SHORT;
                } else {
                    m_WaitType = WAIT_TYPE_LONG;
                }
                switch (m_WaitType) {
                case WAIT_TYPE_NONE:
                case WAIT_TYPE_NO:
                    m_Wait = 0;
                    break;
                case WAIT_TYPE_SHORT:
                    m_Wait = 150;
                    break;
                case WAIT_TYPE_LONG:
                    m_Wait = 300;
                    break;
                }
            }
            m_Rno2 = HIDE_WAIT;
            m_Rno3 = 0;
        }
        break;
    case HIDE_WAIT:
        if (m_Wait <= 0) {
            m_Sub.initMove1_pos(this, 0, 80, cVec(0.0f, 2.4f, 0.0f), 0.2f, 0.0f);
            m_Sub.setVibration(0, 5, 0.0f, 2.0f, 4.0f);
            if (m_pDamageTake) {
                m_pDamageTake->SetDamageCollActive(true);
            }
            SetEffect(eEffDataType_0, (eEffId)0x4A, this, 0, -1, (cObj *)0xFFFFFFFF);
            m_IsUp = 1;
            m_Timer = 30;
            m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
            bitOff(m_OmFlag, OM_FLAG_NO_TARGET);
            m_Rot.y += Turn_dest(*m_pPos, m_Rot.y, *Getplayer()->m_pPos, PI);
            m_Rot.y = Adjust_theta(m_Rot.y);
            m_MoveSe = Snd.SeCall(SE_BLK_0, 0x106, *this, 0, 0, 0, 0);
            m_ShakeAng = getRot()->z;
            m_Rno2 = HIDE_RISE;
            m_Rno3 = 0;
        } else if (dir.magnitudeSq() >= 25.0f) {
            m_Rno2 = HIDE_SEARCH;
            m_Rno3 = 0;
        }
        m_Wait--;
        break;
    case HIDE_RISE:
        if (m_Timer > 0) {
            if (--m_Timer == 0) {
                SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
            }
        } else {
            moveMotion(this);
        }
        if (!m_Sub.move()) {
            if (m_MoveSe) {
                Snd.SeStop((eSndId)m_MoveSe);
                m_MoveSe = 0;
            }
            m_Rno2 = HIDE_END;
            m_Rno3 = 0;
        }
        break;
    case HIDE_END:
        m_Wait = 600;
        m_Rno1 = R1_STAY;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
}

void cOm5d::R1_stay() {
    moveMotion(this);
    if (m_Wait <= 0) {
        m_Rno1 = R1_SINK;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    m_Wait--;
}

void cOm5d::R1_sink() {
    switch (m_Rno2) {
    case SINK_INIT:
        m_Sub.initMove1_pos(this, 0, 210, cVec(0.0f, -2.4f, 0.0f), 0.2f, 0.0f);
        m_Sub.setVibration(5, 0, 4.0f, 2.0f, 0.0f);
        m_Rno2 = SINK_MOVE;
        m_Rno3 = 0;
        SetMotion(this, m_pData[4] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        SetEffect(eEffDataType_0, (eEffId)0x50, this, 0, -1, (cObj *)0xFFFFFFFF);
        m_MoveSe = Snd.SeCall(SE_BLK_0, 0x107, *this, 0, 0, 0, 0);
        break;
    case SINK_MOVE:
        if (moveMotion(this)) {
            SetMotion(this, m_pData[4] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        }
        if (!m_Sub.move()) {
            m_IsUp = 0;
            if (m_pDamageTake) {
                m_pDamageTake->SetDamageCollActive(false);
            }
            m_ModelFlag |= MODEL_NO_CLIP_OUT;
            bitOn(m_OmFlag, OM_FLAG_NO_TARGET);
            if (m_MoveSe) {
                Snd.SeStop((eSndId)m_MoveSe);
                m_MoveSe = 0;
            }
            m_Rno2 = SINK_END;
            m_Rno3 = 0;
        }
        break;
    case SINK_END:
        break;
    }
}

void cOm5d::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        cVec pos;
        pos = *getPos();
        SetEffectPos(eEffDataType_0, eEffId_CC, 0, pos, 1.0f, -1);
        if (m_MoveSe) {
            Snd.SeStop((eSndId)m_MoveSe);
            m_MoveSe = 0;
        }
        Snd.SeCall(SE_BLK_2, 0x56, *this, 0, 0, 0, 0);
        setDropItem();
        setAllPiece();
        breakCommon();
        m_Timer = 30;
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case BREAK_FLY:
        if (--m_Timer <= 0) {
            m_Timer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_FADE:
        m_Timer--;
        m_Color.w = m_Timer / 15.0f;
        if (m_Timer <= 0) {
            m_Rno1 = BREAK_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_END:
        m_Rno0 = R0_DIE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
    for (int i = PIECE_BEGIN; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move();
    }
}

void cOm5d::R0_die() {
    dieCommon();
}

void cOm5d::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    cVec s = speed;
    cVec r = rotSpeed;
    s.x += fRand1_1() * 0.2f;
    s.y += fRand0_1() * 0.2f;
    s.z += fRand1_1() * 0.2f;
    r.x += fRand1_1() * 0.1f;
    r.y += fRand1_1() * 0.1f;
    r.z += fRand1_1() * 0.1f;
    m_Piece[no].start(&getParts(no)->m_Mtx, s, r, -0.02f);
}

void cOm5d::setAllPiece() {
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    setMeshDispFromLayer(LAYER_WHOLE_0, false);
    setMeshDispFromLayer(LAYER_WHOLE_1, false);
    setMeshDispFromLayer(LAYER_WHOLE_2, false);
    setMeshDispFromLayer(LAYER_WHOLE_3, false);
    setMeshDispFromLayer(LAYER_BROKEN, true);
    setMeshTransFromLayer(LAYER_WHOLE_0, false);
    setMeshTransFromLayer(LAYER_WHOLE_1, false);
    setMeshTransFromLayer(LAYER_WHOLE_2, false);
    setMeshTransFromLayer(LAYER_WHOLE_3, false);
    setMeshTransFromLayer(LAYER_BROKEN, false);
    m_ModelFlag |= MODEL_CLIP_OFF;
    for (int i = PIECE_BEGIN; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    calcParts();
    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.01f;
    speed.y += 0.02f * 5.0f;
    for (int i = PIECE_BEGIN; i < PIECE_NUM && m_PartsNum != i; i++) {
        setPiece(i, speed, rotSpeed);
    }
}

/* the fewer hit points, the redder and higher it is */
void cOm5d::setDamageLook() {
    f32 rate = (f32)m_Hp / m_HpMax;
    if (getParts(1)) {
        getParts(1)->m_pLocalPos->y = m_PartsY - rate * 0.4f;
    }
    f32 color = rate * 0.5f + 0.5f;
    setMeshColorFromLayer(LAYER_WHOLE_0, 1.0f, color, color);
}

/* GUESS: the name; an item by chance */
static inline int getRandomItem() {
    f32 rnd = fRand0_1();
    struct {
        eObjId m_Id;
        f32 m_Rate; /* all together are 1 */
    } table[] = {
        { OBJ_ID_ITEM_LIFE_3D0, 0.2f },
        { OBJ_ID_ITEM_3E0, 0.1f },
        { OBJ_ID_ITEM_3E1, 0.2f },
        { OBJ_ID_ITEM_3E2, 0.2f },
        { OBJ_ID_ITEM_3DE, 0.3f }
    };
    for (u32 i = 0; i < 5; i++) {
        if (rnd < table[i].m_Rate) {
            return table[i].m_Id;
        }
        rnd -= table[i].m_Rate;
    }
    return OBJ_ID_ITEM_3E2;
}

/* when the data of the room names none */
void cOm5d::setDropItem() {
    if (m_DropItem == OBJ_ID_NONE) {
        m_DropItem = getRandomItem();
    }
}
