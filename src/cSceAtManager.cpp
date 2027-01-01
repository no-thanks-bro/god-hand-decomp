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

bool cSceHitArea::HitCheck(const cVec &pos, int ckEnable) {
    if (ckEnable == 1 && !(m_Flag & FLAG_ENABLE)) {
        return false;
    }
    switch (m_Flag & KIND_MASK) {
    case KIND_QUAD:
        return hitCheckQuad(pos);
    case KIND_CIRCLE:
        return hitCheckCircle(pos);
    case KIND_SPHERE:
        return hitCheckSphere(pos);
    }
    return false;
}

bool cSceHitArea::hitCheckQuad(const cVec &pos) {
    if (pos.y < m_Low) {
        return false;
    }
    if (pos.y > m_High) {
        return false;
    }
    f32 px = pos.x - m_Corner[0].x;
    f32 pz = pos.z - m_Corner[0].z;
    f32 ax = m_Corner[1].x - m_Corner[0].x;
    f32 az = m_Corner[1].z - m_Corner[0].z;
    f32 bx = m_Corner[3].x - m_Corner[0].x;
    f32 bz = m_Corner[3].z - m_Corner[0].z;
    if (ax * pz > az * px) {
        return false;
    }
    if (bx * pz < bz * px) {
        return false;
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
        return false;
    }
    return true;
}

bool cSceHitArea::hitCheckCircle(const cVec &pos) {
    if (pos.y < m_Low) {
        return false;
    }
    if (pos.y > m_High) {
        return false;
    }
    f32 x = pos.x - m_Center.x;
    f32 z = pos.z - m_Center.z;
    f32 r = m_Radius;
    if (fpuSqrt(x * x + z * z) > r) {
        return false;
    }
    return true;
}

bool cSceHitArea::hitCheckSphere(const cVec &pos) {
    f32 x = pos.x - m_Center.x;
    f32 y = pos.y - m_Low;
    f32 z = pos.z - m_Center.z;
    f32 r = m_Radius;
    if (fpuSqrt(x * x + y * y + z * z) > r) {
        return false;
    }
    return true;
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

bool cSceAtUnit::isHit(eScehitType type) {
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
    return false;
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
    SCE_JUMP_FILE *pFile = (SCE_JUMP_FILE *)SearchData(Sys.m_pRoomData, "JMP", 0);
    if (!pFile) {
        return;
    }
    u32 num = 0;
    for (u32 i = 0; i < pFile->m_Num; i++) {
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
        SCE_JUMP_POINT *pPoint = &pFile->m_Point[i];
        if (pPoint->m_RoomNo == Sys.m_RoomNo && pPoint->m_No == i) {
            continue;
        }
        m_pJumpUnit[num]->AtInit(SCE_AT_JUMP, AREA_HIT_FRONT_ANGLE, AREA_TRG_PUSH, ACT_TYPE_NONE);
        s16 ang = pPoint->m_DoorAngY + 180;
        if (ang > 180) {
            ang -= 360;
        }
        m_pJumpUnit[num]->m_Dir = ang / 2;
        m_pJumpUnit[num]->m_DirRange = 40;
        cVec pos(toFloat(pPoint->m_DoorPos[0], 0.01f), toFloat(pPoint->m_DoorPos[1], 0.01f), toFloat(pPoint->m_DoorPos[2], 0.01f));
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
    cSceAtUnit *pUnit = getTop();
    while ((pUnit = getNext(pUnit)) != 0) {
        bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
        if (bitCkTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ON)) {
            bitOnTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
        }
        bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
        bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_PUSH);
        bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_5);
        bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_EXEC);
    }
}

/* what each eSceAt_id does; the function returns 1 when no other unit with isAlways 0 may follow */
struct SCE_AT_FUNC_DATA {
    int (*pFunc)(cSceAtUnit *unit, u32 trg);
    u8 isAlways;
};

static int execNone(cSceAtUnit *pUnit, u32 trg);
static int execJump(cSceAtUnit *pUnit, u32 trg);
static int execFunc(cSceAtUnit *pUnit, u32 trg);
static int execFlag(cSceAtUnit *pUnit, u32 trg);
static int execMess(cSceAtUnit *pUnit, u32 trg);
static int exec5(cSceAtUnit *pUnit, u32 trg);
static int execButton(cSceAtUnit *pUnit, u32 trg);
static int execDisp(cSceAtUnit *pUnit, u32 trg);
static int exec8(cSceAtUnit *pUnit, u32 trg);
static int exec9(cSceAtUnit *pUnit, u32 trg);
static int exec10(cSceAtUnit *pUnit, u32 trg);
static int execFall(cSceAtUnit *pUnit, u32 trg);
static int exec12(cSceAtUnit *pUnit, u32 trg);
static int exec13(cSceAtUnit *pUnit, u32 trg);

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
    {exec13, 1}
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
    cPlBase *pPl = Getplayer();
    cVec front;
    cVec pos;
    front.set(0.0f, 0.4f, 1.0f);
    int isExec = 0;
    int on;
    int old;
    MtxMulVec(front, pPl->m_Mtx, front);
    pos = *pPl->m_pPos;
    pos.y += 0.4f;
    cVec hit;
    if (ChkLine(pos, front, &hit, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::FLAG_OBJECT, 0, 0, 0, 0, 0, 0, true)) {
        front = hit;
    }
    u32 trg = AREA_TRG_IN;
    if (Sys.m_Key.m_Push & 1) {
        trg |= AREA_TRG_PUSH;
    }
    if (Sys.m_Key.m_On & 1) {
        trg |= AREA_TRG_HOLD;
    }
    cSceAtUnit *pUnit = getTop();
    while (1) {
        trg &= ~(AREA_TRG_ENTER | AREA_TRG_LEAVE | AREA_TRG_40);
        pUnit = getNext(pUnit);
        if (!pUnit) {
            break;
        }
        bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
        bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        if (!pUnit->isEnable()) {
            bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
            continue;
        }
        if (!hitCheckUnit(pUnit, front, pos)) {
            bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
            old = isHitBit(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
            if (!old) {
                continue;
            }
            trg |= AREA_TRG_LEAVE;
            bitOnTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        } else {
            bitOnTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
            if (trg & AREA_TRG_PUSH) {
                bitOnTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_PUSH);
            }
            on = isHitBit(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
            old = isHitBit(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
            if ((old ^ on) & on) {
                trg |= AREA_TRG_ENTER;
                bitOnTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
            }
            if (bitCkTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_5)) {
                trg |= AREA_TRG_40;
            }
        }
        if (pUnit->m_Id == SCE_AT_FUNC && !pUnit->m_pExecFunc) {
            continue;
        }
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_UNPLAYABLE)) {
            switch (pUnit->m_Id) {
            case SCE_AT_DISP:
            case SCE_AT_8:
                break;
            default:
                continue;
            }
        }
        int id = pUnit->m_pExecFunc ? SCE_AT_FUNC : pUnit->m_Id;
        if (pUnit->m_TrgType & AREA_TRG_ACT_BTN) {
            if (isActBtnOk(pUnit) == 1) {
                if (id == SCE_AT_BUTTON) {
                    g_ActBtn.set((eScePriority)pUnit->m_Priority, (eActType)pUnit->m_ActType, ACT_BTN_TYPE_0, pUnit->m_Button.m_pFunc,
                                 pUnit->m_Button.m_pArg, ACT_FUNC_CALL);
                } else {
                    g_ActBtn.set((eScePriority)pUnit->m_Priority, (eActType)pUnit->m_ActType, ACT_BTN_TYPE_0, (void *)SceAtFunc[id].pFunc, pUnit,
                                 ACT_FUNC_SCE_AT);
                }
            }
        } else if ((pUnit->m_TrgType & trg) && id < SCE_AT_NUM) {
            if (!isExec || SceAtFunc[id].isAlways == 1) {
                bitOnTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_EXEC);
                if (SceAtFunc[id].pFunc(pUnit, trg) == 1) {
                    isExec = 1;
                }
                if (pUnit->m_TrgType & AREA_TRG_ONCE) {
                    if (pUnit->m_Id != SCE_AT_FUNC || pUnit->m_pExecFunc) {
                        pUnit->SetDisable(0);
                    }
                }
            }
        }
    }
    pUnit = getTop();
    while ((pUnit = getNext(pUnit)) != 0) {
        on = isHitBit(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ON);
        old = isHitBit(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_OLD);
        if ((old ^ on) & on) {
            bitOnTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
        } else {
            bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_ENTER);
        }
        if ((old ^ on) & old) {
            bitOnTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        } else {
            bitOffTop(&pUnit->m_HitFlag, cSceAtUnit::HIT_BIT_LEAVE);
        }
    }
    return isExec;
}

int cSceAtManager::hitCheckUnit(cSceAtUnit *pUnit, const cVec &front, const cVec &pos) {
    cPlBase *pPl = Getplayer();
    f32 dir = RAD(pUnit->m_Dir * 2);
    cArea area;
    getWorldArea(area, pUnit);
    if (pUnit->m_pObj) {
        f32 angY;
        if (pUnit->m_PartsNo < 0) {
            angY = pUnit->m_pObj->m_Rot.y;
        } else {
            angY = pUnit->m_pObj->getParts(pUnit->m_PartsNo)->m_Rot.y;
        }
        if (!(pUnit->m_Flag & cSceAtUnit::FLAG_NO_ROT)) {
            dir = adjustAngle(dir + angY);
        }
        if (pUnit->m_Flag & cSceAtUnit::FLAG_DIR) {
            dir = adjustAngle(dir + RAD(pUnit->m_ObjDir * 2));
        }
    }
    int isHit;
    if (pUnit->m_HitType != AREA_HIT_PLAYER) {
        isHit = area.HitCheck(front);
    } else {
        isHit = area.HitCheck(pos);
    }
    if (isHit == 1 && (pUnit->m_HitType & AREA_HIT_ANGLE)) {
        f32 diff = fpuAbs(dir - pPl->m_Rot.y);
        if (diff > PI) {
            diff = 2.0f * PI - diff;
        }
        if (diff > RAD(pUnit->m_DirRange * 2)) {
            isHit = 0;
        }
    }
    return isHit;
}

int cSceAtManager::isActBtnOk(cSceAtUnit *pUnit) {
    cPlBase *pPl = Getplayer();
    cVec pos[2];
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_KEY)) {
        return 0;
    }
    pos[0] = *pPl->m_pPos;
    pos[0].y += 1.0f;
    return 1;
}

void cSceAtManager::getWorldArea(cArea &area, const cSceAtUnit *pUnit) {
    cVec corner[4];
    cMatrix mtx;
    cMatrix world;
    area = pUnit->m_Area;
    if (!pUnit->m_pObj) {
        return;
    }
    if (pUnit->m_PartsNo < 0) {
        MtxCopy(world, pUnit->m_pObj->m_Mtx);
    } else {
        MtxCopy(world, pUnit->m_pObj->getParts(pUnit->m_PartsNo)->m_Mtx);
    }
    if (pUnit->m_Flag & cSceAtUnit::FLAG_NO_ROT) {
        MtxInitRotY(mtx, 0.0f);
        mtx.m[3][0] = world.m[3][0];
        mtx.m[3][1] = world.m[3][1];
        mtx.m[3][2] = world.m[3][2];
    } else if (pUnit->m_Flag & cSceAtUnit::FLAG_DIR) {
        f32 ang = adjustAngle(pUnit->m_pObj->m_Rot.y + RAD(pUnit->m_ObjDir * 2));
        MtxInitRotY(mtx, ang);
        mtx.m[3][0] = world.m[3][0];
        mtx.m[3][1] = world.m[3][1];
        mtx.m[3][2] = world.m[3][2];
    } else {
        MtxCopy(mtx, world);
    }
    switch (area.m_Kind) {
    case cArea::KIND_QUAD:
        corner[0].set(area.m_Corner[0].x, area.m_Y, area.m_Corner[0].z);
        corner[1].set(area.m_Corner[1].x, area.m_Y, area.m_Corner[1].z);
        corner[2].set(area.m_Corner[2].x, area.m_Y, area.m_Corner[2].z);
        corner[3].set(area.m_Corner[3].x, area.m_Y, area.m_Corner[3].z);
        MtxMulVec(corner[0], mtx, corner[0]);
        MtxMulVec(corner[1], mtx, corner[1]);
        MtxMulVec(corner[2], mtx, corner[2]);
        MtxMulVec(corner[3], mtx, corner[3]);
        area.m_Y = corner[0].y;
        area.m_Corner[0].x = corner[0].x;
        area.m_Corner[0].z = corner[0].z;
        area.m_Corner[1].x = corner[1].x;
        area.m_Corner[1].z = corner[1].z;
        area.m_Corner[2].x = corner[2].x;
        area.m_Corner[2].z = corner[2].z;
        area.m_Corner[3].x = corner[3].x;
        area.m_Corner[3].z = corner[3].z;
        break;
    case cArea::KIND_CIRCLE:
        corner[0].set(area.m_Corner[0].x, area.m_Y, area.m_Corner[0].z);
        MtxMulVec(corner[0], mtx, corner[0]);
        area.m_Corner[0].x = corner[0].x;
        area.m_Y = corner[0].y;
        area.m_Corner[0].z = corner[0].z;
        break;
    }
}

static int execNone(cSceAtUnit *pUnit, u32 trg) {
    return 0;
}

static int execJump(cSceAtUnit *pUnit, u32 trg) {
    cSceAtUnit::Jump *pJump = &pUnit->m_Jump;
    if (!flagTest(Sys.m_Flag584, cSys::FLAG584_GAME_OVER)) {
        cDoor *pDoor = &Door;
        if (!pDoor->getJumpData(pJump->m_JumpNo, pJump->m_DoorKind, 2, false, 0)) {
            return 0;
        }
        switch (pJump->m_Kind) {
        case 0:
            break;
        case cSceAtUnit::JUMP_KIND_UP:
            return 0;
        }
        if (pJump->m_pDoorFunc) {
            Sce()->SetDoorExitFunc(pJump->m_pDoorFunc, pJump->m_pDoorArg);
            if (pDoor->m_Jump.m_RoomNo != cDoor::ROOM_SAME) {
                pJump->m_pDoorFunc = 0;
            }
        }
        Door.setDoorJump();
    }
    return 0;
}

static int execFunc(cSceAtUnit *pUnit, u32 trg) {
    if (!pUnit->m_pExecFunc) {
        return 0;
    }
    int no = Sce()->taskExec(*(void (*)(void *))pUnit->m_pExecFunc, pUnit->m_pExecArg, pUnit->m_ExecTaskNo);
    Sce()->m_TaskWork[no][1] = trg;
    return 1;
}

static int execFlag(cSceAtUnit *pUnit, u32 trg) {
    cSceAtUnit::FlagData *pFlag = &pUnit->m_FlagData;
    switch (pFlag->m_Kind) {
    case cSceAtManager::FLAG_KIND_ROOM:
        if (pFlag->m_On == 1) {
            int no = pFlag->m_No;
            if (no < cSceAtManager::FLAG_NUM) {
                bitOnTop(&Sys.m_RoomWorkFlag, no);
            }
        } else {
            int no = pFlag->m_No;
            if (no < cSceAtManager::FLAG_NUM) {
                bitOffTop(&Sys.m_RoomWorkFlag, no);
            }
        }
        break;
    case cSceAtManager::FLAG_KIND_1:
        break;
    case cSceAtManager::FLAG_KIND_SAVE: {
        SCE_ROOM_DATA *pRoom = Sce()->getRoomData(Sys.m_RoomNo);
        if (pRoom && pRoom->saveNo != 0xFFFF) {
            if (pFlag->m_On == 1) {
                int no = pFlag->m_No;
                if (no < cSceAtManager::FLAG_NUM) {
                    bitOnTop(&CoreSave.m_pSave->m_Flag, no);
                }
            } else {
                int no = pFlag->m_No;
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

static int execMess(cSceAtUnit *pUnit, u32 trg) {
    Sce()->taskExec((void *)messTask, pUnit, 1);
    return 1;
}

void messTask(void *arg) {
    cSceAtUnit *pUnit = (cSceAtUnit *)arg;
    cSceAtUnit::Mess *pMess = &pUnit->m_Mess;
    u16 no = pMess->m_MessNo;
    if (no < 0x1000) {
        no = Message->getMessNo(*(u16 *)pUnit->m_Data, no);
    }
    Sce()->execUpCut(no, pMess->m_pCam, false, 0, 1);
    Sce()->exit();
}

static int exec5(cSceAtUnit *pUnit, u32 trg) {
    g_SceAt.m_pAt5 = pUnit;
    return 0;
}

static int execButton(cSceAtUnit *pUnit, u32 trg) {
    return 0;
}

static int execDisp(cSceAtUnit *pUnit, u32 trg) {
    g_SceAt.m_pDispFlag = pUnit->m_Disp.m_Flag;
    g_SceAt.field_0x6c = pUnit->m_Disp.field_0x7c;
    return 0;
}

static int exec8(cSceAtUnit *pUnit, u32 trg) {
    if (!g_SceAt.m_pAt8) {
        if (trg & AREA_TRG_ENTER) {
            g_SceAt.m_pAt8 = &pUnit->m_At8;
            g_SceAt.m_At8Value = pUnit->m_At8.m_Enter;
        } else if (trg & AREA_TRG_LEAVE) {
            g_SceAt.m_At8Value = pUnit->m_At8.m_Leave;
        } else {
            g_SceAt.m_pAt8 = &pUnit->m_At8;
        }
    }
    return 0;
}

static int exec9(cSceAtUnit *pUnit, u32 trg) {
    return 0;
}

static int exec10(cSceAtUnit *pUnit, u32 trg) {
    return 0;
}

static int execFall(cSceAtUnit *pUnit, u32 trg) {
    return 0;
}

static int exec12(cSceAtUnit *pUnit, u32 trg) {
    return 0;
}

static int exec13(cSceAtUnit *pUnit, u32 trg) {
    return 0;
}

int cSceAtManager::isHitFall(const cVec &pos, cVec *back) {
    cSceAtUnit *pUnit = getTop();
    while ((pUnit = getNext(pUnit)) != 0) {
        if ((pUnit->m_Flag & cSceAtUnit::FLAG_ENABLE) && pUnit->m_Id == SCE_AT_FALL) {
            cArea area;
            getWorldArea(area, pUnit);
            if (area.HitCheck(pos) == true) {
                if (back) {
                    back->x = pUnit->m_Pos[0];
                    back->y = pUnit->m_Pos[1];
                    back->z = pUnit->m_Pos[2];
                }
                return 1;
            }
        }
    }
    return 0;
}

int cSceAtManager::isHitAt13(const cVec &pos, cVec *back) {
    cSceAtUnit *pUnit = getTop();
    while ((pUnit = getNext(pUnit)) != 0) {
        if (pUnit->m_Id == SCE_AT_13) {
            cArea area;
            getWorldArea(area, pUnit);
            if (area.HitCheck(pos) == true) {
                if (back) {
                    back->x = pUnit->m_Pos[0];
                    back->y = pUnit->m_Pos[1];
                    back->z = pUnit->m_Pos[2];
                }
                return 1;
            }
        }
    }
    return 0;
}

int cSceAtManager::isHitAt12(const cVec &pos, cVec *center, f32 *radius) {
    cSceAtUnit *pUnit = getTop();
    while ((pUnit = getNext(pUnit)) != 0) {
        if (!(pUnit->m_Flag & cSceAtUnit::FLAG_ENABLE)) {
            continue;
        }
        if (pUnit->m_Id == SCE_AT_12) {
            cArea area;
            getWorldArea(area, pUnit);
            if (area.HitCheck(pos) == true) {
                if (center) {
                    pUnit->getCenterPos(*center);
                }
                if (radius) {
                    *radius = pUnit->m_Area.m_Radius;
                }
                return 1;
            }
        }
    }
    return 0;
}

void cSceAtManager::SetDoorFunc(cSceAtUnit *pUnit, void *func, void *arg) {
    if (pUnit && pUnit->m_Id == SCE_AT_JUMP) {
        pUnit->m_Jump.m_pDoorFunc = func;
        pUnit->m_Jump.m_pDoorArg = arg;
    }
}

void cSceAtManager::AtDataSet_exec(cSceAtUnit *pUnit, int taskNo, void *func, void *arg, eAreaTrgType trgType) {
    if (pUnit) {
        if (trgType != AREA_TRG_NONE) {
            if (pUnit->m_TrgTypeOld == AREA_TRG_NONE) {
                pUnit->m_TrgTypeOld = pUnit->m_TrgType;
            }
            pUnit->m_TrgType = trgType;
        }
        pUnit->m_ExecTaskNo = taskNo;
        pUnit->m_pExecFunc = func;
        pUnit->m_pExecArg = arg;
    }
}

void cSceAtManager::AtDataSet_exec(u16 no, int taskNo, void *func, void *arg, eAreaTrgType trgType) {
    cSceAtUnit *pUnit = getUnit(no);
    if (pUnit) {
        AtDataSet_exec(pUnit, taskNo, func, arg, trgType);
    }
}

void cSceAtManager::AtDataReset(cSceAtUnit *pUnit) {
    if (pUnit) {
        if (pUnit->m_TrgTypeOld != AREA_TRG_NONE) {
            pUnit->m_TrgType = pUnit->m_TrgTypeOld;
            pUnit->m_TrgTypeOld = AREA_TRG_NONE;
        }
        pUnit->m_ExecTaskNo = 0;
        pUnit->m_pExecFunc = 0;
    }
}

void cSceAtManager::AtDataReset(u16 no) {
    cSceAtUnit *pUnit = getUnit(no);
    if (pUnit) {
        AtDataReset(pUnit);
    }
}

void cSceAtManager::AtExecute(cSceAtUnit *pUnit) {
    if (pUnit) {
        SceAtFunc[pUnit->m_Id].pFunc(pUnit, 0xFF);
    }
}

void cSceAtManager::AtExecute(u16 no) {
    cSceAtUnit *pUnit = getUnit(no);
    if (pUnit) {
        SceAtFunc[pUnit->m_Id].pFunc(pUnit, 0xFF);
    }
}

int cSceAtManager::SetEnable(cSceAtUnit *pUnit) {
    if (!m_pSca || !pUnit) {
        return 0;
    }
    if (!pUnit->isEnable()) {
        pUnit->SetEnable(0);
    }
    return 1;
}

int cSceAtManager::SetEnable(u16 no) {
    if (!m_pSca) {
        return 0;
    }
    cSceAtUnit *pUnit = getUnit(no);
    if (!pUnit) {
        return 0;
    }
    return SetEnable(pUnit);
}

int cSceAtManager::SetDisable(cSceAtUnit *pUnit) {
    if (!m_pSca || !pUnit) {
        return 0;
    }
    if (pUnit->isEnable()) {
        pUnit->SetDisable(0);
    }
    return 1;
}

int cSceAtManager::SetDisable(u16 no) {
    if (!m_pSca) {
        return 0;
    }
    cSceAtUnit *pUnit = getUnit(no);
    if (!pUnit) {
        return 0;
    }
    return SetDisable(pUnit);
}

void cSceAtManager::getCenterPos(u16 no, cVec &pos) {
    if (m_pSca) {
        cSceAtUnit *pUnit = getUnit(no);
        if (pUnit) {
            pUnit->getCenterPos(pos);
        }
    }
}

bool cSceAtManager::isHit(u32 no, eScehitType type) {
    cSceAtUnit *pUnit = getUnit(no);
    if (!pUnit) {
        return false;
    }
    return pUnit->isHit(type);
}

cSceAtUnit *cSceAtManager::getJumpPointAt(u32 no) {
    cSceAtUnit *pUnit = getTop();
    while ((pUnit = getNext(pUnit)) != 0) {
        if (pUnit->m_Id == SCE_AT_JUMP && pUnit->m_Jump.m_JumpNo == no) {
            return pUnit;
        }
    }
    return 0;
}

int cSceAtManager::getJumpUpPoint(const cVec &pos, cVec *to, f32 *angY) {
    cSceAtUnit *pUnit = getTop();
    while ((pUnit = getNext(pUnit)) != 0) {
        if (pUnit->m_Id != SCE_AT_JUMP) {
            continue;
        }
        if (pUnit->m_Jump.m_Kind != cSceAtUnit::JUMP_KIND_UP) {
            continue;
        }
        cVec checkPos(pos);
        cArea area;
        getWorldArea(area, pUnit);
        if (area.HitCheck(checkPos) != true) {
            continue;
        }
        SCE_JUMP_FILE *pFile = (SCE_JUMP_FILE *)SearchData(Sys.m_pRoomData, "JMP", 0);
        if (!pFile) {
            return 0;
        }
        if (pUnit->m_Jump.m_JumpNo >= pFile->m_Num) {
            return 0;
        }
        SCE_JUMP_POINT *pPoint = &pFile->m_Point[pUnit->m_Jump.m_JumpNo];
        if (pPoint->m_RoomNo == Sys.m_RoomNo) {
            to->set(toFloat(pPoint->m_Pos[0], 0.01f), toFloat(pPoint->m_Pos[1], 0.01f), toFloat(pPoint->m_Pos[2], 0.01f));
            *angY = toFloat(pPoint->m_AngY, RAD(1.0f));
            return 1;
        }
        break;
    }
    return 0;
}

void cSceAtManager::initUnit() {
    cSceAtUnit *pUnit = getTop();
    while ((pUnit = getNext(pUnit)) != 0) {
        switch (pUnit->m_Id) {
        case SCE_AT_MESS:
            if (!(pUnit->m_TrgType & AREA_TRG_ACT_BTN)) {
                pUnit->m_TrgType = (pUnit->m_TrgType & AREA_TRG_ONCE) | AREA_TRG_ACT_BTN;
                pUnit->m_ActType = ACT_TYPE_CHECK;
                pUnit->m_Priority = SCE_PRIORITY_1;
                if (pUnit->m_Mess.m_CamNo) {
                    char name[16];
                    sprintf(name, "A%02d", pUnit->m_Mess.m_CamNo - 1);
                    pUnit->m_Mess.m_pCam = SearchCameraData(name);
                } else {
                    pUnit->m_Mess.m_pCam = 0;
                }
            }
            break;
        case SCE_AT_5:
            pUnit->m_TrgType = AREA_TRG_IN;
            break;
        case SCE_AT_JUMP:
            if (!(pUnit->m_TrgType & AREA_TRG_ACT_BTN)) {
                switch (pUnit->m_Jump.m_Kind) {
                case 0:
                default:
                    pUnit->m_TrgType = (pUnit->m_TrgType & AREA_TRG_ONCE) | AREA_TRG_ACT_BTN;
                    pUnit->m_ActType = ACT_TYPE_NEXT_AREA;
                    pUnit->m_Priority = SCE_PRIORITY_4;
                    break;
                case cSceAtUnit::JUMP_KIND_UP:
                    pUnit->m_TrgType = AREA_TRG_NONE;
                    pUnit->m_ActType = ACT_TYPE_NONE;
                    pUnit->m_Priority = SCE_PRIORITY_0;
                    break;
                }
            } else if (pUnit->m_Jump.m_Kind == cSceAtUnit::JUMP_KIND_UP) {
                pUnit->m_TrgType = AREA_TRG_NONE;
                pUnit->m_ActType = ACT_TYPE_NONE;
                pUnit->m_Priority = SCE_PRIORITY_0;
            }
            break;
        case SCE_AT_9:
            initAt9(pUnit);
            break;
        case SCE_AT_10:
            if (!(pUnit->m_TrgType & AREA_TRG_ACT_BTN)) {
                pUnit->m_TrgType = (pUnit->m_TrgType & AREA_TRG_ONCE) | AREA_TRG_ACT_BTN;
                pUnit->m_ActType = ACT_TYPE_CHECK;
                pUnit->m_Priority = SCE_PRIORITY_4;
            }
            break;
        case SCE_AT_8:
            pUnit->m_TrgType = AREA_TRG_IN | AREA_TRG_ENTER | AREA_TRG_LEAVE;
            break;
        case SCE_AT_FALL:
            initFall(pUnit);
            break;
        }
    }
}

void cSceAtManager::initAt9(cSceAtUnit *pUnit) {
    if (pUnit->m_Area.m_Kind == cArea::KIND_QUAD && (pUnit->m_Flag & cSceAtUnit::FLAG_ENABLE)) {
        pUnit->onEnable();
    }
}

void cSceAtManager::initFall(cSceAtUnit *pUnit) {}

int cSceAtManager::AtHitCheckNo(const cVec &pos, int no) {
    cSceAtUnit *pUnit = getUnit(no);
    cVec checkPos(pos.x, pos.y, pos.z);
    if (!pUnit) {
        return 0;
    }
    cArea area;
    getWorldArea(area, pUnit);
    return area.HitCheck(checkPos);
}

void cSceAtManager::addUnitData(cSceAtUnit *pUnit, eScePriority priority, cObj *pObj, s16 partsNo) {
    if (pUnit) {
        pUnit->m_pObj = pObj;
        pUnit->m_PartsNo = partsNo;
        pUnit->m_Priority = priority;
        addOt(&m_Ot[priority], pUnit);
    }
}

void cSceAtManager::delUnitData(cSceAtUnit *pUnit) {
    if (pUnit) {
        delOt(&m_Ot[SCE_PRIORITY_NUM - 1], pUnit);
    }
}

void cSceAtManager::clearOt(u32 *ot, int num) {
    *ot = 0xFFFFFFFF;
    for (int i = 0; i < num - 1; i++) {
        ot[1] = (u32)ot & 0x7FFFFFFF;
        ot++;
    }
}

void cSceAtManager::addOt(u32 *ot, cSceAtUnit *pUnit) {
    pUnit->m_Tag = *ot;
    *ot = (u32)pUnit | 0x80000000;
}

void cSceAtManager::delOt(u32 *ot, cSceAtUnit *pUnit) {
    while (*ot != 0xFFFFFFFF) {
        if ((*ot & 0x80000000) && (cSceAtUnit *)(*ot & 0x7FFFFFFF) == pUnit) {
            *ot = pUnit->m_Tag;
            return;
        }
        ot = (u32 *)(*ot & 0x7FFFFFFF);
    }
}

cSceAtUnit *cSceAtManager::getTop() {
    return (cSceAtUnit *)&m_Ot[SCE_PRIORITY_NUM - 1];
}

cSceAtUnit *cSceAtManager::getNext(cSceAtUnit *pUnit) {
    u32 tag = pUnit->m_Tag;
    while (tag != 0xFFFFFFFF) {
        pUnit = (cSceAtUnit *)(tag & 0x7FFFFFFF);
        if (tag & 0x80000000) {
            return pUnit;
        }
        tag = pUnit->m_Tag;
    }
    return 0;
}

cSceAtUnit *cSceAtManager::getUnit(u32 no) {
    if (no == cSceAtUnit::NO_NO_UNIT) {
        return 0;
    }
    cSceAtUnit *pUnit = getTop();
    while ((pUnit = getNext(pUnit)) != 0) {
        if (pUnit->m_No == no) {
            return pUnit;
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
