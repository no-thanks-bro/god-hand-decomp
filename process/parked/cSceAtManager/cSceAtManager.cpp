/* cSceAtManager, the whole file as a draft; the functions that src/cSceAtManager.cpp has as INCLUDE_ASM did not match with these texts (score):
   92.06% hitCheckQuad__11cSceHitAreaRC4cVec
   93.94% hitCheckCircle__11cSceHitAreaRC4cVec
   88.00% hitCheckSphere__11cSceHitAreaRC4cVec
   51.43% AtInit__10cSceAtUnit9eSceAt_id12eAre
   80.00% AreaSet__10cSceAtUnitR4cVecff9eAreaT
   77.08% isHit__10cSceAtUnit11eScehitType  ou
   98.91% roomInit__13cSceAtManager  ours 183,
   85.00% makeJumpUnit__13cSceAtManager  ours
   34.75% hitCheckAll__13cSceAtManager  ours 1
   95.04% hitCheckUnit__13cSceAtManagerP10cSce
   63.00% getWorldArea__13cSceAtManagerR5cArea
   48.94% execJump__FP10cSceAtUnitUi  ours 45,
   41.00% execFlag__FP10cSceAtUnitUi  ours 100
   83.33% messTask__FPv  ours 30, original 30
   83.33% isHitFall__13cSceAtManagerRC4cVecP4c
   83.02% isHitAt13__13cSceAtManagerRC4cVecP4c
   93.33% AtDataSet_exec__13cSceAtManagerP10cS
   95.00% SetEnable__13cSceAtManagerUs  ours 2
   95.00% SetDisable__13cSceAtManagerUs  ours
   46.49% getJumpUpPoint__13cSceAtManagerRC4cV
   56.25% clearOt__13cSceAtManagerPUii  ours 1
   76.92% delOt__13cSceAtManagerPUiP10cSceAtUn
   50.00% getNext__13cSceAtManagerP10cSceAtUni
   89.66% getUnit__13cSceAtManagerUi  ours 27,
   One or two tries each. Not written: the second half of hitCheckAll (from 0x2c1880: what the unit does, g_ActBtn.set, the table at 0x3c2650,
   AREA_TRG_ONCE, and the second loop that sets HIT_BIT_ENTER / HIT_BIT_LEAVE) and execButton (0x2c2468 returns 0, matches).
   Next ideas: hitCheckCircle / Sphere: m_Radius is loaded before the square root, compared as `m_Radius < r`. getNext, delOt: the constant 0xFFFFFFFF
   stands in two registers, so the loop is a do-while behind an if. isHitFall, isHitAt13: as isHitAt12, which matches, but both tests in one
   load (lw, andi 0xFF01, bne 0xB01). isHit: `m_HitFlag` through a local pointer. AreaSet: the call takes the kind as the third argument last.
   execFlag: constant and flag word loaded in another order in each arm. AtInit: the order of the stores. */
#include <new>
#include "cSceAtManager.h"
#include "Sys.h"
#include "bit.h"
#include "cActionButton.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDoor.h"
#include "cMessage.h"
#include "cObj.h"
#include "cPlBase.h"
#include "cScenario.h"
#include "fpu.h"
#include "math.h"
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

int cSceHitArea::hitCheckQuad(const cVec &pos) {
    if (pos.y < m_Low) {
        return 0;
    }
    if (pos.y > m_High) {
        return 0;
    }
    f32 px = pos.x - m_Corner[0].x;
    f32 pz = pos.z - m_Corner[0].z;
    f32 ax = m_Corner[1].x - m_Corner[0].x;
    f32 az = m_Corner[1].z - m_Corner[0].z;
    f32 bx = m_Corner[3].x - m_Corner[0].x;
    f32 bz = m_Corner[3].z - m_Corner[0].z;
    if (ax * pz > az * px) {
        return 0;
    }
    if (bx * pz < bz * px) {
        return 0;
    }
    f32 cx = m_Corner[2].x - m_Corner[0].x;
    f32 cz = m_Corner[2].z - m_Corner[0].z;
    px -= cx;
    pz -= cz;
    ax -= cx;
    az -= cz;
    bx -= cx;
    bz -= cz;
    if (ax * pz < az * px) {
        return 0;
    }
    if (bx * pz > bz * px) {
        return 0;
    }
    return 1;
}

int cSceHitArea::hitCheckCircle(const cVec &pos) {
    if (pos.y < m_Low) {
        return 0;
    }
    if (pos.y > m_High) {
        return 0;
    }
    f32 x = pos.x - m_Center.x;
    f32 z = pos.z - m_Center.z;
    if (m_Radius < fpuSqrt(x * x + z * z)) {
        return 0;
    }
    return 1;
}

int cSceHitArea::hitCheckSphere(const cVec &pos) {
    f32 x = pos.x - m_Center.x;
    f32 y = pos.y - m_Low;
    f32 z = pos.z - m_Center.z;
    if (m_Radius < fpuSqrt(x * x + y * y + z * z)) {
        return 0;
    }
    return 1;
}

void cSceAtUnit::AtInit(eSceAt_id id, eAreaHitType hitType, eAreaTrgType trgType, eActType actType) {
    memset(this, 0, sizeof(cSceAtUnit));
    m_Flag = 3;
    m_Priority = SCE_PRIORITY_8;
    m_ActType2 = ACT_TYPE_NONE;
    m_No = NO_NONE;
    m_TrgType = trgType;
    m_HitType = hitType;
    m_ActType = actType;
    m_Id = id;
}

void cSceAtUnit::AreaSet(cVec &pos, f32 a, f32 b, eAreaType type) {
    m_Area.set(pos, type, a, a, b);
}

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

int cSceAtUnit::isHit(eScehitType type) {
    switch (type) {
    case SCE_HIT_0:
        return bitCkTop(&m_HitFlag, HIT_BIT_ON);
    case SCE_HIT_1:
        return bitCkTop(&m_HitFlag, HIT_BIT_ENTER);
    case SCE_HIT_2:
        return bitCkTop(&m_HitFlag, HIT_BIT_LEAVE);
    case SCE_HIT_3:
        return bitCkTop(&m_HitFlag, HIT_BIT_ON) ^ bitCkTop(&m_HitFlag, HIT_BIT_OLD);
    case SCE_HIT_4:
        return bitCkTop(&m_HitFlag, HIT_BIT_PUSH);
    case SCE_HIT_5:
        return bitCkTop(&m_HitFlag, HIT_BIT_ON) && bitCkTop(&m_HitFlag, HIT_BIT_PUSH);
    case SCE_HIT_6:
        return bitCkTop(&m_HitFlag, HIT_BIT_5);
    case SCE_HIT_7:
        return bitCkTop(&m_HitFlag, HIT_BIT_EXEC);
    }
    return 0;
}

void cSceAtManager::roomInit() {
    m_pMehUnit = 0;
    m_pScaUnit = 0;
    clearOt(m_Ot, SCE_PRIORITY_NUM);
    m_pSca = (SCE_AT_FILE *)SearchData(Sys.m_pRoomData, "SCA", 0);
    if (m_pSca && m_pSca->m_Version == SCE_AT_VERSION) {
        m_pScaUnit = (cSceAtUnit *)(m_pSca + 1);
        for (int i = m_pSca->m_Num - 1; i >= 0; i--) {
            addOt(&m_Ot[m_pScaUnit[i].m_Priority], &m_pScaUnit[i]);
        }
    }
    m_pMeh = (SCE_AT_FILE *)SearchData(Sys.m_pRoomData, "MEH", 0);
    if (m_pMeh && m_pMeh->m_Version == SCE_AT_VERSION) {
        m_pMehUnit = (cSceAtUnit *)(m_pMeh + 1);
        for (int i = 0; i < m_pMeh->m_Num; i++) {
            m_pMehUnit[i].m_No += 0x80;
            addOt(&m_Ot[m_pMehUnit[i].m_Priority], &m_pMehUnit[i]);
        }
    }
    m_pSci = (SCE_AT_FILE *)SearchData(Sys.m_pRoomData, "SCI", 0);
    if (m_pSci && m_pSci->m_Version == SCE_AT_VERSION) {
        m_pSciUnit = (cSceAtUnit *)(m_pSci + 1);
        for (int i = m_pSci->m_Num - 1; i >= 0; i--) {
            m_pSciUnit[i].m_No += 0x100;
            addOt(&m_Ot[m_pSciUnit[i].m_Priority], &m_pSciUnit[i]);
        }
    }
    m_pScl = (SCE_AT_FILE *)SearchData(Sys.m_pRoomData, "SCL", 0);
    if (m_pScl && m_pScl->m_Version == SCE_AT_VERSION) {
        m_pSclUnit = (cSceAtUnit *)(m_pScl + 1);
        for (int i = m_pScl->m_Num - 1; i >= 0; i--) {
            m_pSclUnit[i].m_No += 0x180;
            addOt(&m_Ot[m_pSclUnit[i].m_Priority], &m_pSclUnit[i]);
        }
    }
    makeJumpUnit();
    initUnit();
    m_pAt5 = 0;
    m_pDispFlag = 0;
    field_0x6c = 0;
    m_pAt8 = 0;
    field_0x64 = 0;
}

void cSceAtManager::roomExit() {
    for (u32 i = 0; i < JUMP_UNIT_NUM; i++) {
        if (m_pJumpUnit[i]) {
            delete m_pJumpUnit[i];
            m_pJumpUnit[i] = 0;
        }
    }
}

void cSceAtManager::makeJumpUnit() {
    for (u32 i = 0; i < JUMP_UNIT_NUM; i++) {
        m_pJumpUnit[i] = 0;
    }
    SCE_JUMP_FILE *file = (SCE_JUMP_FILE *)SearchData(Sys.m_pRoomData, "JMP", 0);
    if (!file) {
        return;
    }
    u32 num = 0;
    for (u32 i = 0; i < file->m_Num; i++) {
        if (num >= JUMP_UNIT_NUM) {
            break;
        }
        if (getJumpPointAt(i)) {
            continue;
        }
        m_pJumpUnit[num] = new cSceAtUnit;
        if (!m_pJumpUnit[num]) {
            break;
        }
        SCE_JUMP_POINT *point = &file->m_Point[i];
        if (point->m_RoomNo == Sys.m_RoomNo && point->m_No == i) {
            continue;
        }
        m_pJumpUnit[num]->AtInit(SCE_AT_JUMP, AREA_HIT_FRONT_ANGLE, AREA_TRG_PUSH, ACT_TYPE_NONE);
        s16 ang = point->m_DoorAngY + 180;
        if (ang > 180) {
            ang -= 360;
        }
        m_pJumpUnit[num]->m_Dir = ang / 2;
        m_pJumpUnit[num]->m_DirRange = 40;
        cVec pos(point->m_DoorPos[0] * 0.01f, point->m_DoorPos[1] * 0.01f, point->m_DoorPos[2] * 0.01f);
        m_pJumpUnit[num]->AreaSet(pos, 3.0f, 3.0f, AREA_TYPE_1);
        m_pJumpUnit[num]->m_Jump.m_JumpNo = i;
        addOt(&m_Ot[SCE_PRIORITY_4], m_pJumpUnit[num]);
        num++;
    }
}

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

int cSceAtManager::hitCheckAll() {
    cPlBase *pl = Getplayer();
    cVec front;
    cVec pos;
    front.set(0.0f, 0.4f, 1.0f);
    int isExec = 0;
    MtxMulVec(front, pl->m_Mtx, front);
    pos = *pl->m_pPos;
    pos.y += 0.4f;
    cVec hit;
    if (ChkLine(pos, front, &hit, 0, 7, 0x10, 0, 0, 0, 0, 1, 0, false)) {
        front = hit;
    }
    u32 trg = AREA_TRG_IN;
    if (Sys.m_Key.m_Push & 1) {
        trg |= AREA_TRG_PUSH;
    }
    if (Sys.m_Key.m_On & 1) {
        trg |= AREA_TRG_HOLD;
    }
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        trg &= ~(AREA_TRG_ENTER | AREA_TRG_LEAVE | AREA_TRG_40);
        bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
        bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        if (!unit->isEnable()) {
            bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
            continue;
        }
        if (!hitCheckUnit(unit, front, pos)) {
            bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
            if (!bitCkTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD)) {
                continue;
            }
            trg |= AREA_TRG_LEAVE;
            bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        } else {
            bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
            if (trg & AREA_TRG_PUSH) {
                bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_PUSH);
            }
            if ((bitCkTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON) ^ bitCkTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD)) & bitCkTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON)) {
                trg |= AREA_TRG_ENTER;
                bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
            }
            if (bitCkTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_5)) {
                trg |= AREA_TRG_40;
            }
        }
    }
    return isExec;
}

int cSceAtManager::hitCheckUnit(cSceAtUnit *unit, const cVec &front, const cVec &pos) {
    cPlBase *pl = Getplayer();
    f32 dir = unit->m_Dir * 2 * DEG_TO_RAD;
    cArea area;
    getWorldArea(area, unit);
    if (unit->m_pObj) {
        f32 angY;
        if (unit->m_PartsNo < 0) {
            angY = unit->m_pObj->m_Rot.y;
        } else {
            angY = unit->m_pObj->getParts(unit->m_PartsNo)->m_Rot.y;
        }
        if (!(unit->m_Flag & cSceAtUnit::FLAG_NO_ROT)) {
            dir = adjustAngle(dir + angY);
        }
        if (unit->m_Flag & cSceAtUnit::FLAG_DIR) {
            dir = adjustAngle(dir + unit->m_ObjDir * 2 * DEG_TO_RAD);
        }
    }
    int isHit = area.HitCheck(unit->m_HitType != AREA_HIT_0 ? front : pos);
    if (isHit == 1 && (unit->m_HitType & AREA_HIT_ANGLE)) {
        f32 diff = fabsf(dir - pl->m_Rot.y);
        if (diff > PI) {
            diff = 2.0f * PI - diff;
        }
        if (diff > unit->m_DirRange * 2 * DEG_TO_RAD) {
            isHit = 0;
        }
    }
    return isHit;
}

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

void cSceAtManager::getWorldArea(cArea &area, const cSceAtUnit *unit) {
    cVec p[4];
    cMatrix mtx;
    cMatrix world;
    area = unit->m_Area;
    if (!unit->m_pObj) {
        return;
    }
    if (unit->m_PartsNo < 0) {
        MtxCopy(world, unit->m_pObj->m_Mtx);
    } else {
        MtxCopy(world, unit->m_pObj->getParts(unit->m_PartsNo)->m_Mtx);
    }
    if (unit->m_Flag & cSceAtUnit::FLAG_NO_ROT) {
        MtxInitRotY(mtx, 0.0f);
        mtx.row(3) = world.row(3);
    } else if (unit->m_Flag & cSceAtUnit::FLAG_DIR) {
        MtxInitRotY(mtx, adjustAngle(unit->m_pObj->m_Rot.y + unit->m_ObjDir * 2 * DEG_TO_RAD));
        mtx.row(3) = world.row(3);
    } else {
        MtxCopy(mtx, world);
    }
    switch (area.m_Kind) {
    case cArea::KIND_QUAD:
        p[0].set(area.m_Corner[0].x, area.m_Y, area.m_Corner[0].z);
        p[1].set(area.m_Corner[1].x, area.m_Y, area.m_Corner[1].z);
        p[2].set(area.m_Corner[2].x, area.m_Y, area.m_Corner[2].z);
        p[3].set(area.m_Corner[3].x, area.m_Y, area.m_Corner[3].z);
        MtxMulVec(p[0], mtx, p[0]);
        MtxMulVec(p[1], mtx, p[1]);
        MtxMulVec(p[2], mtx, p[2]);
        MtxMulVec(p[3], mtx, p[3]);
        area.m_Corner[0].x = p[0].x;
        area.m_Corner[0].z = p[0].z;
        area.m_Corner[1].x = p[1].x;
        area.m_Corner[1].z = p[1].z;
        area.m_Corner[2].x = p[2].x;
        area.m_Corner[2].z = p[2].z;
        area.m_Corner[3].x = p[3].x;
        area.m_Corner[3].z = p[3].z;
        area.m_Y = p[0].y;
        break;
    case cArea::KIND_CIRCLE:
        p[0].set(area.m_Corner[0].x, area.m_Y, area.m_Corner[0].z);
        MtxMulVec(p[0], mtx, p[0]);
        area.m_Corner[0].x = p[0].x;
        area.m_Corner[0].z = p[0].z;
        area.m_Y = p[0].y;
        break;
    }
}

static int execNone(cSceAtUnit *unit, u32 trg) {
    return 0;
}

static int execJump(cSceAtUnit *unit, u32 trg) {
    if (!flagTest(Sys.m_Flag584, 3)) {
        if (!Door.getJumpData(unit->m_Jump.m_JumpNo, unit->m_Jump.field_0x5e, 2, false, 0)) {
            return 0;
        }
        switch (unit->m_Jump.m_Kind) {
        case 0:
            break;
        case cSceAtUnit::JUMP_KIND_UP:
            return 0;
        }
        if (unit->m_Jump.m_pDoorFunc) {
            Sce()->SetDoorExitFunc(unit->m_Jump.m_pDoorFunc, unit->m_Jump.m_pDoorArg);
            if (Door.m_RoomNo == 0xFFFF) {
                unit->m_Jump.m_pDoorFunc = 0;
            }
        }
        Door.setDoorJump();
    }
    return 0;
}

static int execFunc(cSceAtUnit *unit, u32 trg) {
    if (!unit->m_pExecFunc) {
        return 0;
    }
    int no = Sce()->taskExec(*(void (*)(void *))unit->m_pExecFunc, unit->m_pExecArg, unit->m_ExecTaskNo);
    Sce()->m_TaskWork[no][1] = trg;
    return 1;
}

static int execFlag(cSceAtUnit *unit, u32 trg) {
    switch (unit->m_FlagData.m_Kind) {
    case cSceAtManager::FLAG_KIND_ROOM:
        if (unit->m_FlagData.m_On == 1) {
            if (unit->m_FlagData.m_No < cSceAtManager::FLAG_NUM) {
                bitOnTop(&Sys.m_Flag5ec, unit->m_FlagData.m_No);
            }
        } else if (unit->m_FlagData.m_No < cSceAtManager::FLAG_NUM) {
            bitOffTop(&Sys.m_Flag5ec, unit->m_FlagData.m_No);
        }
        break;
    case cSceAtManager::FLAG_KIND_1:
        break;
    case cSceAtManager::FLAG_KIND_SAVE: {
        SCE_ROOM_DATA *room = Sce()->getRoomData(Sys.m_RoomNo);
        if (room && room->saveNo != 0xFFFF) {
            if (unit->m_FlagData.m_On == 1) {
                if (unit->m_FlagData.m_No < cSceAtManager::FLAG_NUM) {
                    bitOnTop(&CoreSave.m_pSave->m_Flag, unit->m_FlagData.m_No);
                }
            } else if (unit->m_FlagData.m_No < cSceAtManager::FLAG_NUM) {
                bitOffTop(&CoreSave.m_pSave->m_Flag, unit->m_FlagData.m_No);
            }
        }
        break;
    }
    }
    return 0;
}

void messTask(void *arg);

static int execMess(cSceAtUnit *unit, u32 trg) {
    Sce()->taskExec((void *)messTask, unit, 1);
    return 1;
}

void messTask(void *arg) {
    cSceAtUnit *unit = (cSceAtUnit *)arg;
    u32 no = unit->m_Mess.m_MessNo;
    if (no < 0x1000) {
        no = Message->getMessNo(*(u16 *)unit->m_Data, no);
    }
    Sce()->execUpCut(no, unit->m_Mess.m_pCam, false, 0, 1);
    Sce()->exit();
}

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

int cSceAtManager::isHitFall(const cVec &pos, cVec *back) {
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        if ((unit->m_Flag & cSceAtUnit::FLAG_ENABLE) && unit->m_Id == SCE_AT_FALL) {
            cArea area;
            getWorldArea(area, unit);
            if (area.HitCheck(pos) == 1) {
                if (back) {
                    *back = unit->m_Pos;
                }
                return 1;
            }
        }
    }
    return 0;
}

int cSceAtManager::isHitAt13(const cVec &pos, cVec *back) {
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        if (unit->m_Id == SCE_AT_13) {
            cArea area;
            getWorldArea(area, unit);
            if (area.HitCheck(pos) == 1) {
                if (back) {
                    *back = unit->m_Pos;
                }
                return 1;
            }
        }
    }
    return 0;
}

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

void cSceAtManager::AtDataSet_exec(cSceAtUnit *unit, int taskNo, void *func, void *arg, eAreaTrgType trgType) {
    if (unit) {
        if (trgType != AREA_TRG_NONE) {
            if (unit->m_TrgTypeOld == AREA_TRG_NONE) {
                unit->m_TrgTypeOld = unit->m_TrgType;
            }
            unit->m_TrgType = trgType;
        }
        unit->m_pExecFunc = func;
        unit->m_ExecTaskNo = taskNo;
        unit->m_pExecArg = arg;
    }
}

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

int cSceAtManager::SetEnable(u16 no) {
    if (m_pSca) {
        cSceAtUnit *unit = getUnit(no);
        if (unit) {
            return SetEnable(unit);
        }
    }
    return 0;
}

int cSceAtManager::SetDisable(cSceAtUnit *unit) {
    if (!m_pSca || !unit) {
        return 0;
    }
    if (unit->isEnable()) {
        unit->SetDisable(0);
    }
    return 1;
}

int cSceAtManager::SetDisable(u16 no) {
    if (m_pSca) {
        cSceAtUnit *unit = getUnit(no);
        if (unit) {
            return SetDisable(unit);
        }
    }
    return 0;
}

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

int cSceAtManager::getJumpUpPoint(const cVec &pos, cVec *to, f32 *angY) {
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        if (unit->m_Id == SCE_AT_JUMP && unit->m_Jump.m_Kind == cSceAtUnit::JUMP_KIND_UP) {
            cVec p(pos);
            cArea area;
            getWorldArea(area, unit);
            if (area.HitCheck(p) == 1) {
                SCE_JUMP_FILE *file = (SCE_JUMP_FILE *)SearchData(Sys.m_pRoomData, "JMP", 0);
                if (!file) {
                    return 0;
                }
                if (unit->m_Jump.m_JumpNo >= file->m_Num) {
                    return 0;
                }
                SCE_JUMP_POINT *point = &file->m_Point[unit->m_Jump.m_JumpNo];
                if (point->m_RoomNo != Sys.m_RoomNo) {
                    return 0;
                }
                to->set(point->m_Pos[0] * 0.01f, point->m_Pos[1] * 0.01f, point->m_Pos[2] * 0.01f);
                *angY = point->m_AngY * DEG_TO_RAD;
                return 1;
            }
        }
    }
    return 0;
}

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

void cSceAtManager::clearOt(u32 *ot, int num) {
    *ot = 0xFFFFFFFF;
    for (num--; num > 0; num--) {
        ot[1] = (u32)ot & 0x7FFFFFFF;
        ot++;
    }
}

void cSceAtManager::addOt(u32 *ot, cSceAtUnit *unit) {
    unit->m_Tag = *ot;
    *ot = (u32)unit | 0x80000000;
}

void cSceAtManager::delOt(u32 *ot, cSceAtUnit *unit) {
    while (*ot != 0xFFFFFFFF) {
        u32 tag = *ot;
        if ((tag & 0x80000000) && (cSceAtUnit *)(tag & 0x7FFFFFFF) == unit) {
            *ot = unit->m_Tag;
            return;
        }
        ot = (u32 *)(tag & 0x7FFFFFFF);
    }
}

cSceAtUnit *cSceAtManager::getTop() {
    return (cSceAtUnit *)&m_Ot[SCE_PRIORITY_NUM - 1];
}

cSceAtUnit *cSceAtManager::getNext(cSceAtUnit *unit) {
    u32 tag = unit->m_Tag;
    while (tag != 0xFFFFFFFF) {
        if (tag & 0x80000000) {
            return (cSceAtUnit *)(tag & 0x7FFFFFFF);
        }
        tag = *(u32 *)(tag & 0x7FFFFFFF);
    }
    return 0;
}

cSceAtUnit *cSceAtManager::getUnit(u32 no) {
    if (no == cSceAtUnit::NO_NONE) {
        return 0;
    }
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        if (unit->m_No == no) {
            return unit;
        }
    }
    return 0;
}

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
