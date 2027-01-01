#include <new>
#include "cOmb3.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cSnd.h"
#include "range.h"
#include "rnd.h"

static void (cOmb3::*R0_tbl[])() = {
    &cOmb3::R0_wait,
    &cOmb3::R0_shake,
    &cOmb3::R0_spin,
    &cOmb3::R0_break,
    &cOmb3::R0_die
};

cOmb3::cOmb3()
    : m_Flag(0) {
    m_pObjColl = 0;
    m_pDamageTake = 0;
    m_pDamageGive[0] = 0;
    m_pDamageGive[1] = 0;
    m_SeId = 0;
}

cOmb3::~cOmb3() {
    releaseColl();
}

int cOmb3::Initialize() {
    cOmBase::Initialize();

    cVec size(0.8f, 2.2f, 0.8f);
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
    if (m_pDamageTake) {
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageTake->AddDamageCollCylinder(getParts(0)->m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), size.y, size.x * 0.7f);
        m_pDamageTake->SetDamageCollActive(true);
    }
    initHp(75);
    m_pDamageGive[0] = g_DmgManage.CreateDamageGive(DMG_KIND_ENEMY, this);
    if (m_pDamageGive[0]) {
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageGive[0]->AddDamageCollCylinder(getParts(0)->m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), size.y, size.x * 1.8f);
        m_pDamageGive[0]->setDamageNo(DAMAGE_NO_PL_DOWN);
        m_pDamageGive[0]->m_Damage = 20;
        m_pDamageGive[0]->SetDamageCollActive(false);
        m_pDamageGive[0]->setHandOn(0, 0xF0);
    }
    m_pDamageGive[1] = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    if (m_pDamageGive[1]) {
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageGive[1]->AddDamageCollCylinder(getParts(0)->m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), size.y, size.x * 1.8f);
        m_pDamageGive[1]->setDamageNo(DAMAGE_NO_OBJ);
        m_pDamageGive[1]->m_Damage = 20;
        m_pDamageGive[1]->SetDamageCollActive(false);
        m_pDamageGive[1]->setHandOn(0, 0xF0);
    }
    {
        cVec ofs(0.0f, size.y * 0.5f, 0.0f);
        cVec rot(0.0f, 0.0f, 0.0f);
        AK_HIT_INFO attr[6] = {
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR, AK_HIT_INFO::FLAG_OBJECT | AK_HIT_INFO::FLAG_PATH },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING, AK_HIT_INFO::FLAG_OBJECT | AK_HIT_INFO::FLAG_PATH },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT | AK_HIT_INFO::FLAG_PATH },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT | AK_HIT_INFO::FLAG_PATH },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT | AK_HIT_INFO::FLAG_PATH },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, AK_HIT_INFO::FLAG_OBJECT | AK_HIT_INFO::FLAG_PATH }
        };
        const cMatrix *mtx = &getParts(0)->m_Mtx;
        m_pObjColl = g_CollScr.createBox(this, mtx, ofs, rot, size, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    }

    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    bitOn(m_OmFlag, OM_FLAG_TARGET);
    m_pPoint = 0;
    m_PointNum = 0;
    m_NextPoint = 0;
    m_Speed = 0.0f;
    m_SpeedMax = 0.06666667f;
    m_SpeedUp = 0.0044444446f;
    m_SpeedDown = 0.0044444446f;
    m_Spin = 0.0f;
    m_SpinMax = PI / 5.0f;
    m_SpinUp = 0.0418879f;
    m_SpinDown = 0.0418879f;
    m_WaitTime = 0.0f;
    m_WaitTimeMax = 90.0f;
    m_SpinTime = 0.0f;
    m_SpinTimeMin = 150.0f;
    m_Rno0 = R0_WAIT;
    m_Rno1 = 0;
    m_Rno2 = 0;
    bitOn(m_Flag, FLAG_2);
    m_SeId = 0;
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_1, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    return 1;
}

void cOmb3::Move() {
    if (moveBegin()) {
        if (checkDamage(m_pDamageTake)) {
            if (m_Hp <= 0) {
                Snd.SeCall(SE_BLK_ROOM, 137, *this, 0, 0, 0, 0);
                m_Rno0 = R0_BREAK;
                m_Rno1 = 0;
                bitOn(m_OmStat, OM_STAT_BREAK);
            } else {
                Snd.SeCall(SE_BLK_ROOM, 142, *this, 0, 0, 0, 0);
            }
            startHit();
        }
        (this->*R0_tbl[m_Rno0])();
        moveSpin();
        moveHit();
        switch (m_Rno0) {
        case R0_WAIT:
            if (m_Lean > 0.0f) {
                if (getParts(PARTS_ARM_L)) {
                    getParts(PARTS_ARM_L)->m_pLocalPos->x = m_Lean;
                }
                if (getParts(PARTS_ARM_R)) {
                    getParts(PARTS_ARM_R)->m_pLocalPos->x = -m_Lean;
                }
            }
            break;
        case R0_SHAKE:
            if (m_Lean > 0.0f) {
                m_Lean -= 0.05f;
                if (m_Lean < 0.0f) {
                    m_Lean = 0.0f;
                }
                if (getParts(PARTS_ARM_L)) {
                    getParts(PARTS_ARM_L)->m_pLocalPos->x = m_Lean;
                }
                if (getParts(PARTS_ARM_R)) {
                    getParts(PARTS_ARM_R)->m_pLocalPos->x = -m_Lean;
                }
            }
            break;
        default:
            m_Lean = 0.0f;
            break;
        }
        cVec hit;
        if (ChkCollScrGround(*this, 10.0f, &hit, 0, 0)) {
            m_pPos->y = hit.y;
        }
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOmb3::R0_wait() {
    switch (m_Rno1) {
    case WAIT_INIT:
        m_WaitTime = m_WaitTimeMax;
        m_Rno1 = WAIT_TIME;
    case WAIT_TIME:
        if (m_WaitTime <= 0.0f) {
            m_Rno0 = R0_SHAKE;
            m_Rno1 = 0;
        } else {
            m_WaitTime -= g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
        }
        break;
    }
}

void cOmb3::R0_shake() {
    switch (m_Rno1) {
    case SHAKE_INIT:
        m_ShakeTime = 30;
        m_ShakeAng = m_Rot.y;
        m_Rno1 = SHAKE_MOVE;
    case SHAKE_MOVE:
        if (m_ShakeTime) {
            m_Rot.y = m_ShakeAng + (f32)(u32)(m_ShakeTime & 1) * (PI / 45.0f);
            m_ShakeTime--;
        } else {
            m_Rno1 = SHAKE_END;
        }
        break;
    case SHAKE_END:
        m_Rot.y = m_ShakeAng;
        m_Rno0 = R0_SPIN;
        m_Rno1 = 0;
        break;
    }
}

void cOmb3::R0_spin() {
    switch (m_Rno1) {
    case SPIN_INIT: {
        m_Speed = 0.0f;
        m_SpinTime = m_SpinTimeMin + limitInt(Rnd(), 0, 6) * 10;
        m_Rno1 = SPIN_START;
        m_Rno2 = SPEED_UP;
        m_SeId = Snd.SeCall(SE_BLK_ROOM, 171, *this, 0, 0, 0, 0);
    }
    case SPIN_START:
        m_Speed += m_SpeedUp * g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
        if (m_Speed >= m_SpeedMax) {
            getParts(PARTS_CORE)->m_Scale.x += g_EmManage.GetSpeedRate() * 0.1f * Sys.m_SpeedRate;
            if (getParts(PARTS_CORE)->m_Scale.x > 1.0f) {
                getParts(PARTS_CORE)->m_Scale.x = 1.0f;
                if (m_pDamageGive[0]) {
                    m_pDamageGive[0]->SetDamageCollActive(true);
                }
                if (m_pDamageGive[1]) {
                    m_pDamageGive[1]->SetDamageCollActive(true);
                }
                m_Rno1 = SPIN_LOOP;
            }
            m_Speed = m_SpeedMax;
        }
        break;
    case SPIN_LOOP:
        if (m_SpinTime <= 0.0f) {
            m_Rno1 = SPIN_STOP;
            m_Rno2 = SPEED_DOWN;
        } else {
            m_SpinTime -= g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
        }
        break;
    case SPIN_STOP:
        getParts(PARTS_CORE)->m_Scale.x -= 0.1f;
        if (getParts(PARTS_CORE)->m_Scale.x < 0.2f) {
            getParts(PARTS_CORE)->m_Scale.x = 0.2f;
            if (m_pDamageGive[0]) {
                m_pDamageGive[0]->SetDamageCollActive(false);
            }
            if (m_pDamageGive[1]) {
                m_pDamageGive[1]->SetDamageCollActive(false);
            }
        }
        m_Speed -= m_SpeedDown;
        if (m_Speed <= 0.0f) {
            Snd.SeStop((eSndId)m_SeId);
            m_SeId = 0;
            m_Speed = 0.0f;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = SPEED_INIT;
        }
        break;
    }
    moveToPoint();
}

void cOmb3::moveSpin() {
    switch (m_Rno2) {
    case SPEED_INIT:
        m_Spin = 0.0f;
        m_Rno2 = SPEED_NONE;
        break;
    case SPEED_NONE:
        break;
    case SPEED_UP:
        m_Spin += m_SpinUp * g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
        if (m_Spin >= m_SpinMax) {
            m_Spin = m_SpinMax;
        }
        break;
    case SPEED_DOWN:
        m_Spin -= m_SpinDown * g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
        if (m_Spin <= 0.0f) {
            m_Spin = 0.0f;
        }
        break;
    }
    getParts(0)->m_Rot.y += m_Spin * g_EmManage.GetSpeedRate() * Sys.m_SpeedRate;
}

void cOmb3::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT:
        if (m_pDamageTake) {
            m_pDamageTake->SetDamageCollActive(false);
        }
        if (m_pDamageGive[0]) {
            m_pDamageGive[0]->SetDamageCollActive(false);
        }
        if (m_pDamageGive[1]) {
            m_pDamageGive[1]->SetDamageCollActive(false);
        }
        Snd.SeStop((eSndId)m_SeId);
        m_SeId = 0;
        setAllPiece();
        breakCommon();
        m_Timer = 30;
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
        setRno(this, R0_DIE, 0, 0, 0);
        break;
    }

    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move();
    }
}

void cOmb3::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);

    cVec spd = speed;
    cVec rot = rotSpeed;
    spd.x += fRand1_1() * 0.2f;
    spd.y += fRand0_1() * 0.2f;
    spd.z += fRand1_1() * 0.2f;
    rot.x += fRand1_1() * 0.1f;
    rot.y += fRand1_1() * 0.1f;
    rot.z += fRand1_1() * 0.1f;

    m_Piece[no].start(&getParts(no)->m_Mtx, spd, rot, -0.02f);
}

void cOmb3::setAllPiece() {
    setMeshDispFromLayer(LAYER_WHOLE, false);
    setMeshDispFromLayer(LAYER_1, false);
    setMeshDispFromLayer(LAYER_BROKEN, true);
    setMeshTransFromLayer(LAYER_WHOLE, false);
    setMeshTransFromLayer(LAYER_1, false);
    setMeshTransFromLayer(LAYER_BROKEN, false);
    m_ModelFlag |= MODEL_CLIP_OFF;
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
    releaseColl();
}

void cOmb3::R0_die() {
    dieCommon();
}

void cOmb3::SetPointTbl(cVec *pPoint, u16 num) {
    m_pPoint = pPoint;
    m_PointNum = num;
}

void cOmb3::SetNextPoint(u16 no) {
    if (no < m_PointNum) {
        m_NextPoint = no;
    }
}

int cOmb3::moveToPoint() {
    if (!m_pPoint) {
        return 0;
    }
    cVec dir;
    dir = (m_pPoint[m_NextPoint] - *m_pPos).normalize();
    *m_pPos += dir * (m_Speed * g_EmManage.GetSpeedRate() * Sys.m_SpeedRate);
    f32 x = m_pPoint[m_NextPoint].x - m_pPos->x;
    f32 z = m_pPoint[m_NextPoint].z - m_pPos->z;
    if (x * x + z * z <= m_SpeedMax * m_SpeedMax * 1.5f) {
        *m_pPos = m_pPoint[m_NextPoint];
        if (bitTest(m_Flag, FLAG_TO_AND_FRO)) {
            if (bitTest(m_Flag, FLAG_BACK)) {
                if (m_NextPoint == 0) {
                    m_NextPoint++;
                    bitOff(m_Flag, FLAG_BACK);
                } else {
                    m_NextPoint--;
                }
            } else {
                if (m_NextPoint == m_PointNum - 1) {
                    m_NextPoint = m_PointNum - 2;
                    bitOn(m_Flag, FLAG_BACK);
                } else {
                    m_NextPoint++;
                }
            }
        } else {
            if (bitTest(m_Flag, FLAG_BACK)) {
                if (m_NextPoint) {
                    m_NextPoint--;
                }
            } else {
                if (m_NextPoint < m_PointNum - 1) {
                    m_NextPoint++;
                }
            }
        }
        return 1;
    }
    return 0;
}

void cOmb3::startHit() {
    Snd.SeCall(SE_BLK_CORE, SE_NO_HIT, *this, 0, 0, 0, 0);
    setMeshColorFromLayer(LAYER_WHOLE, 1.0f, 0.0f, 0.0f);
    m_HitTime = 4;
    if (m_Rno0 == R0_WAIT) {
        m_Lean += 0.04f;
        if (m_Lean >= 0.3f) {
            m_Lean = 0.3f;
        }
    }
    bitOn(m_Flag, FLAG_HIT);
}

void cOmb3::moveHit() {
    if (bitTest(m_Flag, FLAG_HIT)) {
        if (m_HitTime == 0) {
            setMeshColorFromLayer(LAYER_WHOLE, 1.0f, 1.0f, 1.0f);
            bitOff(m_Flag, FLAG_HIT);
        } else {
            f32 ang = PI / 30.0f;
            if (m_HitTime % 2 != 0) {
                ang = -ang;
            }
            getParts(0)->m_Rot.y += ang;
            m_HitTime--;
        }
    }
}

void cOmb3::releaseColl() {
    if (m_pObjColl) {
        g_CollScr.release(m_pObjColl);
        m_pObjColl = 0;
    }
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive[0]) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive[0]);
        m_pDamageGive[0] = 0;
    }
    if (m_pDamageGive[1]) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive[1]);
        m_pDamageGive[1] = 0;
    }
}
