#include <new>
#include "cOm15.h"
#include "bit.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "espSys.h"
#include "rnd.h"

/* GUESS: nothing calls this function, all that is left of it in the game is its virtual table. */
cOm15::cOm15() {
    m_pDamageTake = 0;
}

cOm15::~cOm15() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

/* Shows or hides the meshes of the pieces. GUESS: nothing calls this function, all that is left of it in the game are its texts, the names of the meshes */
void cOm15::setPiecesDisp(bool disp) {
    if (disp) {
        getMeshPtr("_00m")->m_Flag &= ~MESH::NO_DISP;
        getMeshPtr("_01m")->m_Flag &= ~MESH::NO_DISP;
        getMeshPtr("_02m")->m_Flag &= ~MESH::NO_DISP;
        getMeshPtr("_03m")->m_Flag &= ~MESH::NO_DISP;
        getMeshPtr("_04m")->m_Flag &= ~MESH::NO_DISP;
        getMeshPtr("_05m")->m_Flag &= ~MESH::NO_DISP;
        getMeshPtr("_06m")->m_Flag &= ~MESH::NO_DISP;
        getMeshPtr("_07m")->m_Flag &= ~MESH::NO_DISP;
        getMeshPtr("_08m")->m_Flag &= ~MESH::NO_DISP;
        getMeshPtr("_09m")->m_Flag &= ~MESH::NO_DISP;
    } else {
        getMeshPtr("_00m")->m_Flag |= MESH::NO_DISP;
        getMeshPtr("_01m")->m_Flag |= MESH::NO_DISP;
        getMeshPtr("_02m")->m_Flag |= MESH::NO_DISP;
        getMeshPtr("_03m")->m_Flag |= MESH::NO_DISP;
        getMeshPtr("_04m")->m_Flag |= MESH::NO_DISP;
        getMeshPtr("_05m")->m_Flag |= MESH::NO_DISP;
        getMeshPtr("_06m")->m_Flag |= MESH::NO_DISP;
        getMeshPtr("_07m")->m_Flag |= MESH::NO_DISP;
        getMeshPtr("_08m")->m_Flag |= MESH::NO_DISP;
        getMeshPtr("_09m")->m_Flag |= MESH::NO_DISP;
    }
}

int cOm15::Initialize() {
    cOmBase::Initialize();

    cVec size(2.74f, 2.36f, 0.274f);
    {
        cVec box(size.x, size.y, size.z);
        cVec ofs(0.0f, size.y * 0.5f, 0.0f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollCylinder(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box.y, box.x * 0.5f);
        }
    }
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    m_Count = 30;
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    return 1;
}

void cOm15::Move() {
    if (moveBegin()) {
        if (m_Count != 0) {
            m_Count--;
        }
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOm15::R0_wait,
            (OM_FUNC)&cOm15::R0_damage,
            (OM_FUNC)&cOm15::R0_break,
            (OM_FUNC)&cOm15::R0_die
        };
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm15::R0_wait() {
    if (m_pDamageTake) {
        m_BreakSpeed = cVec(m_pDamageTake->m_HitVec);
        if (bitTest(m_pDamageTake->m_TakeFlag, 2)) {
            if (bitTest(m_pDamageTake->m_TakeFlag, 6)) {
                m_Rno0 = R0_BREAK;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
                bitOn(m_OmStat, OM_STAT_BREAK);
            } else {
                m_Rno0 = R0_DAMAGE;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        }
        if (bitTest(m_pDamageTake->m_TakeFlag, 3)) {
            if (fRand0_1() < 0.8f) {
                m_Rno0 = R0_BREAK;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
                bitOn(m_OmStat, OM_STAT_BREAK);
            } else {
                m_Rno0 = R0_DAMAGE;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        }
    }
}

void cOm15::R0_damage() {
    switch (m_Rno1) {
    case 0:
        m_Timer = 15;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case 1:
        if (--m_Timer <= 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOm15::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        cVec pos;
        pos = *getPos();
        SetEffectPos(eEffDataType_Core, eEffId_7, 0, pos, 1.0f, -1);
        Snd.SeCall(SE_BLK_2, 0, *this, 0, 0, 0, 0);
        setAllPiece();
        breakCommon();
        m_Timer = 30;
        m_Rno1 = BREAK_STAY;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case BREAK_STAY:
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

    /* the pieces of this object do not move */
    for (int i = 0; i < PIECE_NUM && m_PartsNum != i; i++) {
    }
}

void cOm15::R0_die() {
    dieCommon();
}

void cOm15::setAllPiece() {
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    setMeshDispFromLayer(LAYER_WHOLE, false);
    setMeshDispFromLayer(LAYER_BROKEN, true);
    setMeshTransFromLayer(0, false);
    setMeshTransFromLayer(0x80, false);
    m_ModelFlag |= MODEL_CLIP_OFF;
}
