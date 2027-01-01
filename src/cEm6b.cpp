#include <new>
#include "cEm6b.h"
#include "Sys.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cOmbe.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "capVu0.h"
#include "dbObj.h"
#include "espSys.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"
#include "worldLight.h"

static void (cEm6b::*R0_tbl[])() = {
    &cEm6b::R0_move,
    &cEm6b::R0_damage,
    &cEm6b::R0_die
};

static void (cEm6b::*R1_move_func[])() = {
    &cEm6b::R1_move_stand,
    &cEm6b::R1_move_taunt,
    &cEm6b::R1_move_blow,
    &cEm6b::R1_move_moveToPlayer,
    &cEm6b::R1_move_parentShoot,
    &cEm6b::R1_move_shoot,
    &cEm6b::R1_move_catch,
    &cEm6b::R1_move_changeSide,
    &cEm6b::R1_move_blow2,
    &cEm6b::R1_move_turnBlow,
    &cEm6b::R1_move_callEm20,
    &cEm6b::R1_move_damageLight,
    &cEm6b::R1_move_damageHeavy,
    &cEm6b::R1_move_damageParent,
    &cEm6b::R1_move_damageDir,
    &cEm6b::R1_move_catched28,
    &cEm6b::R1_move_dizzy,
    &cEm6b::R1_move_catched39
};

cEm6b::cEm6b() {
    m_pClassName = "cEm6b";
}

cEm6b::~cEm6b() {
    KillMotionEffect(this);
    Release();
}

int cEm6b::Initialize() {
    SET_EM_DATA set;
    m_EmKind = OBJ_ID_EM6B;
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
    SetMotion(this, DATA(3), DATA(4), 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    m_ModelFlag |= MODEL_CLIP_OFF;
    m_FadeFar = 6000;
    m_HpBarOff = 1;
    m_RaderMark = -1;
    g_CollSolidManage.SetActive(this, false);
    setRotationOrder(4);
    initHp(1);
    m_pDamageTake = 0;
    if (m_EmKind != OBJ_ID_EM6B) {
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    m_IdFlag &= ~ID_FLAG_EM;
    World_light_work.Init_SatanLight(this);
    m_LockOff = 1;
    m_Gravity = 0.02f;
    m_FallSpeed = 0;
    m_ScrollAng = 0.0f;
    return 1;
}

void cEm6b::Release() {
    g_CollSolidManage.ReleaseUnit(this);
    KillEffect(this, 1, eEspEraseMode_2);
}

void cEm6b::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    m_MotionSpeed = g_EmManage.GetSpeedRate();
    SetMotionStep(this, m_MotionSpeed);
    m_TgtDistSq = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
    checkDamage();
    m_Flag &= ~(FLAG_SHOOT | FLAG_AIM);
    (this->*R0_tbl[m_Rno0])();
    SetSeqEffect();
    calcParentPos();
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    g_CollSolidManage.SetActive(this, false);
    f32 step = (capVu0Sin(m_ScrollAng) * 0.5f + 1.0f) * 2.0f * m_MotionSpeed;
    m_ScrollAng += m_MotionSpeed * 10.0f * (PI / 180.0f);
    m_ScrollAng = Adjust_theta(m_ScrollAng);
    ScrollTexture(step);
    m_PosOld = *m_pPos;
}

void cEm6b::checkDamage() {
    if (m_EmKind == OBJ_ID_EM6B) {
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
        SetEffectPos(eEffDataType_Em00, eEffId_10, 0, *pParts->m_pPos, 1.0f, -1);
    }
    m_MutekiTime = 3.0f;
    setHp(0);
    m_Rno0 = R0_DIE;
    m_Rno1 = DIE_MOTION;
    m_Rno2 = 0;
    m_Rno3 = 0;
}

void cEm6b::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
}

void cEm6b::R1_move_stand() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(3), DATA(4), 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm6b::R1_move_taunt() {
    switch (m_Rno2) {
    case 0:
        switch (m_Rno3) {
        case 0:
        default:
            SetMotion(this, DATA(11), DATA(12), 5, 0.0f, 0, 0);
            break;
        case 1:
            SetMotion(this, DATA(13), DATA(14), 5, 0.0f, 0, 0);
            break;
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm6b::R1_move_blow() {
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            SetMotion(this, DATA(15), DATA(17), 5, 0.0f, 0, 0);
        } else {
            SetMotion(this, DATA(15), DATA(16), 5, 0.0f, 0, 0);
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

void cEm6b::R1_move_moveToPlayer() {
    int mode = 0;
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            SetMotion(this, DATA(18), DATA(20), 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, DATA(18), DATA(19), 5, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, DATA(18), DATA(22), 5, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, DATA(18), DATA(24), 5, 0.0f, mode, 0);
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

void cEm6b::R1_move_parentShoot() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(25), DATA(26), 5, 0.0f, 0, 0);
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

void cEm6b::R1_move_shoot() {
    int mode = 0;
    cEm00 *pEm = m_pParent;
    int isWeak;
    m_Flag |= FLAG_SHOOT;
    switch (m_Rno2) {
    case 0:
        isWeak = 0;
        if (pEm) {
            isWeak = pEm->m_Hp <= pEm->m_HpMax / 2;
        }
        if (isWeak && (irand() & 1)) {
            SetMotion(this, DATA(38), DATA(39), 5, 0.0f, mode, 0);
        } else if (CoreSave.getGameLevel() >= GAME_LEVEL_3) {
            SetMotion(this, DATA(27), DATA(29), 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, DATA(27), DATA(28), 5, 0.0f, mode, 0);
        }
        m_WorkI[0] = 1;
        m_StateTimer = 1;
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
    if (m_SeqFlag & SEQ_BLOW) {
        if (m_WorkI[0]) {
            m_WorkI[0] = 0;
            shoot(0, 0);
            shoot(0, 1);
            m_StateTimer = 0;
        }
    } else {
        m_WorkI[0] = 1;
    }
    if (m_StateTimer) {
        m_Flag |= FLAG_AIM;
    }
}

void cEm6b::R1_move_catch() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(30), DATA(31), 5, 0.0f, 0, 0);
        m_WorkI[0] = 1;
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

void cEm6b::R1_move_changeSide() {
    int mode = 0;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(5), DATA(6), 5, 0.0f, mode, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, DATA(7), DATA(8), 5, 0.0f, mode, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case 4:
        SetMotion(this, DATA(9), DATA(10), 5, 0.0f, mode, 0);
        m_WorkI[0] = 1;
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

void cEm6b::R1_move_blow2() {
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            SetMotion(this, DATA(32), DATA(34), 5, 0.0f, 0, 0);
        } else {
            SetMotion(this, DATA(32), DATA(33), 5, 0.0f, 0, 0);
        }
        m_WorkI[0] = 1;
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

void cEm6b::R1_move_turnBlow() {
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            SetMotion(this, DATA(35), DATA(37), 5, 0.0f, 0, 0);
        } else {
            SetMotion(this, DATA(35), DATA(36), 5, 0.0f, 0, 0);
        }
        m_WorkI[0] = 1;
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

void cEm6b::R1_move_callEm20() {
    int mode = 0;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(78), DATA(79), 5, 0.0f, mode, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, DATA(80), DATA(81), 5, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, DATA(80), DATA(81), 5, 0.0f, mode, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno0 = R0_MOVE;
            m_Rno1 = MOVE_STAND;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case 6:
        SetMotion(this, DATA(84), DATA(85), 5, 0.0f, mode, 0);
        m_Rno2++;
    case 7:
        moveMotion(this);
        break;
    }
}

void cEm6b::R1_move_damageLight() {
    cEm00 *pEm = m_pParent;
    switch (m_Rno2) {
    case 0:
        if (pEm->isDizzy()) {
            switch (irand() & 1) {
            case 0:
            default:
                SetMotion(this, DATA(68), DATA(69), 2, 0.0f, 0, 0);
                break;
            case 1:
                SetMotion(this, DATA(68), DATA(69), 2, 0.0f, 0, 0);
                break;
            }
        } else {
            switch (irand() % 3) {
            case 0:
            default:
                SetMotion(this, DATA(52), DATA(53), 2, 0.0f, 0, 0);
                break;
            case 1:
                SetMotion(this, DATA(54), DATA(55), 2, 0.0f, 0, 0);
                break;
            case 2:
                SetMotion(this, DATA(56), DATA(57), 2, 0.0f, 0, 0);
                break;
            }
        }
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (pEm->isDizzy()) {
                m_Rno0 = R0_MOVE;
                m_Rno1 = MOVE_DIZZY;
                m_Rno2 = 2;
                m_Rno3 = 0;
            } else {
                m_Rno0 = R0_MOVE;
                m_Rno1 = MOVE_STAND;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        }
        break;
    }
}

void cEm6b::R1_move_damageHeavy() {
    cEm00 *pEm = m_pParent;
    switch (m_Rno2) {
    case 0:
        if (pEm->isDizzy()) {
            switch (irand() & 1) {
            case 0:
            default:
                SetMotion(this, DATA(70), DATA(71), 2, 0.0f, 0, 0);
                break;
            case 1:
                SetMotion(this, DATA(70), DATA(71), 2, 0.0f, 0, 0);
                break;
            }
        } else {
            switch (irand() % 3) {
            case 0:
            default:
                SetMotion(this, DATA(58), DATA(59), 2, 0.0f, 0, 0);
                break;
            case 1:
                SetMotion(this, DATA(58), DATA(61), 2, 0.0f, 0, 0);
                break;
            case 2:
                SetMotion(this, DATA(58), DATA(63), 2, 0.0f, 0, 0);
                break;
            }
        }
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (pEm->isDizzy()) {
                m_Rno0 = R0_MOVE;
                m_Rno1 = MOVE_DIZZY;
                m_Rno2 = 2;
                m_Rno3 = 0;
            } else {
                m_Rno0 = R0_MOVE;
                m_Rno1 = MOVE_STAND;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        }
        break;
    }
}

void cEm6b::R1_move_damageParent() {
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) { /* both branches do the same */
            SetMotion(this, DATA(64), DATA(65), 2, 0.0f, 0, 0);
        } else {
            SetMotion(this, DATA(64), DATA(65), 2, 0.0f, 0, 0);
        }
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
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

void cEm6b::R1_move_damageDir() {
    int mode = 0;
    switch (m_Rno2) {
    case 0:
        switch (m_Rno3) {
        case 0:
        default:
            SetMotion(this, DATA(42), DATA(43), 2, 0.0f, mode, 0);
            break;
        case 1:
            SetMotion(this, DATA(40), DATA(41), 2, 0.0f, mode, 0);
            break;
        case 2:
            SetMotion(this, DATA(44), DATA(45), 2, 0.0f, mode, 0);
            break;
        case 3:
            SetMotion(this, DATA(46), DATA(47), 2, 0.0f, mode, 0);
            break;
        case 4:
            SetMotion(this, DATA(48), DATA(49), 2, 0.0f, mode, 0);
            break;
        case 5:
            SetMotion(this, DATA(50), DATA(51), 2, 0.0f, mode, 0);
            break;
        }
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm6b::R1_move_catched28() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(86), DATA(87), 2, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, DATA(88), DATA(89), 2, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    }
}

void cEm6b::R1_move_dizzy() {
    int mode = 0;
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(72), DATA(73), 2, 0.0f, mode, 0);
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, DATA(74), DATA(75), 2, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, DATA(76), DATA(77), 2, 0.0f, mode, 0);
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

void cEm6b::R1_move_catched39() {
    int mode = 0;
    m_MotionSpeed = Getplayer()->m_MotionSpeed;
    SetMotionStep(this, m_MotionSpeed);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(90), DATA(91), 2, 0.0f, mode, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, DATA(92), DATA(93), 2, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, DATA(94), DATA(95), 2, 0.0f, mode, 0);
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

void cEm6b::R0_damage() {
}

void cEm6b::R0_die() {
    EM_FUNC R1_die_func[] = {
        (EM_FUNC)&cEm6b::R1_die_motion,
        (EM_FUNC)&cEm6b::R1_die_fade
    };
    if (m_Rno1 >= sizeof(R1_die_func) / sizeof(R1_die_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_die_func[m_Rno1])();
}

void cEm6b::R1_die_motion() {
}

void cEm6b::R1_die_fade() {
}

bool cEm6b::isClip() const {
    if (stopCk(cSys::NOSTOP2_EM)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void cEm6b::vfunc_20() {
}

int cEm6b::initModel() {
    SetSeqSEBase(this, 0);
    const SCR_HEADER *model = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(model, tex, false, false);
    }
    return 0;
}

void cEm6b::setParent(cEm00 *pParent, int parts, const cVec &pos, const cVec &rot) {
    tagEFF_PARAM param;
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
            param.m_SizeRate = m_Scale.y;
            SetEffect(eEffDataType_Em6a, eEffId_1, this, &param, 1, EFF_OWNER_SAME);
        }
    }
}

void cEm6b::calcParentPos() {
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

void cEm6b::shoot(int type, int no) {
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
        cParts *pParts = getParts(0);
        if (pParts) {
            cMatrix mtx;
            dir = target - *pParts->m_pPos;
            MtxInitRotY(mtx, capVu0Atan2(dir.x, dir.z));
            if (no) {
                dir.x = -0.4f;
                dir.y = 0.0f;
                dir.z = 0.0f;
            } else {
                dir.x = 0.4f;
                dir.y = 0.0f;
                dir.z = 0.0f;
            }
            dir *= mtx;
            target += dir;
        }
        pos.x = 0.0f;
        pos.y = 1.3f;
        pos.z = 0.3f;
        pos *= m_Mtx;
        if (no) {
            pParts = getParts(5);
        } else {
            pParts = getParts(4);
        }
        if (pParts) {
            pos = *pParts->m_pPos;
        }
        dir = target - pos;
        speed = dir.normalize();
        if (CoreSave.getGameLevel() == GAME_LEVEL_MAX) {
            speed *= 1.7f;
        } else {
            speed *= 1.5f;
        }
        pObj->Initialize();
        *pObj->m_pPos = pos;
        pObj->m_PosOld = *pObj->m_pPos;
        pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
        pObj->SetSpeed(this, speed, (OMBE_TYPE)30);
    }
}

void cEm6b::setMoveStand() {
    setRno(this, R0_MOVE, MOVE_STAND, 0, 0);
}

void cEm6b::setMoveTaunt(u8 type) {
    setRno(this, R0_MOVE, MOVE_TAUNT, 0, type);
}

void cEm6b::setMoveBlow(u8 type) {
    setRno(this, R0_MOVE, MOVE_BLOW, 0, type);
}

void cEm6b::setMoveToPlayer(u32 step, u8 type) {
    switch (step) {
    case 0:
    default:
        setRno(this, R0_MOVE, MOVE_MOVE_TO_PLAYER, 0, type);
        break;
    case 1:
        setRno(this, R0_MOVE, MOVE_MOVE_TO_PLAYER, 2, type);
        break;
    case 2:
        setRno(this, R0_MOVE, MOVE_MOVE_TO_PLAYER, 4, type);
        break;
    case 3:
        setRno(this, R0_MOVE, MOVE_MOVE_TO_PLAYER, 6, type);
        break;
    }
}

void cEm6b::setMoveParentShoot() {
    setRno(this, R0_MOVE, MOVE_PARENT_SHOOT, 0, 0);
}

void cEm6b::setMoveShoot() {
    setRno(this, R0_MOVE, MOVE_SHOOT, 0, 0);
}

void cEm6b::setMoveCatch() {
    setRno(this, R0_MOVE, MOVE_CATCH, 0, 0);
}

void cEm6b::setMoveChangeSide(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, R0_MOVE, MOVE_CHANGE_SIDE, 0, 0);
        break;
    case 1:
        setRno(this, R0_MOVE, MOVE_CHANGE_SIDE, 2, 0);
        break;
    case 2:
        setRno(this, R0_MOVE, MOVE_CHANGE_SIDE, 4, 0);
        break;
    }
}

void cEm6b::setMoveBlow2(u8 type) {
    setRno(this, R0_MOVE, MOVE_BLOW2, 0, type);
}

void cEm6b::setMoveTurnBlow(u8 type) {
    setRno(this, R0_MOVE, MOVE_TURN_BLOW, 0, type);
}

void cEm6b::setMoveCallEm20(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, R0_MOVE, MOVE_CALL_EM20, 0, 0);
        break;
    case 1:
        setRno(this, R0_MOVE, MOVE_CALL_EM20, 2, 0);
        break;
    case 2:
        setRno(this, R0_MOVE, MOVE_CALL_EM20, 4, 0);
        break;
    case 3:
        setRno(this, R0_MOVE, MOVE_CALL_EM20, 6, 0);
        break;
    }
}

void cEm6b::setMoveDamageDir(u8 type) {
    setRno(this, R0_MOVE, MOVE_DAMAGE_DIR, 0, type);
}

void cEm6b::setMoveCatched28(u8 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, R0_MOVE, MOVE_CATCHED28, 0, 0);
        break;
    case 1:
        setRno(this, R0_MOVE, MOVE_CATCHED28, 2, 0);
        break;
    }
}

void cEm6b::setMoveDamageLight() {
    setRno(this, R0_MOVE, MOVE_DAMAGE_LIGHT, 0, 0);
}

void cEm6b::setMoveDamageHeavy() {
    setRno(this, R0_MOVE, MOVE_DAMAGE_HEAVY, 0, 0);
}

void cEm6b::setMoveDamageParent(u8 type) {
    setRno(this, R0_MOVE, MOVE_DAMAGE_PARENT, 0, type);
}

void cEm6b::setMoveDizzy(u8 step) {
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

void cEm6b::setMoveCatched39(u8 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, R0_MOVE, MOVE_CATCHED39, 0, 0);
        break;
    case 1:
        setRno(this, R0_MOVE, MOVE_CATCHED39, 2, 0);
        break;
    case 2:
        setRno(this, R0_MOVE, MOVE_CATCHED39, 4, 0);
        break;
    }
}

u32 cEm6b::isShoot() {
    return m_Flag & FLAG_SHOOT;
}

bool cEm6b::isAim() {
    if (m_Flag & FLAG_AIM) {
        return true;
    }
    return false;
}

