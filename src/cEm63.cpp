#include <new>
#include "cEm63.h"
#include "Sys.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cOmWeapon.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "capVu0.h"
#include "espSys.h"
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"
#include "include_asm.h"

static void (cEm63::*R0_tbl[])() = {
    &cEm63::R0_move,
    &cEm63::R0_damage,
    &cEm63::R0_die
};

static void (cEm63::*R1_move_func[])() = {
    &cEm63::R1_move_00,
    &cEm63::R1_move_01,
    &cEm63::R1_move_02,
    &cEm63::R1_move_03,
    &cEm63::R1_move_04,
    &cEm63::R1_move_05,
    &cEm63::R1_move_06,
    &cEm63::R1_move_07,
    &cEm63::R1_move_08,
    &cEm63::R1_move_09,
    &cEm63::R1_move_10
};


cEm63::cEm63() {
    m_pClassName = "cEm63";
}

cEm63::~cEm63() {
    KillMotionEffect(this);
    Release();
}

INCLUDE_ASM(Initialize__5cEm63);

void cEm63::Release() {
    g_CollSolidManage.ReleaseUnit(this);
    if (m_pWeapon) {
        m_pWeapon->dieCommon();
        m_pWeapon = 0;
    }
}

INCLUDE_ASM(Move__5cEm63);

void cEm63::checkDamage() {
    if (field_0x564 == OBJ_ID_EM63) {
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

void cEm63::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
}

INCLUDE_ASM(R1_move_00__5cEm63);

void cEm63::R1_move_01() {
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
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    if (field_0x3ac & 1) {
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

INCLUDE_ASM(R1_move_02__5cEm63);

void cEm63::R1_move_03() {
    switch (m_Rno2) {
    case 0:
        SetMotion(this, m_pData[10] + (u32)m_pData, m_pData[11] + (u32)m_pData, 5, 0.0f, 0, 0);
        SetMotionEffect(this, (eEffDataType)0xBC, (eEffId)28, 0, eEspEraseMode_2, m_pWeapon);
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

void cEm63::R1_move_04() {
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_EM, 0, *this, 0, 0, 0, 0);
        SetMotion(this, m_pData[12] + (u32)m_pData, m_pData[13] + (u32)m_pData, 5, 0.0f, 0, 0);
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

void cEm63::R1_move_05() {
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
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm63::R1_move_06() {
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
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cEm63::R1_move_07() {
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
            m_Rno0 = 0;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

INCLUDE_ASM(R1_move_08__5cEm63);

void cEm63::R1_move_09() {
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

void cEm63::R1_move_10() {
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
        (EM_FUNC)&cEm63::R1_die_00,
        (EM_FUNC)&cEm63::R1_die_01
    };
    if (m_Rno1 >= sizeof(R1_die_func) / sizeof(R1_die_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_die_func[m_Rno1])();
}

void cEm63::R1_die_00() {
}

void cEm63::R1_die_01() {
}

bool cEm63::isClip() const {
    if (stopCk(1)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, 9);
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

INCLUDE_ASM(moveSwing__5cEm63);

INCLUDE_ASM(shoot__5cEm63ii);

void cEm63::setMove_02() {
    setRno(0, 2, 0, 0);
}

void cEm63::setMove_04() {
    setRno(0, 4, 0, 0);
}

void cEm63::setMove_05(u32 type) {
    switch (type) {
    case 0:
    default:
        setRno(0, 5, 0, 0);
        break;
    case 1:
        setRno(0, 5, 0, 1);
        break;
    }
}

void cEm63::setMove_06(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(0, 6, 0, 0);
        break;
    case 1:
        setRno(0, 6, 2, 0);
        break;
    case 2:
        setRno(0, 6, 4, 0);
        break;
    case 3:
        setRno(0, 6, 0, 1);
        break;
    case 4:
        setRno(0, 6, 2, 1);
        break;
    case 5:
        setRno(0, 6, 4, 1);
        break;
    }
}

void cEm63::setMove_07(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(0, 7, 0, 0);
        break;
    case 1:
        setRno(0, 7, 2, 0);
        break;
    case 2:
        setRno(0, 7, 4, 0);
        break;
    }
}

void cEm63::setMove_08(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(0, 8, 0, 0);
        break;
    case 1:
        setRno(0, 8, 2, 0);
        break;
    case 2:
        setRno(0, 8, 4, 0);
        break;
    case 3:
        setRno(0, 8, 6, 0);
        break;
    }
}

void cEm63::setMove_09(u8 type) {
    setRno(0, 9, 0, type);
}

void cEm63::setMove_10(u8 type) {
    setRno(0, 10, 0, type);
}

void cEm63::setMove_03() {
    setRno(0, 3, 0, 0);
}

u32 cEm63::isShoot() {
    return m_Flag & FLAG_SHOOT;
}

void cEm63::setShootWait(f32 time) {
    if (m_ShootWait < time) {
        m_ShootWait = time;
    }
}

