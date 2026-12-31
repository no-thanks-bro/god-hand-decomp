#include <new>
#include "include_asm.h"
#include "cOme9.h"
#include "cSnd.h"
#include "espSys.h"
#include "motion.h"
#include "rnd.h"

static void (cOme9::*R0_func[])() = {
    &cOme9::R0_wait,
    &cOme9::R0_swell,
    &cOme9::R0_break,
    &cOme9::R0_die
};

cOme9::cOme9() {
}

cOme9::~cOme9() {
    EspSys.effDataRelease(eEffDataType_Ome9);
}

int cOme9::Initialize() {
    cOmBase::Initialize();
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    EspSys.effDataRegist(eEffDataType_Ome9, (void *)(m_pData[4] + (u32)m_pData));
    return 1;
}

void cOme9::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOme9::R0_wait() {
}

void cOme9::R0_swell() {
    switch (m_Rno1) {
    case SWELL_INIT:
        Snd.SeCall(SE_BLK_2, 8, *this, 0, 0, 0, 0);
        SetMotion(this, m_pData[3] + (u32)m_pData, 0, 0, 0.0f, 0, 0);
        m_Rno1 = SWELL_MOTION;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case SWELL_MOTION:
        if (moveMotion(this)) {
            m_Timer = 10;
            m_Rno1 = SWELL_WAIT;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case SWELL_WAIT:
        if (m_Timer < 0) {
            m_Rno1 = SWELL_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    case SWELL_END:
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
        break;
    }
}

void cOme9::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT:
        Snd.SeCall(SE_BLK_2, 9, *this, 0, 0, 0, 0);
        setAllPiece();
        breakCommon();
        m_Timer = 30;
        SetEffect(eEffDataType_Ome9, eEffId_1, this, 0, -1, (cObj *)-1);
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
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
        m_Piece[i].move();
    }
}

void cOme9::R0_die() {
    dieCommon();
}

void cOme9::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);

    cVec spd = speed;
    cVec rot = rotSpeed;
    spd.x += fRand1_1() * 0.05f;
    spd.y += fRand0_1() * 0.2f;
    spd.z += fRand1_1() * 0.05f;
    rot.x += fRand1_1() * 0.1f;
    rot.y += fRand1_1() * 0.1f;
    rot.z += fRand1_1() * 0.1f;

    m_Piece[no].start(&getParts(no)->m_Mtx, spd, rot, -0.02f);
    cVec scale(3.0f, 3.0f, 3.0f);
    m_Piece[no].changeScale(scale);
}

void cOme9::setAllPiece() {
    setMeshDispFromLayer(LAYER_WHOLE, false);
    setMeshDispFromLayer(LAYER_BROKEN, true);
    setMeshTransFromLayer(LAYER_WHOLE, false);
    setMeshTransFromLayer(LAYER_BROKEN, false);
    m_ModelFlag |= 0x10000;

    cVec speed(0.0f, 0.0f, 0.0f);
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        setPiece(i, speed, rotSpeed);
    }
}

void cOme9::setSwell() {
    m_Rno0 = R0_SWELL;
    m_Rno1 = 0;
    m_Rno2 = 0;
    m_Rno3 = 0;
}
