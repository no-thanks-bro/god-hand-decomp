#include <new>
#include "cOmGlass.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "espSys.h"

cOmGlass::cOmGlass() {
}

cOmGlass::~cOmGlass() {
}

int cOmGlass::Initialize() {
    getMeshPtr(0)->m_Flag &= ~MESH::NO_DISP;
    if (m_pDamageTake) {
        m_pDamageTake->m_Flag |= 1;
    }
    return 1;
}

void cOmGlass::Move() {
    if (moveBegin()) {
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOmGlass::R0_wait,
            (OM_FUNC)&cOmGlass::R0_damage,
            (OM_FUNC)&cOmGlass::R0_break,
            (OM_FUNC)&cOmGlass::R0_die
        };
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOmGlass::R0_wait() {
    if (checkDamage(m_pDamageTake) == 1) {
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
    }
}

void cOmGlass::R0_damage() {
}

void cOmGlass::callBreakSe() {
    Snd.SeCall(SE_BLK_2, 10, *this, 0, 0, 0, 0);
}

void cOmGlass::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        f32 ang = capVu0Atan2(m_BreakSpeed.x, m_BreakSpeed.z);
        cVec pos;
        pos = *getPos();
        tagEFF_PARAM param;
        param.m_Rot.y = ang;
        param.m_Trans = pos;
        param.m_SizeRate = 1.0f;
        SetEffect(eEffDataType_Core, eEffId_1C, 0, &param, -1, EFF_OWNER_SAME);
        callBreakSe();
        hide();
        breakCommon();
        m_Timer = 30;
        m_Rno1 = BREAK_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case BREAK_WAIT:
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
}

void cOmGlass::R0_die() {
    dieCommon();
}

void cOmGlass::hide() {
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    getMeshPtr(0)->m_Flag |= MESH::NO_DISP;
    getMeshPtr(0)->m_Flag |= MESH::NO_TRANS;
    m_ModelFlag |= MODEL_CLIP_OFF;
}

void cOmGlass::setBreak() {
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
    }
}
