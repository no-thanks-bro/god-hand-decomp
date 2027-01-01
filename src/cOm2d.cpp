#include <new>
#include "cOm2d.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cSnd.h"
#include "espSys.h"
#include "rnd.h"

/* the first joint of a group and the number of joints */
static const u8 PartsGroup[cOm2d::GROUP_NUM][2] = {
    { 10, 1 }, { 11, 1 }, { 0, 5 }, { 5, 5 }
};

/* the joint behind the last one of a group */
static inline int getGroupEnd(const int &group) { return PartsGroup[group][0] + PartsGroup[group][1]; }

cOm2d::cOm2d() {
    m_BrokenNum = 0;
}

cOm2d::~cOm2d() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOm2d::Initialize() {
    cOmBase::Initialize();

    cVec size(1.2f, 2.0f, 1.2f);
    {
        cVec box(size.x, size.y, size.z);
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake) {
            m_pDamageTake->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        }
    }
    initHp(1);
    setMeshDispFromLayer(GROUP_PART_0, true);
    setMeshDispFromLayer(GROUP_PART_1, true);
    setMeshDispFromLayer(GROUP_PART_0 | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_PART_1 | LAYER_PIECES, false);
    for (int i = GROUP_PART_0_PIECES; i < GROUP_NUM; i++) {
        for (int j = PartsGroup[i][0]; j < PartsGroup[i][0] + PartsGroup[i][1] && j < getPartsNum(); j++) {
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
    }
    return 1;
}

void cOm2d::Move() {
    if (moveBegin()) {
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOm2d::R0_wait,
            (OM_FUNC)&cOm2d::R0_damage,
            (OM_FUNC)&cOm2d::R0_break,
            (OM_FUNC)&cOm2d::R0_die
        };
        (this->*R0_func[m_Rno0])();
        for (int i = 0; i < PIECE_NUM; i++) {
            if (m_PartsNum == i) {
                break;
            }
            m_Piece[i].move();
        }
        fadeNearCamera(0);
        moveEnd();
    }
}

void cOm2d::R0_wait() {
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

void cOm2d::R0_damage() {
    switch (m_Rno1) {
    case 0: {
        cVec pos;
        pos = *getPos(); /* not used */
        m_Timer = 15;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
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

void cOm2d::R0_break() {
    switch (m_Rno1) {
    case BREAK_PART: {
        cVec pos;
        pos = *getPos();
        SetEffectPos(eEffDataType_Core, eEffId_CC, 0, pos, 1.0f, -1);
        Snd.SeCall(SE_BLK_2, 0, *this, 0, 0, 0, 0);
        if (m_BrokenNum == 0) {
            breakGroup(GROUP_PART_0, GROUP_PART_0_PIECES);
            g_EmManage.CreateItem(*m_pPos, OBJ_ID_NONE, 0);
            m_Hp = m_HpMax;
            m_BrokenNum++;
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        breakGroup(GROUP_PART_1, GROUP_PART_1_PIECES);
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
}

void cOm2d::R0_die() {
    dieCommon();
}

void cOm2d::startPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    getParts(no)->calcWorldMtx(m_ModelFlag);
    cVec s = speed;
    cVec r = rotSpeed;
    s.x += fRand1_1() * 0.2f;
    s.y += fRand0_1() * 0.2f;
    s.z += fRand1_1() * 0.2f;
    r.x += fRand1_1() * 0.1f;
    r.y += fRand1_1() * 0.1f;
    r.z += fRand1_1() * 0.1f;
    m_Piece[no].start(&getParts(no)->m_Mtx, s, r, -0.02f);
}

void cOm2d::breakGroup(u32 no, int group) {
    setMeshDispFromLayer(no, false);
    setMeshDispFromLayer(no | LAYER_PIECES, true);
    setMeshTransFromLayer(no, false);
    setMeshTransFromLayer(no | LAYER_PIECES, false);
    m_ModelFlag |= MODEL_CLIP_OFF;
    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.01f;
    for (int i = PartsGroup[group][0]; i < getGroupEnd(group) && m_PartsNum != i; i++) {
        startPiece(i, speed, rotSpeed);
    }
}
