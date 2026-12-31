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
#include "math.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"
#include "turn.h"
#include "worldLight.h"
#include "include_asm.h"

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
    SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    m_ModelFlag |= 0x10000;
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
        SetEffectPos((eEffDataType)0x58, (eEffId)0x10, 0, *pParts->m_pPos, 1.0f, -1);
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
        SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 5, 0.0f, 0, 0);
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
            SetMotion(this, m_pData[11] + (u32)m_pData, m_pData[12] + (u32)m_pData, 5, 0.0f, 0, 0);
            break;
        case 1:
            SetMotion(this, m_pData[13] + (u32)m_pData, m_pData[14] + (u32)m_pData, 5, 0.0f, 0, 0);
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
            SetMotion(this, m_pData[15] + (u32)m_pData, m_pData[17] + (u32)m_pData, 5, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[15] + (u32)m_pData, m_pData[16] + (u32)m_pData, 5, 0.0f, 0, 0);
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
            SetMotion(this, m_pData[18] + (u32)m_pData, m_pData[20] + (u32)m_pData, 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[18] + (u32)m_pData, m_pData[19] + (u32)m_pData, 5, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[18] + (u32)m_pData, m_pData[22] + (u32)m_pData, 5, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, m_pData[18] + (u32)m_pData, m_pData[24] + (u32)m_pData, 5, 0.0f, mode, 0);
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
        SetMotion(this, m_pData[25] + (u32)m_pData, m_pData[26] + (u32)m_pData, 5, 0.0f, 0, 0);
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
            SetMotion(this, m_pData[38] + (u32)m_pData, m_pData[39] + (u32)m_pData, 5, 0.0f, mode, 0);
        } else if (CoreSave.getGameLevel() >= 3) {
            SetMotion(this, m_pData[27] + (u32)m_pData, m_pData[29] + (u32)m_pData, 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[27] + (u32)m_pData, m_pData[28] + (u32)m_pData, 5, 0.0f, mode, 0);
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
    if (m_SeqFlag & 1) {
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
        SetMotion(this, m_pData[30] + (u32)m_pData, m_pData[31] + (u32)m_pData, 5, 0.0f, 0, 0);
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
        SetMotion(this, m_pData[5] + (u32)m_pData, m_pData[6] + (u32)m_pData, 5, 0.0f, mode, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[7] + (u32)m_pData, m_pData[8] + (u32)m_pData, 5, 0.0f, mode, 0);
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
        SetMotion(this, m_pData[9] + (u32)m_pData, m_pData[10] + (u32)m_pData, 5, 0.0f, mode, 0);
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
            SetMotion(this, m_pData[32] + (u32)m_pData, m_pData[34] + (u32)m_pData, 5, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[32] + (u32)m_pData, m_pData[33] + (u32)m_pData, 5, 0.0f, 0, 0);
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
            SetMotion(this, m_pData[35] + (u32)m_pData, m_pData[37] + (u32)m_pData, 5, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[35] + (u32)m_pData, m_pData[36] + (u32)m_pData, 5, 0.0f, 0, 0);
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
        SetMotion(this, m_pData[78] + (u32)m_pData, m_pData[79] + (u32)m_pData, 5, 0.0f, mode, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[80] + (u32)m_pData, m_pData[81] + (u32)m_pData, 5, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, m_pData[80] + (u32)m_pData, m_pData[81] + (u32)m_pData, 5, 0.0f, mode, 0);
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
        SetMotion(this, m_pData[84] + (u32)m_pData, m_pData[85] + (u32)m_pData, 5, 0.0f, mode, 0);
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
                SetMotion(this, m_pData[68] + (u32)m_pData, m_pData[69] + (u32)m_pData, 2, 0.0f, 0, 0);
                break;
            case 1:
                SetMotion(this, m_pData[68] + (u32)m_pData, m_pData[69] + (u32)m_pData, 2, 0.0f, 0, 0);
                break;
            }
        } else {
            switch (irand() % 3) {
            case 0:
            default:
                SetMotion(this, m_pData[52] + (u32)m_pData, m_pData[53] + (u32)m_pData, 2, 0.0f, 0, 0);
                break;
            case 1:
                SetMotion(this, m_pData[54] + (u32)m_pData, m_pData[55] + (u32)m_pData, 2, 0.0f, 0, 0);
                break;
            case 2:
                SetMotion(this, m_pData[56] + (u32)m_pData, m_pData[57] + (u32)m_pData, 2, 0.0f, 0, 0);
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
                SetMotion(this, m_pData[70] + (u32)m_pData, m_pData[71] + (u32)m_pData, 2, 0.0f, 0, 0);
                break;
            case 1:
                SetMotion(this, m_pData[70] + (u32)m_pData, m_pData[71] + (u32)m_pData, 2, 0.0f, 0, 0);
                break;
            }
        } else {
            switch (irand() % 3) {
            case 0:
            default:
                SetMotion(this, m_pData[58] + (u32)m_pData, m_pData[59] + (u32)m_pData, 2, 0.0f, 0, 0);
                break;
            case 1:
                SetMotion(this, m_pData[58] + (u32)m_pData, m_pData[61] + (u32)m_pData, 2, 0.0f, 0, 0);
                break;
            case 2:
                SetMotion(this, m_pData[58] + (u32)m_pData, m_pData[63] + (u32)m_pData, 2, 0.0f, 0, 0);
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
        if (m_Rno3) { /* both arms are equal, in the game too */
            SetMotion(this, m_pData[64] + (u32)m_pData, m_pData[65] + (u32)m_pData, 2, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[64] + (u32)m_pData, m_pData[65] + (u32)m_pData, 2, 0.0f, 0, 0);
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
            SetMotion(this, m_pData[42] + (u32)m_pData, m_pData[43] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 1:
            SetMotion(this, m_pData[40] + (u32)m_pData, m_pData[41] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 2:
            SetMotion(this, m_pData[44] + (u32)m_pData, m_pData[45] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 3:
            SetMotion(this, m_pData[46] + (u32)m_pData, m_pData[47] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 4:
            SetMotion(this, m_pData[48] + (u32)m_pData, m_pData[49] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 5:
            SetMotion(this, m_pData[50] + (u32)m_pData, m_pData[51] + (u32)m_pData, 2, 0.0f, mode, 0);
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
        SetMotion(this, m_pData[86] + (u32)m_pData, m_pData[87] + (u32)m_pData, 2, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[88] + (u32)m_pData, m_pData[89] + (u32)m_pData, 2, 0.0f, 0, 0);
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
        SetMotion(this, m_pData[72] + (u32)m_pData, m_pData[73] + (u32)m_pData, 2, 0.0f, mode, 0);
        Snd.SeCall(SE_BLK_EM, GetSeqSEBase(this), *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[74] + (u32)m_pData, m_pData[75] + (u32)m_pData, 2, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, m_pData[76] + (u32)m_pData, m_pData[77] + (u32)m_pData, 2, 0.0f, mode, 0);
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
        SetMotion(this, m_pData[90] + (u32)m_pData, m_pData[91] + (u32)m_pData, 2, 0.0f, mode, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[92] + (u32)m_pData, m_pData[93] + (u32)m_pData, 2, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, m_pData[94] + (u32)m_pData, m_pData[95] + (u32)m_pData, 2, 0.0f, mode, 0);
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
            SetEffect((eEffDataType)0xC2, (eEffId)1, this, &param, 1, (cObj *)-1);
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
        if (CoreSave.getGameLevel() == 5) {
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

