#include <new>
#include "cOm09.h"
#include "cDamageUnit.h"
#include "cCollisionScroll.h"
#include "cSnd.h"
#include "espSys.h"
#include "rnd.h"

cOm09::cOm09() {
}

cOm09::~cOm09() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm09::Initialize() {
    cOmBase::Initialize();

    cVec size(1.02f, 1.288f, 1.02f);
    {
        cVec box(size.x, size.y, size.z);
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollCylinder(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box.y, box.x * 0.5f);
        }
    }
    initHp(this, 1);
    getMeshPtr(MESH_BROKEN)->m_Flag |= MESH::NO_DISP;
    getMeshPtr(MESH_WHOLE)->m_Flag &= ~MESH::NO_DISP;
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    return 1;
}

void cOm09::Move() {
    if (moveBegin()) {
        if (!bitTest(m_OmStat, OM_STAT_THROW)) {
            OM_FUNC R0_func[] = {
                (OM_FUNC)&cOm09::R0_wait,
                (OM_FUNC)&cOm09::R0_damage,
                (OM_FUNC)&cOm09::R0_break,
                (OM_FUNC)&cOm09::R0_die
            };
            (this->*R0_func[m_Rno0])();
            fadeNearCamera(0);
            moveEnd();
        } else {
            cOmThrow::Move();
        }
    }
}

void cOm09::R0_wait() {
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

void cOm09::R0_damage() {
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

void cOm09::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        cVec pos;
        pos = *getPos();
        SetEffectPos(eEffDataType_0, eEffId_7, 0, pos, 1.0f, -1);
        Snd.SeCall(SE_BLK_2, 0, *this, 0, 0, 0, 0);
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

    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move(-1000.0f);
    }
}

void cOm09::R0_die() {
    dieCommon();
}

void cOm09::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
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

void cOm09::setAllPiece() {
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
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        setPiece(i, speed, rotSpeed);
    }
}

void cOm09::setCarry() {
    bitOff(m_OmStat, OM_STAT_CARRY);
    bitOn(m_OmStat, OM_STAT_THROW);
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    g_CollScr.SetCollEnable(m_ScrName, false);
    cOmThrow::Initialize();
}

void cOm09::setBreak() {
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        m_BreakSpeed = *m_pPos - m_PosOld;
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
        bitOff(m_OmStat, OM_STAT_THROW);
    }
}
