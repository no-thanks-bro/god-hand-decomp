#include "cOmBase.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cDamageUnit.h"
#include "cRoomSave.h"
#include "dbObj.h"
#include "stageData.h"
#include "include_asm.h"

cOmBase::cOmBase() : m_OmStat(0), m_DamageFlag(0), m_OmFlag(0) {
    m_DropItem = 0xFFFF;
    m_pClassName = "cOmBase";
    m_pOmData = 0;
    m_DamageEffType = eEffDataType_0;
    m_DamageEffId = eEffId_0;
    m_BreakEffType = eEffDataType_0;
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
    field_0x254 |= 0x80000000;
    field_0x254 |= 0x8000000;
    field_0x4a8 |= 0x10000000;
    m_MotionEffNo = -1;
    m_MotionEffErase = 2;
    field_0x3a8 = 1.0f;
    if (m_Id == 0x359) {
        Cockpit->m_MiddleBoss.setObj(this);
    }
    return 1;
}

int cOmBase::setOmData(const OM_SET_DATA *data) {
    m_pOmData = data;
    if (data->m_DropItem) {
        if (data->m_DropItem < 0x200) {
            m_DropItem = data->m_DropItem + 0x300;
        } else {
            m_DropItem = data->m_DropItem + 0x700;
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
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (mesh->m_Layer == layer) {
            mesh->m_Color.set(r, g, b);
        }
    }
}

void cOmBase::setMeshAlphaFromLayer(u32 layer, f32 alpha) {
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (mesh->m_Layer == layer) {
            mesh->m_Color.w = alpha;
        }
    }
}

void cOmBase::setMeshDispFromLayer(u32 layer, bool disp) {
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (mesh->m_Layer == layer) {
            if (disp == true) {
                mesh->m_Flag &= ~MESH::NO_DISP;
            } else {
                mesh->m_Flag |= MESH::NO_DISP;
            }
        }
    }
}

void cOmBase::setMeshTransFromLayer(u32 layer, bool trans) {
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (mesh->m_Layer == layer) {
            if (trans == true) {
                mesh->m_Flag &= ~MESH::NO_TRANS;
            } else {
                mesh->m_Flag |= MESH::NO_TRANS;
            }
        }
    }
}

INCLUDE_ASM(checkDamage__7cOmBaseP11cDamageTake);

INCLUDE_ASM(setDamageFlag__7cOmBaseP11cDamageTake);

void cOmBase::setScrSollEnable(bool enable) {
    u64 name = m_ScrName;
    g_CollScr.SetCollEnable(name, enable);
}

int cOmBase::moveBegin() {
    if (Sys.m_StopFlag[0] & 0x20000000) {
        return 0;
    }
    m_DamageFlag = 0;
    return 1;
}

void cOmBase::moveEnd() {
    if (bitTest(m_OmStat, OM_STAT_BREAK) == true && !bitTest(m_OmFlag, 9) && !(Sys.m_Flag5e4[0] & 0x1000000)) {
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
    if (!bitTest(m_OmFlag, 9) && !(Sys.m_Flag5e4[0] & 0x1000000)) {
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
    if (bitTest(m_OmStat, OM_STAT_CARRY)) {
        return true;
    }
    return false;
}

INCLUDE_ASM(canTarget__7cOmBase);

bool cOmBase::canItemDrop() {
    if (bitTest(m_OmStat, OM_STAT_NO_BREAK) == true) {
        return false;
    }
    if (m_DropItem == 0x9C3) {
        return false;
    }
    if (m_DropItem != 0xFFFF) {
        return true;
    }
    switch (m_Id) {
    case 0x301:
    case 0x302:
    case 0x309:
    case 0x30A:
    case 0x30B:
    case 0x30C:
    case 0x325:
    case 0x32A:
    case 0x32B:
    case 0x32C:
    case 0x32E:
    case 0x32F:
    case 0x332:
    case 0x33D:
    case 0x33F:
    case 0x340:
    case 0x341:
    case 0x342:
    case 0x343:
    case 0x344:
    case 0x345:
    case 0x347:
    case 0x348:
    case 0x400:
    case 0x401:
    case 0x402:
    case 0x410:
    case 0x411:
    case 0x418:
    case 0x419:
    case 0x41A:
    case 0x41F:
    case 0x42E:
        return true;
    }
    return false;
}

INCLUDE_ASM(dropItem__7cOmBase);

INCLUDE_ASM(calcParabolaVector__7cOmBaseR4cVecRC4cVecT2ff);

void cOmBase::setTexChange(u32 no) {
    field_0x254 |= 0x10000000;
    setTextureExchange((const u32 *)field_0x284, SearchData(m_pData, "TXE", 0), no);
}

void cOmBase::setPos(const cVec &pos) {
    cGameObj::setPos(pos);
    bitOn(m_OmFlag, OM_FLAG_MOVED);
}

void cOmBase::setRot(const cVec &rot) {
    cGameObj::setRot(rot);
    bitOn(m_OmFlag, OM_FLAG_MOVED);
}

INCLUDE_ASM(setPickUpButton__7cOmBasef);

INCLUDE_ASM(isItem__C7cOmBase);
