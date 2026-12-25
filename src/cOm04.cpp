#include <new>
#include "cOm04.h"
#include "cDamageUnit.h"
#include "cCollisionScroll.h"
#include "cSnd.h"
#include "espSys.h"
#include "include_asm.h"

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

INCLUDE_ASM(Initialize__5cOm04);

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

INCLUDE_ASM(setPiece__5cOm04iRC4cVecT2);

INCLUDE_ASM(setAllPiece__5cOm04);

void cOm04::setBreak() {
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
    }
}
