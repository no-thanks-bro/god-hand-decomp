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
#include "motion.h"
#include "mtx.h"
#include "rnd.h"
#include "stageData.h"
#include "worldLight.h"
#include "include_asm.h"

static void (cEm6c::*R0_func[])() = {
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

INCLUDE_ASM(Initialize__5cEm6c);

void cEm6c::Release() {
    g_CollSolidManage.ReleaseUnit(this);
}

INCLUDE_ASM(Move__5cEm6c);

void cEm6c::checkDamage() {
    if (field_0x564 == OBJ_ID_EM6C) {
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

INCLUDE_ASM(R1_move_00__5cEm6c);

INCLUDE_ASM(R1_move_01__5cEm6c);

INCLUDE_ASM(R1_move_02__5cEm6c);

INCLUDE_ASM(R1_move_03__5cEm6c);

INCLUDE_ASM(R1_move_04__5cEm6c);

INCLUDE_ASM(R1_move_05__5cEm6c);

INCLUDE_ASM(R1_move_06__5cEm6c);

INCLUDE_ASM(R1_move_07__5cEm6c);

INCLUDE_ASM(R1_move_08__5cEm6c);

INCLUDE_ASM(R1_move_09__5cEm6c);

INCLUDE_ASM(R1_move_10__5cEm6c);

INCLUDE_ASM(R1_move_11__5cEm6c);

INCLUDE_ASM(R1_move_12__5cEm6c);

INCLUDE_ASM(R1_move_13__5cEm6c);

INCLUDE_ASM(R1_move_14__5cEm6c);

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
    if (stopCk(1)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, 9);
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
    setRno(0, 0, 0, 0);
}

void cEm6c::setMove_01(u8 type) {
    setRno(0, 1, 0, type);
}

void cEm6c::setMirror() {
    m_IsMirror = 1;
}

void cEm6c::setMove_02(u8 type) {
    setRno(0, 2, 0, type);
}

void cEm6c::setMove_03(u32 step, u8 type) {
    switch (step) {
    case 0:
    default:
        setRno(0, 3, 0, type);
        break;
    case 1:
        setRno(0, 3, 2, type);
        break;
    case 2:
        setRno(0, 3, 4, type);
        break;
    case 3:
        setRno(0, 3, 6, type);
        break;
    }
}

void cEm6c::setMove_04() {
    setRno(0, 4, 0, 0);
}

void cEm6c::setMove_05() {
    setRno(0, 5, 0, 0);
}

void cEm6c::setMove_07(u8 type) {
    setRno(0, 7, 0, type);
}

void cEm6c::setMove_08(u8 type) {
    setRno(0, 8, 0, type);
}

void cEm6c::setMove_06(u32 step) {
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
    }
}

void cEm6c::setMove_09(u32 step) {
    switch (step) {
    case 0:
    default:
        setRno(0, 9, 0, 0);
        break;
    case 1:
        setRno(0, 9, 2, 0);
        break;
    case 2:
        setRno(0, 9, 4, 0);
        break;
    case 3:
        setRno(0, 9, 6, 0);
        break;
    }
}

void cEm6c::setMove_11(u8 type) {
    setRno(0, 11, 0, type);
}

void cEm6c::setMove_12(u8 step) {
    switch (step) {
    case 0:
    default:
        setRno(0, 12, 0, 0);
        break;
    case 1:
        setRno(0, 12, 2, 0);
        break;
    }
}

void cEm6c::setMove_10(u8 type) {
    setRno(0, 10, 0, type);
}

void cEm6c::setMove_13(u8 step) {
    switch (step) {
    case 0:
    default:
        setRno(0, 13, 0, 0);
        break;
    case 1:
        setRno(0, 13, 2, 0);
        break;
    case 2:
        setRno(0, 13, 4, 0);
        break;
    }
}

void cEm6c::setMove_14(u8 step) {
    switch (step) {
    case 0:
    default:
        setRno(0, 14, 0, 0);
        break;
    case 1:
        setRno(0, 14, 2, 0);
        break;
    case 2:
        setRno(0, 14, 4, 0);
        break;
    }
}

