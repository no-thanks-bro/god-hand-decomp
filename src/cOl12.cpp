#include <new>
#include "cOl12.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "espSys.h"
#include "rnd.h"

/* the first joint of a group and the number of joints */
static const u8 PartsGroup[cOl12::GROUP_NUM][2] = {
    { 0, 1 }, { 1, 1 }, { 2, 1 }, { 3, 5 }, { 8, 5 }, { 13, 6 }
};

/* the joint behind the last one of a group */
static inline int getGroupEnd(const int &group) { return PartsGroup[group][0] + PartsGroup[group][1]; }

cOl12::cOl12() {
    m_BrokenFlag[0] = 0;
}

cOl12::~cOl12() {
    for (int i = 0; i < POST_NUM; i++) {
        if (m_pDamageTake[i]) {
            g_DmgManage.ReleaseDamageTake(m_pDamageTake[i]);
            m_pDamageTake[i] = 0;
        }
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOl12::Initialize() {
    cOmBase::Initialize();

    {
        cVec boardSize(7.5f, 0.4f, 2.0f);
        cVec boardOfs(0.0f, -0.2f, 0.0f);
        m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_2, this);
        if (m_pDamageGive) {
            m_pDamageGive->AddDamageCollBox(getParts(PartsGroup[GROUP_BOARD][0])->m_Mtx, boardOfs, cVec(0.0f, 0.0f, 0.0f), boardSize);
            m_pDamageGive->m_DamageNo = DAMAGE_NO_FALLING;
            m_pDamageGive->m_Damage = 10;
            m_pDamageGive->SetDamageCollActive(false);
        }

        cVec postSize(0.3f, 3.0f, 0.3f);
        cVec postOfs0(0.0f, 0.0f, 0.0f);
        cVec postOfs1(0.0f, 0.0f, 0.0f);
        m_pDamageTake[0] = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        m_pDamageTake[1] = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake[0]) {
            m_pDamageTake[0]->AddDamageCollBox(getParts(PartsGroup[GROUP_POST_0][0])->m_Mtx, postOfs0, cVec(0.0f, 0.0f, 0.0f), postSize);
            m_pDamageTake[0]->m_Flag |= 1;
        }
        if (m_pDamageTake[1]) {
            m_pDamageTake[1]->AddDamageCollBox(getParts(PartsGroup[GROUP_POST_1][0])->m_Mtx, postOfs1, cVec(0.0f, 0.0f, 0.0f), postSize);
            m_pDamageTake[1]->m_Flag |= 1;
        }
    }
    m_PostHp[1] = m_PostHp[0] = 1;

    setMeshDispFromLayer(GROUP_POST_0, true);
    setMeshDispFromLayer(GROUP_POST_1, true);
    setMeshDispFromLayer(GROUP_BOARD, true);
    setMeshDispFromLayer(GROUP_POST_0 | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_POST_1 | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_BOARD | LAYER_PIECES, false);
    calcParts();
    for (int i = GROUP_POST_0_PIECES; i < GROUP_NUM; i++) {
        for (int j = PartsGroup[i][0]; j < PartsGroup[i][0] + PartsGroup[i][1] && j < getPartsNum(); j++) {
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
    }
    return 1;
}

void cOl12::Move() {
    if (moveBegin()) {
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOl12::R0_wait,
            (OM_FUNC)&cOl12::R0_damage,
            (OM_FUNC)&cOl12::R0_break,
            (OM_FUNC)&cOl12::R0_die
        };
        (this->*R0_func[m_Rno0])();
        for (int i = 0; i < PIECE_NUM; i++) {
            if (m_PartsNum == i) {
                break;
            }
            m_Piece[i].move();
        }
        moveEnd();
    }
}

void cOl12::R0_wait() {
    for (int i = 0; i < POST_NUM; i++) {
        if (checkDamage(m_pDamageTake[i]) == 1) {
            int damage = m_pDamageTake[i]->m_Damage;
            m_PostHp[i] -= damage;
            if (m_PostHp[i] < 0) {
                m_BreakPost = i;
                bitOn(m_OmStat, OM_STAT_BREAK);
                m_Rno0 = R0_BREAK;
                m_Rno1 = BREAK_POST;
                m_Rno2 = 0;
                m_Rno3 = 0;
            } else {
                m_Rno0 = R0_DAMAGE;
                m_Rno1 = 0;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
        }
    }
}

void cOl12::R0_damage() {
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

void cOl12::R0_break() {
    switch (m_Rno1) {
    case BREAK_POST: {
        Snd.SeCall(SE_BLK_2, 4, *this, 0, 0, 0, 0);
        switch (m_BreakPost) {
        case 0:
            breakGroup(GROUP_POST_0, GROUP_POST_0_PIECES);
            break;
        case 1:
            breakGroup(GROUP_POST_1, GROUP_POST_1_PIECES);
            break;
        }
        breakPost(m_BreakPost);
        int broken = 0;
        for (u32 i = 0; i < POST_NUM; i++) {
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
        cVec speed(0.0f, 0.0f, 0.0f);
        cVec rotSpeed;
        rotSpeed.x += fRand1_1() * 0.01f;
        rotSpeed.y += fRand1_1() * 0.01f;
        rotSpeed.z += fRand1_1() * 0.01f;
        for (u32 i = 0; i < POST_NUM; i++) {
            if (!bitCkTop(m_BrokenFlag, i)) {
                bitOn(getParts(PartsGroup[i][0])->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
                bitOn(getParts(PartsGroup[i][0])->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
                m_Piece[PartsGroup[i][0]].start(&getParts(PartsGroup[i][0])->m_Mtx, speed, rotSpeed, -0.02f);
            }
        }
        bitOn(getParts(PartsGroup[GROUP_BOARD][0])->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(PartsGroup[GROUP_BOARD][0])->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        m_Piece[PartsGroup[GROUP_BOARD][0]].start(&getParts(PartsGroup[GROUP_BOARD][0])->m_Mtx, speed, rotSpeed, -0.02f);
        if (m_BreakEffId) {
            SetEffect(m_BreakEffType, m_BreakEffId, 0, 0, -1, EFF_OWNER_SAME);
        }
        Snd.SeCall(SE_BLK_2, 4, *this, 0, 0, 0, 0);
        m_BreakSpeed.set(0.0f, 12.0f, 0.0f);
        m_Timer = 20;
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollActive(true);
        }
        m_Rno1 = BREAK_FALL;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case BREAK_FALL:
        if (--m_Timer <= 0) {
            m_Rno1 = BREAK_BOARD;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_BOARD: {
        for (u32 i = 0; i < POST_NUM; i++) {
            if (!bitCkTop(m_BrokenFlag, i)) {
                switch (i) {
                case 0:
                    breakGroup(GROUP_POST_0, GROUP_POST_0_PIECES);
                    break;
                case 1:
                    breakGroup(GROUP_POST_1, GROUP_POST_1_PIECES);
                    break;
                }
            }
        }
        cMatrix &board = getParts(PartsGroup[GROUP_BOARD][0])->m_Mtx;
        for (u32 i = PartsGroup[GROUP_BOARD_PIECES][0]; i < PartsGroup[GROUP_BOARD_PIECES][0] + PartsGroup[GROUP_BOARD_PIECES][1]; i++) {
            MtxMultiply(getParts(i)->m_Mtx, board, getParts(i)->m_LocalMtx);
        }
        breakGroup(GROUP_BOARD, GROUP_BOARD_PIECES);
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

void cOl12::R0_die() {
    dieCommon();
}

void cOl12::startPiece(int no, const cVec &speed, const cVec &rotSpeed, int) {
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

void cOl12::breakPost(u32 no) {
    if (m_pDamageTake[no]) {
        m_pDamageTake[no]->SetDamageCollActive(false);
    }
    bitOnTop(m_BrokenFlag, no);
}

void cOl12::breakGroup(u32 no, int group) {
    bitOnTop(m_BrokenFlag, no);
    setMeshDispFromLayer(no, false);
    setMeshDispFromLayer(no | LAYER_PIECES, true);
    setMeshTransFromLayer(no, false);
    setMeshTransFromLayer(no | LAYER_PIECES, false);
    m_ModelFlag |= MODEL_CLIP_OFF;
    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.02f;
    for (int i = PartsGroup[group][0]; i < getGroupEnd(group) && m_PartsNum != i; i++) {
        startPiece(i, speed, rotSpeed, group);
    }
}
