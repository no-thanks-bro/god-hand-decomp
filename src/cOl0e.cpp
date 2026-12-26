#include <new>
#include "cOl0e.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cDamageUnit.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "espSys.h"
#include "math.h"
#include "mtx.h"
#include "rnd.h"

/* the first joint of a group and the number of joints */
static const u8 PartsGroup[cOl0e::GROUP_NUM][2] = {
    { 0, 1 }, { 1, 1 }, { 2, 7 }, { 9, 11 }
};

/* the joint behind the last one of a group */
static inline int getGroupEnd(const int &group) { return PartsGroup[group][0] + PartsGroup[group][1]; }

cOl0e::cOl0e() {
    m_BrokenFlag[0] = 0;
    m_pObjColl = 0;
}

cOl0e::~cOl0e() {
    for (int i = 0; i < FOOT_NUM; i++) {
        if (m_pDamageTake[i]) {
            g_DmgManage.ReleaseDamageTake(m_pDamageTake[i]);
            m_pDamageTake[i] = 0;
        }
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
    if (m_pObjColl) {
        g_CollScr.release(m_pObjColl);
        m_pObjColl = 0;
    }
}

int cOl0e::Initialize() {
    cOmBase::Initialize();

    cVec size(2.1f, 10.0f, 2.1f);
    {
        cVec box(2.1f, 2.5f, 2.1f);
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageGive = 0;
        m_pDamageTake[0] = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake[0]) {
            m_pDamageTake[0]->AddDamageCollBox(m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
            m_pDamageTake[0]->m_Flag |= 1;
        }
    }
    m_FootHp[0] = 200;
    {
        cVec box(size.x, size.y, size.z);
        box += 0.1f;
        cVec ofs(0.0f, size.y * 0.5f, 0.0f);
        cVec rot(0.0f, 0.0f, 0.0f);
        AK_HIT_INFO attr[6] = {
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x10 },
            { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x10 }
        };
        const cMatrix *mtx = &m_Mtx;
        m_pObjColl = g_CollScr.createBox(this, mtx, ofs, rot, box, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    }

    setMeshDispFromLayer(GROUP_FOOT, true);
    setMeshDispFromLayer(GROUP_PILLAR, true);
    setMeshDispFromLayer(GROUP_FOOT | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_PILLAR | LAYER_PIECES, false);
    calcParts();
    for (int i = GROUP_FOOT_PIECES; i < GROUP_NUM; i++) {
        for (int j = PartsGroup[i][0]; j < PartsGroup[i][0] + PartsGroup[i][1] && j < getPartsNum(); j++) {
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
    }
    bitOn(m_OmFlag, 7);
    bitOn(m_OmFlag, OM_FLAG_TARGET);
    bitOn(m_OmFlag, 10);
    m_IsFake = false;
    return 1;
}

void cOl0e::Move() {
    if (moveBegin()) {
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOl0e::R0_wait,
            (OM_FUNC)&cOl0e::R0_fake,
            (OM_FUNC)&cOl0e::R0_break,
            (OM_FUNC)&cOl0e::R0_die
        };
        (this->*R0_func[m_Rno0])();
        if (!m_IsFake) {
            fadeNearCamera(0);
        }
        for (int i = 0; i < PIECE_NUM; i++) {
            if (m_PartsNum == i) {
                break;
            }
            m_Piece[i].move();
        }
        moveEnd();
    }
}

void cOl0e::R0_wait() {
    for (int i = 0; i < FOOT_NUM; i++) {
        if (checkDamage(m_pDamageTake[i]) == 1) {
            int damage = m_pDamageTake[i]->m_Damage;
            m_FootHp[i] -= damage;
            if (m_FootHp[i] < 0) {
                m_Rno0 = R0_BREAK;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
                bitOn(m_OmStat, OM_STAT_BREAK);
                m_BreakFoot = i;
            } else {
                startShake();
            }
        }
    }
    setPickUpButton(2.5f);
    moveShake();
}

/* GUESS: the name; the game only shows the code */
static inline bool isBelow(const f32 &y, const f32 &ground) { return y < ground; }

void cOl0e::R0_fake() {
    f32 w; /* the new m_Color.w */
    f32 alpha = 1.0f; /* by the distance of the player */
    cVec dir = *Getplayer()->getPos() - *getPos();
    f32 dist = sqrtf(dir.magnitudeSq());
    if (dist > 15.0f) {
        alpha = 1.0f;
    } else if (dist > 5.0f) {
        alpha = (dist - 5.0f) / 10.0f;
    } else {
        alpha = 0.0f;
    }
    int time = (int)((1.0f - alpha) * 60.0f) + 1;
    if (m_Timer < time) {
        m_Timer = time;
    }
    switch (m_Rno1) {
    case FAKE_INIT:
        m_Rno1 = FAKE_SHOWN;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case FAKE_SHOWN:
        if (dist < 15.0f) {
            m_Rno1 = FAKE_FADE_OUT;
            m_Rno2 = 0;
            m_Rno3 = 0;
            m_Timer = 0;
        }
        break;
    case FAKE_FADE_OUT: {
        m_Timer++;
        w = 1.0f - m_Timer / 60.0f;
        if (w > alpha) {
            w = alpha;
        }
        m_Color.w = w;
        if (m_Timer > FADE_TIME) {
            m_Color.w = 0.0f;
            m_Rno1 = FAKE_HIDDEN;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    case FAKE_HIDDEN:
        m_Color.w = 0.0f;
        if (dist > 18.0f) {
            m_Rno1 = FAKE_FADE_IN;
            m_Rno2 = 0;
            m_Rno3 = 0;
            m_Timer = 0;
        }
        break;
    case FAKE_FADE_IN: {
        m_Timer++;
        w = m_Timer / 60.0f;
        if (w > alpha) {
            w = alpha;
        }
        m_Color.w = w;
        if (m_Timer > FADE_TIME) {
            m_Color.w = 1.0f;
            m_Rno1 = FAKE_SHOWN;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        if (dist < 15.0f) {
            m_Rno1 = FAKE_FADE_OUT;
            m_Rno2 = 0;
            m_Rno3 = 0;
            m_Timer = FADE_TIME - m_Timer;
        }
        break;
    }
    }
}

void cOl0e::R0_break() {
    switch (m_Rno1) {
    case BREAK_FOOT: {
        SetEffect(eEffDataType_1, eEffId_0B, this, 0, -1, (cObj *)0xFFFFFFFF);
        Snd.SeCall(SE_BLK_2, 0x2E, *this, 0, 0, 0, 0);
        m_GroundY = getPos()->y;
        switch (m_BreakFoot) {
        case 0:
            breakGroup(GROUP_FOOT, GROUP_FOOT_PIECES);
            break;
        }
        breakFoot(m_BreakFoot);
        int broken = 0;
        for (u32 i = 0; i < FOOT_NUM; i++) {
            if (bitCkTop(m_BrokenFlag, i)) {
                broken++;
            }
        }
        if (broken == 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            break;
        }
        breakCommon();
        if (m_pObjColl) {
            g_CollScr.release(m_pObjColl);
            m_pObjColl = 0;
        }
        {
            cVec speed(0.0f, 0.0f, 0.0f);
            cVec rotSpeed;
            if (irand() & 1) {
                rotSpeed.x = 0.04f;
            } else {
                rotSpeed.x = -0.04f;
            }
            rotSpeed.y = fRand1_1() * 0.01f;
            rotSpeed.z = fRand1_1() * 0.02f;
            for (u32 i = 0; i < FOOT_NUM; i++) {
                if (!bitCkTop(m_BrokenFlag, i)) {
                    bitOn(getParts(PartsGroup[GROUP_PILLAR_PIECES][0] + i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
                    bitOn(getParts(PartsGroup[GROUP_PILLAR_PIECES][0] + i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
                    m_Piece[PartsGroup[GROUP_PILLAR_PIECES][0] + i].start(&getParts(PartsGroup[GROUP_PILLAR_PIECES][0] + i)->m_Mtx, speed, rotSpeed, -0.02f);
                }
            }
            bitOn(getParts(PartsGroup[GROUP_PILLAR][0])->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(PartsGroup[GROUP_PILLAR][0])->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
            m_Piece[PartsGroup[GROUP_PILLAR][0]].start(&getParts(PartsGroup[GROUP_PILLAR][0])->m_Mtx, speed, rotSpeed, -0.016f);
        }
        if (m_BreakEffId) {
            cVec pos;
            SetEffectPos(m_BreakEffType, m_BreakEffId, 0, pos, 1.0f, -1);
        }
        Snd.SeCall(SE_BLK_2, 4, *this, 0, 0, 0, 0);
        m_BreakSpeed.set(0.0f, 12.0f, 0.0f);
        m_Timer = 33;
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollActive(true);
        }
        m_Rno1 = BREAK_FALL;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case BREAK_FALL: {
        m_Timer--;
        cVec pos = m_Piece[PartsGroup[GROUP_PILLAR][0]].m_Pos;
        if (isBelow(pos.y, m_GroundY)) {
            cVec speed = m_Piece[PartsGroup[GROUP_PILLAR][0]].m_Speed;
            cVec rotSpeed = m_Piece[PartsGroup[GROUP_PILLAR][0]].m_RotSpeed;
            speed.y *= -0.5f;
            if (rotSpeed.x > 0.0f) {
                rotSpeed.x = 0.06f;
            } else {
                rotSpeed.x = -0.06f;
            }
            m_Piece[PartsGroup[GROUP_PILLAR][0]].setSpeed(speed);
            m_Piece[PartsGroup[GROUP_PILLAR][0]].setRotSpeed(rotSpeed);
            m_Rno1 = BREAK_BOUNCE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
    case BREAK_BOUNCE:
        if (--m_Timer <= 0) {
            m_Rno1 = BREAK_PILLAR;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_PILLAR: {
        for (u32 i = 0; i < FOOT_NUM; i++) {
            if (!bitCkTop(m_BrokenFlag, i)) {
                switch (i) {
                case 0:
                    breakGroup(GROUP_FOOT, GROUP_FOOT_PIECES);
                    break;
                }
            }
        }
        cMatrix &pillar = getParts(PartsGroup[GROUP_PILLAR][0])->m_Mtx;
        for (u32 i = PartsGroup[GROUP_PILLAR_PIECES][0]; i < PartsGroup[GROUP_PILLAR_PIECES][0] + PartsGroup[GROUP_PILLAR_PIECES][1]; i++) {
            MtxMultiply(getParts(i)->m_Mtx, pillar, getParts(i)->m_LocalMtx);
        }
        breakGroup(GROUP_PILLAR, GROUP_PILLAR_PIECES);
        m_Timer = 25;
        m_Rno1 = BREAK_STAY;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
    case BREAK_STAY:
        if (--m_Timer <= 0) {
            m_Timer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
            if (m_pDamageGive) {
                m_pDamageGive->SetDamageCollActive(false);
            }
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

void cOl0e::R0_die() {
    dieCommon();
}

void cOl0e::startShake() {
    m_ShakeY = getRot()->y;
    m_ShakeTime = 6;
    Snd.SeCall(SE_BLK_2, 0x2D, *this, 0, 0, 0, 0);
    Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
}

void cOl0e::moveShake() {
    if (m_ShakeTime > 0) {
        if (--m_ShakeTime) {
            setPos(cVec(getPos()->x, m_ShakeY + fRand1_1() * (1.5f * 3.14159265f / 180.0f), getPos()->z));
        } else {
            setPos(cVec(getPos()->x, m_ShakeY, getPos()->z));
        }
    }
}

void cOl0e::startPiece(int no, const cVec &speed, const cVec &rotSpeed, int) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    getParts(no)->calcWorldMtx(m_ModelFlag);
    cVec s = speed;
    cVec r = rotSpeed;
    s.x += fRand1_1() * 0.05f;
    s.y += fRand0_1() * 0.05f;
    s.z += fRand1_1() * 0.05f;
    r.x += fRand1_1() * 0.08f;
    r.y += fRand1_1() * 0.08f;
    r.z += fRand1_1() * 0.08f;
    m_Piece[no].start(&getParts(no)->m_Mtx, s, r, -0.02f);
}

void cOl0e::breakFoot(u32 no) {
    if (m_pDamageTake[no]) {
        m_pDamageTake[no]->SetDamageCollActive(false);
    }
    bitOnTop(m_BrokenFlag, no);
}

void cOl0e::breakGroup(u32 no, int group) {
    bitOnTop(m_BrokenFlag, no);
    setMeshDispFromLayer(no, false);
    setMeshDispFromLayer(no | LAYER_PIECES, true);
    setMeshTransFromLayer(no, false);
    setMeshTransFromLayer(no | LAYER_PIECES, false);
    m_ModelFlag |= 0x10000;
    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.02f;
    for (int i = PartsGroup[group][0]; i < getGroupEnd(group) && m_PartsNum != i; i++) {
        startPiece(i, speed, rotSpeed, group);
    }
}

void cOl0e::setFake(bool on) {
    if (bitTest(m_OmStat, OM_STAT_NO_BREAK) == true) {
        return;
    }
    m_IsFake = on;
    if (on == true) {
        if (m_pDamageTake[0]) {
            m_pDamageTake[0]->SetDamageCollActive(false);
        }
        if (m_pObjColl) {
            bitOff(m_pObjColl->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
        }
        m_Rno0 = R0_FAKE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOff(m_OmFlag, OM_FLAG_TARGET);
    } else {
        if (m_pDamageTake[0]) {
            m_pDamageTake[0]->SetDamageCollActive(true);
        }
        if (m_pObjColl) {
            bitOn(m_pObjColl->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
        }
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmFlag, OM_FLAG_TARGET);
    }
    m_Color.w = 1.0f;
}
