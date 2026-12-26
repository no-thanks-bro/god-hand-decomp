#include <new>
#include "pl00.h"
#include "Sys.h"
#include "cActionButton.h"
#include "cCamManager.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cHeatSys.h"
#include "cOmThrow.h"
#include "cOmWeapon.h"
#include "cSnd.h"
#include "dbObj.h"
#include "include_asm.h"
#include "mesh.h"
#include "motion.h"
#include "pl01.h"
#include "stageData.h"
#include "turn.h"

extern "C" void func_001CF8B0(cOmWeapon *);
extern "C" void func_001C8D48(cOmThrow *);
extern "C" void func_001CF3A8(cObjBase *);

#define DATA(no) (m_pData[no] + (u32)m_pData)

/* m_Rno0 */
static void (pl00::*R0Table[])() = {
    &pl00::R0_move, &pl00::R0_damage, &pl00::R0_die, &pl00::func_0010BE10, &pl00::R0_event, &pl00::R0_subScreen, &pl00::R0_cannon
};

/* m_Rno1 */
static void (pl00::*R1MoveTable[])() = {
    &pl00::func_0010BE18, &pl00::func_0010C300, &pl00::func_0010C5A8, &pl00::func_0010C930,
    &pl00::func_0010CB10, &pl00::func_0010CC58, &pl00::func_0010CD38, &pl00::func_0010D0E0,
    &pl00::func_00114120, &pl00::func_001142E0, &pl00::func_00114460, &pl00::func_0010D3A8,
    &pl00::func_0010DE70, &pl00::func_0010E230, &pl00::func_0010E5B8, &pl00::func_0010EBF8,
    &pl00::func_0010F4B8, &pl00::func_0010F720, &pl00::func_0010FE18, &pl00::func_0010FF80,
    &pl00::func_001101A8, &pl00::func_00110B20, &pl00::func_00110E98, &pl00::func_00111010,
    &pl00::func_0010EE80, &pl00::func_0010F1F0, &pl00::func_00111210, &pl00::func_001114B0,
    &pl00::func_00111750, &pl00::func_00111A20, &pl00::func_00111DD8, &pl00::func_001120A8,
    &pl00::func_00112318, &pl00::func_001125A0, &pl00::func_001127F8, &pl00::func_00112A48,
    &pl00::func_00112CB8, &pl00::func_00113228, &pl00::func_001134C8, &pl00::func_00113768,
    &pl00::func_00113A20, &pl00::func_00113CF8, &pl00::func_00113F68, &pl00::func_00114608,
    &pl00::func_00114AC0, &pl00::func_00114CB8, &pl00::func_00114E28, &pl00::func_00115030,
    &pl00::func_00115310, &pl00::func_001156D8, &pl00::func_001158E8, &pl00::func_00115C00,
    &pl00::func_00115F60, &pl00::func_001160A0, &pl00::func_001161E0, &pl00::func_001162C0,
    &pl00::func_00116A88, &pl00::func_00117600, &pl00::func_001177F8, &pl00::func_001179C8,
    &pl00::func_00117F78, &pl00::func_00118158, &pl00::func_00118690, &pl00::func_00118B68,
    &pl00::func_001191A0, &pl00::func_00119750, &pl00::func_00119BF0, &pl00::func_0011A060,
    &pl00::func_0011A2C0, &pl00::func_0011A530, &pl00::func_0011A660
};

static void (pl00::*R1DamageTable[])() = {
    &pl00::func_0011A8F8, &pl00::func_0011AAA0, &pl00::func_0011AC80, &pl00::func_0011ADD8,
    &pl00::func_0011B280, &pl00::func_0011B3E8, &pl00::func_0011B5F8, &pl00::func_0011B900,
    &pl00::func_0011BAF8, &pl00::func_0011BF20, &pl00::func_0011C348, &pl00::func_0011C608,
    &pl00::func_0011C988, &pl00::func_0011CEE8, &pl00::func_0011D198, &pl00::func_0011D4B0,
    &pl00::func_0011DA30, &pl00::func_0011DE30, &pl00::func_0011E1E0, &pl00::func_0011E748,
    &pl00::func_0011ECB0, &pl00::func_0011F0D0, &pl00::func_0011F438, &pl00::func_0011F810,
    &pl00::func_0011FD10, &pl00::func_001205D8, &pl00::func_001209A0, &pl00::func_00120BC0,
    &pl00::func_00120E00, &pl00::func_001212D0, &pl00::func_001215C8, &pl00::func_00121798,
    &pl00::func_00121AC0, &pl00::func_00121E88, &pl00::func_00122140, &pl00::func_001223F8,
    &pl00::func_001228D8, &pl00::func_00122A50
};

static void (pl00::*R1DieTable[])() = {
    &pl00::func_00122D18, &pl00::func_00122E90
};

pl00::pl00() {
    m_pClassName = "pl00";
    m_pWeapon = 0;
    m_pThrowObj = 0;
    field_0x69c = 0;
    field_0x6a4 = 0;
    m_pPaper = 0;
}

pl00::~pl00() {
    g_CollSolidManage.ReleaseUnit(this);
}

bool pl00::isClip() const {
    if (bitCkTop(&Sys.m_StopFlag2, 0)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return false;
}

int pl00::Initialize() {
    cPlBase::Initialize();

    const SCR_HEADER *model = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
    bool isT3L;
    u32 tex = (u32)SearchData(m_pData, "TM3", 0);
    if (tex) {
        isT3L = false;
    } else {
        tex = (u32)SearchData(m_pData, "T3L", 0);
        if (tex) {
            isT3L = true;
        } else {
            tex = (u32)SearchData(m_pData, "T32", 0);
            isT3L = false;
        }
    }
    setupModel(model, tex, false, isT3L);

    Sys.m_pPlayer = this;
    m_TransFlag |= TRANS_LIGHT;
    m_pHair = (pl01 *)CreateObj((eObjId)0x101, OBJ_ID_NONE);
    if (m_pHair) {
        if (m_pHair->Initialize()) {
            m_pHair->SetParent(this, 17);
        } else {
            m_pHair = 0;
        }
    }
    setRotationOrder(4);
    KageInit(m_Kage, HUMAN_SHADOWLIST);
    cParts *parts = getParts(27);
    if (parts) {
        parts->m_PartsFlag |= 0x100000;
        parts->m_PartsFlag |= 0x1000000;
    }
    parts = getParts(28);
    if (parts) {
        parts->m_PartsFlag |= 0x100000;
        parts->m_PartsFlag |= 0x2000000;
    }

    g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    m_HpMax = CoreSave.getVitalMax();
    setHp(CoreSave.getVital());

    m_pDmgTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_0);
    if (m_pDmgTake) {
        m_DmgColl[0] = m_pDmgTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
        m_DmgColl[1] = m_pDmgTake->AddDamageCollSphere(getParts(3)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
        m_DmgColl[2] = m_pDmgTake->AddDamageCollSphere(getParts(19)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
        m_DmgColl[3] = m_pDmgTake->AddDamageCollSphere(getParts(23)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    m_DmgGive[0].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_0, this);
    m_DmgGive[0].m_Coll = m_DmgGive[0].m_pGive->AddDamageCollCylinder(m_Mtx, cVec(0.0f, 0.5f, 0.0f), cVec(0.0f, 0.0f, 0.0f), 1.0f, 1.0f);
    m_DmgGive[0].m_pGive->SetDamageCollActive(false);
    m_DmgGive[1].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_0, this);
    m_DmgGive[1].m_Coll = m_DmgGive[1].m_pGive->AddDamageCollCylinder(m_Mtx, cVec(0.0f, 1.3f, 0.2f), cVec(PI / 2, 0.0f, 0.0f), 0.5f, 0.2f);
    m_DmgGive[1].m_pGive->SetDamageCollActive(false);
    m_DmgGive[2].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_0, this);
    m_DmgGive[2].m_Coll = m_DmgGive[2].m_pGive->AddDamageCollCylinder(m_Mtx, cVec(0.0f, 0.8f, 0.2f), cVec(PI / 2, 0.0f, 0.0f), 0.5f, 0.2f);
    m_DmgGive[2].m_pGive->SetDamageCollActive(false);
    m_DmgGive[3].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_0, this);
    m_DmgGive[3].m_Coll = m_DmgGive[3].m_pGive->AddDamageCollCylinder(m_Mtx, cVec(0.0f, 1.0f, -0.2f), cVec(-PI / 2, 0.0f, 0.0f), 5.0f, 0.3f);
    m_DmgGive[3].m_pGive->SetDamageCollActive(false);
    m_DmgGive[4].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_0, this);
    m_DmgGive[4].m_Coll = m_DmgGive[4].m_pGive->AddDamageCollBox(m_Mtx, cVec(0.0f, 1.3f, 0.0f), cVec(0.0f, 0.0f, 0.0f), cVec(1.0f, 0.5f, 1.0f));
    m_DmgGive[4].m_pGive->SetDamageCollActive(false);

    m_pMeshGodHand = 0;
    switch (CoreSave.getCostumeNo()) {
    default:
    case 0:
    case 2:
    case 4:
    case 6:
        m_pMeshGodHand = getMeshPtr("GH_00");
        break;
    case 1:
    case 3:
    case 5:
    case 7:
        m_pMeshGodHand = getMeshPtr("GH_00");
        if (m_pMeshGodHand) {
            m_pMeshGodHand->m_Flag |= 1;
            m_pMeshGodHand = 0;
        }
        break;
    }
    m_pMeshGodArm = getMeshPtr("GHA_00");
    m_pMeshHandR[0] = getMeshPtr("RH_00");
    m_pMeshHandR[1] = getMeshPtr("RH_01");
    m_pMeshHandR[2] = getMeshPtr("RH_02");
    m_pMeshHandR[3] = getMeshPtr("RH_03");
    m_pMeshHandL[0] = getMeshPtr("LH_00");
    m_pMeshHandL[1] = getMeshPtr("LH_01");
    m_pMeshHandL[2] = getMeshPtr("LH_02");
    m_pMeshHandL[3] = getMeshPtr("LH_03");

    MESH *mesh;
    switch (CoreSave.getCostumeNo()) {
    default:
    case 0:
        mesh = getMeshPtr("cort");
        if (mesh) {
            mesh->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[0]) {
            m_pMeshHandL[0]->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[1]) {
            m_pMeshHandL[1]->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[2]) {
            m_pMeshHandL[2]->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[3]) {
            m_pMeshHandL[3]->m_Flag2 |= 0x40000000;
        }
        break;
    case 1:
    case 3:
        break;
    case 2:
        mesh = getMeshPtr("L_arm");
        if (mesh) {
            mesh->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[0]) {
            m_pMeshHandL[0]->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[1]) {
            m_pMeshHandL[1]->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[2]) {
            m_pMeshHandL[2]->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[3]) {
            m_pMeshHandL[3]->m_Flag2 |= 0x40000000;
        }
        break;
    case 4:
    case 6:
        mesh = getMeshPtr("GHA_01");
        if (mesh) {
            mesh->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[0]) {
            m_pMeshHandL[0]->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[1]) {
            m_pMeshHandL[1]->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[2]) {
            m_pMeshHandL[2]->m_Flag2 |= 0x40000000;
        }
        if (m_pMeshHandL[3]) {
            m_pMeshHandL[3]->m_Flag2 |= 0x40000000;
        }
        mesh = getMeshPtr("ZglabR");
        if (mesh) {
            mesh->m_Flag |= 1;
        }
        break;
    case 5:
    case 7:
        mesh = getMeshPtr("ZglabR");
        if (mesh) {
            mesh->m_Flag |= 1;
        }
        mesh = getMeshPtr("ZglabL");
        if (mesh) {
            mesh->m_Flag |= 1;
        }
        break;
    }

    field_0x5dc = m_MotionSpeed;
    m_PlFlag |= 0x20;
    m_Gravity = 0.02f;
    m_SpeedY = 0.0f;
    m_ComboCnt = 0;
    m_ComboNo = 0;
    field_0x5f2 = 0;
    m_AttackSe = SND_ID_0;
    m_LoopSe = SND_ID_0;
    field_0x5fc = 0;
    m_pTarget = 0;
    field_0x644 = 0;
    setRno(this, 0, 0, 0, 0);
    SetMotion(this, DATA(10), DATA(10), 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    g_HeatSys.SetHeatMode(0);
    field_0x5e8 = 0x72;
    field_0x5ec = 0x72;
    m_PosOld = *m_pPos;
    field_0x630 = m_PosOld;
    if (CoreSave.ckPaper()) {
        setPaper();
    }
    m_AttackRate = 1.0f;
    switch (Sys.m_Stage) {
    case 1:
        break;
    case 2:
        m_AttackRate = 1.2f;
        break;
    case 3:
        m_AttackRate = 1.4f;
        break;
    case 4:
        m_AttackRate = 1.6f;
        break;
    case 5:
        m_AttackRate = 1.8f;
        break;
    case 6:
        m_AttackRate = 2.0f;
        break;
    case 7:
        m_AttackRate = 2.2f;
        break;
    case 8:
        m_AttackRate = 2.4f;
        break;
    }
    field_0x650.x = 0.0f;
    field_0x650.y = 0.0f;
    field_0x650.z = 0.0f;
    field_0x674 = 0.0f;
    m_pNearEm = 0;
    return 1;
}

INCLUDE_ASM(Move__4pl00);

INCLUDE_ASM(func_00109928);

void pl00::clearAttackColl() {
    if (m_DmgGive[0].m_pGive && m_DmgGive[1].m_pGive && m_DmgGive[2].m_pGive && m_DmgGive[3].m_pGive && m_DmgGive[4].m_pGive) {
        m_DmgGive[0].m_pGive->field_0x46 = 0;
        m_DmgGive[0].m_pGive->SetDamageCollActive(false);
        m_DmgGive[0].m_pGive->SetDamageCollRadius(m_DmgGive[0].m_Coll, 0.0f);
        m_DmgGive[0].m_pGive->m_Damage = 0;
        m_DmgGive[1].m_pGive->field_0x46 = 0;
        m_DmgGive[1].m_pGive->SetDamageCollActive(false);
        m_DmgGive[1].m_pGive->SetDamageCollRadius(m_DmgGive[1].m_Coll, 0.0f);
        m_DmgGive[1].m_pGive->m_Damage = 0;
        m_DmgGive[2].m_pGive->field_0x46 = 0;
        m_DmgGive[2].m_pGive->SetDamageCollActive(false);
        m_DmgGive[2].m_pGive->SetDamageCollRadius(m_DmgGive[2].m_Coll, 0.0f);
        m_DmgGive[2].m_pGive->m_Damage = 0;
        m_DmgGive[3].m_pGive->field_0x46 = 0;
        m_DmgGive[3].m_pGive->SetDamageCollActive(false);
        m_DmgGive[3].m_pGive->SetDamageCollRadius(m_DmgGive[3].m_Coll, 0.0f);
        m_DmgGive[3].m_pGive->m_Damage = 0;
        m_DmgGive[4].m_pGive->field_0x46 = 0;
        m_DmgGive[4].m_pGive->SetDamageCollActive(false);
        m_DmgGive[4].m_pGive->SetDamageCollRadius(m_DmgGive[4].m_Coll, 0.0f);
        m_DmgGive[4].m_pGive->m_Damage = 0;
    }
}

void pl00::setAttack1(int damage, int part, int type, int seBlk, s16 seNo) {
    m_AttackDamage[0] = damage;
    m_AttackPart[0] = part;
    m_AttackType[0] = type;
    m_AttackSeBlk[0] = seBlk;
    m_AttackSeNo[0] = seNo;
}

void pl00::setAttack2(int damage, int part, int type, int seBlk, s16 seNo) {
    m_AttackDamage[1] = damage;
    m_AttackPart[1] = part;
    m_AttackType[1] = type;
    m_AttackSeBlk[1] = seBlk;
    m_AttackSeNo[1] = seNo;
}

INCLUDE_ASM(moveAttack__4pl00);

int pl00::isAttackHit(int any) {
    cGameObj *obj;
    obj = m_DmgGive[0].m_pGive->m_pHitObj;
    if (obj) {
        if (any) {
            return 1;
        }
        if (obj->field_0x564 == 0x2A2) {
            return 0;
        }
        if (obj->field_0x564 == 0x2A5) {
            return 0;
        }
        if (isIdInRange(obj->m_Id, 0x200, 0x300)) {
            return 1;
        }
        switch (obj->m_Id) {
        case 0x31F:
        case 0x359:
        case 0x35A:
        case 0x35D:
        case 0x3B3:
        case 0x440:
            return 1;
        }
    }
    obj = m_DmgGive[1].m_pGive->m_pHitObj;
    if (obj) {
        if (any) {
            return 1;
        }
        if (obj->field_0x564 == 0x2A2) {
            return 0;
        }
        if (obj->field_0x564 == 0x2A5) {
            return 0;
        }
        if (isIdInRange(obj->m_Id, 0x200, 0x300)) {
            return 1;
        }
        switch (obj->m_Id) {
        case 0x31F:
        case 0x359:
        case 0x35A:
        case 0x35D:
        case 0x3B3:
        case 0x440:
            return 1;
        }
    }
    obj = m_DmgGive[2].m_pGive->m_pHitObj;
    if (obj) {
        if (any) {
            return 1;
        }
        if (obj->field_0x564 == 0x2A2) {
            return 0;
        }
        if (obj->field_0x564 == 0x2A5) {
            return 0;
        }
        if (isIdInRange(obj->m_Id, 0x200, 0x300)) {
            return 1;
        }
        switch (obj->m_Id) {
        case 0x31F:
        case 0x359:
        case 0x35A:
        case 0x35D:
        case 0x3B3:
        case 0x440:
            return 1;
        }
    }
    obj = m_DmgGive[3].m_pGive->m_pHitObj;
    if (obj) {
        if (any) {
            return 1;
        }
        if (obj->field_0x564 == 0x2A2) {
            return 0;
        }
        if (obj->field_0x564 == 0x2A5) {
            return 0;
        }
        if (isIdInRange(obj->m_Id, 0x200, 0x300)) {
            return 1;
        }
        switch (obj->m_Id) {
        case 0x31F:
        case 0x359:
        case 0x35A:
        case 0x35D:
        case 0x3B3:
        case 0x440:
            return 1;
        }
    }
    obj = m_DmgGive[4].m_pGive->m_pHitObj;
    if (obj) {
        if (any) {
            return 1;
        }
        if (obj->field_0x564 == 0x2A2) {
            return 0;
        }
        if (obj->field_0x564 == 0x2A5) {
            return 0;
        }
        if (isIdInRange(obj->m_Id, 0x200, 0x300)) {
            return 1;
        }
        switch (obj->m_Id) {
        case 0x31F:
        case 0x359:
        case 0x35A:
        case 0x35D:
        case 0x3B3:
        case 0x440:
            return 1;
        }
    }
    return 0;
}

bool pl00::isDamage() {
    return m_Rno0 == R0_DAMAGE;
}

bool pl00::func_0010B5C8() {
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    return m_Rno1 == 6;
}

int pl00::func_0010B5F0() {
    if (m_Rno0 != R0_MOVE) {
        return 0;
    }
    if (m_Rno1 != 0 && m_Rno1 != 10) {
        return 0;
    }
    return 1;
}

bool pl00::func_0010B620() {
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    return m_Rno1 == 3;
}

bool pl00::func_0010B648() {
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    return m_Rno1 == 17;
}

bool pl00::func_0010B670() {
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    return m_Rno1 == 7;
}

bool pl00::func_0010B698() {
    bool ret = false;
    if (m_PlFlag & 0x400000) {
        ret = true;
    }
    return ret;
}

void pl00::R0_move() {
    if (m_Rno1 >= sizeof(R1MoveTable) / sizeof(R1MoveTable[0])) {
        m_Rno1 = 0;
    }
    (this->*R1MoveTable[m_Rno1])();
}

void pl00::R0_event() {
    cObjBase::R0_scenario();
}

void pl00::R0_subScreen() {
    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    m_PlFlag |= 0x2000;
    m_MotionSpeed = 1.0f;
    SetMotionStep(this, 1.0f);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(10), DATA(11), 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    }
    field_0x3ac |= 0x404;
}

INCLUDE_ASM(SubscreenMode__4pl00Ui);

void pl00::SubscreenMotSet(u32 no) {
    setSkill(no, 1);
    setRno(this, R0_SUB_SCREEN, 0, 2, 0);
}

INCLUDE_ASM(R0_cannon__4pl00);

void pl00::CannonGameMode(u32 mode) {
    if (mode) {
        m_MutekiTime = 5.0f;
        setRno(this, R0_CANNON, 0, 0, 0);
    } else {
        reset();
    }
}

void pl00::SetCannonReflect(u8 on) {
    setRno(this, R0_CANNON, 0, 2, on);
}

INCLUDE_ASM(SetCannonDamage__4pl00);

void pl00::func_0010BE10() {
    m_Rno0 = R0_MOVE;
}

INCLUDE_ASM(func_0010BE18__4pl00);

INCLUDE_ASM(func_0010C300__4pl00);

INCLUDE_ASM(func_0010C5A8__4pl00);

INCLUDE_ASM(func_0010C930__4pl00);

INCLUDE_ASM(func_0010CB10__4pl00);

INCLUDE_ASM(func_0010CC58__4pl00);

INCLUDE_ASM(func_0010CD38__4pl00);

INCLUDE_ASM(func_0010D0E0__4pl00);

INCLUDE_ASM(func_0010D3A8__4pl00);

INCLUDE_ASM(func_0010DE70__4pl00);

INCLUDE_ASM(func_0010E230__4pl00);

INCLUDE_ASM(func_0010E5B8__4pl00);

INCLUDE_ASM(func_0010EBF8__4pl00);

INCLUDE_ASM(func_0010EE80__4pl00);

INCLUDE_ASM(func_0010F1F0__4pl00);

INCLUDE_ASM(func_0010F4B8__4pl00);

INCLUDE_ASM(func_0010F720__4pl00);

void pl00::func_0010FE18() {
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        clearActionButton();
        clearMotionCam(0, 0);
        setAttack1(20, 11, 10, 0, 10);
        setAttack2(20, 11, 10, 0, 10);
        m_IsAttackStart = 0;
        SetMotion(this, DATA(64), DATA(66), 3, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if ((field_0x3ac & SEQ_ATTACK) && (m_WorkI[0] != 0)) {
        m_WorkI[0] = 0;
        func_00129EB0();
    }
    checkCommand(1);
}

INCLUDE_ASM(func_0010FF80__4pl00);

INCLUDE_ASM(func_001101A8__4pl00);

INCLUDE_ASM(func_00110B20__4pl00);

INCLUDE_ASM(func_00110E98__4pl00);

void pl00::func_00111010() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 3.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        if (m_Rno3 != 0) {
            motion = DATA(303);
            seq = DATA(304);
            setAttack1(50, 38, 29, 0, 291);
            setAttack2(50, 38, 29, 0, 291);
        } else {
            motion = DATA(293);
            seq = DATA(294);
            setAttack1(50, 37, 29, 0, 291);
            setAttack2(50, 37, 29, 0, 291);
        }
        m_IsAttackStart = 0;
        SetMotion(this, motion, seq, 0, 0.0f, 0, 0);
        CoreSave.addGameLevelPoint(0x64);
        m_MutekiTime = 15.0f;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1U, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.05f);
    }
    if (checkCommand(1) != 0) {
        clearMotionCam(1U, 0);
    }
}

void pl00::func_00111210() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 != 0 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(400, 15, 30, 0, 291);
        setAttack2(400, 15, 30, 0, 291);
        m_IsAttackStart = 1;
        SetMotion(this, DATA(103), DATA(104), 3, 0.0f, 0, 0);
        setGodHandEffect();
        g_EmManage.SetSpeedRate(0.1f);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::func_001114B0() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 != 0 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(700, 16, 30, 0, 291);
        setAttack2(700, 16, 30, 0, 291);
        m_IsAttackStart = 1;
        SetMotion(this, DATA(389), DATA(390), 3, 0.0f, 0, 0);
        setGodHandEffect();
        g_EmManage.SetSpeedRate(0.2f);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.05f);
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::func_00111750() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 != 0 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(130, 17, 31, 0, 291);
        setAttack2(130, 17, 31, 0, 291);
        m_IsAttackStart = 1;
        SetMotion(this, DATA(112), DATA(113), 3, 0.0f, 0, 0);
        setGodHandEffect();
        g_EmManage.SetSpeedRate(0.1f);
        turnTarget(PI);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (field_0x3ac & 0x100) {
            g_CollSolidManage.SetActive(this, 0);
        }
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

INCLUDE_ASM(func_00111A20__4pl00);

void pl00::func_00111DD8() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        m_IsAttackStart = 1;
        setGodHandEffect();
        CoreSave.useGodItem();
        CoreSave.useGodItem();
        CoreSave.useGodItem();
        SetMotion(this, DATA(8), DATA(9), 3, 0.0f, 0, 0);
        g_EmManage.SetSpeedRate(0.1f);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_ATTACK1) && (m_WorkI[0] != 0)) {
        m_WorkI[0] = 0;
        switch (CoreSave.getCostumeNo()) {
        default:
        case 0:
        case 2:
        case 4:
        case 6:
            func_0012BC00(0x29, 0);
            break;
        case 1:
        case 3:
        case 5:
        case 7:
            func_0012BC00(0x2A, 0);
            func_0012BC00(0x2B, 0);
            break;
        }
    }
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::func_001120A8() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        m_IsAttackStart = 1;
        setGodHandEffect();
        CoreSave.useGodItem();
        CoreSave.useGodItem();
        SetMotion(this, DATA(540), DATA(541), 3, 0.0f, 0, 0);
        g_EmManage.SetSpeedRate(0.1f);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_ATTACK1) && (m_WorkI[0] != 0)) {
        m_WorkI[0] = 0;
        func_0012BC00(0x2F, 0);
    }
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.05f);
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::func_00112318() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 != 0 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(50, 22, 34, 0, 10);
        setAttack2(50, 22, 34, 0, 10);
        m_IsAttackStart = 1;
        setGodHandEffect();
        SetMotion(this, DATA(134), DATA(135), 3, 0.0f, 0, 0);
        g_EmManage.SetSpeedRate(0.1f);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::func_001125A0() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 != 0 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(20, 29, 35, 0, 10);
        setAttack2(80, 15, 30, 0, 291);
        m_IsAttackStart = 1;
        setGodHandEffect();
        SetMotion(this, DATA(176), DATA(177), 3, 0.0f, 0, 0);
        g_EmManage.SetSpeedRate(0.1f);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::func_001127F8() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(140, 30, 37, 0, 291);
        setAttack2(140, 30, 37, 0, 291);
        m_IsAttackStart = 1;
        CoreSave.useGodItem();
        setGodHandEffect();
        SetMotion(this, DATA(297), DATA(298), 3, 0.0f, 0, 0);
        g_EmManage.SetSpeedRate(0.1f);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if ((field_0x3ac & SEQ_ATTACK1) && (m_WorkI[0] != 0)) {
        m_WorkI[0] = 0;
        func_0012BC00(0x2E, 0);
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

INCLUDE_ASM(func_00112A48__4pl00);

INCLUDE_ASM(func_00112CB8__4pl00);

void pl00::func_00113228() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 != 0 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(200, 20, 38, 0, 291);
        setAttack2(200, 20, 38, 0, 291);
        m_IsAttackStart = 1;
        setGodHandEffect();
        SetMotion(this, DATA(387), DATA(388), 3, 0.0f, 0, 0);
        g_EmManage.SetSpeedRate(0.1f);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                field_0x330.x = 0.0f;
                field_0x330.z = 0.0f;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

INCLUDE_ASM(func_001134C8__4pl00);

INCLUDE_ASM(func_00113768__4pl00);

INCLUDE_ASM(func_00113A20__4pl00);

INCLUDE_ASM(func_00113CF8__4pl00);

void pl00::func_00113F68() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setGodHandEffect();
        CoreSave.useGodItem();
        SetMotion(this, DATA(385), DATA(386), 3, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (field_0x3ac & 0x200) {
            g_EmManage.SetPlSorry();
        }
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        if (m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.setGameLevel(0);
        }
    }
    if (checkCommand(1) != 0) {
        endGodHandEffect();
        clearMotionCam(0, 0);
    }
}

INCLUDE_ASM(func_00114120__4pl00);

void pl00::func_001142E0() {
    m_MutekiTime = 15.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        SetMotion(this, DATA(6), DATA(7), 3, 0.0f, 0, 0);
        setAttack1(5, 23, 42, 0, 10);
        setAttack2(5, 23, 42, 0, 10);
        m_IsAttackStart = 1;
        field_0x3ac |= SEQ_ATTACK1;
        moveAttack();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (!checkCommand(1)) {
        if (field_0x3ac & SEQ_ATTACK1) {
            m_PlFlag = (m_PlFlag & ~0x10) | 0x20;
        }
        field_0x3ac |= 0x800;
        field_0x674 = 0.05f;
    }
}

INCLUDE_ASM(func_00114460__4pl00);

INCLUDE_ASM(func_00114608__4pl00);

INCLUDE_ASM(func_00114AC0__4pl00);

INCLUDE_ASM(func_00114CB8__4pl00);

INCLUDE_ASM(func_00114E28__4pl00);

INCLUDE_ASM(func_00115030__4pl00);

INCLUDE_ASM(func_00115310__4pl00);

INCLUDE_ASM(func_001156D8__4pl00);

INCLUDE_ASM(func_001158E8__4pl00);

INCLUDE_ASM(func_00115C00__4pl00);

INCLUDE_ASM(func_00115F60__4pl00);

INCLUDE_ASM(func_001160A0__4pl00);

void pl00::func_001161E0() {
    m_MutekiTime = 5.0f;
    m_PlFlag |= 0x2080;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        SetMotion(this, DATA(566), DATA(567), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

INCLUDE_ASM(func_001162C0__4pl00);

INCLUDE_ASM(func_001169D8);

INCLUDE_ASM(func_00116A88__4pl00);

INCLUDE_ASM(func_00117600__4pl00);

INCLUDE_ASM(func_001177F8__4pl00);

INCLUDE_ASM(func_001179C8__4pl00);

INCLUDE_ASM(func_00117F78__4pl00);

INCLUDE_ASM(func_00118158__4pl00);

INCLUDE_ASM(func_00118690__4pl00);

INCLUDE_ASM(func_00118B68__4pl00);

INCLUDE_ASM(func_001191A0__4pl00);

INCLUDE_ASM(func_00119750__4pl00);

INCLUDE_ASM(func_00119BF0__4pl00);

INCLUDE_ASM(func_0011A060__4pl00);

INCLUDE_ASM(func_0011A2C0__4pl00);

INCLUDE_ASM(func_0011A530__4pl00);

INCLUDE_ASM(func_0011A660__4pl00);

void pl00::R0_damage() {
    clearTarget();
    m_ComboCnt = 0;
    m_ComboNo = 0;
    field_0x1603 = 0;
    field_0x1618 = 0;
    dropThrowObj();
    if (m_Rno1 >= sizeof(R1DamageTable) / sizeof(R1DamageTable[0])) {
        m_Rno1 = 0;
    }
    (this->*R1DamageTable[m_Rno1])();
}

INCLUDE_ASM(func_0011A8F8__4pl00);

INCLUDE_ASM(func_0011AAA0__4pl00);

INCLUDE_ASM(func_0011AC80__4pl00);

INCLUDE_ASM(func_0011ADD8__4pl00);

INCLUDE_ASM(func_0011B280__4pl00);

INCLUDE_ASM(func_0011B3E8__4pl00);

INCLUDE_ASM(func_0011B5F8__4pl00);

INCLUDE_ASM(func_0011B900__4pl00);

INCLUDE_ASM(func_0011BAF8__4pl00);

INCLUDE_ASM(func_0011BF20__4pl00);

INCLUDE_ASM(func_0011C348__4pl00);

INCLUDE_ASM(func_0011C608__4pl00);

INCLUDE_ASM(func_0011C988__4pl00);

INCLUDE_ASM(func_0011CEE8__4pl00);

INCLUDE_ASM(func_0011D198__4pl00);

INCLUDE_ASM(func_0011D4B0__4pl00);

INCLUDE_ASM(func_0011DA30__4pl00);

INCLUDE_ASM(func_0011DE30__4pl00);

INCLUDE_ASM(func_0011E1E0__4pl00);

INCLUDE_ASM(func_0011E748__4pl00);

INCLUDE_ASM(func_0011ECB0__4pl00);

INCLUDE_ASM(func_0011F0D0__4pl00);

INCLUDE_ASM(func_0011F438__4pl00);

INCLUDE_ASM(func_0011F810__4pl00);

INCLUDE_ASM(func_0011FD10__4pl00);

INCLUDE_ASM(func_001205D8__4pl00);

INCLUDE_ASM(func_001209A0__4pl00);

INCLUDE_ASM(func_00120BC0__4pl00);

INCLUDE_ASM(func_00120E00__4pl00);

INCLUDE_ASM(func_001212D0__4pl00);

INCLUDE_ASM(func_001215C8__4pl00);

INCLUDE_ASM(func_00121798__4pl00);

INCLUDE_ASM(func_00121AC0__4pl00);

INCLUDE_ASM(func_00121E88__4pl00);

INCLUDE_ASM(func_00122140__4pl00);

INCLUDE_ASM(func_001223F8__4pl00);

INCLUDE_ASM(func_001228D8__4pl00);

INCLUDE_ASM(func_00122A50__4pl00);

void pl00::R0_die() {
    clearTarget();
    dropWeapon();
    dropThrowObj();
    if (m_Rno1 >= sizeof(R1DieTable) / sizeof(R1DieTable[0])) {
        m_Rno1 = 0;
    }
    (this->*R1DieTable[m_Rno1])();
}

INCLUDE_ASM(func_00122D18__4pl00);

INCLUDE_ASM(func_00122E90__4pl00);

INCLUDE_ASM(func_00123160);

INCLUDE_ASM(func_00123460);

INCLUDE_ASM(func_001236E8);

INCLUDE_ASM(func_00123908);

INCLUDE_ASM(checkCommand__4pl00i);

INCLUDE_ASM(func_00124540__4pl00i);

INCLUDE_ASM(func_00124C30);

void pl00::clearTarget() {
    m_pTarget = 0;
    field_0x648 = 0;
}

void pl00::turnTarget(f32 speed) {
    if (m_pTarget) {
        SetTgtTurn(*m_pTarget->getLockOnPos(), speed);
    }
}

void pl00::setPartsCam() {
    CamManager.setPartsCamera(0);
    CamManager.m_PartsCamera.SetParts(this, getParts(27), getParts(28));
    m_PlFlag |= 2;
}

void pl00::clearMotionCam(u32 a, u32 b) {
    if (!(b & 1)) {
        if (!(m_PlFlag & 2)) {
            return;
        }
        m_PlFlag &= ~2;
    }
    cPlCamera *cam = &CamManager.m_PlCamera;
    if (cam) {
        cam->setCamUpdate(a);
    }
    CamManager.setPlCamera(0);
}

int pl00::ckMotionCam() {
    int ret = 0;
    if (m_PlFlag & 2) {
        ret = 1;
    }
    return ret;
}

bool pl00::func_00124FD8(cGameObj *obj) {
    if (isIdInRange(obj->m_Id, 0x200, 0x300) && !isIdInRange(obj->m_Id, 0x2A0, 0x300)) {
        return ((cEm00 *)obj)->ckDown() != 0;
    }
    return false;
}

INCLUDE_ASM(func_00125048);

INCLUDE_ASM(func_00125F38);

void pl00::clearActionButton() {
    if (m_pActionButton) {
        m_pActionButton->setExit();
        m_pActionButton = 0;
    }
    stopAttackSe();
    Snd.SeStop(m_LoopSe);
    m_LoopSe = SND_ID_0;
}

void pl00::okActionButton() {
    if (m_pActionButton) {
        m_pActionButton->setOk();
    }
}

void pl00::checkPushLog() {
    if (!(Sys.m_Pad[0].m_Push & 0x90)) {
        if (m_PushLogTime) {
            m_PushLogTime--;
        } else {
            clearPushLog();
        }
    } else if (Sys.m_Pad[0].m_Push & 0x10) {
        clearPushLog();
        addPushLog(2);
    } else if (Sys.m_Pad[0].m_Push & 0x80) {
        addPushLog(1);
    }
}

void pl00::addPushLog(int no) {
    for (u32 i = 0; i < 5; i++) {
        if (m_PushLog[i] == 0) {
            m_PushLog[i] = no;
            m_PushLogTime = 15;
            return;
        }
    }
}

void pl00::clearPushLog() {
    for (u32 i = 0; i < 5; i++) {
        m_PushLog[i] = 0;
    }
}

int pl00::setNextCombo() {
    if (m_ComboCnt >= CoreSave.getComboMax(m_ComboNo)) {
        m_ComboNo = 0;
        m_ComboCnt = 0;
    }
    int no = CoreSave.getCombo(m_ComboNo, m_ComboCnt);
    CoreSave.getComboLv(m_ComboNo, m_ComboCnt);
    field_0x5e4 = 0;
    field_0x5e6 = 0;
    m_AttackDamage[0] = m_AttackDamage[1] = pl_skill_power_tbl[no].m_Power;
    setSkill(no, 0);
    m_ComboCnt++;
    return no;
}

INCLUDE_ASM(setSkill__4pl00ii);

void pl00::func_00129430() {
    if (field_0x1616 == 0) {
        field_0x1615 = 0;
    }
    field_0x1616 = 45;
    field_0x1615++;
    if (field_0x1615 == 5) {
        Snd.SeCall(SE_BLK_0, 0x36, *this, 0, 0, 0, 0);
        CoreSave.addGameLevelPoint(100);
    }
    f32 gage = 1.5f;
    if (field_0x1615 > 1) {
        gage = 0.5f;
    }
    if (CoreSave.getGameLevel() == 5) {
        gage *= 0.5f;
    }
    g_HeatSys.AddHeatGage(gage, 0);
    if (field_0x1615 % 3 == 1) {
        Snd.SeCall(SE_BLK_0, 0xEE, *this, 0, 0, 0, 0);
    }
    CoreSave.addGameLevelPoint(50);
}

void pl00::setGodHandEffect() {
    if (m_PlFlag & 0x20) {
        m_PlFlag &= ~0x20;
        switch (CoreSave.getCostumeNo()) {
        default:
        case 0:
        case 2:
        case 4:
        case 6:
            SetEffect((eEffDataType)0, (eEffId)0x19, this, 0, -1, (cObj *)-1);
            break;
        case 1:
        case 3:
        case 5:
        case 7:
            SetEffect((eEffDataType)0, (eEffId)0x75, this, 0, -1, (cObj *)-1);
            break;
        }
    }
    m_IsAttackHit = 0;
}

void pl00::endGodHandEffect() {
    if (!(m_PlFlag & 0x10)) {
        m_PlFlag |= 0x20;
        switch (CoreSave.getCostumeNo()) {
        default:
        case 0:
        case 2:
        case 4:
        case 6:
            SetEffect((eEffDataType)0, (eEffId)0x2E, this, 0, -1, (cObj *)-1);
            break;
        case 1:
        case 3:
        case 5:
        case 7:
            SetEffect((eEffDataType)0, (eEffId)0x74, this, 0, -1, (cObj *)-1);
            break;
        }
    }
    Snd.m_SuspendFlag2 &= ~cSnd::SUSPEND_START;
    Snd.m_SuspendFlag &= ~cSnd::SUSPEND_START;
}

void pl00::setCatched(cEm00 *em, int no) {
    switch (no) {
    case 0:
        setRno(this, R0_DAMAGE, 8, 0, 0);
        break;
    case 1:
        setRno(this, R0_DAMAGE, 9, 0, 0);
        break;
    case 2:
        setRno(this, R0_DAMAGE, 10, 0, 0);
        break;
    case 3:
        setRno(this, R0_DAMAGE, 11, 0, 0);
        break;
    case 4:
        setRno(this, R0_DAMAGE, 12, 0, 0);
        break;
    case 5:
        setRno(this, R0_DAMAGE, 13, 0, 0);
        break;
    case 6:
        setRno(this, R0_DAMAGE, 14, 0, 0);
        break;
    case 7:
        setRno(this, R0_DAMAGE, 15, 0, 0);
        break;
    case 8:
        setRno(this, R0_DAMAGE, 16, 0, 0);
        break;
    case 12:
        setRno(this, R0_DAMAGE, 17, 0, 0);
        break;
    case 13:
        setRno(this, R0_DAMAGE, 18, 0, 0);
        break;
    case 14:
        setRno(this, R0_DAMAGE, 19, 0, 0);
        break;
    case 15:
        setRno(this, R0_DAMAGE, 20, 0, 0);
        break;
    case 16:
        setRno(this, R0_DAMAGE, 21, 0, 0);
        break;
    case 17:
        setRno(this, R0_DAMAGE, 22, 0, 0);
        break;
    case 18:
        setRno(this, R0_DAMAGE, 23, 0, 0);
        break;
    case 19:
        setRno(this, R0_DAMAGE, 24, 0, 0);
        break;
    case 20:
        setRno(this, R0_DAMAGE, 25, 0, 0);
        break;
    case 9:
        setRno(this, R0_DAMAGE, 26, 0, 0);
        break;
    case 10:
        setRno(this, R0_DAMAGE, 27, 0, 0);
        break;
    case 11:
        setRno(this, R0_DAMAGE, 28, 0, 0);
        break;
    case 21:
        setRno(this, R0_DAMAGE, 29, 0, 0);
        break;
    case 22:
        setRno(this, R0_DAMAGE, 30, 0, 0);
        break;
    case 23:
        setRno(this, R0_DAMAGE, 31, 0, 0);
        break;
    case 24:
        setRno(this, R0_DAMAGE, 32, 0, 0);
        break;
    case 25:
        setRno(this, R0_DAMAGE, 33, 0, 0);
        break;
    case 26:
        setRno(this, R0_DAMAGE, 34, 0, 0);
        break;
    case 27:
        setRno(this, R0_DAMAGE, 35, 0, 0);
        break;
    case 28:
        setRno(this, R0_MOVE, 56, 0, 0);
        break;
    case 29:
        setRno(this, R0_MOVE, 57, 0, 0);
        break;
    case 30:
        setRno(this, R0_MOVE, 58, 0, 0);
        break;
    case 31:
        setRno(this, R0_MOVE, 59, 0, 0);
        break;
    case 32:
        setRno(this, R0_MOVE, 60, 0, 0);
        break;
    case 33:
        setRno(this, R0_MOVE, 61, 0, 0);
        break;
    case 34:
        setRno(this, R0_MOVE, 62, 0, 0);
        break;
    case 35:
        setRno(this, R0_MOVE, 63, 0, 0);
        break;
    case 36:
        setRno(this, R0_MOVE, 64, 0, 0);
        break;
    case 37:
        setRno(this, R0_MOVE, 65, 0, 0);
        break;
    case 38:
        setRno(this, R0_MOVE, 66, 0, 0);
        break;
    case 39:
        setRno(this, R0_MOVE, 67, 0, 0);
        break;
    case 40:
        setRno(this, R0_DAMAGE, 36, 0, 0);
        break;
    case 41:
        setRno(this, R0_DAMAGE, 37, 0, 0);
        break;
    default:
        return;
    }
    clearActionButton();
    m_MutekiTime = 5.0f;
    Snd.SeStop(m_LoopSe);
    m_LoopSe = SND_ID_0;
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_pCatchEm = em;
}

void pl00::setCatchPos(cEm00 *em, const cVec &ofs, int mode, f32 angY) {
    if (em) {
        switch (mode) {
        default:
        case 0:
            m_Rot.y += Turn_dest(*m_pPos, m_Rot.y, *em->m_pPos, PI);
            m_Rot.y = Adjust_theta(m_Rot.y);
            em->m_Rot.y = m_Rot.y + PI;
            em->m_Rot.y = Adjust_theta(em->m_Rot.y);
            m_Rot.y += angY;
            m_Rot.y = Adjust_theta(m_Rot.y);
            break;
        case 1:
            em->m_Rot.y = m_Rot.y + PI;
            em->m_Rot.y = Adjust_theta(em->m_Rot.y);
            break;
        }
        cMatrix mtx;
        cVec pos;
        MtxInitRotY(mtx, em->m_Rot.y);
        pos.x = ofs.x * em->m_Scale.x;
        pos.y = 0.0f;
        pos.z = ofs.z * em->m_Scale.z;
        pos = mtx * pos;
        pos += *em->m_pPos;
        m_pPos->x = pos.x;
        m_pPos->z = pos.z;
        em->field_0x550.x = 0.0f;
        em->field_0x550.y = 0.0f;
        em->field_0x550.z = 0.0f;
        field_0x550.x = 0.0f;
        field_0x550.y = 0.0f;
        field_0x550.z = 0.0f;
    }
}

INCLUDE_ASM(func_00129BA0);

INCLUDE_ASM(func_00129CC8);

INCLUDE_ASM(func_00129EB0__4pl00);

INCLUDE_ASM(func_0012A108);

INCLUDE_ASM(func_0012A2E0);

INCLUDE_ASM(func_0012A3C0);

INCLUDE_ASM(func_0012A578);

INCLUDE_ASM(func_0012A610);

INCLUDE_ASM(func_0012A8D8__4pl00);

void pl00::dropWeapon() {
    if (m_pWeapon) {
        m_pWeapon->setFall();
        m_pWeapon = 0;
    }
}

void pl00::DiscardWeapon() {
    if (m_pWeapon) {
        func_001CF8B0(m_pWeapon);
        m_pWeapon = 0;
    }
}

INCLUDE_ASM(func_0012AC98);

INCLUDE_ASM(func_0012AFE8);

void pl00::damageWeapon(int damage) {
    if (m_pWeapon && m_pWeapon->SetDamage(damage)) {
        m_pWeapon->SetBreak();
        m_pWeapon = 0;
    }
}

INCLUDE_ASM(func_0012B328);

INCLUDE_ASM(func_0012B5C0);

INCLUDE_ASM(func_0012B618);

void pl00::dropThrowObj() {
    if (m_pThrowObj) {
        cVec speed; /* not used */
        speed.x = 0.0f;
        speed.y = 0.1f;
        speed.z = 0.0f;
        m_pThrowObj->SetFall();
        *m_pThrowObj->m_pPos = *m_pPos;
        m_pThrowObj->m_pPos->y += 1.6f;
        m_pThrowObj->m_PosOld = *m_pThrowObj->m_pPos;
        m_pThrowObj = 0;
    }
}

void pl00::DiscardThrowObj() {
    if (m_pThrowObj) {
        cVec speed; /* not used */
        speed.x = 0.0f;
        speed.y = 0.1f;
        speed.z = 0.0f;
        func_001C8D48(m_pThrowObj);
        *m_pThrowObj->m_pPos = *m_pPos;
        m_pThrowObj->m_pPos->y += 1.6f;
        m_pThrowObj->m_PosOld = *m_pThrowObj->m_pPos;
        m_pThrowObj = 0;
    }
}

int pl00::CkSubScreen() {
    if (m_Rno0 != R0_MOVE) {
        return 0;
    }
    switch (m_Rno1) {
    default:
        return 0;
    case 0:
    case 1:
    case 2:
    case 3:
        return 1;
    }
}

INCLUDE_ASM(func_0012BAF0);

INCLUDE_ASM(func_0012BB38__4pl00);

INCLUDE_ASM(Trans_Extra__4pl00);

INCLUDE_ASM(func_0012BC00__4pl00ii);

int pl00::ckAtkActBtnEnable() {
    if (m_pThrowObj) {
        return 0;
    }
    if (m_Hp <= 0) {
        return 0;
    }
    if (func_0010B698()) {
        return 0;
    }
    if (g_EmManage.CkPlCatched()) {
        return 0;
    }
    if (m_PlFlag & 0x100) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM(func_0012BFB8__4pl00);

INCLUDE_ASM(func_0012C000__4pl00i);

void pl00::setEventWait() {
    setRno(this, R0_MOVE, 69, 0, 0);
}

INCLUDE_ASM(addDamage__4pl00i);

INCLUDE_ASM(setVib__4pl00Ui);

void pl00::reset() {
    clearMotionCam(0, 0);
    clearActionButton();
    setRno(this, 0, 0, 0, 0);
    SetMotion(this, DATA(10), DATA(11), 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    if (m_pPaper) {
        func_001CF3A8(m_pPaper);
        m_pPaper->calcParts();
    }
    m_PlFlag &= ~0x10;
    m_PlFlag |= 0x20;
    g_HeatSys.SetHeatMode(0);
    m_pTarget = 0;
}

int pl00::func_0012C4F0() {
    if (m_Rno0 == R0_DAMAGE && m_Rno1 == 6) {
        return 1;
    }
    if (m_Rno0 == R0_DAMAGE && m_Rno1 == 5) {
        return 1;
    }
    return 0;
}

bool pl00::isPl03() {
    bool ret = false;
    if (m_PlFlag & 0x1000) {
        ret = true;
    }
    return ret;
}

INCLUDE_ASM(changePl03__4pl00i);

void pl00::func_0012C708() {
    field_0x5fc = 600;
    SetEffect((eEffDataType)0, (eEffId)0x4E, this, 0, 5, (cObj *)-1);
}

bool pl00::func_0012C748() {
    return field_0x5fc != 0;
}

INCLUDE_ASM(func_0012C758);

INCLUDE_ASM(setSuspend__4pl00b);

INCLUDE_ASM(setPaper__4pl00);

bool pl00::func_0012CA48() {
    bool ret = false;
    if (m_PlFlag & 0x100000) {
        ret = true;
    }
    return ret;
}

INCLUDE_ASM(func_0012CA60);

INCLUDE_ASM(func_0012CAE0);

INCLUDE_ASM(func_0012CC00);

INCLUDE_ASM(func_0012CC70);

void pl00::setJump(f32 angY) {
    field_0x670 = angY;
    setRno(this, R0_MOVE, 51, 0, 0);
}

void pl00::setIgnition(const cVec &pos, f32 angY) {
    field_0x660 = pos;
    field_0x670 = angY;
    setRno(this, R0_MOVE, 52, 0, 0);
}

void pl00::setPyramidIn() {
    setRno(this, R0_MOVE, 54, 0, 0);
}

void pl00::func_0012CDF0(const cVec &pos) {
    field_0x650 = pos;
}

void pl00::lookCliff(const cVec &pos, f32 angY) {
    field_0x660 = pos;
    field_0x670 = angY;
    setRno(this, R0_MOVE, 53, 0, 0);
}

void pl00::setPos(const cVec &pos) {
    *m_pPos = pos;
    m_PosOld = pos;
    m_Mtx.m[3][0] = pos.x;
    m_Mtx.m[3][1] = pos.y;
    m_Mtx.m[3][2] = pos.z;
    if (m_pHair) {
        m_pHair->field_0x2f0 |= 1;
    }
}

bool pl00::func_0012CED8() {
    bool ret = false;
    if (m_PlFlag & 0x1000000) {
        ret = true;
    }
    return ret;
}

bool pl00::func_0012CEF0() {
    if (m_PlFlag & 0x80) {
        return true;
    }
    return false;
}
