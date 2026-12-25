#include <new>
#include "cOm04.h"
#include "cDamageUnit.h"
#include "cCollisionScroll.h"
#include "cSnd.h"
#include "espSys.h"
#include "rnd.h"

cOm04::cOm04() {
}

cOm04::~cOm04() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOm04::Initialize() {
    cOmBase::Initialize();

    cVec size(0.6f, 1.5f, 0.6f);
    {
        cVec box(size.x, size.y, size.z);
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        }
        m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_0, this);
        if (m_pDamageGive) {
            m_pDamageGive->AddDamageCollSphere(m_Mtx, cVec(0.0f, 0.0f, 0.0f), 1.0f);
            m_pDamageGive->field_0x46 = 0x2E;
            m_pDamageGive->m_Damage = 0;
            m_pDamageGive->SetDamageCollActive(false);
        }
    }
    initHp(this, 1);
    m_Count = 30;
    getMeshPtr(MESH_BROKEN)->m_Flag |= MESH::NO_DISP;
    getMeshPtr(MESH_WHOLE)->m_Flag &= ~MESH::NO_DISP;
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    return 1;
}

void cOm04::Move() {
    if (moveBegin()) {
        if (m_Count != 0) {
            m_Count--;
        }
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOm04::R0_wait,
            (OM_FUNC)&cOm04::R0_damage,
            (OM_FUNC)&cOm04::R0_break,
            (OM_FUNC)&cOm04::R0_die
        };
        (this->*R0_func[m_Rno0])();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm04::R0_wait() {
    if (checkDamage(m_pDamageTake) == 1) {
        if (m_Hp <= 0) {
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

void cOm04::R0_damage() {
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

void cOm04::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        cVec pos;
        pos = *getPos();
        SetEffectPos(eEffDataType_0, eEffId_7, 0, pos, 1.0f, -1);
        Snd.SeCall(SE_BLK_2, 0, *this, 0, 0, 0, 0);
        setAllPiece();
        breakCommon();
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollFlashActive(true, 1);
        }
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

    for (int i = 0; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move(-1000.0f);
    }
}

void cOm04::R0_die() {
    dieCommon();
}

void cOm04::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);

    cVec spd = speed;
    cVec rot = rotSpeed;
    spd.x += fRand1_1() * 0.2f;
    spd.y += fRand0_1() * 0.4f;
    spd.z += fRand1_1() * 0.2f;
    rot.x += fRand1_1() * 0.1f;
    rot.y += fRand1_1() * 0.1f;
    rot.z += fRand1_1() * 0.1f;

    m_Piece[no].start(&getParts(no)->m_Mtx, spd, rot, -0.02f);
}

void cOm04::setAllPiece() {
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    getMeshPtr(MESH_WHOLE)->m_Flag |= MESH::NO_DISP;
    getMeshPtr(MESH_BROKEN)->m_Flag &= ~MESH::NO_DISP;
    getMeshPtr(MESH_BROKEN)->m_Flag |= MESH::NO_TRANS;
    getMeshPtr(MESH_WHOLE)->m_Flag |= MESH::NO_TRANS;
    m_ModelFlag |= 0x10000;
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    calcParts();

    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.01f;
    speed.y += 0.02f * 5.0f;
    for (int i = 0; i < PIECE_NUM && m_PartsNum != i; i++) {
        setPiece(i, speed, rotSpeed);
    }
}

void cOm04::setBreak() {
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
    }
}
