#include <new>
#include "cOl2c.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "espSys.h"
#include "rnd.h"
#include "include_asm.h"

static void (cOl2c::*Rno0_func[])() = {
    &cOl2c::R0_wait,
    &cOl2c::R0_open,
    &cOl2c::R0_end,
    &cOl2c::R0_die
};

static void (cOl2c::*Rno1_func[])() = {
    &cOl2c::R1_wait
};

cOl2c::cOl2c() {
}

cOl2c::~cOl2c() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

INCLUDE_ASM(Initialize__5cOl2c);

/* The layers 2 to 4 show the damage, 5 the open object; the colour goes from blue over green to red. */
void cOl2c::updateMesh() {
    f32 rate = (f32)m_Hp / m_HpMax;

    if (m_Hp > 0) {
        if (rate > 0.66f) {
            setMeshDispFromLayer(2, true);
            setMeshDispFromLayer(3, false);
            setMeshDispFromLayer(4, false);
            setMeshDispFromLayer(5, false);
        } else if (rate > 0.33f) {
            setMeshDispFromLayer(2, false);
            setMeshDispFromLayer(3, true);
            setMeshDispFromLayer(4, false);
            setMeshDispFromLayer(5, false);
        } else {
            setMeshDispFromLayer(2, false);
            setMeshDispFromLayer(3, false);
            setMeshDispFromLayer(4, true);
            setMeshDispFromLayer(5, false);
        }
    } else {
        setMeshDispFromLayer(2, false);
        setMeshDispFromLayer(3, false);
        setMeshDispFromLayer(4, false);
        setMeshDispFromLayer(5, true);
        setMeshColorFromLayer(5, 0.8f, 0.2f, 0.2f);
    }

    f32 colorRate = (f32)m_Hp / m_HpMax;
    if (colorRate >= 0.7f) {
        f32 r = 0.2f;
        colorRate = (1.0f - colorRate) / 0.3f;
        f32 g = colorRate * 0.8f + 0.2f;
        f32 b = 1.0f - g;
        setMeshColorFromLayer(2, r, g, b);
        setMeshColorFromLayer(3, r, g, b);
        setMeshColorFromLayer(4, r, g, b);
    } else {
        f32 b = 0.2f;
        colorRate = (0.7f - colorRate) / 0.7f;
        f32 r = colorRate * 0.8f + 0.2f;
        f32 g = 1.0f - r;
        setMeshColorFromLayer(2, r, g, b);
        setMeshColorFromLayer(3, r, g, b);
        setMeshColorFromLayer(4, r, g, b);
    }
}

void cOl2c::Move() {
    if (moveBegin()) {
        (this->*Rno0_func[m_Rno0])();
        moveShake();
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOl2c::moveShake() {
    if (m_ShakeTimer > 0) {
        if (--m_ShakeTimer != 0) {
            m_pPos->y = m_ShakePosY + fRand1_1() * 0.015f;
        } else {
            m_pPos->y = m_ShakePosY;
        }
    }
}

void cOl2c::R0_wait() {
    (this->*Rno1_func[m_Rno1])();

    if (--m_HealTimer <= 0) {
        m_HealTimer = 4;
        setHp(m_Hp + 1);
    }
    if (m_pDamageTake && bitTest(m_pDamageTake->m_TakeFlag, 0)) {
        int hp = m_Hp;
        hp -= m_pDamageTake->m_Damage;
        m_MutekiTime = 3.0f;
        setHp(hp);
        if (m_Hp <= 0) {
            m_Rno0 = 1;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        } else {
            m_ShakeTimer = 8;
            m_ShakePosY = m_pPos->y;
        }
        Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
    }
    updateMesh();
}

void cOl2c::R1_wait() {
}

INCLUDE_ASM(R0_open__5cOl2c);

void cOl2c::R0_end() {
}

void cOl2c::R0_die() {
    dieCommon();
}

u8 cOl2c::isFireStart() {
    return m_IsFireStart;
}

u8 cOl2c::isFire() {
    return m_IsFire;
}
