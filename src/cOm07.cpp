#include <new>
#include "cOm07.h"
#include "cDamageUnit.h"
#include "cSnd.h"
#include "espSys.h"
#include "rnd.h"

/* the first joint of a group and the number of joints */
static const u8 PartsGroup[cOm07::GROUP_NUM][2] = {
    { 0, 1 }, { 1, 1 }, { 2, 1 }, { 3, 3 }, { 6, 3 }, { 9, 9 }
};

/* the joint behind the last one of a group */
static inline int getGroupEnd(const int &group) { return PartsGroup[group][0] + PartsGroup[group][1]; }

cOm07::cOm07() {
}

cOm07::~cOm07() {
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

int cOm07::Initialize() {
    cOmBase::Initialize();

    {
        cVec boardSize(2.5f, 0.5f, 7.5f);
        cVec boardOfs(0.0f, 0.0f, 0.0f);
        m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_OBJECT, this);
        if (m_pDamageGive) {
            m_pDamageGive->AddDamageCollBox(getParts(PartsGroup[GROUP_BOARD][0])->m_Mtx, boardOfs, cVec(0.0f, 0.0f, 0.0f), boardSize);
            m_pDamageGive->m_DamageNo = DAMAGE_NO_FALLING;
            m_pDamageGive->m_Damage = 10;
            m_pDamageGive->SetDamageCollActive(false);
        }

        cVec postSize(0.3f, 3.0f, 0.3f);
        cVec postOfs0(-1.8026f, 0.14f, -3.7497f);
        cVec postOfs1(-1.8126f, 0.14f, 3.3203f);
        m_pDamageTake[0] = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
        m_pDamageTake[1] = g_DmgManage.CreateDamageTake(this, DMG_KIND_OBJECT);
        if (m_pDamageTake[0]) {
            m_pDamageTake[0]->AddDamageCollBox(m_Mtx, postOfs0, cVec(0.0f, 0.0f, 0.0f), postSize);
            bitOn(m_pDamageTake[0]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
        if (m_pDamageTake[1]) {
            m_pDamageTake[1]->AddDamageCollBox(m_Mtx, postOfs1, cVec(0.0f, 0.0f, 0.0f), postSize);
            bitOn(m_pDamageTake[1]->m_Flag, cDamageUnit::FLAG_THROUGH_WALL);
        }
    }
    m_PostHp[1] = m_PostHp[0] = 1;

    setMeshDispFromLayer(GROUP_POST_0, true);
    setMeshDispFromLayer(GROUP_POST_1, true);
    setMeshDispFromLayer(GROUP_BOARD, true);
    setMeshDispFromLayer(GROUP_POST_0 | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_POST_1 | LAYER_PIECES, false);
    setMeshDispFromLayer(GROUP_BOARD | LAYER_PIECES, false);
    for (int i = GROUP_POST_0_PIECES; i < GROUP_NUM; i++) {
        for (int j = PartsGroup[i][0]; j < PartsGroup[i][0] + PartsGroup[i][1] && j < getPartsNum(); j++) {
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(j)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
    }

    /* the places of the pieces of the board, against the board */
    u32 num = PartsGroup[GROUP_BOARD_PIECES][1];
    cVec boardPos;
    MtxGetTrans(boardPos, getParts(PartsGroup[GROUP_BOARD][0])->m_LocalMtx);
    for (u32 i = 0; i < num; i++) {
        cParts *pParts = getParts(PartsGroup[GROUP_BOARD_PIECES][0] + i);
        cVec pos;
        MtxGetTrans(pos, pParts->m_LocalMtx);
        pos = pos - boardPos;
        MtxSetTrans(pParts->m_LocalMtx, pos);
    }
    return 1;
}

void cOm07::Move() {
    if (moveBegin()) {
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOm07::R0_wait,
            (OM_FUNC)&cOm07::R0_damage,
            (OM_FUNC)&cOm07::R0_break,
            (OM_FUNC)&cOm07::R0_die
        };
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOm07::R0_wait() {
    for (int i = 0; i < POST_NUM; i++) {
        if (checkDamage(m_pDamageTake[i]) == 1) {
            int damage = m_pDamageTake[i]->m_Damage;
            m_PostHp[i] -= damage;
            if (m_PostHp[i] < 0) {
                m_BreakPost = i;
                bitOn(m_OmStat, OM_STAT_BREAK);
                setRno(this, R0_BREAK, BREAK_POST, 0, 0);
            } else {
                setRno(this, R0_DAMAGE, 0, 0, 0);
            }
        }
    }
}

void cOm07::R0_damage() {
    switch (m_Rno1) {
    case DAMAGE_INIT:
        m_Timer = 15;
        m_Rno1 = DAMAGE_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case DAMAGE_WAIT:
        if (--m_Timer <= 0) {
            setRno(this, R0_WAIT, 0, 0, 0);
        }
        break;
    }
}

void cOm07::R0_break() {
    switch (m_Rno1) {
    case BREAK_POST: {
        Snd.SeCall(SE_BLK_ROOM, SE_ROOM_BOARD_BREAK, *this, 0, 0, 0, 0);
        breakCommon();
        {
            cVec speed(0.0f, 0.0f, 0.0f);
            cVec rotSpeed;
            rotSpeed.x += fRand1_1() * 0.01f;
            rotSpeed.y += fRand1_1() * 0.01f;
            rotSpeed.z += fRand1_1() * 0.01f;
            if (m_BreakPost == 0) {
                breakGroup(GROUP_POST_0, GROUP_POST_0_PIECES);
                bitOn(getParts(PartsGroup[GROUP_POST_1][0])->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
                bitOn(getParts(PartsGroup[GROUP_POST_1][0])->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
                m_Piece[PartsGroup[GROUP_POST_1][0]].start(&getParts(PartsGroup[GROUP_POST_1][0])->m_Mtx, speed, rotSpeed, -0.02f);
            } else {
                breakGroup(GROUP_POST_1, GROUP_POST_1_PIECES);
                bitOn(getParts(PartsGroup[GROUP_POST_0][0])->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
                bitOn(getParts(PartsGroup[GROUP_POST_0][0])->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
                m_Piece[PartsGroup[GROUP_POST_0][0]].start(&getParts(PartsGroup[GROUP_POST_0][0])->m_Mtx, speed, rotSpeed, -0.02f);
            }
            bitOn(getParts(PartsGroup[GROUP_BOARD][0])->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(PartsGroup[GROUP_BOARD][0])->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
            m_Piece[PartsGroup[GROUP_BOARD][0]].start(&getParts(PartsGroup[GROUP_BOARD][0])->m_Mtx, speed, rotSpeed, -0.02f);
        }
        breakPost(m_BreakPost);
        if (m_BreakEffId) {
            SetEffectPos(m_BreakEffType, m_BreakEffId, 0, cVec(), 1.0f, -1);
        }
        Snd.SeCall(SE_BLK_ROOM, SE_ROOM_BOARD_BREAK, *this, 0, 0, 0, 0);
        m_BreakSpeed.set(0.0f, 12.0f, 0.0f);
        m_Timer = 18;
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
    case BREAK_BOARD:
        if (m_BreakPost == 0) {
            breakPost(1);
            breakGroup(GROUP_POST_1, GROUP_POST_1_PIECES);
        } else {
            breakPost(0);
            breakGroup(GROUP_POST_0, GROUP_POST_0_PIECES);
        }
        breakGroup(GROUP_BOARD, GROUP_BOARD_PIECES);
        m_Timer = 30;
        m_Rno1 = BREAK_STAY;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    case BREAK_STAY:
        if (--m_Timer <= 0) {
            m_Timer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
            if (m_pDamageGive) {
                g_DmgManage.ReleaseDamageGive(m_pDamageGive);
                m_pDamageGive = 0;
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
        setRno(this, R0_DIE, 0, 0, 0);
        break;
    }

    for (int i = 0; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move();
    }
}

void cOm07::R0_die() {
    dieCommon();
}

void cOm07::startPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    getParts(no)->calcWorldMtx(m_ModelFlag);
    cVec pieceSpeed = speed;
    cVec pieceRotSpeed = rotSpeed;
    pieceSpeed.x += fRand1_1() * 0.05f;
    pieceSpeed.y += fRand0_1() * 0.05f;
    pieceSpeed.z += fRand1_1() * 0.05f;
    pieceRotSpeed.x += fRand1_1() * 0.08f;
    pieceRotSpeed.y += fRand1_1() * 0.08f;
    pieceRotSpeed.z += fRand1_1() * 0.08f;
    m_Piece[no].start(&getParts(no)->m_Mtx, pieceSpeed, pieceRotSpeed, -0.02f);
}

void cOm07::breakPost(u32 no) {
    if (m_pDamageTake[no]) {
        m_pDamageTake[no]->SetDamageCollActive(false);
    }
}

void cOm07::breakGroup(u32 no, int group) {
    setMeshDispFromLayer(no, false);
    setMeshDispFromLayer(no | LAYER_PIECES, true);
    setMeshTransFromLayer(no, false);
    setMeshTransFromLayer(no | LAYER_PIECES, false);
    m_ModelFlag |= MODEL_CLIP_OFF;
    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.02f;
    for (int i = PartsGroup[group][0]; i < getGroupEnd(group) && m_PartsNum != i; i++) {
        startPiece(i, speed, rotSpeed);
    }
}
