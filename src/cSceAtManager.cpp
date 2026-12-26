#include <new>
#include "cSceAtManager.h"
#include "Sys.h"
#include "bit.h"
#include "cDoor.h"
#include "cMessage.h"
#include "cObj.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "include_asm.h"
#include "mtx.h"
#include "stageData.h"
#include "stdio.h"
#include "string.h"

#define DEG_TO_RAD (PI / 180.0f)

int cSceHitArea::HitCheck(const cVec &pos, int ckEnable) {
    if (ckEnable == 1 && !(m_Flag & FLAG_ENABLE)) {
        return 0;
    }
    switch (m_Flag & KIND_MASK) {
    case KIND_QUAD:
        return hitCheckQuad(pos);
    case KIND_CIRCLE:
        return hitCheckCircle(pos);
    case KIND_SPHERE:
        return hitCheckSphere(pos);
    }
    return 0;
}

INCLUDE_ASM(hitCheckQuad__11cSceHitAreaRC4cVec);

INCLUDE_ASM(hitCheckCircle__11cSceHitAreaRC4cVec);

INCLUDE_ASM(hitCheckSphere__11cSceHitAreaRC4cVec);

INCLUDE_ASM(AtInit__10cSceAtUnit9eSceAt_id12eAreaHitType12eAreaTrgType8eActType);

INCLUDE_ASM(AreaSet__10cSceAtUnitR4cVecff9eAreaType);

void cSceAtUnit::ActTypeSet(eActType type, eActType type2) {
    m_ActType = type;
    m_ActType2 = type2;
}

void cSceAtUnit::SetEnable(u8) {
    m_Flag |= FLAG_ENABLE;
    switch (m_Id) {
    case SCE_AT_9:
        onEnable();
        break;
    }
}

void cSceAtUnit::onEnable() {}

void cSceAtUnit::SetDisable(u8) {
    m_Flag &= ~FLAG_ENABLE;
    switch (m_Id) {
    case SCE_AT_9:
        onDisable();
        break;
    }
}

void cSceAtUnit::onDisable() {}

int cSceAtUnit::isEnable() {
    return m_Flag & FLAG_ENABLE;
}

void cSceAtUnit::getCenterPos(cVec &pos) {
    if (!(m_Flag & FLAG_ENABLE)) {
        return;
    }
    m_Area.AreaGetCenterPos(pos);
    pos.y += 0.4f;
}

INCLUDE_ASM(isHit__10cSceAtUnit11eScehitType);

INCLUDE_ASM(roomInit__13cSceAtManager);

void cSceAtManager::roomExit() {
    for (u32 i = 0; i < JUMP_UNIT_NUM; i++) {
        if (m_pJumpUnit[i]) {
            delete m_pJumpUnit[i];
            m_pJumpUnit[i] = 0;
        }
    }
}

INCLUDE_ASM(makeJumpUnit__13cSceAtManager);

void cSceAtManager::move() {
    if (!bitCkTop(Sys.m_StopFlag, 11)) {
        m_pAt5 = 0;
        m_pDispFlag = 0;
        field_0x6c = 0;
        m_pAt8 = 0;
        field_0x64 = 0;
        hitCheckAll();
    }
}

void cSceAtManager::moveBegin() {
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
        if (bitCkTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON)) {
            bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
        }
        bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
        bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_PUSH);
        bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_5);
        bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_EXEC);
    }
}

/* what each eSceAt_id does; the function returns 1 when no other unit with isAlways 0 may follow */
struct SCE_AT_FUNC_DATA {
    int (*pFunc)(cSceAtUnit *unit, u32 trg);
    u8 isAlways;
};
extern SCE_AT_FUNC_DATA D_003C2650[];

INCLUDE_ASM(hitCheckAll__13cSceAtManager);

INCLUDE_ASM(hitCheckUnit__13cSceAtManagerP10cSceAtUnitRC4cVecT2);

int cSceAtManager::isActBtnOk(cSceAtUnit *unit) {
    cPlBase *pl = Getplayer();
    cVec pos[2];
    if (bitCkTop(Sys.m_StopFlag, 6)) {
        return 0;
    }
    pos[0] = *pl->m_pPos;
    pos[0].y += 1.0f;
    return 1;
}

INCLUDE_ASM(getWorldArea__13cSceAtManagerR5cAreaPC10cSceAtUnit);

static int execNone(cSceAtUnit *unit, u32 trg) {
    return 0;
}

INCLUDE_ASM(execJump__FP10cSceAtUnitUi);

static int execFunc(cSceAtUnit *unit, u32 trg) {
    if (!unit->m_pExecFunc) {
        return 0;
    }
    int no = Sce()->taskExec(*(void (*)(void *))unit->m_pExecFunc, unit->m_pExecArg, unit->m_ExecTaskNo);
    Sce()->m_TaskWork[no][1] = trg;
    return 1;
}

INCLUDE_ASM(execFlag__FP10cSceAtUnitUi);

void messTask(void *arg);

static int execMess(cSceAtUnit *unit, u32 trg) {
    Sce()->taskExec((void *)messTask, unit, 1);
    return 1;
}

INCLUDE_ASM(messTask__FPv);

static int exec5(cSceAtUnit *unit, u32 trg) {
    g_SceAt.m_pAt5 = unit;
    return 0;
}

static int execButton(cSceAtUnit *unit, u32 trg) {
    return 0;
}

static int execDisp(cSceAtUnit *unit, u32 trg) {
    g_SceAt.m_pDispFlag = unit->m_Disp.m_Flag;
    g_SceAt.field_0x6c = unit->m_Disp.field_0x7c;
    return 0;
}

static int exec8(cSceAtUnit *unit, u32 trg) {
    if (!g_SceAt.m_pAt8) {
        if (trg & AREA_TRG_ENTER) {
            g_SceAt.m_pAt8 = &unit->m_At8;
            g_SceAt.field_0x64 = unit->m_At8.m_Enter;
        } else if (trg & AREA_TRG_LEAVE) {
            g_SceAt.field_0x64 = unit->m_At8.m_Leave;
        } else {
            g_SceAt.m_pAt8 = &unit->m_At8;
        }
    }
    return 0;
}

static int exec9(cSceAtUnit *unit, u32 trg) {
    return 0;
}

static int exec10(cSceAtUnit *unit, u32 trg) {
    return 0;
}

static int execFall(cSceAtUnit *unit, u32 trg) {
    return 0;
}

static int exec12(cSceAtUnit *unit, u32 trg) {
    return 0;
}

static int exec13(cSceAtUnit *unit, u32 trg) {
    return 0;
}

INCLUDE_ASM(isHitFall__13cSceAtManagerRC4cVecP4cVec);

INCLUDE_ASM(isHitAt13__13cSceAtManagerRC4cVecP4cVec);

int cSceAtManager::isHitAt12(const cVec &pos, cVec *center, f32 *radius) {
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        if (!(unit->m_Flag & cSceAtUnit::FLAG_ENABLE)) {
            continue;
        }
        if (unit->m_Id == SCE_AT_12) {
            cArea area;
            getWorldArea(area, unit);
            if (area.HitCheck(pos) == 1) {
                if (center) {
                    unit->getCenterPos(*center);
                }
                if (radius) {
                    *radius = unit->m_Area.m_Radius;
                }
                return 1;
            }
        }
    }
    return 0;
}

void cSceAtManager::SetDoorFunc(cSceAtUnit *unit, void *func, void *arg) {
    if (unit && unit->m_Id == SCE_AT_JUMP) {
        unit->m_Jump.m_pDoorFunc = func;
        unit->m_Jump.m_pDoorArg = arg;
    }
}

INCLUDE_ASM(AtDataSet_exec__13cSceAtManagerP10cSceAtUnitiPvT312eAreaTrgType);

void cSceAtManager::AtDataSet_exec(u16 no, int taskNo, void *func, void *arg, eAreaTrgType trgType) {
    cSceAtUnit *unit = getUnit(no);
    if (unit) {
        AtDataSet_exec(unit, taskNo, func, arg, trgType);
    }
}

void cSceAtManager::AtDataReset(cSceAtUnit *unit) {
    if (unit) {
        if (unit->m_TrgTypeOld != AREA_TRG_NONE) {
            unit->m_TrgType = unit->m_TrgTypeOld;
            unit->m_TrgTypeOld = AREA_TRG_NONE;
        }
        unit->m_ExecTaskNo = 0;
        unit->m_pExecFunc = 0;
    }
}

void cSceAtManager::AtDataReset(u16 no) {
    cSceAtUnit *unit = getUnit(no);
    if (unit) {
        AtDataReset(unit);
    }
}

void cSceAtManager::AtExecute(cSceAtUnit *unit) {
    if (unit) {
        D_003C2650[unit->m_Id].pFunc(unit, 0xFF);
    }
}

void cSceAtManager::AtExecute(u16 no) {
    cSceAtUnit *unit = getUnit(no);
    if (unit) {
        D_003C2650[unit->m_Id].pFunc(unit, 0xFF);
    }
}

int cSceAtManager::SetEnable(cSceAtUnit *unit) {
    if (!m_pSca || !unit) {
        return 0;
    }
    if (!unit->isEnable()) {
        unit->SetEnable(0);
    }
    return 1;
}

INCLUDE_ASM(SetEnable__13cSceAtManagerUs);

int cSceAtManager::SetDisable(cSceAtUnit *unit) {
    if (!m_pSca || !unit) {
        return 0;
    }
    if (unit->isEnable()) {
        unit->SetDisable(0);
    }
    return 1;
}

INCLUDE_ASM(SetDisable__13cSceAtManagerUs);

void cSceAtManager::getCenterPos(u16 no, cVec &pos) {
    if (m_pSca) {
        cSceAtUnit *unit = getUnit(no);
        if (unit) {
            unit->getCenterPos(pos);
        }
    }
}

int cSceAtManager::isHit(u32 no, eScehitType type) {
    cSceAtUnit *unit = getUnit(no);
    if (!unit) {
        return 0;
    }
    return unit->isHit(type);
}

cSceAtUnit *cSceAtManager::getJumpPointAt(u32 no) {
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        if (unit->m_Id == SCE_AT_JUMP && unit->m_Jump.m_JumpNo == no) {
            return unit;
        }
    }
    return 0;
}

INCLUDE_ASM(getJumpUpPoint__13cSceAtManagerRC4cVecP4cVecPf);

void cSceAtManager::initUnit() {
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        switch (unit->m_Id) {
        case SCE_AT_MESS:
            if (!(unit->m_TrgType & AREA_TRG_8)) {
                unit->m_TrgType = (unit->m_TrgType & AREA_TRG_ONCE) | AREA_TRG_8;
                unit->m_ActType = ACT_TYPE_2;
                unit->m_Priority = SCE_PRIORITY_1;
                if (unit->m_Mess.m_CamNo) {
                    char name[16];
                    sprintf(name, "A%02d", unit->m_Mess.m_CamNo - 1);
                    unit->m_Mess.m_pCam = SearchCameraData(name);
                } else {
                    unit->m_Mess.m_pCam = 0;
                }
            }
            break;
        case SCE_AT_5:
            unit->m_TrgType = AREA_TRG_IN;
            break;
        case SCE_AT_JUMP:
            if (!(unit->m_TrgType & AREA_TRG_8)) {
                switch (unit->m_Jump.m_Kind) {
                case 0:
                default:
                    unit->m_TrgType = (unit->m_TrgType & AREA_TRG_ONCE) | AREA_TRG_8;
                    unit->m_ActType = ACT_TYPE_JUMP;
                    unit->m_Priority = SCE_PRIORITY_4;
                    break;
                case cSceAtUnit::JUMP_KIND_UP:
                    unit->m_TrgType = AREA_TRG_NONE;
                    unit->m_ActType = ACT_TYPE_NONE;
                    unit->m_Priority = SCE_PRIORITY_0;
                    break;
                }
            } else if (unit->m_Jump.m_Kind == cSceAtUnit::JUMP_KIND_UP) {
                unit->m_TrgType = AREA_TRG_NONE;
                unit->m_ActType = ACT_TYPE_NONE;
                unit->m_Priority = SCE_PRIORITY_0;
            }
            break;
        case SCE_AT_9:
            initAt9(unit);
            break;
        case SCE_AT_10:
            if (!(unit->m_TrgType & AREA_TRG_8)) {
                unit->m_TrgType = (unit->m_TrgType & AREA_TRG_ONCE) | AREA_TRG_8;
                unit->m_ActType = ACT_TYPE_2;
                unit->m_Priority = SCE_PRIORITY_4;
            }
            break;
        case SCE_AT_8:
            unit->m_TrgType = AREA_TRG_IN | AREA_TRG_ENTER | AREA_TRG_LEAVE;
            break;
        case SCE_AT_FALL:
            initFall(unit);
            break;
        }
    }
}

void cSceAtManager::initAt9(cSceAtUnit *unit) {
    if (unit->m_Area.m_Kind == cArea::KIND_QUAD && (unit->m_Flag & cSceAtUnit::FLAG_ENABLE)) {
        unit->onEnable();
    }
}

void cSceAtManager::initFall(cSceAtUnit *unit) {}

int cSceAtManager::AtHitCheckNo(const cVec &pos, int no) {
    cSceAtUnit *unit = getUnit(no);
    cVec p(pos.x, pos.y, pos.z);
    if (!unit) {
        return 0;
    }
    cArea area;
    getWorldArea(area, unit);
    return area.HitCheck(p);
}

void cSceAtManager::addUnitData(cSceAtUnit *unit, eScePriority priority, cObj *obj, s16 partsNo) {
    if (unit) {
        unit->m_pObj = obj;
        unit->m_PartsNo = partsNo;
        unit->m_Priority = priority;
        addOt(&m_Ot[priority], unit);
    }
}

void cSceAtManager::delUnitData(cSceAtUnit *unit) {
    if (unit) {
        delOt(&m_Ot[SCE_PRIORITY_NUM - 1], unit);
    }
}

INCLUDE_ASM(clearOt__13cSceAtManagerPUii);

void cSceAtManager::addOt(u32 *ot, cSceAtUnit *unit) {
    unit->m_Tag = *ot;
    *ot = (u32)unit | 0x80000000;
}

INCLUDE_ASM(delOt__13cSceAtManagerPUiP10cSceAtUnit);

cSceAtUnit *cSceAtManager::getTop() {
    return (cSceAtUnit *)&m_Ot[SCE_PRIORITY_NUM - 1];
}

INCLUDE_ASM(getNext__13cSceAtManagerP10cSceAtUnit);

INCLUDE_ASM(getUnit__13cSceAtManagerUi);

int cSceAtManager::isDisp(u8 no) {
    int on = 1;
    if (m_pDispFlag) {
        if (bitCkTop(m_pDispFlag, no)) {
            on = 0;
        }
    }
    return on;
}

f32 cSceAtManager::adjustAngle(f32 ang) {
    if (ang >= PI) {
        do {
            ang -= 2.0f * PI;
        } while (ang >= PI);
    } else {
        while (ang < -PI) {
            ang += 2.0f * PI;
        }
    }
    return ang;
}
