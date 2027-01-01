#include <new>
#include "pl03.h"
#include "Sys.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cEmManage.h"
#include "cSnd.h"
#include "manParts.h"
#include "motion.h"
#include "pl00.h"
#include "rnd.h"

static void (pl03::*R0Table[])() = {
    &pl03::R0_move, &pl03::R0_damage, &pl03::R0_die, &pl03::R0_damage, &pl03::R0_scenario
};

static void (pl03::*R1MoveTable[])() = {
    &pl03::R1_wait, &pl03::R1_walk, &pl03::R1_back, &pl03::R1_turn, &pl03::R1_escape, &pl03::R1_attack, &pl03::R1_hidden, &pl03::R1_appear
};

static void (pl03::*R1DamageTable[])() = { &pl03::R1_damage };

static void (pl03::*R1DieTable[])() = { &pl03::R1_die };

static f32 TurnCamRate = 0.5f;

int pl03::Initialize() {
    if (!setupModel((const SCR_HEADER *)DATA(2), DATA(1), false, false)) {
        return 0;
    }
    m_TransFlag |= TRANS_LIGHT;
    setRotationOrder(4);
    KageInit(m_Kage, PlShadowList);
    g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIGURE, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    m_HpMax = CoreSave.getVitalMax();
    setHp(CoreSave.getVital());
    m_pDmgTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_PLAYER);
    if (m_pDmgTake) {
        m_DmgColl = m_pDmgTake->AddDamageCollSphere(getParts(MAN_BELLY)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    setRno(this, R0_MOVE, R1_HIDDEN, 0, 0);
    SetMotion(this, DATA(3), DATA(4), 0, 0.0f, 0, 0);
    moveMotion(this);
    m_ModelFlag |= MODEL_NO_CLIP_OUT;
    m_Gravity = 0.02f;
    m_SpeedY = 0.0f;
    m_PosOld = *m_pPos;
    g_EmManage.m_pPl03 = this;
    return 1;
}

bool pl03::isClip() const {
    if (bitCkTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL)) {
        return true;
    }
    if (cModel::isClip()) {
        return true;
    }
    return false;
}

pl03::~pl03() {
}

void pl03::Move() {
    cPlBase *pPl = Getplayer();
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_PL)) {
        return;
    }
    if (m_ActiveTimer != 0) {
        m_ActiveTimer--;
    }
    checkDamage();
    g_CollSolidManage.SetActive(this, true);
    m_ModelFlag &= ~MODEL_CLIP_OFF;
    (this->*R0Table[m_Rno0])();
    g_CollSolidManage.ChkHit(this);
    if (flagTest(m_Pl03Flag, PL03_ACTIVE)) {
        cVec hit;
        AK_HIT_INFO *pInfo;
        if (ChkCollScrWall(*this, 0.4f, &hit, 0, &pInfo, 0, 0)) {
            m_pPos->x = hit.x;
            m_pPos->z = hit.z;
        }
    }
    if (flagTest(m_Pl03Flag, PL03_ACTIVE)) {
        m_FloorAttr = 0;
        f32 y = m_pPos->y;
        cVec hit;
        AK_HIT_INFO *pInfo;
        if (ChkCollScrGround(*this, 20.0f, &hit, 0, &pInfo)) {
            y = hit.y;
            m_FloorAttr = pInfo->m_Material;
        }
        m_SpeedY -= m_Gravity;
        m_pPos->y += m_SpeedY;
        if (m_pPos->y < y) {
            m_pPos->y = y;
            m_SpeedY = 0.0f;
        }
    }
    SetSeqEffect();
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    m_PosOld = *m_pPos;
    if (flagTest(m_Pl03Flag, PL03_ACTIVE)) {
        *pPl->m_pPos = *m_pPos;
        pPl->m_Rot = m_Rot;
    }
}

void pl03::checkDamage() {
    pl00 *pl = (pl00 *)Getplayer();
    if (flagTest(m_Pl03Flag, PL03_ACTIVE)) {
        if (pl->m_Hp > 0 && m_Rno0 == R0_MOVE && m_ActiveTimer <= 0) {
            pl->changePl03(0);
            m_MutekiTime = 5.0f;
            return;
        }
        if (flagTest(m_Pl03Flag, PL03_ACTIVE) && m_pDmgTake && flagTest(m_pDmgTake->m_TakeFlag, cDamageTake::TAKE_HIT) && !(m_MutekiTime > 0.0f)) {
            int damage = m_pDmgTake->m_Damage;
            cGameObj *pEm = m_pDmgTake->m_pHitObj;
            pl->addDamage(damage);
            if (damage > 0) {
                CoreSave.addGameLevelPoint(-320);
            }
            int blk = m_pDmgTake->m_SeBlk;
            s16 no = m_pDmgTake->m_SeNo;
            if (blk != -1) {
                Snd.SeCall((eSeBlk)blk, no, *this, 0, 0, 0, 0);
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_HIT, *this, 0, 0, 0, 0);
            }
            switch (m_pDmgTake->m_DamageNo) {
            default: {
                cParts *pParts = getParts(MAN_HEAD);
                if (pParts) {
                    SetEffectPos(eEffDataType_Core, eEffId_3, 0, *pParts->m_pPos, 1.0f, -1);
                }
                break;
            }
            case DAMAGE_NO_PL_SCREEN1:
                SetEffect(eEffDataType_Em00, eEffId_2A, 0, 0, -1, EFF_OWNER_SAME);
                if (pEm) {
                    Snd.SeCall(SE_BLK_EM, GetSeqSEBase(pEm) + 0x1F, -1, -1, 0, 0);
                }
                break;
            case DAMAGE_NO_PL_SCREEN2:
                SetEffect(eEffDataType_Em50, eEffId_0E, 0, 0, -1, EFF_OWNER_SAME);
                if (pEm) {
                    Snd.SeCall(SE_BLK_EM, GetSeqSEBase(pEm) + 0x1F, -1, -1, 0, 0);
                }
                break;
            case DAMAGE_NO_PL_SCREEN3:
                SetEffect(eEffDataType_Em0b, eEffId_0E, 0, 0, -1, EFF_OWNER_SAME);
                if (pEm) {
                    Snd.SeCall(SE_BLK_EM, GetSeqSEBase(pEm) + 0x1F, -1, -1, 0, 0);
                }
                break;
            }
            m_MutekiTime = 5.0f;
            pl->clearMotionCam(0, 0);
            if (m_pDmgTake->m_DamageNo == DAMAGE_NO_BOMB1 || m_pDmgTake->m_DamageNo == DAMAGE_NO_BOMB2) {
                g_EmManage.SetPlBombHit();
            }
            if (pl->m_Hp > 0) {
                setRno(this, R0_DAMAGE, 0, 0, 0);
            } else {
                setRno(this, R0_DIE, 0, 0, 0);
            }
        }
    }
}

void pl03::R0_move() {
    if (m_Rno1 >= ARRAY_NUM(R1MoveTable)) {
        m_Rno1 = 0;
    }
    (this->*R1MoveTable[m_Rno1])();
}

void pl03::R1_wait() {
    pl00 *pl = (pl00 *)Getplayer();
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(3), DATA(4), 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (!bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_KEY) && pl->m_StickOnL) {
            f32 ang = pl->m_StickAngAbsL - PI / 6.0f;
            if (ang < 0.0f) {
                ang = 0.0f;
            }
            ang *= 0.2f;
            if (ang > 0.06544985f) {
                ang = 0.06544985f;
            }
            if (pl->m_StickAngL < 0.0f) {
                ang = -ang;
            }
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    checkCommand();
}

void pl03::R1_walk() {
    pl00 *pl = (pl00 *)Getplayer();
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(5), DATA(6), 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (pl->m_StickOnL) {
            f32 ang = pl->m_StickAngAbsL - PI / 6.0f;
            if (ang < 0.0f) {
                ang = 0.0f;
            }
            ang *= 0.4f;
            if (ang > 0.0418879f) {
                ang = 0.0418879f;
            }
            if (pl->m_StickAngL < 0.0f) {
                ang = -ang;
            }
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    checkCommand();
}

void pl03::R1_back() {
    pl00 *pl = (pl00 *)Getplayer();
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(7), DATA(8), 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (pl->m_StickOnL) {
            f32 ang = PI - pl->m_StickAngAbsL - PI / 6.0f;
            if (ang < 0.0f) {
                ang = 0.0f;
            }
            ang *= 0.4f;
            if (ang > 0.0418879f) {
                ang = 0.0418879f;
            }
            if (pl->m_StickAngL < 0.0f) {
                ang = -ang;
            }
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    checkCommand();
}

void pl03::R1_turn() {
    pl00 *pl = (pl00 *)Getplayer();
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(9), DATA(9), 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        pl->m_CamRate = TurnCamRate;
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl03::R1_escape() {
    u16 mode = 0;

    switch (m_Rno2) {
    case 0: {
        u32 motion;
        u32 seq;
        switch (m_Rno3) {
        default:
        case ESCAPE_FRONT:
            motion = DATA(27);
            seq = DATA(28);
            mode = (irand() & 1) << 1;
            break;
        case ESCAPE_BACK:
            motion = DATA(25);
            seq = DATA(26);
            break;
        case ESCAPE_LEFT:
            motion = DATA(23);
            seq = DATA(24);
            break;
        case ESCAPE_RIGHT:
            mode = 2;
            motion = DATA(23);
            seq = DATA(24);
            break;
        }
        SetMotion(this, motion, seq, 5, 0.0f, mode, 0);
        m_Rno2++;
    }
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl03::R1_attack() {
    switch (m_Rno2) {
    case 0: {
        u32 motion;
        u32 seq;
        switch (m_Rno3) {
        default:
        case ATTACK_SQUARE:
            motion = DATA(13);
            seq = DATA(14);
            break;
        case ATTACK_TRIANGLE:
            motion = DATA(15);
            seq = DATA(16);
            break;
        case ATTACK_CROSS:
            motion = DATA(17);
            seq = DATA(18);
            break;
        }
        SetMotion(this, motion, seq, 5, 0.0f, 0, 0);
        m_Rno2++;
    }
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl03::R1_hidden() {
    cPlBase *pPl = Getplayer();
    g_CollSolidManage.SetActive(this, false);
    m_ModelFlag |= MODEL_NO_CLIP_OUT;
    m_MutekiTime = 2.0f;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(3), DATA(4), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        *m_pPos = *pPl->m_pPos;
        m_Rot = pPl->m_Rot;
        moveMotion(this);
        break;
    }
}

void pl03::R1_appear() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(21), DATA(22), 0, 0.0f, 0, 0);
        SetEffect(eEffDataType_Core, eEffId_51, this, 0, -1, EFF_OWNER_SAME);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl03::R0_damage() {
    if (m_Rno1 >= ARRAY_NUM(R1DamageTable)) {
        m_Rno1 = 0;
    }
    (this->*R1DamageTable[m_Rno1])();
}

void pl03::R1_damage() {
    pl00 *pl = (pl00 *)Getplayer();
    m_MutekiTime = 5.0f;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(11), DATA(12), 1, 0.0f, 0, 0);
        SetEffect(eEffDataType_Core, eEffId_52, this, 0, -1, EFF_OWNER_SAME);
        pl->setVib(pl00::VIB_SHORT);
        pl->clearMotionCam(0, 0);
        if (m_pDmgTake) {
            cVec vec = m_pDmgTake->m_HitVec;
            m_Rot.y = capVu0Atan2(vec.x, vec.z) + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl03::R0_die() {
    if (m_Rno1 >= ARRAY_NUM(R1DieTable)) {
        m_Rno1 = 0;
    }
    (this->*R1DieTable[m_Rno1])();
}

void pl03::R1_die() {
    pl00 *pl = (pl00 *)Getplayer();
    m_MutekiTime = 30.0f;
    switch (m_Rno2) {
    case 0: {
        u32 motion = DATA(19);
        u32 seq = DATA(20);
        Snd.DieDemoStart();
        CoreSave.lowerGameLevel();
        pl->setVib(pl00::VIB_LONGEST);
        SetMotion(this, motion, seq, 2, 0.0f, 0, 0);
        SetEffect(eEffDataType_Core, eEffId_53, this, 0, -1, EFF_OWNER_SAME);
        m_DieTimer = 130;
        m_Rno2++;
    }
    case 1:
        if (m_DieTimer != 0) {
            m_DieTimer--;
        } else {
            bitOn(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        if (moveMotion(this)) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        break;
    }
}

int pl03::checkCommand() {
    pl00 *pl = (pl00 *)Getplayer();
    if (!bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_KEY)) {
        if (pl->m_PushSquare) {
            setRno(this, R0_MOVE, R1_ATTACK, 0, ATTACK_SQUARE);
            return 1;
        }
        if (pl->m_PushTriangle) {
            setRno(this, R0_MOVE, R1_ATTACK, 0, ATTACK_TRIANGLE);
            return 1;
        }
        if (pl->m_PushCross) {
            setRno(this, R0_MOVE, R1_ATTACK, 0, ATTACK_CROSS);
            return 1;
        }
        if (pl->m_StickPushR) {
            if (pl->m_StickAngAbsR < PI / 4.0f) {
                m_MutekiTime = 5.0f;
                setRno(this, R0_MOVE, R1_ESCAPE, 0, ESCAPE_FRONT);
                return 1;
            }
            if (pl->m_StickAngAbsR > RAD(135.0f)) {
                m_MutekiTime = 5.0f;
                setRno(this, R0_MOVE, R1_ESCAPE, 0, ESCAPE_BACK);
                return 1;
            }
            if (pl->m_StickAngR > 0.0f) {
                m_MutekiTime = 5.0f;
                setRno(this, R0_MOVE, R1_ESCAPE, 0, ESCAPE_LEFT);
                return 1;
            }
            m_MutekiTime = 5.0f;
            setRno(this, R0_MOVE, R1_ESCAPE, 0, ESCAPE_RIGHT);
            return 1;
        }
        if (Sys.m_Pad[0].m_Push & PAD_L1) {
            if (m_Rno0 == R0_MOVE && m_Rno1 == R1_TURN) {
                return 0;
            }
            setRno(this, R0_MOVE, R1_TURN, 0, 0);
            return 1;
        }
        if (pl->m_StickOnL) {
            if (pl->m_StickAngAbsL < RAD(70.0f)) {
                if (m_Rno0 == R0_MOVE && m_Rno1 == R1_WALK) {
                    return 0;
                }
                setRno(this, R0_MOVE, R1_WALK, 0, 0);
                return 1;
            }
            if (pl->m_StickAngAbsL > RAD(120.0f)) {
                if (m_Rno0 == R0_MOVE && m_Rno1 == R1_BACK) {
                    return 0;
                }
                setRno(this, R0_MOVE, R1_BACK, 0, 0);
                return 1;
            }
        }
    }
    if (m_Rno0 == R0_MOVE && m_Rno1 == R1_WAIT) {
        return 0;
    }
    setRno(this, R0_MOVE, R1_WAIT, 0, 0);
    return 1;
}

void pl03::change(int on) {
    *m_pPos = *Getplayer()->m_pPos;
    m_PosOld = *m_pPos;
    m_Rot = Getplayer()->m_Rot;
    calcParts();
    switch (on) {
    default:
    case 0:
        m_Rno0 = R0_MOVE;
        m_Rno2 = 0;
        m_Rno3 = 0;
        m_Pl03Flag &= ~(1 << PL03_ACTIVE);
        m_Rno1 = R1_HIDDEN;
        m_ActiveTimer = 0;
        break;
    case 1:
        m_Rno0 = R0_MOVE;
        m_Rno2 = 0;
        m_Rno3 = 0;
        m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
        m_Pl03Flag |= 1 << PL03_ACTIVE;
        m_Rno1 = R1_APPEAR;
        m_ActiveTimer = ACTIVE_TIME;
        break;
    }
}
