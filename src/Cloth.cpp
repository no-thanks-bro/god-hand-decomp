#include <new>
#include "Cloth.h"
#include "fpu.h"
#include "obb.h"

/* what all cloth is made of. GUESS: the names */
static int g_StepNum = 3;
static f32 g_SpringPower = 226.7f;
static f32 g_SpringDamping = 2.0f;
static f32 g_Gravity = -9.8f;
static f32 g_AirDrag = 0.15f;
static f32 g_ForceMax = 50.0f;

static inline int &StepNum() { return g_StepNum; }
static inline f32 &SpringPower() { return g_SpringPower; }
static inline f32 &SpringDamping() { return g_SpringDamping; }
static inline f32 &Gravity() { return g_Gravity; }
static inline f32 &AirDrag() { return g_AirDrag; }
static inline f32 &ForceMax() { return g_ForceMax; }

Cloth::Cloth(int divX, int divY, CLOTH_POINT *pPoint, CLOTH_SPRING *pSpring, int springNum) : m_PushNum(0), m_pPoint(0), m_pSpring(0) {
    m_DivX = divX;
    m_DivY = divY;
    m_SpringNum = springNum;
    m_pPoint = pPoint;
    m_pSpring = pSpring;
}

Cloth::~Cloth() {
    m_pSpring = 0;
    m_pPoint = 0;
}

void Cloth::init(u32 massSum, const CLOTH_POINT_DATA *pPoint, int pointNum, const CLOTH_SPRING_DATA *pSpring, int springNum, f32 mass) {
    mass /= massSum;
    for (int i = 0; i < pointNum; i++, pPoint++) {
        CLOTH_POINT &p = getPoint(pPoint->m_X, pPoint->m_Y);
        p.m_Mass = pPoint->m_Mass * mass;
        p.m_InvMass = 1.0f / p.m_Mass;
        if (pPoint->m_IsFix == 1) {
            p.m_IsFix = 1;
        } else {
            p.m_IsFix = 0;
        }
    }
    for (int y = 0; y <= m_DivY; y++) {
        for (int x = 0; x <= m_DivX; x++) {
            CLOTH_POINT &p = getPoint(x, y);
            p.m_InvMass = 1.0f / p.m_Mass;
            p.m_Speed.set(0.0f, 0.0f, 0.0f);
            p.m_Acc.set(0.0f, 0.0f, 0.0f);
            p.m_Force.set(0.0f, 0.0f, 0.0f);
        }
    }
    const CLOTH_SPRING_DATA *pData = pSpring;
    int no = 0;
    for (int i = 0; i < springNum; pData++, no++, i++) {
        m_pSpring[no].m_pPoint[0] = &getPoint(pData->m_X0, pData->m_Y0);
        m_pSpring[no].m_pPoint[1] = &getPoint(pData->m_X1, pData->m_Y1);
        m_pSpring[no].m_Power = SpringPower();
        m_pSpring[no].m_Damping = SpringDamping();
        m_pSpring[no].m_IsHit = pData->m_Type == SPRING_SLANT;
        m_pSpring[no].m_Length = (m_pSpring[no].m_pPoint[0]->m_Pos - m_pSpring[no].m_pPoint[1]->m_Pos).magnitude();
    }
}

void Cloth::move(f32 time) {
    f32 step = time / StepNum();
    for (int i = 0; i < StepNum(); i++) {
        calcForce();
        for (int y = 0; y <= m_DivY; y++) {
            for (int x = 0; x <= m_DivX; x++) {
                CLOTH_POINT &p = getPoint(x, y);
                if (p.m_IsFix != 1) {
                    cVec acc = p.m_Force * p.m_InvMass;
                    p.m_Acc = acc;
                    p.m_Speed += acc * step;
                    p.m_Pos += p.m_Speed * step;
                }
            }
        }
    }
}

void Cloth::calcForce() {
    CLOTH_POINT *p;
    for (int y = 0; y <= m_DivY; y++) {
        for (int x = 0; x <= m_DivX; x++) {
            getPoint(x, y).m_Force.set(0.0f, 0.0f, 0.0f);
        }
    }
    for (int y = 0; y <= m_DivY; y++) {
        for (int x = 0; x <= m_DivX; x++) {
            CLOTH_POINT &p = getPoint(x, y);
            if (p.m_IsFix != 1) {
                p.m_Force.y += Gravity() * p.m_Mass;
                cVec dir = getPoint(x, y).m_Speed.normalize();
                CLOTH_POINT &q = getPoint(x, y);
                cVec drag = dir * q.m_Speed.magnitudeSq() * AirDrag();
                q.m_Force -= drag;
            }
        }
    }
    CLOTH_SPRING *pSpring = m_pSpring;
    for (int i = 0; i < m_SpringNum; i++, pSpring++) {
        cVec diff = pSpring->m_pPoint[0]->m_Pos - pSpring->m_pPoint[1]->m_Pos;
        cVec speed = pSpring->m_pPoint[0]->m_Speed - pSpring->m_pPoint[1]->m_Speed;
        f32 length = diff.magnitude();
        cVec force = diff / length * -((length - pSpring->m_Length) * pSpring->m_Power + speed.dot(diff) / length * pSpring->m_Damping);
        cVec back(-force.x, -force.y, -force.z);
        if (!pSpring->m_pPoint[0]->m_IsFix) {
            pSpring->m_pPoint[0]->m_Force += force;
        }
        if (!pSpring->m_pPoint[1]->m_IsFix) {
            pSpring->m_pPoint[1]->m_Force += back;
        }
    }
    for (int y = 0; y <= m_DivY; y++) {
        for (int x = 0; x <= m_DivX; x++) {
            p = &getPoint(x, y);
            if (p->m_IsFix != 1) {
                if (p->m_Force.magnitudeSq() > ForceMax() * ForceMax()) {
                    p->m_Force *= ForceMax() / sqrtf(p->m_Force.magnitudeSq());
                }
            }
        }
    }
}

void Cloth::hitCapsule(const cVec &pos, f32 radius, f32 height) {
    if (m_PushNum >= PUSH_MAX) {
        return;
    }
    CLOTH_SPRING *pSpring = m_pSpring;
    for (int i = 0; i < m_SpringNum; i++, pSpring++) {
        if (pSpring->m_IsHit) {
            cVec own;
            cVec other;
            LineGetNearestPos(pSpring->m_pPoint[0]->m_Pos, pSpring->m_pPoint[1]->m_Pos, pos, pos + cVec(0.0f, height, 0.0f), own, other);
            cVec diff = own - other;
            f32 sq = diff.magnitudeSq();
            if (sq < radius * radius && m_PushNum + 1 < PUSH_MAX) {
                diff = diff.normalize() * (radius - sqrtf(sq));
                m_Push[m_PushNum].m_pPoint = pSpring->m_pPoint[0];
                m_Push[m_PushNum].m_Move = diff;
                m_PushNum++;
                m_Push[m_PushNum].m_pPoint = pSpring->m_pPoint[1];
                m_Push[m_PushNum].m_Move = diff;
                m_PushNum++;
            }
        }
    }
}

void Cloth::hitBall(const cVec &pos, f32 radius) {
    if (m_PushNum >= PUSH_MAX) {
        return;
    }
    CLOTH_SPRING *pSpring = m_pSpring;
    for (int i = 0; i < m_SpringNum; i++, pSpring++) {
        if (pSpring->m_IsHit && m_PushNum + 1 < PUSH_MAX) {
            cVec diff;
            if (LineSphere(pSpring->m_pPoint[0]->m_Pos, pSpring->m_pPoint[1]->m_Pos, pos, radius, &diff)) {
                diff -= pos;
                f32 length = sqrtf(diff.magnitudeSq());
                diff = diff.normalize();
                diff = diff * (radius - length);
                m_Push[m_PushNum].m_pPoint = pSpring->m_pPoint[0];
                m_Push[m_PushNum].m_Move = diff;
                m_PushNum++;
                m_Push[m_PushNum].m_pPoint = pSpring->m_pPoint[1];
                m_Push[m_PushNum].m_Move = diff;
                m_PushNum++;
            }
        }
    }
}

void Cloth::moveOut() {
    for (int i = 0; i < m_PushNum; i++) {
        CLOTH_PUSH &push = m_Push[i];
        push.m_pPoint->m_Pos += push.m_Move;
    }
    m_PushNum = 0;
}

void Cloth::AddWind(const cVec &pos, f32 range, const cVec &dir, f32 power) {
    f32 rangeSq = range * range;
    for (int y = 0; y <= m_DivY; y++) {
        for (int x = 0; x <= m_DivX; x++) {
            CLOTH_POINT &p = getPoint(x, y);
            if (!p.m_IsFix) {
                f32 sq = (p.m_Pos - pos).magnitudeSq();
                if (sq < rangeSq) {
                    f32 length = fpuSqrt(sq);
                    p.m_Speed += dir * power * capVu0Cos(length / range);
                }
            }
        }
    }
}
