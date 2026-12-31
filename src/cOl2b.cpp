#include <new>
#include "cOl2b.h"
#include "bit.h"
#include "cParts.h"
#include "cSnd.h"
#include "espSys.h"
#include "math.h"


/* the angles of the joints before it was used */
static const cVec InitAng[] = {
    cVec(RAD(-8.188f), RAD(53.016f), RAD(58.974f)),
    cVec(0.0f, RAD(78.495f), 0.0f),
    cVec(RAD(-9.673f), RAD(19.064f), RAD(-0.785f))
};
/* open */
static const cVec OpenAng[] = {
    cVec(RAD(-13.348f), RAD(47.348f), RAD(34.053f)),
    cVec(0.0f, RAD(49.2f), 0.0f),
    cVec(RAD(-20.348f), RAD(25.265f), RAD(-19.045f))
};
/* closed */
static const cVec CloseAng[] = {
    cVec(RAD(-3.072f), RAD(61.608f), RAD(43.86f)),
    cVec(0.0f, RAD(122.4f), 0.0f),
    cVec(RAD(-1.075f), RAD(6.97f), RAD(-0.528f))
};

static void (cOl2b::*R0_func[])() = {
    &cOl2b::R0_wait,
    &cOl2b::R0_open,
    &cOl2b::R0_close,
    &cOl2b::R0_init,
    &cOl2b::R0_die
};

cOl2b::cOl2b() {
}

cOl2b::~cOl2b() {
}

int cOl2b::Initialize() {
    cOmBase::Initialize();
    m_IsFire = 0;
    m_IsActive = 0;
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    m_ModelFlag |= 0x10000;
    m_State = STATE_CLOSE;
    setOpenFix();
    return 1;
}

void cOl2b::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOl2b::R0_wait() {
}

void cOl2b::R0_die() {
    dieCommon();
}

void cOl2b::R0_open() {
    switch (m_Rno1) {
    case 0: {
        if (m_State == STATE_OPEN) {
            break;
        }
        for (int i = 0; i < JOINT_NUM; i++) {
            cParts *pParts = getParts(i);
            if (pParts) {
                cVec ang = OpenAng[i] - pParts->m_Rot;
                m_Sub[i].initMove1_ang(this, i, 60, ang, 0.1f, 0.1f, 0);
            }
        }
        cParts *pParts = getParts(1);
        Snd.SeCall(SE_BLK_2, 0xDF, *this, 0, pParts, 0, 0);
        m_IsActive = 1;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case 1: {
        int isMove = 0;
        for (int i = 0; i < JOINT_NUM; i++) {
            if (m_Sub[i].move()) {
                isMove = 1;
            }
        }
        if (!isMove) {
            m_State = STATE_OPEN;
            m_IsActive = 0;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    }
}

void cOl2b::R0_close() {
    switch (m_Rno1) {
    case 0: {
        if (m_State == STATE_CLOSE) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        for (int i = 0; i < JOINT_NUM; i++) {
            cParts *pParts = getParts(i);
            if (pParts) {
                cVec ang = CloseAng[i] - pParts->m_Rot;
                m_Sub[i].initMove1_ang(this, i, 60, ang, 0.1f, 0.1f, 0);
            }
        }
        cParts *pParts = getParts(1);
        Snd.SeCall(SE_BLK_2, 0xDF, *this, 0, pParts, 0, 0);
        m_IsActive = 1;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case 1: {
        int isMove = 0;
        for (int i = 0; i < JOINT_NUM; i++) {
            if (m_Sub[i].move()) {
                isMove = 1;
            }
        }
        if (!isMove) {
            m_State = STATE_CLOSE;
            m_IsActive = 0;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    }
}

void cOl2b::R0_init() {
    switch (m_Rno1) {
    case 0: {
        if (m_State == STATE_INIT) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        for (int i = 0; i < JOINT_NUM; i++) {
            cParts *pParts = getParts(i);
            if (pParts) {
                cVec ang = InitAng[i] - pParts->m_Rot;
                m_Sub[i].initMove1_ang(this, i, 60, ang, 0.1f, 0.1f, 0);
            }
        }
        cParts *pParts = getParts(1);
        Snd.SeCall(SE_BLK_2, 0xDF, *this, 0, pParts, 0, 0);
        m_IsActive = 1;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case 1: {
        int isMove = 0;
        for (int i = 0; i < JOINT_NUM; i++) {
            if (m_Sub[i].move()) {
                isMove = 1;
            }
        }
        if (!isMove) {
            m_State = STATE_INIT;
            m_IsActive = 0;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    }
}

void cOl2b::setOpen() {
    if (m_State != STATE_OPEN) {
        m_Rno0 = R0_OPEN;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl2b::setClose() {
    if (m_State != STATE_CLOSE) {
        m_Rno0 = R0_CLOSE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl2b::setInit() {
    if (m_State != STATE_INIT) {
        m_Rno0 = R0_INIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl2b::setOpenFix() {
    if (m_State != STATE_OPEN) {
        for (int i = 0; i < JOINT_NUM; i++) {
            cParts *pParts = getParts(i);
            if (pParts) {
                pParts->m_Rot = OpenAng[i];
            }
        }
        m_State = STATE_OPEN;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl2b::setCloseFix() {
    if (m_State != STATE_CLOSE) {
        for (int i = 0; i < JOINT_NUM; i++) {
            cParts *pParts = getParts(i);
            if (pParts) {
                pParts->m_Rot = CloseAng[i];
            }
        }
        m_State = STATE_CLOSE;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl2b::setInitFix() {
    if (m_State != STATE_INIT) {
        for (int i = 0; i < JOINT_NUM; i++) {
            cParts *pParts = getParts(i);
            if (pParts) {
                pParts->m_Rot = InitAng[i];
            }
        }
        m_State = STATE_INIT;
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOl2b::setFire() {
    if (!m_IsFire) {
        SetEffect(eEffDataType_1, eEffId_3, this, 0, -1, (cObj *)-1);
        cParts *pParts = getParts(2);
        Snd.SeCall(SE_BLK_2, 0xDD, *this, 0, pParts, 0, 0);
        m_IsFire = 1;
    }
}

void cOl2b::clearFire() {
    if (m_IsFire) {
        KillEffect(eEffDataType_1, eEffId_3, eEspEraseMode_2);
        m_IsFire = 0;
    }
}

int cOl2b::getState() {
    return m_State;
}

int cOl2b::isActive() {
    return m_IsActive;
}
