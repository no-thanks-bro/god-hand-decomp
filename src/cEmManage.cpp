#include "cEmManage.h"
#include "cDataManager.h"
#include "cEm00.h"
#include "cEma2.h"
#include "cEmSetParam.h"
#include "memory.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cPlBase.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "Sys.h"
#include "dbObj.h"
#include "espSys.h"
#include "include_asm.h"
#include "math.h"
#include "rnd.h"
#include "string.h"
#include "turn.h"

extern "C" bool func_0026ECC0(cEm00 *pEm); /* it is active */


void SetMotionStep(cObjBase *pObj, f32 step);

extern "C" {
int func_0028FE58(cDataManager *pManager);         /* the number of the kinds that are loaded */
int func_0028FED8(cDataManager *pManager, u32 no); /* the kind, 0xFFFF: no more */
void func_00125F38(cPlBase *pPl);
void func_00291D48(cEmManage *pManage);
void func_00292018(cEmManage *pManage, int time);
bool func_00292F18(cEmManage *pManage);
void func_00292F68(cEmManage *pManage);
int func_002930A8(cEmManage *pManage);
void func_002930B8(cEmManage *pManage);
void func_00293718(cEmManage *pManage, u8 flag);
void func_00293728(cEmManage *pManage);
void func_00293738(cEmManage *pManage, u8 flag);
void func_00293750(cEmManage *pManage);
void func_00293760(cEmManage *pManage, cEm00 *pEm);
void func_00294968(cEmManage *pManage, f32 time);
bool func_00294970(cEmManage *pManage);
bool func_00294998(cEmManage *pManage);
void func_002949C8(cEmManage *pManage);
bool func_002949E8(cEmManage *pManage, u32 num);
bool func_00294A68(cEmManage *pManage);
bool func_00294A78(cEmManage *pManage);
void func_00294A88(cEmManage *pManage);
void func_00294AD8(cEmManage *pManage);
}

EM_NODE::EM_NODE() {
    m_pPrev = 0;
    m_pNext = 0;
    m_pEm = 0;
    m_Group = -1;
    m_Used = 0;
}

void EM_NODE::init() {
    m_pEm = 0;
    m_Group = -1;
    m_Used = 0;
    m_pPrev = 0;
    m_pNext = 0;
}

void EM_NODE::set(cEmBase *pEm, int group) {
    if (pEm == 0 || group < -1) {
        return;
    }
    if (m_pEm != 0 || m_Group != -1 || m_Used == 1) {
        return;
    }
    m_pEm = pEm;
    m_Group = group;
    m_Used = 1;
}

cEmManage::cEmManage() {
    m_EmNum = 0;
    m_GroupNum = 0;
}

void cEmManage::init() {
    u32 i;
    for (i = 0; i < NODE_NUM; i++) {
        m_Node[i].init();
    }
    m_List.m_pTop = 0;
    m_List.m_pLast = 0;
    m_EmNum = 0;
    m_GroupNum = 0;
    field_0x55c = 0;
    m_SpeedRate = 1.0f;
    field_0x53f = irand() % 5;
    field_0x53e = 0;
    field_0x540 = 0;
    field_0x541 = 0;
    field_0x560 = 0;
    field_0x564 = 0;
    field_0x568 = 0;
    field_0x56c = 0;
    field_0x570 = 0;
    field_0x588 = 0;
    field_0x58c = 0;
    field_0x590 = 0;
    field_0x594 = 0;
    for (i = 0; i < 2; i++) {
        field_0x5ac[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        field_0x574[i] = 0;
    }
    m_DarkWorld = 0;
    scrArray.field_0x04 = 0;
    scrArray.field_0x08 = 0;
    scrArray.field_0x0c = 0;
    field_0x5b5 = 0;
}

void cEmManage::roomInit() {
    init();
}

void cEmManage::Main() {
    func_00294AD8(this);
    if (Sys.m_StopFlag[0] & cSys::STOPFLAG_EM_MOVE) {
        return;
    }
    if (field_0x510) {
        field_0x510--;
    }
    if (m_SlotWait) {
        m_SlotWait--;
    }
    if (m_DangerTime) {
        m_DangerTime--;
    }
    if (m_BigHitEffWait) {
        m_BigHitEffWait--;
    }
    if (field_0x539) {
        field_0x539--;
    }
    if (field_0x53a) {
        field_0x53a--;
    }
    if (m_PlBombHit) {
        m_PlBombHit--;
    }
    if (m_PlCatched) {
        m_PlCatched--;
    }
    if (m_PlSorry) {
        m_PlSorry--;
    }
    if (field_0x544 > 0.0f) {
        field_0x544 -= m_SpeedRate;
    }
    if (field_0x540) {
        field_0x540--;
    }
    if (field_0x541) {
        field_0x541--;
    }
    if (field_0x542) {
        field_0x542--;
    }
    if (field_0x560 && (field_0x560->m_ModelFlag & 0x80000000)) {
        field_0x560 = 0;
    }
    if (field_0x564 && (field_0x564->m_ModelFlag & 0x80000000)) {
        field_0x564 = 0;
    }
    if (field_0x568 && (field_0x568->m_ModelFlag & 0x80000000)) {
        field_0x568 = 0;
    }
    if (field_0x56c && (field_0x56c->m_ModelFlag & 0x80000000)) {
        field_0x56c = 0;
    }
    if (field_0x570 && (field_0x570->m_ModelFlag & 0x80000000)) {
        field_0x570 = 0;
    }
    if (field_0x588 && (field_0x588->m_ModelFlag & 0x80000000)) {
        field_0x588 = 0;
    }
    if (field_0x58c && (field_0x58c->m_ModelFlag & 0x80000000)) {
        field_0x58c = 0;
    }
    if (field_0x590 && (field_0x590->m_ModelFlag & 0x80000000)) {
        field_0x590 = 0;
    }
    if (field_0x594 && (field_0x594->m_ModelFlag & 0x80000000)) {
        field_0x594 = 0;
    }
    u32 i;
    for (i = 0; i < 5; i++) {
        if (field_0x574[i] && (field_0x574[i]->m_ModelFlag & 0x80000000)) {
            field_0x574[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (field_0x5ac[i] && (field_0x5ac[i]->m_ModelFlag & 0x80000000)) {
            field_0x5ac[i] = 0;
        }
    }
    if (field_0x5a3 == 3) {
        field_0x5a0 = 1;
    } else {
        field_0x5a0 = 0;
    }
    if (field_0x5a4 == 3) {
        field_0x5a1 = 1;
    } else {
        field_0x5a1 = 0;
    }
    if (field_0x5a5) {
        field_0x5a2 = 1;
    } else {
        field_0x5a2 = 0;
    }
    if (field_0x560 == 0 || field_0x564 == 0) {
        field_0x5a0 = 0;
        field_0x5a1 = 0;
        field_0x5a2 = 0;
    }
    func_00125F38(Getplayer());
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm) {
            pEm->m_MotionSpeed = m_SpeedRate * Sys.m_SpeedRate;
            SetMotionStep(pEm, pEm->m_MotionSpeed);
        }
    }
    m_SpeedRate = 1.0f;
    func_00291D48(this);
    func_00292F68(this);
}

cEmBase *cEmManage::EntryEm(SET_EM_DATA *pData, int group, cEmBase *pParent) {
    if (pData == 0 || group < -1) {
        return 0;
    }
    int no = getFreeNode();
    if (no == -1) {
        return 0;
    }
    if (!g_EmdManager.isLoaded(pData->m_Id)) {
        g_EmdManager.loadWait(pData->m_Id, RoomHeap, true);
    }
    g_EmdManager.loadSeWait(pData->m_Id, (eObjId)pData->field_0x28, pData->field_0x2c);
    cEmBase *pEm = (cEmBase *)CreateObj(pData->m_Id, OBJ_ID_NONE);
    if (pEm == 0) {
        return 0;
    }
    EM_NODE *pNode = &m_Node[no];
    pNode->set(pEm, group);
    m_List.add(pNode);
    m_EmNum++;
    if (getGroupEmNum(group) == 1) {
        m_GroupNum++;
    }
    pEm->m_DeadFlagNo = pData->m_No;
    if (pEm->setup(pData, (int)pParent) == 0) {
        ReleaseEm(pEm);
        return 0;
    }
    return pEm;
}

int cEmManage::ReleaseEm(cEmBase *em) {
    g_EmSet.keepEm(em);
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        if (pNode->m_pEm == em) {
            g_EmSet.saveHp(em);
            ReleaseObj(em);
            m_List.remove(pNode);
            int group = pNode->m_Group;
            pNode->init();
            if (getGroupEmNum(group) == 0) {
                m_GroupNum--;
            }
            m_EmNum--;
            return 1;
        }
    }
    return 0;
}

cEm00 *cEmManage::GetEm(u8 no) {
    if (no == 0xFF) {
        return 0;
    }
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm->m_DeadFlagNo == no) {
            return (cEm00 *)pEm;
        }
    }
    return 0;
}

void cEmManage::ReleaseEmAll() {
    EM_NODE *pNode = m_List.m_pTop;
    while (pNode) {
        cEmBase *pEm = pNode->m_pEm;
        pNode = pNode->m_pNext;
        ReleaseEm(pEm);
    }
    for (cObjBase **p = objbaseArray.m_pList->m_pBegin; p != objbaseArray.m_pList->m_pEnd; p++) {
        cObj *pObj = (cObj *)*p;
        if (pObj->m_Id == 0x364) {
            ReleaseObj(pObj);
        }
    }
}

int cEmManage::getFreeNode() {
    EM_NODE *pNode = m_Node;
    for (u32 i = 0; i < NODE_NUM; i++, pNode++) {
        if (pNode->m_Used == 0) {
            return i;
        }
    }
    return -1;
}

int cEmManage::getGroupEmNum(int group) {
    int num = 0;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        if (pNode->m_Group == group) {
            num++;
        }
    }
    return num;
}

bool cEmManage::ChkActiveEm(cEmBase *em) {
    if (em == 0) {
        return false;
    }
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        if (pNode->m_pEm == em && pNode->m_Used == 1) {
            return true;
        }
    }
    return false;
}

INCLUDE_ASM(GetTargetNear__9cEmManageG4cVecfffP4cObjUi);

INCLUDE_ASM(func_00291010);

INCLUDE_ASM(func_002917F8);

int cEmManage::getKindEmNum(int a, int kind) {
    int num = 0;
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm && pEm->field_0x564 == kind) {
            num++;
        }
    }
    return num;
}

bool cEmManage::ckNearEm(const cVec &pos, f32 range) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm && !isIdInRange(pEm->m_Id, OBJ_ID_EM + 0xA0, OBJ_ID_OM) && (pEm->m_Rno0 == 1 || pEm->m_Rno1 == 2)) {
            if (capVu0MagnitudeSqXZ(*pEm->m_pPos, pos) < range * range) {
                return true;
            }
        }
    }
    return false;
}

INCLUDE_ASM(ckNearActiveEm__9cEmManageRC4cVecP7cEmBasef);

INCLUDE_ASM(SetEmAnger__9cEmManageG4cVecfff);

INCLUDE_ASM(func_00291D48);

bool cEmManage::DarkWorldCk() {
    return m_DarkWorld != 0;
}

bool cEmManage::CkDangerPos() {
    return m_DangerTime > 0;
}

void cEmManage::SetDangerPos(const cVec &pos, int time) {
    m_DangerPos = pos;
    m_DangerTime = time;
}

void func_00292018(cEmManage *pManage, int time) {
    if (pManage->field_0x510 < time) {
        pManage->field_0x510 = time;
    }
}

void cEmManage::SetSlotWait(int time) {
    if (m_SlotWait < time) {
        m_SlotWait = time;
    }
}

eObjId cEmManage::getItemObjId(eObjId id) {
    if (id < 0x900) {
        return id;
    }
    if (id < 0x940) {
        return (eObjId)0x3DA;
    }
    if (id < 0xA00) {
        switch (id) {
        case 0x9C0:
            return (eObjId)0x9C0;
        case 0x9C2:
            return (eObjId)0x3DC;
        }
        return id;
    }
    if (id < 0xB00) {
        return (eObjId)0x3DB;
    }
    return OBJ_ID_NONE;
}

INCLUDE_ASM(func_002920B0);

INCLUDE_ASM(CreateItem__9cEmManageRC4cVec6eObjIdUi);

int cEmManage::getItemEmId(SET_EM_DATA *pData) {
    for (u32 i = 0; i < func_0028FE58(&g_EmdManager); i++) {
        int id = func_0028FED8(&g_EmdManager, i);
        switch (id) {
        case 0x202:
        case 0x208:
        case 0x278:
            if (pData) {
                pData->m_Id = (eObjId)id;
                pData->field_0x28 = 0x20F;
            }
            return 0x20F;
        case 0x207:
        case 0x20D:
        case 0x270:
            if (pData) {
                pData->m_Id = (eObjId)id;
                pData->field_0x28 = 0x210;
            }
            return 0x210;
        case 0x21D:
        case 0x276:
            if (pData) {
                pData->m_Id = (eObjId)id;
                pData->field_0x28 = 0x226;
            }
            return 0x226;
        }
    }
    return 0xFFFF;
}

cEmBase *cEmManage::EntryItemEm(const cVec &pos) {
    SET_EM_DATA data;
    if (getItemEmId(&data) == 0xFFFF) {
        return 0;
    }
    cVec dir;
    dir = *Getplayer()->m_pPos - pos;
    f32 ang = capVu0Atan2(dir.x, dir.z);
    data.m_Pos = pos;
    data.m_AngY = ang;
    data.m_Flag = 0x44000000;
    data.field_0x30 = 8;
    data.field_0x2c = 0;
    return g_EmManage.EntryEm(&data, 0, 0);
}

void cEmManage::SetEma2Damage(const cVec &pos) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) continue;
        if (strcmp("cEma2", pEm->m_pClassName) != 0) continue;
        if (pEm->m_Hp <= 0) continue;
        if (capVu0MagnitudeSqXZ(*pEm->m_pPos, pos) > 2.0f * 2.0f) continue;
        ((cEma2 *)pEm)->setDamage();
    }
}

cEmBase *cEmManage::SearchEma2(const cVec &pos, f32 range) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm == 0) continue;
        if (strcmp("cEma2", pEm->m_pClassName) != 0) continue;
        if (pEm->m_Hp <= 0) continue;
        if (capVu0MagnitudeSqXZ(*pEm->m_pPos, pos) > range * range) continue;
        return pEm;
    }
    return 0;
}

void cEmManage::SetBigHitEff() {
    if (Sys.m_Flag58c[1] & 0x800) {
        return;
    }
    if (CkBigHitEffWait()) {
        return;
    }
    SetEffect((eEffDataType)0, (eEffId)0xF, 0, 0, -1, (cObj *)0xFFFFFFFF);
    SetBigHitEffWait(2);
}

void cEmManage::SetBigHitEffWait(int time) {
    if (m_BigHitEffWait < time) {
        m_BigHitEffWait = time;
    }
}

bool cEmManage::CkBigHitEffWait() {
    return m_BigHitEffWait != 0;
}

bool func_00292F18(cEmManage *pManage) {
    if (pManage->field_0x539) {
        return false;
    }
    pManage->field_0x539 = 15;
    return true;
}

void cEmManage::SetSpeedRate(f32 rate) {
    m_SpeedRate = rate;
    EspSys.field_0x420 = rate;
    scrArray.m_SpeedRate = rate;
}

f32 cEmManage::GetSpeedRate() {
    return m_SpeedRate * Sys.m_SpeedRate;
}

void func_00292F68(cEmManage *) {
}

INCLUDE_ASM(func_00292F70);

int func_002930A8(cEmManage *pManage) {
    int no = pManage->field_0x55c;
    pManage->field_0x55c = no + 1;
    return no;
}

void func_002930B8(cEmManage *pManage) {
    pManage->field_0x53a = 2;
}

void cEmManage::SetPlBombHit() {
    m_PlBombHit = 60;
}

bool cEmManage::CkPlBombHit() {
    return m_PlBombHit != 0;
}

void cEmManage::SetPlCatched() {
    m_PlCatched = 2;
}

bool cEmManage::CkPlCatched() {
    return m_PlCatched != 0;
}

void cEmManage::SetPlSorry() {
    m_PlSorry = 2;
}

bool cEmManage::CkPlSorry() {
    return m_PlSorry != 0;
}

EM_NODE *cEmManage::getEmTop() {
    return m_List.m_pTop;
}

INCLUDE_ASM(func_00293138);

void func_00293718(cEmManage *pManage, u8 flag) {
    pManage->field_0x5a3 |= flag;
}

void func_00293728(cEmManage *pManage) {
    pManage->field_0x5a3 = 0;
    pManage->field_0x5a0 = 0;
}

void func_00293738(cEmManage *pManage, u8 flag) {
    pManage->field_0x5a4 |= flag;
}

void func_00293750(cEmManage *pManage) {
    pManage->field_0x5a5 |= 1;
}

void func_00293760(cEmManage *pManage, cEm00 *pEm) {
    if (pEm == 0) {
        return;
    }
    switch (pEm->field_0x564) {
    case 0x270:
        pManage->field_0x574[1] = pEm;
        break;
    case 0x271:
        pManage->field_0x574[2] = pEm;
        break;
    case 0x272:
        pManage->field_0x574[3] = pEm;
        break;
    case 0x273:
        pManage->field_0x574[4] = pEm;
        break;
    case 0x274:
        pManage->field_0x574[0] = pEm;
        break;
    }
}

INCLUDE_ASM(func_002937C0);

INCLUDE_ASM(func_00293C40);

INCLUDE_ASM(func_00294488);

void cEmManage::EntryOmbb(cOmBase *pOmbb) {
    for (u32 i = 0; i < 2; i++) {
        if (field_0x5ac[i] == 0) {
            field_0x5ac[i] = pOmbb;
            return;
        }
    }
}

cOmBase *cEmManage::GetOmbb(u32 no) {
    if (no >= 2) {
        return 0;
    }
    return field_0x5ac[no];
}

void cEmManage::setSuspend(bool suspend) {
    for (EM_NODE *pNode = m_List.m_pTop; pNode; pNode = pNode->m_pNext) {
        cEmBase *pEm = pNode->m_pEm;
        if (pEm && isIdInRange(pEm->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            pEm->setSuspend(suspend);
        }
    }
}

void func_00294968(cEmManage *pManage, f32 time) {
    pManage->field_0x544 = time;
}

bool func_00294970(cEmManage *pManage) {
    return pManage->field_0x544 > 0.0f;
}

bool func_00294998(cEmManage *pManage) {
    if (pManage->field_0x53e) {
        func_002949C8(pManage);
        return true;
    }
    return false;
}

void func_002949C8(cEmManage *pManage) {
    if (pManage->field_0x53e) {
        pManage->field_0x53e--;
    }
}

bool func_002949E8(cEmManage *pManage, u32 num) {
    u8 n = irand() % num;
    if ((irand() & 3) == 0) {
        pManage->field_0x53f = 0;
    }
    if (pManage->field_0x53f >= n) {
        pManage->field_0x53f = 0;
        return true;
    }
    pManage->field_0x53f++;
    return false;
}

bool func_00294A68(cEmManage *pManage) {
    return pManage->field_0x540 != 0;
}

bool func_00294A78(cEmManage *pManage) {
    return pManage->field_0x541 != 0;
}

void func_00294A88(cEmManage *pManage) {
    if (pManage->field_0x542 == 0) {
        pManage->field_0x542 = 150;
        Snd.SeCall((eSeBlk)2, 0xA4, -1, -1, 0, 0);
    }
}

void func_00294AD8(cEmManage *) {
}

INCLUDE_ASM(func_00294AE0);

INCLUDE_ASM(func_00294B18);
