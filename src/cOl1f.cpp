#include <new>
#include "cOl1f.h"
#include "cDamageUnit.h"
#include "cCollisionScroll.h"
#include "cSnd.h"
#include "espSys.h"
#include "include_asm.h"

cOl1f::cOl1f() {
}

cOl1f::~cOl1f() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

INCLUDE_ASM(Initialize__5cOl1f);

void cOl1f::Move() {
    if (moveBegin()) {
        if (!bitTest(m_OmStat, OM_STAT_THROW)) {
            OM_FUNC R0_func[] = {
                (OM_FUNC)&cOl1f::R0_wait,
                (OM_FUNC)&cOl1f::R0_damage,
                (OM_FUNC)&cOl1f::R0_break,
                (OM_FUNC)&cOl1f::R0_die
            };
            (this->*R0_func[m_Rno0])();
            fadeNearCamera(0);
            moveEnd();
        } else {
            cOmThrow::Move();
        }
    }
}

void cOl1f::R0_wait() {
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

void cOl1f::R0_damage() {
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

void cOl1f::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        cVec pos;
        pos = *getPos();
        SetEffectPos(eEffDataType_0, eEffId_CB, 0, pos, 1.0f, -1);
        Snd.SeCall(SE_BLK_2, 0x2E, *this, 0, 0, 0, 0);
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

void cOl1f::R0_die() {
    dieCommon();
}

INCLUDE_ASM(setPiece__5cOl1fiRC4cVecT2);

INCLUDE_ASM(setAllPiece__5cOl1f);

void cOl1f::setCarry() {
    bitOff(m_OmStat, OM_STAT_CARRY);
    bitOn(m_OmStat, OM_STAT_THROW);
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    g_CollScr.SetCollEnable(m_ScrName, false);
    cOmThrow::Initialize();
}

void cOl1f::setBreak() {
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
