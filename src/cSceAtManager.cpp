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
#include "mtx.h"
#include "stageData.h"
#include "stdio.h"
#include "string.h"


cSceAtManager g_SceAt;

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
    if (ax * pz < az * px || bx * pz > bz * px) {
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
    f32 r = m_Radius;
    if (fpuSqrt(x * x + z * z) > r) {
        return 0;
    }
    return 1;
}

int cSceHitArea::hitCheckSphere(const cVec &pos) {
    f32 x = pos.x - m_Center.x;
    f32 y = pos.y - m_Low;
    f32 z = pos.z - m_Center.z;
    f32 r = m_Radius;
    if (fpuSqrt(x * x + y * y + z * z) > r) {
        return 0;
    }
    return 1;
}

void cSceAtUnit::AtInit(eSceAt_id id, eAreaHitType hitType, eAreaTrgType trgType, eActType actType) {
    memset(this, 0, sizeof(cSceAtUnit));
    m_Flag = 3;
    m_Id = id;
    m_TrgType = trgType;
    m_HitType = hitType;
    m_Priority = SCE_PRIORITY_8;
    m_ActType = actType;
    m_ActType2 = ACT_TYPE_NONE;
    m_No = NO_NONE;
}

void cSceAtUnit::AreaSet(cVec &pos, f32 size, f32 height, eAreaType type) {
    m_Area.set(pos, size, size, height, type);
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
    u32 *flag = &m_HitFlag;
    switch (type) {
    case SCE_HIT_IN:
        return bitCkTop(flag, HIT_BIT_ON);
    case SCE_HIT_ENTER:
        return bitCkTop(flag, HIT_BIT_ENTER);
    case SCE_HIT_LEAVE:
        return bitCkTop(flag, HIT_BIT_LEAVE);
    case SCE_HIT_ENTER_LEAVE:
        return bitCkTop(flag, HIT_BIT_ON) != bitCkTop(flag, HIT_BIT_OLD);
    case SCE_HIT_PUSH:
        return bitCkTop(flag, HIT_BIT_PUSH);
    case SCE_HIT_PUSH_IN:
        return bitCkTop(flag, HIT_BIT_ON) && bitCkTop(flag, HIT_BIT_PUSH);
    case SCE_HIT_6:
        return bitCkTop(flag, HIT_BIT_5);
    case SCE_HIT_EXEC:
        return bitCkTop(flag, HIT_BIT_EXEC);
    }
    return 0;
}

void cSceAtManager::roomInit() {
    m_pScaUnit = 0;
    m_pMehUnit = 0;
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
    m_At8Value = 0;
}

void cSceAtManager::roomExit() {
    for (u32 i = 0; i < JUMP_UNIT_NUM; i++) {
        if (m_pJumpUnit[i]) {
            delete m_pJumpUnit[i];
            m_pJumpUnit[i] = 0;
        }
    }
}

/* a number of a file, which is counted in units: centimetres, degrees. GUESS: the name */
inline f32 toFloat(int value, f32 unit) { return value * unit; }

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
            return;
        }
        if (getJumpPointAt(i)) {
            continue;
        }
        m_pJumpUnit[num] = new cSceAtUnit;
        if (!m_pJumpUnit[num]) {
            return;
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
        cVec pos(toFloat(point->m_DoorPos[0], 0.01f), toFloat(point->m_DoorPos[1], 0.01f), toFloat(point->m_DoorPos[2], 0.01f));
        m_pJumpUnit[num]->AreaSet(pos, 3.0f, 3.0f, AREA_TYPE_QUAD);
        m_pJumpUnit[num]->m_Jump.m_JumpNo = i;
        addOt(&m_Ot[SCE_PRIORITY_4], m_pJumpUnit[num]);
        num++;
    }
}

void cSceAtManager::move() {
    if (!bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_SCE_AT)) {
        m_pAt5 = 0;
        m_pDispFlag = 0;
        field_0x6c = 0;
        m_pAt8 = 0;
        m_At8Value = 0;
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

static int execNone(cSceAtUnit *unit, u32 trg);
static int execJump(cSceAtUnit *unit, u32 trg);
static int execFunc(cSceAtUnit *unit, u32 trg);
static int execFlag(cSceAtUnit *unit, u32 trg);
static int execMess(cSceAtUnit *unit, u32 trg);
static int exec5(cSceAtUnit *unit, u32 trg);
static int execButton(cSceAtUnit *unit, u32 trg);
static int execDisp(cSceAtUnit *unit, u32 trg);
static int exec8(cSceAtUnit *unit, u32 trg);
static int exec9(cSceAtUnit *unit, u32 trg);
static int exec10(cSceAtUnit *unit, u32 trg);
static int execFall(cSceAtUnit *unit, u32 trg);
static int exec12(cSceAtUnit *unit, u32 trg);
static int exec13(cSceAtUnit *unit, u32 trg);

static SCE_AT_FUNC_DATA SceAtFunc[SCE_AT_NUM] = {
    {execNone, 1},
    {execJump, 0},
    {execFunc, 1},
    {execFlag, 1},
    {execMess, 0},
    {exec5, 1},
    {execButton, 1},
    {execDisp, 1},
    {exec8, 1},
    {exec9, 1},
    {exec10, 0},
    {execFall, 1},
    {exec12, 1},
    {exec13, 1},
};

/* GUESS: the name; for the bits of cSceAtUnit::m_HitFlag */
inline u8 isHitBit(const u32 *flag, u32 no) {
    u8 on = 0;
    if (flag[no >> 5] & (0x80000000 >> (no & 31))) {
        on = 1;
    }
    return on;
}

int cSceAtManager::hitCheckAll() {
    cPlBase *pl = Getplayer();
    cVec front;
    cVec pos;
    front.set(0.0f, 0.4f, 1.0f);
    int isExec = 0;
    int on;
    int old;
    MtxMulVec(front, pl->m_Mtx, front);
    pos = *pl->m_pPos;
    pos.y += 0.4f;
    cVec hit;
    if (ChkLine(pos, front, &hit, 0, 7, 0x10, 0, 0, 0, 0, 0, 0, true)) {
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
    while (1) {
        trg &= ~(AREA_TRG_ENTER | AREA_TRG_LEAVE | AREA_TRG_40);
        unit = getNext(unit);
        if (!unit) {
            break;
        }
        bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
        bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        if (!unit->isEnable()) {
            bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
            continue;
        }
        if (!hitCheckUnit(unit, front, pos)) {
            bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
            old = isHitBit(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
            if (!old) {
                continue;
            }
            trg |= AREA_TRG_LEAVE;
            bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        } else {
            bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
            if (trg & AREA_TRG_PUSH) {
                bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_PUSH);
            }
            on = isHitBit(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
            old = isHitBit(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
            if ((old ^ on) & on) {
                trg |= AREA_TRG_ENTER;
                bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
            }
            if (bitCkTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_5)) {
                trg |= AREA_TRG_40;
            }
        }
        if (unit->m_Id == SCE_AT_FUNC && !unit->m_pExecFunc) {
            continue;
        }
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_UNPLAYABLE)) {
            switch (unit->m_Id) {
            case SCE_AT_DISP:
            case SCE_AT_8:
                break;
            default:
                continue;
            }
        }
        int id = unit->m_pExecFunc ? SCE_AT_FUNC : unit->m_Id;
        if (unit->m_TrgType & AREA_TRG_ACT_BTN) {
            if (isActBtnOk(unit) == 1) {
                if (id == SCE_AT_BUTTON) {
                    g_ActBtn.set((eScePriority)unit->m_Priority, (eActType)unit->m_ActType, ACT_BTN_TYPE_0, unit->m_Button.m_pFunc,
                                 unit->m_Button.m_pArg, ACT_FUNC_CALL);
                } else {
                    g_ActBtn.set((eScePriority)unit->m_Priority, (eActType)unit->m_ActType, ACT_BTN_TYPE_0, (void *)SceAtFunc[id].pFunc, unit,
                                 ACT_FUNC_SCE_AT);
                }
            }
        } else if ((unit->m_TrgType & trg) && id < SCE_AT_NUM) {
            if (!isExec || SceAtFunc[id].isAlways == 1) {
                bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_EXEC);
                if (SceAtFunc[id].pFunc(unit, trg) == 1) {
                    isExec = 1;
                }
                if (unit->m_TrgType & AREA_TRG_ONCE) {
                    if (unit->m_Id != SCE_AT_FUNC || unit->m_pExecFunc) {
                        unit->SetDisable(0);
                    }
                }
            }
        }
    }
    unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        on = isHitBit(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
        old = isHitBit(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
        if ((old ^ on) & on) {
            bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
        } else {
            bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
        }
        if ((old ^ on) & old) {
            bitOnTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        } else {
            bitOffTop(&unit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        }
    }
    return isExec;
}

int cSceAtManager::hitCheckUnit(cSceAtUnit *unit, const cVec &front, const cVec &pos) {
    cPlBase *pl = Getplayer();
    f32 dir = RAD(unit->m_Dir * 2);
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
            dir = adjustAngle(dir + RAD(unit->m_ObjDir * 2));
        }
    }
    int isHit;
    if (unit->m_HitType != AREA_HIT_PLAYER) {
        isHit = area.HitCheck(front);
    } else {
        isHit = area.HitCheck(pos);
    }
    if (isHit == 1 && (unit->m_HitType & AREA_HIT_ANGLE)) {
        f32 diff = fpuAbs(dir - pl->m_Rot.y);
        if (diff > PI) {
            diff = 2.0f * PI - diff;
        }
        if (diff > RAD(unit->m_DirRange * 2)) {
            isHit = 0;
        }
    }
    return isHit;
}

int cSceAtManager::isActBtnOk(cSceAtUnit *unit) {
    cPlBase *pl = Getplayer();
    cVec pos[2];
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_KEY)) {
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
        mtx.m[3][0] = world.m[3][0];
        mtx.m[3][1] = world.m[3][1];
        mtx.m[3][2] = world.m[3][2];
    } else if (unit->m_Flag & cSceAtUnit::FLAG_DIR) {
        f32 ang = adjustAngle(unit->m_pObj->m_Rot.y + RAD(unit->m_ObjDir * 2));
        MtxInitRotY(mtx, ang);
        mtx.m[3][0] = world.m[3][0];
        mtx.m[3][1] = world.m[3][1];
        mtx.m[3][2] = world.m[3][2];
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
        area.m_Y = p[0].y;
        area.m_Corner[0].x = p[0].x;
        area.m_Corner[0].z = p[0].z;
        area.m_Corner[1].x = p[1].x;
        area.m_Corner[1].z = p[1].z;
        area.m_Corner[2].x = p[2].x;
        area.m_Corner[2].z = p[2].z;
        area.m_Corner[3].x = p[3].x;
        area.m_Corner[3].z = p[3].z;
        break;
    case cArea::KIND_CIRCLE:
        p[0].set(area.m_Corner[0].x, area.m_Y, area.m_Corner[0].z);
        MtxMulVec(p[0], mtx, p[0]);
        area.m_Corner[0].x = p[0].x;
        area.m_Y = p[0].y;
        area.m_Corner[0].z = p[0].z;
        break;
    }
}

static int execNone(cSceAtUnit *unit, u32 trg) {
    return 0;
}

static int execJump(cSceAtUnit *unit, u32 trg) {
    cSceAtUnit::Jump *jump = &unit->m_Jump;
    if (!flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        cDoor *door = &Door;
        if (!door->getJumpData(jump->m_JumpNo, jump->m_DoorKind, 2, false, 0)) {
            return 0;
        }
        switch (jump->m_Kind) {
        case 0:
            break;
        case cSceAtUnit::JUMP_KIND_UP:
            return 0;
        }
        if (jump->m_pDoorFunc) {
            Sce()->SetDoorExitFunc(jump->m_pDoorFunc, jump->m_pDoorArg);
            if (door->m_Jump.m_RoomNo != cDoor::ROOM_SAME) {
                jump->m_pDoorFunc = 0;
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
    cSceAtUnit::FlagData *flag = &unit->m_FlagData;
    switch (flag->m_Kind) {
    case cSceAtManager::FLAG_KIND_ROOM:
        if (flag->m_On == 1) {
            int no = flag->m_No;
            if (no < cSceAtManager::FLAG_NUM) {
                bitOnTop(&Sys.m_RoomWorkFlag, no);
            }
        } else {
            int no = flag->m_No;
            if (no < cSceAtManager::FLAG_NUM) {
                bitOffTop(&Sys.m_RoomWorkFlag, no);
            }
        }
        break;
    case cSceAtManager::FLAG_KIND_1:
        break;
    case cSceAtManager::FLAG_KIND_SAVE: {
        SCE_ROOM_DATA *room = Sce()->getRoomData(Sys.m_RoomNo);
        if (room && room->saveNo != 0xFFFF) {
            if (flag->m_On == 1) {
                int no = flag->m_No;
                if (no < cSceAtManager::FLAG_NUM) {
                    bitOnTop(&CoreSave.m_pSave->m_Flag, no);
                }
            } else {
                int no = flag->m_No;
                if (no < cSceAtManager::FLAG_NUM) {
                    bitOffTop(&CoreSave.m_pSave->m_Flag, no);
                }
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
    cSceAtUnit::Mess *mess = &unit->m_Mess;
    u16 no = mess->m_MessNo;
    if (no < 0x1000) {
        no = Message->getMessNo(*(u16 *)unit->m_Data, no);
    }
    Sce()->execUpCut(no, mess->m_pCam, false, 0, 1);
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
            g_SceAt.m_At8Value = unit->m_At8.m_Enter;
        } else if (trg & AREA_TRG_LEAVE) {
            g_SceAt.m_At8Value = unit->m_At8.m_Leave;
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
                    back->x = unit->m_Pos[0];
                    back->y = unit->m_Pos[1];
                    back->z = unit->m_Pos[2];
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
                    back->x = unit->m_Pos[0];
                    back->y = unit->m_Pos[1];
                    back->z = unit->m_Pos[2];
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
        unit->m_ExecTaskNo = taskNo;
        unit->m_pExecFunc = func;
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
        SceAtFunc[unit->m_Id].pFunc(unit, 0xFF);
    }
}

void cSceAtManager::AtExecute(u16 no) {
    cSceAtUnit *unit = getUnit(no);
    if (unit) {
        SceAtFunc[unit->m_Id].pFunc(unit, 0xFF);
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
    if (!m_pSca) {
        return 0;
    }
    cSceAtUnit *unit = getUnit(no);
    if (!unit) {
        return 0;
    }
    return SetEnable(unit);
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
    if (!m_pSca) {
        return 0;
    }
    cSceAtUnit *unit = getUnit(no);
    if (!unit) {
        return 0;
    }
    return SetDisable(unit);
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
        if (unit->m_Id != SCE_AT_JUMP) {
            continue;
        }
        if (unit->m_Jump.m_Kind != cSceAtUnit::JUMP_KIND_UP) {
            continue;
        }
        cVec p(pos);
        cArea area;
        getWorldArea(area, unit);
        if (area.HitCheck(p) != 1) {
            continue;
        }
        SCE_JUMP_FILE *file = (SCE_JUMP_FILE *)SearchData(Sys.m_pRoomData, "JMP", 0);
        if (!file) {
            return 0;
        }
        if (unit->m_Jump.m_JumpNo >= file->m_Num) {
            return 0;
        }
        SCE_JUMP_POINT *point = &file->m_Point[unit->m_Jump.m_JumpNo];
        if (point->m_RoomNo == Sys.m_RoomNo) {
            to->set(toFloat(point->m_Pos[0], 0.01f), toFloat(point->m_Pos[1], 0.01f), toFloat(point->m_Pos[2], 0.01f));
            *angY = toFloat(point->m_AngY, RAD(1.0f));
            return 1;
        }
        break;
    }
    return 0;
}

void cSceAtManager::initUnit() {
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        switch (unit->m_Id) {
        case SCE_AT_MESS:
            if (!(unit->m_TrgType & AREA_TRG_ACT_BTN)) {
                unit->m_TrgType = (unit->m_TrgType & AREA_TRG_ONCE) | AREA_TRG_ACT_BTN;
                unit->m_ActType = ACT_TYPE_CHECK;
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
            if (!(unit->m_TrgType & AREA_TRG_ACT_BTN)) {
                switch (unit->m_Jump.m_Kind) {
                case 0:
                default:
                    unit->m_TrgType = (unit->m_TrgType & AREA_TRG_ONCE) | AREA_TRG_ACT_BTN;
                    unit->m_ActType = ACT_TYPE_NEXT_AREA;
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
            if (!(unit->m_TrgType & AREA_TRG_ACT_BTN)) {
                unit->m_TrgType = (unit->m_TrgType & AREA_TRG_ONCE) | AREA_TRG_ACT_BTN;
                unit->m_ActType = ACT_TYPE_CHECK;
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
    for (int i = 0; i < num - 1; i++) {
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
        if ((*ot & 0x80000000) && (cSceAtUnit *)(*ot & 0x7FFFFFFF) == unit) {
            *ot = unit->m_Tag;
            return;
        }
        ot = (u32 *)(*ot & 0x7FFFFFFF);
    }
}

cSceAtUnit *cSceAtManager::getTop() {
    return (cSceAtUnit *)&m_Ot[SCE_PRIORITY_NUM - 1];
}

cSceAtUnit *cSceAtManager::getNext(cSceAtUnit *unit) {
    u32 tag = unit->m_Tag;
    while (tag != 0xFFFFFFFF) {
        unit = (cSceAtUnit *)(tag & 0x7FFFFFFF);
        if (tag & 0x80000000) {
            return unit;
        }
        tag = unit->m_Tag;
    }
    return 0;
}

cSceAtUnit *cSceAtManager::getUnit(u32 no) {
    if (no == cSceAtUnit::NO_NO_UNIT) {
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
