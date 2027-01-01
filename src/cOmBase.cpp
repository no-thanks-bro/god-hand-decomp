#include "cOmBase.h"
#include "cActionButton.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cEmManage.h"
#include "cHeatSys.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "dbObj.h"
#include "fpu.h"
#include "stageData.h"
#include "turn.h"
#include <new>

cOmBase::cOmBase() : m_OmStat(0), m_DamageFlag(0), m_OmFlag(0) {
    m_DropItem = 0xFFFF;
    m_pClassName = "cOmBase";
    m_pOmData = 0;
    m_DamageEffType = eEffDataType_Core;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_Core;
    m_BreakEffId = eEffId_0;
    m_DamageSe = 0;
    m_BreakSe = 0;
    m_PosOld.set(0.0f, 0.0f, 0.0f);
    m_RotOld.set(0.0f, 0.0f, 0.0f);
    bitOn(m_OmFlag, OM_FLAG_MOVED);
}

cOmBase::~cOmBase() {
    g_CollScr.SetCollEnable(m_ScrName, false);
    g_CollSolidManage.ReleaseUnit(this);
    ReleaseObj(this);
    g_DmgManage.releaseOf(this);
}

int cOmBase::Initialize() {
    u32 *model = SearchData(m_pData, "MD", 0);
    u32 *texture = SearchData(m_pData, "TM3", 0);
    bool isT3L = false;
    if (!texture) {
        texture = SearchData(m_pData, "T3L", 0);
        isT3L = true;
        if (!texture) {
            texture = SearchData(m_pData, "T32", 0);
            isT3L = false;
        }
    }
    if (!setupModel((const SCR_HEADER *)model, (u32)texture, false, isT3L)) {
        ReleaseObj(this);
        return 0;
    }
    if (m_pOmData && m_pOmData->m_TexNo) {
        setTexChange(m_pOmData->m_TexNo - 1);
    }
    setRotationOrder(0);
    bitOn(m_OmFlag, 6);
    m_TransFlag |= TRANS_FADE_FAR;
    m_TransFlag |= TRANS_LIGHT;
    m_BaseFlag |= BASE_NO_LIGHT_AREA;
    m_MotionEffNo = -1;
    m_MotionEffErase = 2;
    m_SeqSpeedOld = 1.0f;
    if (m_Id == OBJ_ID_OM59) {
        Cockpit->m_MiddleBoss.setObj(this);
    }
    return 1;
}

int cOmBase::setOmData(const OM_SET_DATA *pData) {
    m_pOmData = pData;
    if (pData->m_DropItem) {
        if (pData->m_DropItem < 0x200) {
            m_DropItem = pData->m_DropItem + 0x300;
        } else {
            m_DropItem = pData->m_DropItem + 0x700;
        }
    }
    Initialize();
    return 1;
}

void cOmBase::Move() {
    if (moveBegin()) {
        moveEnd();
    }
}

void cOmBase::setMeshColorFromLayer(u32 layer, f32 r, f32 g, f32 b) {
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        if (pMesh->m_Layer == layer) {
            pMesh->m_Color.set(r, g, b);
        }
    }
}

void cOmBase::setMeshAlphaFromLayer(u32 layer, f32 alpha) {
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        if (pMesh->m_Layer == layer) {
            pMesh->m_Color.a = alpha;
        }
    }
}

void cOmBase::setMeshDispFromLayer(u32 layer, bool disp) {
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        if (pMesh->m_Layer == layer) {
            if (disp == true) {
                pMesh->m_Flag &= ~MESH::NO_DISP;
            } else {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
        }
    }
}

void cOmBase::setMeshTransFromLayer(u32 layer, bool trans) {
    for (MESH *pMesh = getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        if (pMesh->m_Layer == layer) {
            if (trans == true) {
                pMesh->m_Flag &= ~MESH::NO_TRANS;
            } else {
                pMesh->m_Flag |= MESH::NO_TRANS;
            }
        }
    }
}

int cOmBase::checkDamage(cDamageTake *pTake) {
    if (bitTest(m_OmFlag, OM_FLAG_NO_DAMAGE) == true) {
        return 0;
    }
    if (!pTake) {
        return 0;
    }
    if (bitTest(pTake->m_TakeFlag, cDamageTake::TAKE_HIT)) {
        setDamageFlag(pTake);
        if (bitTest(m_OmFlag, OM_FLAG_HARD) == true && !bitTest(m_DamageFlag, 1) && !bitTest(m_DamageFlag, 0)) {
            return 0;
        }
        int damage = pTake->m_Damage;
        int hp = m_Hp;
        if (g_HeatSys.m_HeatMode) {
            damage *= 2;
        }
        hp -= damage;
        setHp(hp);
        m_MutekiTime = 3.0f;
        cVec dir = pTake->m_HitVec;
        dir = dir.normalize();
        if (damage > 60) {
            damage = 60;
        }
        m_BreakSpeed = dir * (f32)damage;
        return 1;
    }
    return 0;
}

void cOmBase::setDamageFlag(cDamageTake *pTake) {
    s16 type = pTake->m_DamageNo;
    switch (type) {
    case 0x2E:
    case 0x2F:
        bitOn(m_DamageFlag, 0);
        break;
    }
    if (type != 7 && type != 8 && type != 0x15 && type != 0x13 && type != 0x18 && type != 0x1C && type != 0x21 && type != 0x22 && type != 0x29 && type != 0x2A &&
        type != 0x2B && type != 0x31) {
        if (pTake->m_pHitObj && isIdInRange(pTake->m_pHitObj->m_Id, OBJ_ID_PL, 0x1FF) == true && pTake->m_Damage > 10) {
            bitOn(m_DamageFlag, 1);
        }
    }
    if ((type >= 8 && type <= 0xB) || type == 0x1C || type == 0x30 || type == 0x52) {
        bitOn(m_DamageFlag, 2);
    }
}

void cOmBase::setScrSollEnable(bool enable) {
    u64 name = m_ScrName;
    g_CollScr.SetCollEnable(name, enable);
}

int cOmBase::moveBegin() {
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_OM) {
        return 0;
    }
    m_DamageFlag = 0;
    return 1;
}

void cOmBase::moveEnd() {
    if (bitTest(m_OmStat, OM_STAT_BREAK) == true && !bitTest(m_OmFlag, 9) && !(Sys.m_Flag5e4[0] & cSys::MASK5E4_SUSPEND)) {
        bitOff(m_OmFlag, 6);
    }
    ScrollTexture(1.0f);
    if (bitTest(m_OmFlag, OM_FLAG_MOVED) == true || bitTest(m_OmFlag, OM_FLAG_CALC_ALWAYS) == true || m_PosOld != *m_pPos || m_RotOld != m_Rot) {
        calcParts();
        bitOff(m_OmFlag, OM_FLAG_MOVED);
    }
    m_PosOld = *m_pPos;
    m_RotOld = m_Rot;
    if (m_pPos->y < -1000.0f) {
        dieCommon();
    }
}

void cOmBase::breakCommon() {
    if (!bitTest(m_OmFlag, 9) && !(Sys.m_Flag5e4[0] & cSys::MASK5E4_SUSPEND)) {
        bitOff(m_OmFlag, 6);
    }
    g_RoomSave.setOmBreak(m_SaveName);
    g_CollScr.SetCollEnable(m_ScrName, false);
    g_CollSolidManage.ReleaseUnit(this);
    dropItem();
    bitOn(m_OmStat, OM_STAT_NO_BREAK);
    bitOff(m_OmStat, OM_STAT_CARRY);
}

void cOmBase::dieCommon() {
    ReleaseObj(this);
}

bool cOmBase::canCarry() {
    return bitTest(m_OmStat, OM_STAT_CARRY);
}

bool cOmBase::canTarget() {
    if (bitTest(m_OmStat, OM_STAT_NO_BREAK) == true) {
        return false;
    }
    if (bitTest(m_OmFlag, OM_FLAG_NO_TARGET) == true) {
        return false;
    }
    if (canItemDrop() == true) {
        switch (m_Id) {
        case OBJ_ID_ITEM_3DA:
        case OBJ_ID_ITEM_3DB:
        case OBJ_ID_ITEM_3DC:
        case OBJ_ID_OMDD:
        case OBJ_ID_OMEA:
            break;
        default:
            return true;
        }
    }
    return bitTest(m_OmFlag, OM_FLAG_TARGET);
}

bool cOmBase::canItemDrop() {
    if (bitTest(m_OmStat, OM_STAT_NO_BREAK) == true) {
        return false;
    }
    if (m_DropItem == OBJ_ID_ITEM_9C3) {
        return false;
    }
    if (m_DropItem != 0xFFFF) {
        return true;
    }
    switch (m_Id) {
    case OBJ_ID_OM01:
    case OBJ_ID_OM02:
    case OBJ_ID_OM09:
    case OBJ_ID_OM0A:
    case OBJ_ID_OM0B:
    case OBJ_ID_OM0C:
    case OBJ_ID_OM25:
    case OBJ_ID_OM2A:
    case OBJ_ID_OM2B:
    case OBJ_ID_OM2C:
    case OBJ_ID_OM2E:
    case OBJ_ID_OM2F:
    case OBJ_ID_OM32:
    case OBJ_ID_OM3D:
    case OBJ_ID_OM3F:
    case OBJ_ID_OM40:
    case OBJ_ID_OM41:
    case OBJ_ID_OM42:
    case OBJ_ID_OM43:
    case OBJ_ID_OM44:
    case OBJ_ID_OM45:
    case OBJ_ID_OM47:
    case OBJ_ID_OM48:
    case OBJ_ID_OL00:
    case OBJ_ID_OL01:
    case OBJ_ID_OL02:
    case OBJ_ID_OL10:
    case OBJ_ID_OL11:
    case OBJ_ID_OL18:
    case OBJ_ID_OL19:
    case OBJ_ID_OL1A:
    case OBJ_ID_OL1F:
    case OBJ_ID_OL2E:
        return true;
    }
    return false;
}

void cOmBase::dropItem() {
    if (bitTest(m_OmStat, OM_STAT_DROPPED) == true) {
        return;
    }
    bitOn(m_OmStat, OM_STAT_DROPPED);
    if (canItemDrop() == true) {
        if (m_DropItem != OBJ_ID_NONE) {
            g_EmManage.CreateItem(*m_pPos, (eObjId)m_DropItem, 0);
        } else {
            g_EmManage.CreateItem(*m_pPos, OBJ_ID_NONE, 0);
        }
    }
}

void cOmBase::calcParabolaVector(cVec &speed, const cVec &from, const cVec &to, f32 height, f32 gravity) {
    if (height <= 0.0f) {
        speed = to - from;
        return;
    }
    if (to.y < from.y) {
        height += from.y;
    } else {
        height += to.y;
    }
    f32 time = fpuSqrt((height - from.y) * -2.0f / gravity);
    time += fpuSqrt((height - to.y) * -2.0f / gravity);
    speed = to - from;
    speed = speed * 1.0f / time;
    speed.y = fpuSqrt(gravity * -2.0f * (height - from.y));
}

void cOmBase::setTexChange(u32 no) {
    m_TransFlag |= TRANS_TEX_EXCHANGE;
    setTextureExchange((const u32 *)m_TexFile, SearchData(m_pData, "TXE", 0), no);
}

void cOmBase::setPos(const cVec &pos) {
    cGameObj::setPos(pos);
    bitOn(m_OmFlag, OM_FLAG_MOVED);
}

void cOmBase::setRot(const cVec &rot) {
    cGameObj::setRot(rot);
    bitOn(m_OmFlag, OM_FLAG_MOVED);
}

void cOmBase::setPickUpButton(f32 distance) {
    if (!bitTest(m_OmStat, OM_STAT_NO_BREAK)) {
        cVec d = *Getplayer()->getPos() - *getLockOnPos();
        if (d.magnitudeSq() < distance * distance) {
            if (Dest_ck(*Getplayer()->getPos(), Getplayer()->getRot()->y, *getLockOnPos(), RAD(75.0f))) {
                g_ActBtn.set(SCE_PRIORITY_3, ACT_TYPE_PICK_UP_OBJ, ACT_BTN_LEFT, 0, 0, ACT_FUNC_CALL);
            }
        }
    }
}

bool cOmBase::isItem() const {
    return isIdInRange(m_Id, 0x3C0, 0x400);
}
