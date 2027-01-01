#include <new>
#include "cOm1f.h"
#include "bit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCollisionUnit.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cHeatSys.h"
#include "cPlBase.h"
#include "cSnd.h"
#include "espSys.h"
#include "mtx.h"
#include "range.h"
#include "rnd.h"

static void (cOm1f::*R0_func[])() = {
    &cOm1f::R0_wait,
    &cOm1f::R0_move,
    &cOm1f::R0_break,
    &cOm1f::R0_die
};

cOm1f::cOm1f() {
    m_pObjColl = 0;
    m_MoveSe = 0;
}

cOm1f::~cOm1f() {
    if (m_pDamageTake) {
        g_DmgManage.ReleaseDamageTake(m_pDamageTake);
        m_pDamageTake = 0;
    }
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
    if (m_pObjColl) {
        g_CollScr.release(m_pObjColl);
        m_pObjColl = 0;
    }
    EspSys.effDataRelease(eEffDataType_Om1f);
}

int cOm1f::Initialize() {
    cOmBase::Initialize();

    cVec size(2.2f, 2.5f, 2.2f);
    {
        cVec giveSize(size.x - 0.1f, size.y, size.z - 0.1f);
        cVec ofs(0.0f, 0.0f, 0.0f);
        m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_2, this);
        if (m_pDamageGive) {
            m_GiveCollNo = m_pDamageGive->AddDamageCollBox(getParts(PARTS_PRESS)->m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), giveSize);
            m_pDamageGive->m_DamageNo = DAMAGE_NO_KILL;
            m_pDamageGive->m_Damage = 9999;
            m_pDamageGive->m_Flag |= 1;
            m_pDamageGive->SetDamageCollActive(false);
        }
        cVec takeSize(size.x, size.y, size.z);
        m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_2);
        if (m_pDamageTake) {
            m_TakeCollNo = m_pDamageTake->AddDamageCollBox(getParts(PARTS_PRESS)->m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), takeSize);
            m_pDamageTake->SetDamageCollActive(true);
        }
    }
    initHp(120);
    f32 radius = size.x * 0.5f + 0.3f;
    g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIXED, 0.3f);
    g_CollSolidManage.CreateSphere(this, getParts(PARTS_PRESS)->m_Mtx, cVec(0.0f, 1.0f, 0.0f), radius);
    setMeshDispFromLayer(LAYER_BROKEN, false);
    for (int i = PIECE_BEGIN; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOn(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    m_ModelFlag |= MODEL_CLIP_OFF;
    bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    bitOn(m_OmFlag, 7);
    bitOn(m_OmFlag, OM_FLAG_TARGET);
    bitOn(m_OmFlag, 12);
    changeSetType(SET_TYPE_MOVE);
    EspSys.effDataRegist(eEffDataType_Om1f, (void *)(m_pData[3] + (u32)m_pData));
    SetEffect(eEffDataType_1, eEffId_1, this, 0, 1, (cObj *)0xFFFFFFFF);
    m_Rno0 = R0_WAIT;
    m_Rno1 = 0;
    m_Rno2 = 0;
    m_Rno3 = 0;
    return 1;
}

void cOm1f::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        g_CollSolidManage.ChkHit(this);
        moveEnd();
    }
}

void cOm1f::R0_wait() {
}

void cOm1f::checkHit() {
    if (m_pDamageGive && g_HeatSys.m_HeatMode && m_pDamageGive->isHit(Getplayer()) == 1) {
        m_Rno0 = R0_BREAK;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        bitOn(m_OmStat, OM_STAT_BREAK);
    }
    if (checkDamage(m_pDamageTake) == 1) {
        if (m_Hp <= 0) {
            m_Rno0 = R0_BREAK;
            m_Rno1 = 0;
            m_Rno2 = 0;
            m_Rno3 = 0;
            bitOn(m_OmStat, OM_STAT_BREAK);
        } else {
            cParts *pParts = getParts(PARTS_RAIL);
            Snd.SeCall(SE_BLK_2, 0x8C, *this, 0, pParts, 0, 0);
            m_FlashTime = 8;
        }
    }
    if (m_FlashTime) {
        if (--m_FlashTime) {
            if (m_FlashTime & 1) {
                setMeshColorFromLayer(LAYER_WHOLE, 1.0f, 1.0f, 1.0f);
            } else {
                setMeshColorFromLayer(LAYER_WHOLE, 1.0f, 0.0f, 0.0f);
            }
        } else {
            setMeshColorFromLayer(LAYER_WHOLE, 1.0f, 1.0f, 1.0f);
        }
    }
}

void cOm1f::R0_move() {
    OM_FUNC R1_func[] = {
        (OM_FUNC)&cOm1f::R1_chase,
        (OM_FUNC)&cOm1f::R1_stay,
        (OM_FUNC)&cOm1f::R1_press
    };
    (this->*R1_func[m_Rno1])();
    checkHit();
}

static inline f32 sq(f32 x) { return x * x; }

void cOm1f::R1_chase() {
    if (getParts(PARTS_RAIL)) {
        f32 step = g_EmManage.GetSpeedRate() * 0.06f;
        cParts *pParts = getParts(PARTS_RAIL);
        cVec pos = *pParts->m_pPos;
        cVec dest = *Getplayer()->getPos();
        if (dest.x < m_MinX - 1.0f || dest.x > m_MaxX + 1.0f || dest.z < m_MinZ - 1.0f || dest.z > m_MaxZ + 1.0f) {
            dest = m_HomePos;
        }
        switch (m_Rno2) {
        case CHASE_INIT:
            if (m_MoveSe == 0) {
                cParts *pParts = getParts(PARTS_RAIL);
                m_MoveSe = Snd.SeCall(SE_BLK_2, 0xB5, *this, 0, pParts, 0, 0);
            }
            m_Timer = 30;
            m_Rno2 = CHASE_WAIT;
            m_Rno3 = 0;
        case CHASE_WAIT:
            if (--m_Timer < 0) {
                m_Timer = 90;
                m_Rno2 = CHASE_MOVE;
                m_Rno3 = 0;
            }
            break;
        case CHASE_MOVE: {
            f32 dist = sq(pos.x - dest.x);
            if (dist > sq(0.7f)) {
                if (pos.x > dest.x) {
                    pos.x -= step;
                }
                if (pos.x < dest.x) {
                    pos.x += step;
                }
            } else if (dist > sq(0.5f)) {
                if (pos.x > dest.x) {
                    pos.x -= step * 0.25f;
                }
                if (pos.x < dest.x) {
                    pos.x += step * 0.25f;
                }
            }
            dist = sq(pos.z - dest.z);
            if (dist > sq(0.7f)) {
                if (pos.z > dest.z) {
                    pos.z -= step;
                }
                if (pos.z < dest.z) {
                    pos.z += step;
                }
            } else if (dist > sq(0.5f)) {
                if (pos.z > dest.z) {
                    pos.z -= step * 0.25f;
                }
                if (pos.z < dest.z) {
                    pos.z += step * 0.25f;
                }
            }
            cVec from = pos;
            cVec to = dest;
            from.y = 0.0f;
            to.y = 0.0f;
            from -= to;
            if (from.magnitudeSq() < sq(0.7f)) {
                m_Rno1Old = m_Rno1;
                m_Rno1 = R1_PRESS;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
            if (--m_Timer < 0) {
                m_Rno1Old = m_Rno1;
                m_Rno1 = R1_PRESS;
                m_Rno2 = 0;
                m_Rno3 = 0;
            }
            break;
        }
        }
        pos.x = clamp(pos.x, m_MinX, m_MaxX);
        pos.z = clamp(pos.z, m_MinZ, m_MaxZ);
        *pParts->m_pPos = pos;
        m_pPos->z = pos.z;
    }
}

void cOm1f::R1_stay() {
    switch (m_Rno2) {
    case 0:
        m_Timer = 0;
        m_Rno2 = 1;
        m_Rno3 = 0;
    case 1:
        if (--m_Timer < 0) {
            m_Rno1Old = m_Rno1;
            m_Rno1 = R1_PRESS;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    }
}

void cOm1f::R1_press() {
    switch (m_Rno2) {
    case PRESS_INIT:
        if (getParts(PARTS_PRESS)) {
            m_PressY = getParts(PARTS_PRESS)->m_pLocalPos->y;
        }
        m_IsDown = 0;
        m_Timer = 30;
        m_Rno2 = PRESS_SHAKE;
        m_Rno3 = 0;
    case PRESS_SHAKE:
        if (getParts(PARTS_PRESS)) {
            cParts *pParts = getParts(PARTS_PRESS);
            pParts->m_pLocalPos->y = m_PressY + fRand1_1() * 0.05f;
        }
        if (--m_Timer < 0) {
            getParts(PARTS_PRESS)->m_pLocalPos->y = m_PressY;
            m_pDamageGive->SetDamageCollFlashActive(true, 7);
            m_Sub.initMove1_pos(this, PARTS_PRESS, 7, cVec(0.0f, -2.27f, 0.0f), 0.2f, 0.0f);
            m_IsDown = 1;
            m_Rno2 = PRESS_DOWN;
            m_Rno3 = 0;
        }
        break;
    case PRESS_DOWN:
        if (!m_Sub.move()) {
            SetEffect(eEffDataType_Om1f, eEffId_1, this, 0, -1, (cObj *)0xFFFFFFFF);
            cParts *pParts = getParts(PARTS_RAIL);
            Snd.SeCall(SE_BLK_2, 0xB6, *this, 0, pParts, 0, 0);
            m_Timer = 60;
            m_Rno2 = PRESS_REST;
            m_Rno3 = 0;
        }
        break;
    case PRESS_REST:
        if (--m_Timer < 0) {
            cOmSub *pSub = &m_Sub;
            pSub->m_Time0 = 30.0f;
            pSub->setReverse(true);
            cParts *pParts = getParts(PARTS_RAIL);
            Snd.SeCall(SE_BLK_2, 0xB7, *this, 0, pParts, 0, 0);
            m_Rno2 = PRESS_UP;
            m_Rno3 = 0;
        }
        break;
    case PRESS_UP:
        if (!m_Sub.move()) {
            m_IsDown = 0;
            m_Rno2 = PRESS_END;
            m_Rno3 = 0;
        }
        break;
    case PRESS_END:
        m_Rno1 = m_Rno1Old;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
    if (m_IsDown == 1) {
        setPickUpButton(2.3f);
    }
}

void cOm1f::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        if (m_MoveSe) {
            Snd.SeStop((eSndId)m_MoveSe);
            m_MoveSe = 0;
        }
        cVec pos;
        MtxGetTrans(pos, getParts(PARTS_PRESS)->m_Mtx);
        SetEffect(eEffDataType_Om1f, eEffId_2, this, 0, -1, (cObj *)0xFFFFFFFF);
        cParts *pParts = getParts(PARTS_PRESS);
        Snd.SeCall(SE_BLK_2, 0x87, *this, 0, pParts, 0, 0);
        KillEffect(this, 1, eEspEraseMode_2);
        g_EmManage.CreateItem(pos, OBJ_ID_NONE, 0);
        setAllPiece();
        breakCommon();
        m_Timer = 150;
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
        if (--m_Timer <= 0) {
            m_Rno1 = BREAK_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_END:
        m_Rno0 = R0_WAIT;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
    for (int i = PIECE_BEGIN; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move();
    }
}

void cOm1f::R0_die() {
    dieCommon();
}

void cOm1f::setPiece(int no, const cVec &speed, const cVec &rotSpeed) {
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
    bitOn(getParts(no)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    cVec s = speed;
    cVec r = rotSpeed;
    s.x += fRand1_1() * 0.1f;
    s.y += fRand0_1() * 0.3f;
    s.z += fRand1_1() * 0.1f;
    r.x += fRand1_1() * 0.1f;
    r.y += fRand1_1() * 0.1f;
    r.z += fRand1_1() * 0.1f;
    m_Piece[no].start(&getParts(no)->m_Mtx, s, r, -0.02f);
}

void cOm1f::setAllPiece() {
    if (m_pDamageGive) {
        m_pDamageGive->SetDamageCollActive(false);
    }
    if (m_pDamageTake) {
        m_pDamageTake->SetDamageCollActive(false);
    }
    if (m_pObjColl) {
        bitOff(m_pObjColl->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    }
    setMeshDispFromLayer(LAYER_WHOLE, false);
    setMeshDispFromLayer(LAYER_BROKEN, true);
    setMeshTransFromLayer(LAYER_WHOLE, false);
    setMeshTransFromLayer(LAYER_BROKEN, false);
    m_ModelFlag |= MODEL_CLIP_OFF;
    for (int i = PIECE_BEGIN; i < PIECE_NUM && m_PartsNum != i; i++) {
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOff(getParts(i)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
    }
    calcParts();
    cVec speed = m_BreakSpeed;
    cVec rotSpeed(0.0f, 0.0f, 0.0f);
    speed *= 0.005f;
    speed.y += 0.02f * 5.0f;
    for (int i = PIECE_BEGIN; i < PIECE_NUM && m_PartsNum != i; i++) {
        setPiece(i, speed, rotSpeed);
    }
}

cVec *cOm1f::getLockOnPos() {
    if (m_pDamageTake) {
        cCollisionUnit *pUnit = m_pDamageTake->getCollUnit(m_TakeCollNo);
        if (pUnit && pUnit->isActive()) {
            m_LockOnPos = pUnit->m_pShape->getCenter();
            m_LockOnPos.y -= 2.0f;
            if (m_LockOnPos.y < Getplayer()->getPos()->y + 0.5f) {
                m_LockOnPos.y = Getplayer()->getPos()->y + 0.5f;
            }
            return &m_LockOnPos;
        }
    }
    return getPos();
}

cVec *cOm1f::getHitCheckPos() {
    return getLockOnPos();
}

void cOm1f::changeSetType(eSetType type) {
    if (getParts(PARTS_RAIL)) {
        bitOff(getParts(PARTS_RAIL)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
        bitOff(getParts(PARTS_RAIL)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        calcParts();
    }
    switch (type) {
    case SET_TYPE_MOVE:
    default:
        setMeshDispFromLayer(LAYER_RAIL, true);
        m_SetType = SET_TYPE_MOVE;
        if (getParts(PARTS_RAIL)) {
            bitOn(getParts(PARTS_RAIL)->m_PartsFlag, cParts::PARTS_NO_CALC_LOCAL);
            bitOn(getParts(PARTS_RAIL)->m_PartsFlag, cParts::PARTS_NO_CALC_WORLD);
        }
        break;
    case SET_TYPE_STAY:
        setMeshDispFromLayer(LAYER_RAIL, false);
        m_SetType = SET_TYPE_STAY;
        break;
    }
}

void cOm1f::setStart() {
    switch (m_SetType) {
    case SET_TYPE_MOVE:
    default:
        m_Rno0 = R0_MOVE;
        m_Rno1 = R1_CHASE;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    case SET_TYPE_STAY:
        m_Rno0 = R0_MOVE;
        m_Rno1 = R1_STAY;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
}

void cOm1f::setMoveRange(f32 minX, f32 maxX, f32 minZ, f32 maxZ) {
    m_MinX = minX;
    m_MaxX = maxX;
    m_MinZ = minZ;
    m_MaxZ = maxZ;
}

void cOm1f::setHomePos(const cVec &pos) {
    m_HomePos = pos;
}
