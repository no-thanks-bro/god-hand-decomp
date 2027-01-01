#include <new>
#include "cOm59.h"
#include "cOm5c.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "espSys.h"
#include "motion.h"
#include "rnd.h"
#include "texture.h"


cOm59::cOm59() {
    m_ArmFlag = 0;
    m_Wait = 0;
    m_EffType = eEffDataType_None;
    m_EffId = eEffId_101;
    m_EffType2 = eEffDataType_None;
    m_EffId2 = eEffId_101;
    m_pDamageTake = 0;
    m_pDamageGive = 0;
    for (int i = 0; i < REACH_NUM; i++) {
        m_pObjColl[i] = 0;
    }
}

cOm59::~cOm59() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
    for (int i = 0; i < REACH_NUM; i++) {
        if (m_pObjColl[i]) {
            g_CollScr.release(m_pObjColl[i]);
        }
    }
    KillEffect(this, EFFECT_ARM, eEspEraseMode_Both);
    KillEffect(this, EFFECT_ARM_2, eEspEraseMode_Both);
    KillEffect(this, EFFECT_BREAK, eEspEraseMode_Both);
}

int cOm59::Initialize() {
    cOmBase::Initialize();

    cVec size(4.0f, 5.0f, 5.0f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, -2.5f, box.z * 0.5f);
    m_OtType = 1;
    m_TexType = cVram::TYPE_DEFAULT;
    m_OtNo = 13;
    m_pParent = 0;
    m_ParentPartsNo = 0;
    cVec rot(0.0f, 0.0f, 0.0f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_ENEMY);
    if (m_pDamageTake) {
        m_TakeCollNo = m_pDamageTake->AddDamageCollBox(getParts(PARTS_ARM)->m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        bitOn(m_pDamageTake->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        m_pDamageTake->SetDamageCollActive(false);
    }
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_OBJECT, this);
    if (m_pDamageGive) {
        m_GiveCollNo = m_pDamageGive->AddDamageCollSphere(getParts(PARTS_FINGER_TIP)->m_Mtx, cVec(0.0f, 0.0f, 1.5f), 2.0f);
        m_GiveCollBoxNo = m_pDamageGive->AddDamageCollBox(getParts(PARTS_ARM)->m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        m_pDamageGive->m_DamageNo = DAMAGE_NO_BOMB2;
        m_pDamageGive->m_Damage = 20;
        bitOn(m_pDamageGive->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        m_pDamageGive->SetDamageCollActive(false);
    }
    g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIXED, 1.0f);
    g_CollSolidManage.CreateSphere(this, getParts(PARTS_FINGER_TIP)->m_Mtx, cVec(0.0f, 0.5f, 0.0f), 2.0f);
    g_CollSolidManage.SetActive(this, true);

    cVec ofs0(0.0f, 0.0f, 10.0f);
    cVec ofs1(0.0f, 0.0f, 15.0f);
    cVec ofs2(0.0f, 0.0f, 20.0f);
    cVec collSize(3.0f, 5.5f, 3.0f);
    AK_HIT_INFO attr[6] = {
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_PATH },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING, AK_HIT_INFO::FLAG_PATH },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_PATH },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_PATH },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_PATH },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_PATH }
    };
    const cMatrix *mtx = &m_Mtx;
    m_pObjColl[0] = g_CollScr.createBox(this, mtx, ofs0, rot, collSize, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    m_pObjColl[1] = g_CollScr.createBox(this, mtx, ofs1, rot, collSize, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    m_pObjColl[2] = g_CollScr.createBox(this, mtx, ofs2, rot, collSize, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    bitOff(m_pObjColl[0]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    bitOff(m_pObjColl[1]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    bitOff(m_pObjColl[2]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    initHp(200);
    m_ModelFlag |= MODEL_CLIP_OFF;
    bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    bitOn(m_OmFlag, 7);
    bitOn(m_OmFlag, OM_FLAG_TARGET);
    bitOn(m_OmFlag, 10);
    bitOn(m_OmFlag, 12);
    if (m_EffType != eEffDataType_None && m_EffId != OBJ_ID_PL01) {
        SetEffect(m_EffType, m_EffId, this, 0, EFFECT_ARM, EFF_OWNER_SAME);
    }
    if (m_EffType2 != eEffDataType_None && m_EffId2 != OBJ_ID_PL01) {
        SetEffect(m_EffType2, m_EffId2, this, 0, EFFECT_ARM_2, this);
    }
    setRno(this, R0_WAIT, R1_APPEAR, 0, 0);
    return 1;
}

cVec *cOm59::getLockOnPos() {
    if (m_pDamageTake) {
        cCollisionUnit *pUnit = m_pDamageTake->getCollUnit(m_TakeCollNo);
        if (pUnit && pUnit->isActive()) {
            m_LockOnPos = pUnit->m_pShape->getCenter();
            m_LockOnPos.y -= 2.0f;
            if (m_LockOnPos.y < Getplayer()->getPos()->y + 0.5f) {
                m_LockOnPos.y = Getplayer()->getPos()->y + 0.5f;
            }
            return &m_LockOnPos;
        }
    }
    return getPos();
}

void cOm59::Move() {
    if (moveBegin()) {
        g_CollSolidManage.ChkHit(this);
        m_MotionSpeed = g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
        SetMotionStep(this, m_MotionSpeed);
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOm59::R0_wait,
            (OM_FUNC)&cOm59::R0_break,
            (OM_FUNC)&cOm59::R0_die
        };
        (this->*R0_func[m_Rno0])();
        moveBlink();
        moveParent();
        for (int i = PIECE_BEGIN; i < PIECE_BEGIN + PIECE_NUM && m_PartsNum != i; i++) {
            m_Piece[i - PIECE_BEGIN].move();
        }
        SetSeqEffect();
        calcParts();
        calcWorldParts();
    }
}

/* red and white in turn */
void cOm59::moveBlink() {
    if (m_BlinkTime) {
        if (--m_BlinkTime) {
            if (m_BlinkTime & 1) {
                setMeshColorFromLayer(1, 1.0f, 1.0f, 1.0f);
            } else {
                setMeshColorFromLayer(1, 1.0f, 0.0f, 0.0f);
            }
        } else {
            setMeshColorFromLayer(1, 1.0f, 1.0f, 1.0f);
        }
    }
}

void cOm59::startBlink() {
    m_BlinkTime = 8;
}

void cOm59::R0_wait() {
    if (checkDamage(m_pDamageTake) == 1) {
        if (m_Hp <= 0) {
            setRno(this, R0_BREAK, 0, 0, 0);
            bitOn(m_OmStat, OM_STAT_BREAK);
            return;
        }
        startBlink();
        cParts *pParts = getParts(PARTS_HAND);
        Snd.SeCall(SE_BLK_ROOM, SE_ROOM_TRAP_HIT, *this, 0, pParts, 0, 0);
    }
    OM_FUNC R1_func[] = {
        (OM_FUNC)&cOm59::R1_stay,
        (OM_FUNC)&cOm59::R1_strike,
        (OM_FUNC)&cOm59::R1_pullBack,
        (OM_FUNC)&cOm59::R1_sweep,
        (OM_FUNC)&cOm59::R1_appear
    };
    (this->*R1_func[m_Rno1])();
    setPickUpButton(3.0f);
}

void cOm59::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        KillEffect(this, EFFECT_ARM_2, eEspEraseMode_Emitter);
        VanishEffect(this, EFFECT_ARM, eEspEraseMode_Both, 30);
        cVec pos;
        pos = *getPos();
        SetEffectPos(eEffDataType_Core, eEffId_7, 0, pos, 1.0f, -1);
        cParts *pParts = getParts(PARTS_HAND);
        Snd.SeCall(SE_BLK_CORE, SE_NO_CRASH, *this, 0, pParts, 0, 0);
        pParts = getParts(PARTS_HAND);
        Snd.SeCall(SE_BLK_ROOM, SE_ROOM_TRAP_BREAK, *this, 0, pParts, 0, 0);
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
        if (--m_Timer <= 0) {
            m_Rno1 = BREAK_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_END:
        setRno(this, R0_WAIT, 0, 0, 0);
        break;
    }
}

void cOm59::R0_die() {
    dieCommon();
}

void cOm59::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    cVec pieceSpeed = speed;
    cVec pieceRotSpeed = rotSpeed;
    pieceSpeed.x += fRand1_1() * 0.1f;
    pieceSpeed.y += fRand0_1() * 0.3f;
    pieceSpeed.z += fRand1_1() * 0.1f;
    pieceRotSpeed.x += fRand1_1() * 0.1f;
    pieceRotSpeed.y += fRand1_1() * 0.1f;
    pieceRotSpeed.z += fRand1_1() * 0.1f;
    m_Piece[no - PIECE_BEGIN].start(&getParts(no)->m_Mtx, pieceSpeed, pieceRotSpeed, -0.02f);
}

void cOm59::setAllPiece() {
    if (m_pDamageGive) {
        m_pDamageGive->SetDamageCollActive(false);
    }
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    if (m_pObjColl[0]) {
        bitOff(m_pObjColl[0]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    }
    if (m_pObjColl[1]) {
        bitOff(m_pObjColl[1]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    }
    if (m_pObjColl[2]) {
        bitOff(m_pObjColl[2]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    }
    g_CollSolidManage.SetActive(this, false);
    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.005f;
    speed.y += 0.02f * 5.0f;
    for (u32 i = PIECE_BEGIN; i < PIECE_BEGIN + PIECE_NUM && m_PartsNum != i; i++) {
        setPiece(i, speed, rotSpeed);
    }
    SetEffect(eEffDataType_Room, eEffId_0A, this, 0, EFFECT_BREAK, this);
    m_ArmFlag |= ARM_BROKEN;
}

void cOm59::setBreak() {
    if (m_pDamageGive) {
        m_pDamageGive->SetDamageCollActive(false);
    }
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    if (m_pObjColl[0]) {
        bitOff(m_pObjColl[0]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    }
    if (m_pObjColl[1]) {
        bitOff(m_pObjColl[1]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    }
    if (m_pObjColl[2]) {
        bitOff(m_pObjColl[2]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    }
    g_CollSolidManage.SetActive(this, false);
    m_ArmFlag |= ARM_BROKEN;
    KillEffect(this, EFFECT_ARM, eEspEraseMode_Both);
    KillEffect(this, EFFECT_ARM_2, eEspEraseMode_Both);
    setMeshDispFromLayer(1, false);
    setRno(this, R0_WAIT, R1_STAY, 2, 0);
}

void cOm59::setParent(cGameObj *pParent, int partsNo, const cVec &pos, const cVec &rot) {
    m_pParent = pParent;
    m_ParentPartsNo = partsNo;
    m_ParentPos = pos;
    m_ParentRot = rot;
}

void cOm59::moveParent() {
    if (m_pParent) {
        if (m_ParentPartsNo >= 0) {
            cParts *pParts = m_pParent->getParts(m_ParentPartsNo);
            if (pParts) {
                *m_pPos = pParts->getWorldTranslation();
                m_Rot = pParts->m_Rot;
            }
            *m_pPos += m_ParentPos;
            m_Rot.y += m_ParentRot.y;
        } else {
            *m_pPos = m_pParent->getWorldTranslation();
            *m_pPos += m_ParentPos;
            m_Rot = m_pParent->m_Rot;
            m_Rot.y += m_ParentRot.y;
        }
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (m_pParent->m_ModelFlag & MODEL_NO_CLIP_OUT) {
            m_ModelFlag |= MODEL_NO_CLIP_OUT;
        } else {
            m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
            m_Color.w = m_pParent->m_Color.w;
            if (m_pParent->m_ModelFlag & MODEL_FADE) {
                m_ModelFlag |= MODEL_FADE;
            } else {
                m_ModelFlag &= ~MODEL_FADE;
            }
        }
    }
}

void cOm59::R1_stay() {
    if (m_Wait) {
        m_Wait--;
    }
    switch (m_Rno2) {
    case 0:
        m_ArmFlag &= ~ARM_READY;
        SetMotion(this, DATA(DATA_STAY), DATA(DATA_STAY_SEQ), 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this) && (m_ArmFlag & ARM_BROKEN)) {
            m_Rno2++;
            m_Rno3 = 0;
            m_BrokenTime = 0;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setMotionInfo(this, DATA(DATA_STAY), 0, 0, 0.0f, 0.0f, 0);
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_BrokenTime++ < 300) {
            if (m_Rno3 == 0) {
                KillEffect(this, EFFECT_BREAK, eEspEraseMode_Both);
                m_Rno3++;
            }
        }
        break;
    }
}

void cOm59::R1_strike() {
    u32 strike[] = { DATA(DATA_STRIKE), DATA(DATA_STRIKE + DATA_MOTION_STEP), DATA(DATA_STRIKE + DATA_MOTION_STEP * 2) };
    u32 keep[] = { DATA(DATA_KEEP), DATA(DATA_KEEP + DATA_MOTION_STEP), DATA(DATA_KEEP + DATA_MOTION_STEP * 2) };
    u32 pull[] = { DATA(DATA_PULL), DATA(DATA_PULL + DATA_MOTION_STEP), DATA(DATA_PULL + DATA_MOTION_STEP * 2) };
    u32 strikeSeq[] = { DATA(DATA_STRIKE_SEQ), DATA(DATA_STRIKE_SEQ + 1), DATA(DATA_STRIKE_SEQ + 2) };
    u32 keepSeq[] = { DATA(DATA_KEEP_SEQ), DATA(DATA_KEEP_SEQ + 1), DATA(DATA_KEEP_SEQ + 2) };
    u32 pullSeq[] = { DATA(DATA_PULL_SEQ), DATA(DATA_PULL_SEQ + 1), DATA(DATA_PULL_SEQ + 2) };
    int level = CoreSave.getGameLevel();
    int keepTime[LEVEL_NUM] = { 0, 70, 70, 40, 40, 10 };
    int readyTime[LEVEL_NUM] = { 0, 0, 3, 7, 7, 15 };
    level = level < 6 ? level : 5;
    switch (m_Rno2) {
    case 0:
        m_ArmFlag &= ~ARM_AGAIN;
        m_ReadyTime = readyTime[level];
        SetMotion(this, strike[m_Rno3], strikeSeq[m_Rno3], 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (--m_ReadyTime < 0) {
            m_ReadyTime = 0;
            m_ArmFlag |= ARM_READY;
        }
        if (m_SeqFlag & 1) {
            if (m_pDamageGive) {
                m_pDamageGive->m_Damage = 40;
                m_pDamageGive->SetDamageCollFlashActive(m_GiveCollNo, true, 1);
            }
        }
        if (moveMotion(this)) {
            if (isKeepDown(level)) {
                m_Rno2 = 2;
                m_KeepTime = keepTime[level];
            } else if (isStrikeAgain(level)) {
                if (m_pParent) {
                    m_Rno3 = ((cOm5c *)m_pParent)->getReach();
                }
                m_ArmFlag |= ARM_AGAIN;
                m_ArmFlag &= ~ARM_READY;
                m_ReadyTime = readyTime[level];
                SetMotion(this, strike[m_Rno3], strikeSeq[m_Rno3], 10, 0.0f, 0, 0);
            } else {
                m_pDamageTake->SetDamageCollActive(true);
                bitOn(m_pObjColl[m_Rno3]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
                SetMotion(this, pull[m_Rno3], pullSeq[m_Rno3], 10, 0.0f, 0, 0);
                m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_pDamageTake->SetDamageCollActive(true);
        bitOn(m_pObjColl[m_Rno3]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
        SetMotion(this, keep[m_Rno3], keepSeq[m_Rno3], 10, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (--m_KeepTime < 0) {
            m_KeepTime = 0;
            SetMotion(this, pull[m_Rno3], pullSeq[m_Rno3], 10, 0.0f, 0, 0);
            m_Rno2++;
        }
        break;
    case 4:
        if (m_PullTime++ >= 61) {
            m_pDamageTake->SetDamageCollActive(false);
            bitOff(m_pObjColl[m_Rno3]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
        }
        if (moveMotion(this)) {
            m_PullTime = 0;
            m_pDamageTake->SetDamageCollActive(false);
            bitOff(m_pObjColl[m_Rno3]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
            m_Wait = 60;
            setRno(this, R0_WAIT, R1_STAY, 0, 0);
        }
        break;
    }
}

void cOm59::R1_sweep() {
    CoreSave.getGameLevel();
    switch (m_Rno2) {
    case 0:
        m_ArmFlag |= ARM_READY;
        g_CollSolidManage.SetActive(this, false);
        SetMotion(this, DATA(DATA_SWEEP_READY), 0, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_ArmFlag &= ~ARM_READY;
            u32 motion = DATA(DATA_SWEEP);
            if (m_pDamageGive) {
                m_pDamageGive->m_Damage = 60;
                m_pDamageGive->SetDamageCollFlashActive(m_GiveCollBoxNo, true, 60);
            }
            SetMotion(this, motion, 0, 10, 0.0f, 0, 0);
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 3:
        if (moveMotion(this)) {
            m_Wait = 30;
            g_CollSolidManage.SetActive(this, true);
            setRno(this, R0_WAIT, R1_STAY, 0, 0);
        }
        break;
    }
}

void cOm59::R1_pullBack() {
    u32 pull[] = { DATA(DATA_PULL), DATA(DATA_PULL + DATA_MOTION_STEP), DATA(DATA_PULL + DATA_MOTION_STEP * 2) };
    switch (m_Rno2) {
    case 0:
        if (!(m_ArmFlag & ARM_READY)) {
            m_Wait = 60;
            setRno(this, R0_WAIT, R1_STAY, 0, 0);
            break;
        }
        SetMotion(this, pull[m_Rno3], 0, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_WAIT, R1_STAY, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void cOm59::R1_appear() {
    if (m_Wait) {
        m_Wait--;
    }
    switch (m_Rno2) {
    case 0:
        m_ArmFlag &= ~ARM_READY;
        setMotionInfo(this, DATA(DATA_APPEAR), DATA(DATA_APPEAR_SEQ), 0, 0.0f, 0.0f, 0);
        moveMotion(this);
        m_Rno2++;
    case 1:
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            setRno(this, R0_WAIT, R1_STAY, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

int cOm59::isKeepDown(int level) {
    int rate[LEVEL_NUM] = { 0, 0, 0, 6, 6, 3 };
    if (level < 3) {
        return 1;
    }
    return (int)Rnd() % rate[level] == 0;
}

int cOm59::isStrikeAgain(int level) {
    if (m_ArmFlag & ARM_AGAIN) {
        return 0;
    }
    int rate[LEVEL_NUM] = { 0, 0, 0, 6, 6, 3 };
    if (level == 1) {
        return 0;
    }
    return (int)Rnd() % rate[level] == 0;
}
