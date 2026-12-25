#include <new>
#include "cOm10.h"
#include "cDamageUnit.h"
#include "cCollisionScroll.h"
#include "cSnd.h"
#include "espSys.h"
#include "pl00.h"
#include "rnd.h"

cOm10::cOm10() {
}

cOm10::~cOm10() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOm10::Initialize() {
    cOmBase::Initialize();

    cVec size(0.872f, 1.34f, 0.872f);
    {
        cVec box(size.x, size.y, size.z);
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_3, this);
        if (m_pDamageGive) {
            pl00 *pl = (pl00 *)Getplayer();
            m_pDamageGive->AddDamageCollSphere(m_Mtx, cVec(0.0f, 0.0f, 0.0f), 2.5f);
            m_pDamageGive->field_0x46 = 0x52;
            m_pDamageGive->m_Damage = (int)(pl->m_AttackRate * 80.0f);
            m_pDamageGive->SetDamageCollActive(false);
        }
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollCylinder(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box.y, box.x * 0.5f);
        }
    }
    initHp(this, 50);
    field_0x65c = 0;
    setMeshDispFromLayer(LAYER_WHOLE, true);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    return 1;
}

void cOm10::Move() {
    if (moveBegin()) {
        if (!bitTest(m_OmStat, OM_STAT_THROW)) {
            OM_FUNC R0_func[] = {
                (OM_FUNC)&cOm10::R0_wait,
                (OM_FUNC)&cOm10::R0_damage,
                (OM_FUNC)&cOm10::R0_break,
                (OM_FUNC)&cOm10::R0_die
            };
            (this->*R0_func[m_Rno0])();
            if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
                fadeNearCamera(0);
            }
            moveEnd();
        } else {
            cOmThrow::Move();
        }
    }
}

void cOm10::R0_wait() {
    if (checkDamage(m_pDamageTake) == 1) {
        m_Rno0 = R0_DAMAGE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
}

void cOm10::R0_damage() {
    switch (m_Rno1) {
    case 0:
        Snd.SeCall(SE_BLK_2, 7, *this, 0, 0, 0, 0);
        m_Speed = m_BreakSpeed;
        m_Speed = m_Speed.normalize();
        m_Speed *= 0.04f;
        m_Speed.x += fRand1_1() * 0.01f;
        m_Speed.z += fRand1_1() * 0.01f;
        m_RotSpeed.x = 1.5f * PI / 180.0f;
        m_Timer = 2;
        m_SwingNum = 0;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case 1:
        m_Rot.x = Adjust_theta(m_Rot.x + m_RotSpeed.x);
        m_RotSpeed.x *= 0.9f;
        if (--m_Timer <= 0) {
            if (m_SwingNum < 2) {
                m_SwingNum++;
                m_RotSpeed.x = -m_RotSpeed.x;
                m_Timer = 2;
                m_Rno1 = 1;
                m_Rno2 = 0;
                m_Rno3 = 0;
            } else {
                m_Rot.x = 0.0f;
                m_Rot.z = 0.0f;
                m_Rno0 = R0_WAIT;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        }
        break;
    }
}

void cOm10::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        cVec pos;
        pos = *getPos();
        SetEffectPos(eEffDataType_0, eEffId_12, 0, pos, 1.0f, -1);
        Snd.SeCall(SE_BLK_0, 2, *this, 0, 0, 0, 0);
        setAllPiece();
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollFlashActive(true, 2);
        }
        breakCommon();
        m_Timer = 45;
        m_Rno1 = BREAK_START;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
    case BREAK_START:
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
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
    case BREAK_SLIDE:
        *m_pPos += m_Speed;
        m_Speed *= 0.9f;
        if (--m_Timer <= 0) {
            m_Hp = m_HpMax;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }

    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move(-1000.0f);
    }
}

void cOm10::R0_die() {
    dieCommon();
}

void cOm10::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);

    cVec spd = speed;
    cVec rot = rotSpeed;
    spd.x += fRand1_1() * 0.3f;
    spd.y += fRand0_1() * 0.6f;
    spd.z += fRand1_1() * 0.3f;
    rot.x += fRand1_1() * 0.1f;
    rot.y += fRand1_1() * 0.1f;
    rot.z += fRand1_1() * 0.1f;

    m_Piece[no].start(&getParts(no)->m_Mtx, spd, rot, -0.02f);
}

void cOm10::setAllPiece() {
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    setMeshDispFromLayer(LAYER_WHOLE, false);
    setMeshDispFromLayer(LAYER_BROKEN, true);
    setMeshTransFromLayer(LAYER_WHOLE, false);
    setMeshTransFromLayer(LAYER_BROKEN, false);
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

void cOm10::setCarry() {
    bitOff(m_OmStat, OM_STAT_CARRY);
    bitOn(m_OmStat, OM_STAT_THROW);
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    g_CollScr.SetCollEnable(m_ScrName, false);
    cOmThrow::Initialize();
}

void cOm10::setBreak() {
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
