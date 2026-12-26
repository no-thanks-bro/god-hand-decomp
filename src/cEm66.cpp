#include <new>
#include "cEm66.h"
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
#include "include_asm.h"

static void (cEm66::*R0_func[])() = {
    &cEm66::R0_move,
    &cEm66::R0_damage,
    &cEm66::R0_die
};

static void (cEm66::*R1_move_func[])() = {
    &cEm66::R1_move_wait,
    &cEm66::R1_move_fall
};


cEm66::cEm66() {
    m_pClassName = "cEm66";
}

cEm66::~cEm66() {
    Release();
}

INCLUDE_ASM(Initialize__5cEm66);

void cEm66::Release() {
    g_CollSolidManage.ReleaseUnit(this);
}

INCLUDE_ASM(Move__5cEm66);

void cEm66::checkDamage() {
    if (field_0x564 == OBJ_ID_EM66) {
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

void cEm66::R0_move() {
    if (m_Rno1 >= sizeof(R1_move_func) / sizeof(R1_move_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_move_func[m_Rno1])();
}

INCLUDE_ASM(R1_move_wait__5cEm66);

INCLUDE_ASM(R1_move_fall__5cEm66);

void cEm66::R0_damage() {
}

void cEm66::R0_die() {
    EM_FUNC R1_die_func[] = {
        (EM_FUNC)&cEm66::R1_die_00,
        (EM_FUNC)&cEm66::R1_die_01
    };
    if (m_Rno1 >= sizeof(R1_die_func) / sizeof(R1_die_func[0])) {
        m_Rno1 = 0;
    }
    (this->*R1_die_func[m_Rno1])();
}

void cEm66::R1_die_00() {
}

void cEm66::R1_die_01() {
}

bool cEm66::isClip() const {
    if (stopCk(1)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return bitCkTop(Sys.m_Flag58c, 9);
}

void cEm66::vfunc_20() {
}

int cEm66::initModel() {
    SetSeqSEBase(this, 0);
    const SCR_HEADER *model = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        return setupModel(model, tex, false, false);
    }
    return 0;
}

void cEm66::setParent(cEm00 *pParent, int parts, const cVec &pos, const cVec &rot) {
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
            m_Cloth.m_pBody = pParent;
            m_Cloth.m_CollisionNum = 0;
            m_Scale = pParent->m_Scale;
        }
    }
}

INCLUDE_ASM(setFall__5cEm66P5cEm00);

void cEm66::calcParentPos() {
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

INCLUDE_ASM(setMotion__5cEm66i);

INCLUDE_ASM(initCloth__5cEm66);

INCLUDE_ASM(moveCloth__5cEm66);

