#include <new>
#include "cOl1b.h"
#include "bit.h"
#include "cDamageUnit.h"
#include "cParts.h"
#include "cSnd.h"
#include "math.h"
#include "rnd.h"

static void (cOl1b::*R0_func[])() = {
    &cOl1b::R0_wait,
    &cOl1b::R0_open,
    &cOl1b::R0_close,
    &cOl1b::R0_die
};

cOl1b::cOl1b() {
}

cOl1b::~cOl1b() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOl1b::Initialize() {
    cOmBase::Initialize();
    {
        cVec ofs(0.0f, 0.0f, 2.28f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake && getParts(0)) {
            m_pDamageTake->AddDamageCollSphere(getParts(0)->m_Mtx, ofs, 1.0f);
            m_pDamageTake->m_Flag |= 1;
        }
    }
    initHp(120);
    m_ModelFlag |= 0x10000;
    field_0x602 = 0;
    m_IsActive = 0;
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    setOpenFix();
    if (getParts(0)) {
        m_ShakeAng = getParts(0)->m_Rot.x;
    }
    return 1;
}

void cOl1b::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOl1b::startShake() {
    m_ShakeTimer = 6;
}

void cOl1b::moveShake() {
    if (m_ShakeTimer) {
        if (m_Rno0 == R0_WAIT) {
            m_ShakeTimer--;
            Snd.SeCall(SE_BLK_2, 0x1E, -1, -1, 0, 0);
            if (m_ShakeTimer) {
                if (getParts(0)) {
                    getParts(0)->m_Rot.x = m_ShakeAng + 2.0f * fRand1_1() * (PI / 180.0f);
                }
            } else {
                if (getParts(0)) {
                    getParts(0)->m_Rot.x = m_ShakeAng;
                }
            }
        } else {
            m_ShakeTimer = 0;
            if (getParts(0)) {
                getParts(0)->m_Rot.x = m_ShakeAng;
            }
        }
    }
}

void cOl1b::R0_wait() {
    if (field_0x602 == 0 && isOpen() == 1) {
        if (checkDamage(m_pDamageTake) == 1) {
            m_MutekiTime = 3.0f;
            if (m_Hp <= 0) {
                setClose();
            } else {
                startShake();
            }
        }
    }
    moveShake();
    if (isOpen() == 1 && isActive() == 0) {
        setPickUpButton(2.0f);
    }
}

void cOl1b::R0_open() {
    switch (m_Rno1) {
    case MOVE_INIT: {
        if (m_IsOpen == 1) {
            break;
        }
        cVec ang(-80.0f * (PI / 180.0f), 0.0f, 0.0f);
        m_Sub.initMove1_ang(this, 0, 90, ang, 0.2f, 0.0f, 0);
        m_Sub.setVibration(5, 5, 2.0f, 0.5f, 2.0f);
        m_Sub2.initMove1_ang(this, 2, 90, ang, 0.2f, 0.0f, 0);
        m_Sub2.setVibration(5, 5, 2.0f, 0.5f, 2.0f);
        m_Timer = 7;
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case MOVE_WAIT:
        if (m_Timer < 0) {
            m_Rno1 = MOVE_TURN;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    case MOVE_TURN: {
        int isMove = m_Sub.move();
        int isMove2 = m_Sub2.move();
        if (!isMove && !isMove2) {
            m_IsOpen = 1;
            m_IsActive = 0;
            m_Timer = 15;
            m_Rno1 = MOVE_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    case MOVE_END:
        if (m_Timer < 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    }
}

void cOl1b::R0_close() {
    switch (m_Rno1) {
    case MOVE_INIT: {
        if (m_IsOpen == 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        cVec ang(80.0f * (PI / 180.0f), 0.0f, 0.0f);
        m_Sub.initMove1_ang(this, 0, 90, ang, 0.2f, 0.0f, 0);
        m_Sub.setVibration(5, 5, 2.0f, 0.5f, 2.0f);
        m_Sub2.initMove1_ang(this, 2, 90, ang, 0.2f, 0.0f, 0);
        m_Sub2.setVibration(5, 5, 2.0f, 0.5f, 2.0f);
        m_Timer = 7;
        m_Rno1 = MOVE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case MOVE_WAIT:
        if (m_Timer < 0) {
            m_Rno1 = MOVE_TURN;
            m_Rno2 = 0;
            m_Rno3 = 0;
            Snd.SeCall(SE_BLK_2, 0x1F, -1, -1, 0, 0);
        }
        m_Timer--;
        break;
    case MOVE_TURN: {
        int isMove = m_Sub.move();
        int isMove2 = m_Sub2.move();
        if (!isMove && !isMove2) {
            Snd.SeCall(SE_BLK_2, 0x20, -1, -1, 0, 0);
            m_IsOpen = 0;
            m_IsActive = 0;
            m_Timer = 15;
            m_Rno1 = MOVE_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    case MOVE_END:
        if (m_Timer < 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        m_Timer--;
        break;
    }
}

void cOl1b::R0_die() {
    dieCommon();
}

cVec *cOl1b::getLockOnPos() {
    m_LockOnPos = *getPos();
    m_LockOnPos.y += 4.1f;
    return &m_LockOnPos;
}

void cOl1b::setOpenFix() {
    if (field_0x602 != 1 && m_IsOpen == 0) {
        if (getParts(0)) {
            getParts(0)->m_Rot.set(-80.0f * (PI / 180.0f), 0.0f, 0.0f);
        }
        if (getParts(2)) {
            getParts(2)->m_Rot.set(-80.0f * (PI / 180.0f), 0.0f, 0.0f);
        }
        m_IsOpen = 1;
        m_IsActive = 0;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl1b::setClose() {
    if (m_IsOpen == 1) {
        m_IsActive = 1;
        m_Rno0 = R0_CLOSE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl1b::setCloseFix() {
    if (m_IsOpen == 1) {
        if (getParts(0)) {
            getParts(0)->m_Rot.set(80.0f * (PI / 180.0f), 0.0f, 0.0f);
        }
        if (getParts(2)) {
            getParts(2)->m_Rot.set(80.0f * (PI / 180.0f), 0.0f, 0.0f);
        }
        m_IsOpen = 0;
        m_IsActive = 0;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

u8 cOl1b::isOpen() {
    return m_IsOpen;
}

u8 cOl1b::isActive() {
    return m_IsActive;
}
