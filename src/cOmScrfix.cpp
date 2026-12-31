#include <new>
#include "cOmScrfix.h"
#include "cDamageUnit.h"
#include "bit.h"
#include "cSnd.h"
#include "objId.h"
#include "rnd.h"
#include "espSys.h"
#include "include_asm.h"

cOmScrfix::cOmScrfix() {
}

cOmScrfix::~cOmScrfix() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
}

int cOmScrfix::Initialize() {
    field_0x610 = 30;
    setMeshDispFromLayer(0, true);
    setMeshDispFromLayer(LAYER_PIECES, false);
    for (int i = 1; i < m_PieceNum && i < m_PartsNum; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    return 1;
}

void cOmScrfix::Move() {
    if (moveBegin()) {
        if (field_0x610 != 0) {
            field_0x610--;
        }
        OM_FUNC R0_func[] = {
            (OM_FUNC)&cOmScrfix::R0_wait,
            (OM_FUNC)&cOmScrfix::R0_damage,
            (OM_FUNC)&cOmScrfix::R0_break,
            (OM_FUNC)&cOmScrfix::R0_die
        };
        (this->*R0_func[m_Rno0])();
        if (m_Id != OBJ_ID_OM81) {
            fadeNearCamera(0);
        }
        moveEnd();
    }
}

void cOmScrfix::R0_wait() {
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

void cOmScrfix::setDamageEffect() {
    cVec pos;
    pos = *getPos();
    if (m_DamageEffId != eEffId_0) {
        SetEffectPos(eEffDataType_0, m_DamageEffId, 0, pos, 1.0f, -1);
    }
}

void cOmScrfix::callDamageSe() {
    if (m_DamageSe >= 0) {
        Snd.SeCall(SE_BLK_2, m_DamageSe, *this, 0, 0, 0, 0);
    }
}

void cOmScrfix::R0_damage() {
    switch (m_Rno1) {
    case 0:
        setDamageEffect();
        callDamageSe();
        m_BreakTimer = 3;
        m_Rno1 = 1;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case 1:
        if (--m_BreakTimer <= 0) {
            m_Rno0 = R0_WAIT;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOmScrfix::setBreakEffect() {
    cVec pos;
    pos = *getPos();
    if (m_BreakEffId != eEffId_0) {
        SetEffectPos(eEffDataType_0, m_BreakEffId, 0, pos, 1.0f, -1);
    }
}

void cOmScrfix::callBreakSe() {
    if (m_BreakSe >= 0) {
        Snd.SeCall(SE_BLK_2, m_BreakSe, *this, 0, 0, 0, 0);
    }
}

void cOmScrfix::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT:
        setBreakEffect();
        callBreakSe();
        setAllPiece();
        breakCommon();
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollFlashActive(true, 4);
        }
        m_BreakTimer = 30;
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case BREAK_FLY:
        if (--m_BreakTimer <= 0) {
            m_BreakTimer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_FADE:
        m_BreakTimer--;
        m_Color.w = m_BreakTimer / 15.0f;
        if (m_BreakTimer <= 0) {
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

    for (int i = 0; i < m_PieceNum && i < m_PartsNum; i++) {
        m_pPiece[i].move();
    }
}

void cOmScrfix::R0_die() {
    dieCommon();
}

void cOmScrfix::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    if ((u32)no < m_PartsNum && getParts(no)) {
        bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);

        cVec spd = speed;
        cVec rot = rotSpeed;
        switch (m_Id) {
        case OBJ_ID_OM20:
            spd.x += fRand1_1() * 0.05f;
            spd.y += 0.0f;
            spd.z += fRand1_1() * 0.05f;
            break;
        case OBJ_ID_OL03:
        case OBJ_ID_OL04:
        case OBJ_ID_OL05:
            /* what hangs higher than four metres falls straight down */
            if (getParts(no)) {
                cVec base = *getPos();
                cVec pos = getParts(no)->getWorldTranslation();
                f32 height = pos.y - base.y - 2.0f;
                f32 rate;
                if (height < 0.0f) {
                    rate = 1.0f;
                } else if (height >= 0.0f && height < 2.0f) {
                    rate = (2.0f - height) / 2.0f;
                } else {
                    rate = 0.0f;
                }
                spd.x += fRand1_1() * 0.2f;
                spd.y += fRand0_1() * 0.4f;
                spd.z += fRand1_1() * 0.2f;
                spd *= rate;
            }
            break;
        default:
            spd.x += fRand1_1() * 0.2f;
            spd.y += fRand0_1() * 0.4f;
            spd.z += fRand1_1() * 0.2f;
            break;
        }
        rot.x += fRand1_1() * 0.1f;
        rot.y += fRand1_1() * 0.1f;
        rot.z += fRand1_1() * 0.1f;
        if (getParts(no)) {
            m_pPiece[no].start(&getParts(no)->m_Mtx, spd, rot, -0.02f);
        }
    }
}

void cOmScrfix::setAllPiece() {
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    setMeshDispFromLayer(0, false);
    setMeshDispFromLayer(LAYER_PIECES, true);
    setMeshTransFromLayer(0, false);
    setMeshTransFromLayer(LAYER_PIECES, false);
    m_ModelFlag |= 0x10000;
    for (int i = 1; i < m_PieceNum && i < m_PartsNum; i++) {
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    calcParts();

    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.01f;
    speed.y += 0.02f * 5.0f;
    for (int i = 0; i < m_PieceNum && i < m_PartsNum; i++) {
        setPiece(i, speed, rotSpeed);
    }
}

void cOmScrfix::setPos(const cVec &pos) {
    cOmBase::setPos(pos);
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        for (int i = 1; i < m_PieceNum && i < m_PartsNum; i++) {
            bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
        calcParts();
        for (int i = 1; i < m_PieceNum && i < m_PartsNum; i++) {
            bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
    }
}

void cOmScrfix::setRot(const cVec &rot) {
    cOmBase::setRot(rot);
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        for (int i = 1; i < m_PieceNum && i < m_PartsNum; i++) {
            bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
        calcParts();
        for (int i = 1; i < m_PieceNum && i < m_PartsNum; i++) {
            bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
    }
}

void cOmScrfix::setBreak() {
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
    }
}
