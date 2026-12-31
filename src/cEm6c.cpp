#include <new>
#include "cEm6c.h"
#include "Sys.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "capVu0.h"
#include "espSys.h"
#include "math.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"
#include "turn.h"
#include "worldLight.h"
#include "include_asm.h"

static void (cEm6c::*R0_tbl[])() = {
    &cEm6c::R0_move,
    &cEm6c::R0_damage,
    &cEm6c::R0_die
};

static void (cEm6c::*R1_move_func[])() = {
    &cEm6c::R1_move_00,
    &cEm6c::R1_move_01,
    &cEm6c::R1_move_02,
    &cEm6c::R1_move_03,
    &cEm6c::R1_move_04,
    &cEm6c::R1_move_05,
    &cEm6c::R1_move_06,
    &cEm6c::R1_move_07,
    &cEm6c::R1_move_08,
    &cEm6c::R1_move_09,
    &cEm6c::R1_move_10,
    &cEm6c::R1_move_11,
    &cEm6c::R1_move_12,
    &cEm6c::R1_move_13,
    &cEm6c::R1_move_14
};


cEm6c::cEm6c() {
    m_pClassName = "cEm6c";
}

cEm6c::~cEm6c() {
    KillMotionEffect(this);
    Release();
}

int cEm6c::Initialize() {
    SET_EM_DATA set;
    m_EmKind = OBJ_ID_EM6C;
    set.m_Pos.x = 0.0f;
    set.m_Pos.y = 0.0f;
    set.m_Pos.z = 0.0f;
    set.m_AngY = 0.0f;
    if (!initModel()) {
        return 0;
    }
    cEmBase::setup(&set, 0);
    m_Rno0 = 0;
    m_Rno1 = 0;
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
    if (m_EmKind != OBJ_ID_EM6C) {
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
        m_DamageTakeColl = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    m_IsMirror = 0;
    m_IdFlag &= ~ID_FLAG_EM;
    World_light_work.Init_SatanLight(this);
    m_LockOff = 1;
    field_0x1564 = 0.02f;
    field_0x1568 = 0;
    return 1;
}

void cEm6c::Release() {
    g_CollSolidManage.ReleaseUnit(this);
}

void cEm6c::Move() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    m_MotionSpeed = g_EmManage.GetSpeedRate();
    SetMotionStep(this, m_MotionSpeed);
    m_TgtDistSq = capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, *m_pPos);
    checkDamage();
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

void cEm6c::checkDamage() {
    if (m_EmKind == OBJ_ID_EM6C) {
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
    m_Rno0 = 2;
    m_Rno1 = 0;
    m_Rno2 = 0;
    m_Rno3 = 0;
}

void cEm6c::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
}

void cEm6c::R1_move_00() {
    int mode = 0;
    if (m_IsMirror) {
        mode |= 2;
    }
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[3] + (u32)m_pData, m_pData[4] + (u32)m_pData, 5, 0.0f, mode, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm6c::R1_move_01() {
    int mode = 0;
    if (m_IsMirror) {
        mode |= 2;
    }
    switch (m_Rno2) {
    case 0:
        switch (m_Rno3) {
        case 0:
        default:
            SetMotion(this, m_pData[11] + (u32)m_pData, m_pData[12] + (u32)m_pData, 5, 0.0f, mode, 0);
            break;
        case 1:
            SetMotion(this, m_pData[13] + (u32)m_pData, m_pData[14] + (u32)m_pData, 5, 0.0f, mode, 0);
            break;
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm6c::R1_move_02() {
    int mode = 0;
    if (m_IsMirror) {
        mode |= 2;
    }
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            SetMotion(this, m_pData[21] + (u32)m_pData, m_pData[23] + (u32)m_pData, 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[21] + (u32)m_pData, m_pData[22] + (u32)m_pData, 5, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm6c::R1_move_03() {
    int mode = 0;
    if (m_IsMirror) {
        mode |= 2;
    }
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            SetMotion(this, m_pData[24] + (u32)m_pData, m_pData[26] + (u32)m_pData, 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[24] + (u32)m_pData, m_pData[25] + (u32)m_pData, 5, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[27] + (u32)m_pData, m_pData[28] + (u32)m_pData, 5, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        SetMotion(this, m_pData[29] + (u32)m_pData, m_pData[30] + (u32)m_pData, 5, 0.0f, mode, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm6c::R1_move_04() {
    int mode = 0;
    if (m_IsMirror) {
        mode |= 2;
    }
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[31] + (u32)m_pData, m_pData[32] + (u32)m_pData, 5, 0.0f, mode, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm6c::R1_move_05() {
    switch (m_Rno2) {
    case 0:
        if (m_IsMirror) {
            SetMotion(this, m_pData[35] + (u32)m_pData, m_pData[36] + (u32)m_pData, 5, 0.0f, 0, 0);
        } else {
            SetMotion(this, m_pData[33] + (u32)m_pData, m_pData[34] + (u32)m_pData, 5, 0.0f, 0, 0);
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm6c::R1_move_06() {
    int mode = 0;
    switch (m_Rno2) {
    case 0:
        if (m_IsMirror) {
            SetMotion(this, m_pData[15] + (u32)m_pData, m_pData[16] + (u32)m_pData, 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[5] + (u32)m_pData, m_pData[6] + (u32)m_pData, 5, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        if (m_IsMirror) {
            SetMotion(this, m_pData[17] + (u32)m_pData, m_pData[18] + (u32)m_pData, 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[7] + (u32)m_pData, m_pData[8] + (u32)m_pData, 5, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case 4:
        if (m_IsMirror) {
            SetMotion(this, m_pData[19] + (u32)m_pData, m_pData[20] + (u32)m_pData, 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[9] + (u32)m_pData, m_pData[10] + (u32)m_pData, 5, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm6c::R1_move_07() {
    int mode = 0;
    if (m_IsMirror) {
        mode |= 2;
    }
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            SetMotion(this, m_pData[37] + (u32)m_pData, m_pData[39] + (u32)m_pData, 5, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[37] + (u32)m_pData, m_pData[38] + (u32)m_pData, 5, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm6c::R1_move_08() {
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            if (m_IsMirror) {
                SetMotion(this, m_pData[43] + (u32)m_pData, m_pData[45] + (u32)m_pData, 5, 0.0f, 0, 0);
            } else {
                SetMotion(this, m_pData[40] + (u32)m_pData, m_pData[42] + (u32)m_pData, 5, 0.0f, 0, 0);
            }
        } else {
            if (m_IsMirror) {
                SetMotion(this, m_pData[43] + (u32)m_pData, m_pData[44] + (u32)m_pData, 5, 0.0f, 0, 0);
            } else {
                SetMotion(this, m_pData[40] + (u32)m_pData, m_pData[41] + (u32)m_pData, 5, 0.0f, 0, 0);
            }
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm6c::R1_move_09() {
    int mode = 0;
    if (m_IsMirror) {
        mode |= 2;
    }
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
        SetMotion(this, m_pData[82] + (u32)m_pData, m_pData[83] + (u32)m_pData, 5, 0.0f, mode, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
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

void cEm6c::R1_move_10() {
    switch (m_Rno2) {
    case 0:
        if (m_Rno3) {
            if (m_IsMirror) {
                SetMotion(this, m_pData[64] + (u32)m_pData, m_pData[65] + (u32)m_pData, 2, 0.0f, 0, 0);
            } else {
                SetMotion(this, m_pData[60] + (u32)m_pData, m_pData[61] + (u32)m_pData, 2, 0.0f, 0, 0);
            }
        } else {
            if (m_IsMirror) {
                SetMotion(this, m_pData[62] + (u32)m_pData, m_pData[63] + (u32)m_pData, 2, 0.0f, 0, 0);
            } else {
                SetMotion(this, m_pData[58] + (u32)m_pData, m_pData[59] + (u32)m_pData, 2, 0.0f, 0, 0);
            }
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm6c::R1_move_11() {
    int mode = 0;
    if (m_IsMirror) {
        mode |= 2;
    }
    switch (m_Rno2) {
    case 0:
        switch (m_Rno3) {
        case 0:
        default:
            SetMotion(this, m_pData[48] + (u32)m_pData, m_pData[49] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 1:
            SetMotion(this, m_pData[46] + (u32)m_pData, m_pData[47] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 2:
            SetMotion(this, m_pData[50] + (u32)m_pData, m_pData[51] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 3:
            SetMotion(this, m_pData[52] + (u32)m_pData, m_pData[53] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 4:
            SetMotion(this, m_pData[54] + (u32)m_pData, m_pData[55] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        case 5:
            SetMotion(this, m_pData[52] + (u32)m_pData, m_pData[53] + (u32)m_pData, 2, 0.0f, mode, 0);
            break;
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    }
}

void cEm6c::R1_move_12() {
    int mode = 0;
    if (m_IsMirror) {
        mode |= 2;
    }
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[86] + (u32)m_pData, m_pData[87] + (u32)m_pData, 2, 0.0f, mode, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        SetMotion(this, m_pData[88] + (u32)m_pData, m_pData[89] + (u32)m_pData, 2, 0.0f, mode, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    }
}

void cEm6c::R1_move_13() {
    int mode = 0;
    switch (m_Rno2) {
    case 0:
        if (m_IsMirror) {
            SetMotion(this, m_pData[72] + (u32)m_pData, m_pData[73] + (u32)m_pData, 2, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[66] + (u32)m_pData, m_pData[67] + (u32)m_pData, 2, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        if (m_IsMirror) {
            SetMotion(this, m_pData[74] + (u32)m_pData, m_pData[75] + (u32)m_pData, 2, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[68] + (u32)m_pData, m_pData[69] + (u32)m_pData, 2, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        if (m_IsMirror) {
            SetMotion(this, m_pData[76] + (u32)m_pData, m_pData[77] + (u32)m_pData, 2, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[70] + (u32)m_pData, m_pData[71] + (u32)m_pData, 2, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm6c::R1_move_14() {
    int mode = 0;
    m_MotionSpeed = Getplayer()->m_MotionSpeed;
    SetMotionStep(this, m_MotionSpeed);
    switch (m_Rno2) {
    case 0:
        if (m_IsMirror) {
            SetMotion(this, m_pData[96] + (u32)m_pData, m_pData[97] + (u32)m_pData, 2, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[90] + (u32)m_pData, m_pData[91] + (u32)m_pData, 2, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        if (m_IsMirror) {
            SetMotion(this, m_pData[98] + (u32)m_pData, m_pData[99] + (u32)m_pData, 2, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[92] + (u32)m_pData, m_pData[93] + (u32)m_pData, 2, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 3:
        moveMotion(this);
        break;
    case 4:
        if (m_IsMirror) {
            SetMotion(this, m_pData[100] + (u32)m_pData, m_pData[101] + (u32)m_pData, 2, 0.0f, mode, 0);
        } else {
            SetMotion(this, m_pData[94] + (u32)m_pData, m_pData[95] + (u32)m_pData, 2, 0.0f, mode, 0);
        }
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm6c::R0_damage() {
}

void cEm6c::R0_die() {
    EM_FUNC R1_die_func[] = {
        (EM_FUNC)&cEm6c::R1_die_00,
        (EM_FUNC)&cEm6c::R1_die_01
    };
    if (m_Rno1 >= sizeof(R1_die_func) / sizeof(R1_die_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_die_func[m_Rno1])();
}

void cEm6c::R1_die_00() {
}

void cEm6c::R1_die_01() {
}

bool cEm6c::isClip() const {
    if (stopCk(cSys::NOSTOP2_EM)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_EM_DISP);
}

void cEm6c::vfunc_20() {
}

int cEm6c::initModel() {
    SetSeqSEBase(this, 0);
    const SCR_HEADER *model = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(model, tex, false, false);
    }
    return 0;
}

void cEm6c::setParent(cEm00 *pParent, int parts, const cVec &pos, const cVec &rot) {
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

void cEm6c::calcParentPos() {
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

void cEm6c::setMove_00() {
    setRno(this, 0, 0, 0, 0);
}

void cEm6c::setMove_01(u8 type) {
    setRno(this, 0, 1, 0, type);
}

void cEm6c::setMirror() {
    m_IsMirror = 1;
}

void cEm6c::setMove_02(u8 type) {
    setRno(this, 0, 2, 0, type);
}

void cEm6c::setMove_03(u32 step, u8 type) {
    switch (step) {
    case 0:
    default:
        setRno(this, 0, 3, 0, type);
        break;
    case 1:
        setRno(this, 0, 3, 2, type);
        break;
    case 2:
        setRno(this, 0, 3, 4, type);
        break;
    case 3:
        setRno(this, 0, 3, 6, type);
        break;
    }
}

void cEm6c::setMove_04() {
    setRno(this, 0, 4, 0, 0);
}

void cEm6c::setMove_05() {
    setRno(this, 0, 5, 0, 0);
}

void cEm6c::setMove_07(u8 type) {
    setRno(this, 0, 7, 0, type);
}

void cEm6c::setMove_08(u8 type) {
    setRno(this, 0, 8, 0, type);
}

void cEm6c::setMove_06(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, 0, 6, 0, 0);
        break;
    case 1:
        setRno(this, 0, 6, 2, 0);
        break;
    case 2:
        setRno(this, 0, 6, 4, 0);
        break;
    }
}

void cEm6c::setMove_09(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, 0, 9, 0, 0);
        break;
    case 1:
        setRno(this, 0, 9, 2, 0);
        break;
    case 2:
        setRno(this, 0, 9, 4, 0);
        break;
    case 3:
        setRno(this, 0, 9, 6, 0);
        break;
    }
}

void cEm6c::setMove_11(u8 type) {
    setRno(this, 0, 11, 0, type);
}

void cEm6c::setMove_12(u8 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, 0, 12, 0, 0);
        break;
    case 1:
        setRno(this, 0, 12, 2, 0);
        break;
    }
}

void cEm6c::setMove_10(u8 type) {
    setRno(this, 0, 10, 0, type);
}

void cEm6c::setMove_13(u8 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, 0, 13, 0, 0);
        break;
    case 1:
        setRno(this, 0, 13, 2, 0);
        break;
    case 2:
        setRno(this, 0, 13, 4, 0);
        break;
    }
}

void cEm6c::setMove_14(u8 step) {
    switch (step) {
    case 0:
    default:
        setRno(this, 0, 14, 0, 0);
        break;
    case 1:
        setRno(this, 0, 14, 2, 0);
        break;
    case 2:
        setRno(this, 0, 14, 4, 0);
        break;
    }
}

