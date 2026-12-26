#include <new>
#include "pl00.h"
#include "Sys.h"
#include "cActionButton.h"
#include "cCamManager.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cCollisionUnit.h"
#include "cEm00.h"
#include "cEm3f.h"
#include "cEmManage.h"
#include "cEma2.h"
#include "cHeatSys.h"
#include "cOmThrow.h"
#include "cOmWeapon.h"
#include "cSnd.h"
#include "capVu0.h"
#include "dbObj.h"
#include "include_asm.h"
#include "mesh.h"
#include "motion.h"
#include "pl01.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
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
    &pl00::R1_heatStart, &pl00::R1_heatEnd, &pl00::R1_taunt, &pl00::func_0010D3A8,
    &pl00::func_0010DE70, &pl00::func_0010E230, &pl00::func_0010E5B8, &pl00::func_0010EBF8,
    &pl00::func_0010F4B8, &pl00::func_0010F720, &pl00::func_0010FE18, &pl00::func_0010FF80,
    &pl00::func_001101A8, &pl00::func_00110B20, &pl00::R1_throwObj, &pl00::func_00111010,
    &pl00::func_0010EE80, &pl00::func_0010F1F0, &pl00::func_00111210, &pl00::func_001114B0,
    &pl00::func_00111750, &pl00::func_00111A20, &pl00::func_00111DD8, &pl00::func_001120A8,
    &pl00::func_00112318, &pl00::func_001125A0, &pl00::func_001127F8, &pl00::func_00112A48,
    &pl00::func_00112CB8, &pl00::func_00113228, &pl00::func_001134C8, &pl00::R1_godHeat,
    &pl00::R1_godHeal, &pl00::func_00113CF8, &pl00::R1_godLevel, &pl00::func_00114608,
    &pl00::R1_goto, &pl00::R1_takeWeapon, &pl00::func_00114E28, &pl00::func_00115030,
    &pl00::func_00115310, &pl00::func_001156D8, &pl00::func_001158E8, &pl00::R1_jump,
    &pl00::R1_ignition, &pl00::R1_lookCliff, &pl00::R1_pyramidIn, &pl00::func_001162C0,
    &pl00::func_00116A88, &pl00::func_00117600, &pl00::func_001177F8, &pl00::func_001179C8,
    &pl00::func_00117F78, &pl00::func_00118158, &pl00::func_00118690, &pl00::func_00118B68,
    &pl00::func_001191A0, &pl00::func_00119750, &pl00::func_00119BF0, &pl00::R1_catched39,
    &pl00::func_0011A2C0, &pl00::R1_eventWait, &pl00::R1_changePl03
};

static void (pl00::*R1DamageTable[])() = {
    &pl00::func_0011A8F8, &pl00::func_0011AAA0, &pl00::func_0011AC80, &pl00::R1_damageDown,
    &pl00::R1_damageStandUp, &pl00::func_0011B3E8, &pl00::R1_damageDizzy, &pl00::func_0011B900,
    &pl00::R1_catched00, &pl00::R1_catched01, &pl00::R1_catched02, &pl00::R1_catched03,
    &pl00::R1_catched04, &pl00::R1_catched05, &pl00::R1_catched06, &pl00::R1_catched07,
    &pl00::R1_catched08, &pl00::R1_catched12, &pl00::R1_catched13, &pl00::R1_catched14,
    &pl00::R1_catched15, &pl00::R1_catched16, &pl00::R1_catched17, &pl00::R1_catched18,
    &pl00::R1_catched19, &pl00::R1_catched20, &pl00::R1_catched09, &pl00::R1_catched10,
    &pl00::R1_catched11, &pl00::R1_catched21, &pl00::R1_catched22, &pl00::R1_catched23,
    &pl00::R1_catched24, &pl00::R1_catched25, &pl00::R1_catched26, &pl00::R1_catched27,
    &pl00::R1_catched40, &pl00::R1_catched41
};

static void (pl00::*R1DieTable[])() = {
    &pl00::R1_die, &pl00::R1_dieBlow
};

/* GUESS: the names of this type and of its members; numbers to try out how he walks */
struct PL_MOVE_PARAM {
    f32 m_Rate;        /* 0x00 for field_0x15f0 */
    f32 m_RateSlow;    /* 0x04 the same when field_0x5d8 is 4 */
    f32 field_0x08;    /* 0x08 */
    f32 m_TurnMax0;    /* 0x0C the most that he turns in a frame, by the left stick */
    f32 m_TurnMax;     /* 0x10 */
    f32 m_Rate0;       /* 0x14 for field_0x15f0, by the state */
    f32 m_Rate1;       /* 0x18 */
    f32 m_Rate2;       /* 0x1C */
    f32 m_Rate4;       /* 0x20 */
    f32 m_Rate5;       /* 0x24 */
    f32 field_0x28[5]; /* 0x28 */
};
static const PL_MOVE_PARAM MoveParam = {
    0.88f, 0.7f, 0.0f, 0.10471975803375244f, 0.05026548355817795f, 0.7f, 0.7f, 0.7f, 0.5f, 0.5f, { 1.0f, 6.0f, 0.3f, 2.1f, 0.4f }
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
    m_PlFlag |= PLFLAG_NO_WALL;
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

void pl00::func_0010C930() {
    u32 motion;
    u32 seq;

    if (m_Hp <= 0) {
        m_Hp = 1;
    }
    m_MotionSpeed = 1.5f;
    SetMotionStep(this, 1.5f);
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (field_0x648 >= 11) {
            field_0x648 = 10;
        }
        motion = DATA(24);
        seq = DATA(25);
        if (m_pThrowObj) {
            SetMotion(m_pThrowObj, DATA(221), DATA(228), 10, 0.0f, 0, 0);
            motion = DATA(213);
            seq = DATA(214);
        }
        SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (m_StickOnL) {
            f32 ang = PI - m_StickAngAbsL - PI / 6.0f;
            if (ang < 0.0f) {
                ang = 0.0f;
            }
            ang *= 0.4f;
            if (ang > MoveParam.m_TurnMax) {
                ang = MoveParam.m_TurnMax;
            }
            if (m_StickAngL < 0.0f) {
                ang = -ang;
            }
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (!checkCommand(0)) {
        func_0012BFB8();
    }
}

void pl00::func_0010CB10() {
    u32 motion;
    u32 seq;

    if (m_Hp <= 0) {
        m_Hp = 1;
    }
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        motion = DATA(31);
        seq = DATA(32);
        if (m_pThrowObj) {
            SetMotion(m_pThrowObj, DATA(231), DATA(232), 5, 0.0f, 0, 0);
            motion = DATA(233);
            seq = DATA(234);
        }
        SetMotion(this, motion, seq, 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        field_0x15f0 = MoveParam.m_Rate4;
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        checkCommand(1);
        break;
    }
}

void pl00::func_0010CC58() {
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        SetMotion(this, DATA(136), DATA(158), 3, 0.0f, 0, 0);
        m_WorkI[0] = 16;
        m_Rno2++;
    case 1:
        field_0x15f0 = MoveParam.m_Rate5;
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            turnTarget(PI / 16.0f);
        }
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        break;
    }
    checkCommand(1);
}

INCLUDE_ASM(func_0010CD38__4pl00);

void pl00::func_0010D0E0() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        func_00124540(5);
        Snd.SeStop(m_LoopSe);
        m_LoopSe = SND_ID_0;
        switch (field_0x1614) {
        default:
        case 0:
            motion = DATA(161);
            seq = DATA(162);
            if (irand() & 1) {
                field_0x1614 = 1;
            } else {
                field_0x1614 = 2;
            }
            break;
        case 1:
            motion = DATA(159);
            seq = DATA(160);
            if (irand() & 1) {
                field_0x1614 = 0;
            } else {
                field_0x1614 = 2;
            }
            break;
        case 2:
            motion = DATA(163);
            seq = DATA(164);
            if (irand() & 1) {
                field_0x1614 = 0;
            } else {
                field_0x1614 = 1;
            }
            break;
        }
        Snd.SeCall((eSeBlk)0, 65, *this, 0, 0, 0, 0);
        SetMotion(this, motion, seq, 3, 2.0f, 0, 0);
        m_WorkI[1] = 8;
        m_WorkI[0] = 0;
        m_Rno2++;
    case 1:
        if (m_pTarget) {
            field_0x648 = 20;
        }
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_ComboNo = 0;
        if (m_WorkI[1]) {
            m_WorkI[1]--;
            m_PlFlag |= 0x10000;
            field_0x1603 = 2;
            if (m_WorkI[0] == 0) {
                cVec pos = *m_pPos;
                pos.y += 1.0f;
                if (g_CollisionManager.checkNearCollision((eCollisionLayer)2, pos, 1.5f)) {
                    m_WorkI[0] = 1;
                }
            }
            if (m_WorkI[1] == 0) {
                if (m_WorkI[0] == 1) {
                    m_WorkI[0] = 2;
                    func_00129430();
                }
            }
        }
        break;
    }
    if (checkCommand(1)) {
        if (m_WorkI[0] == 1) {
            m_WorkI[0] = 2;
            func_00129430();
        }
    }
}

INCLUDE_ASM(func_0010D3A8__4pl00);

void pl00::func_0010DE70() {
    u32 motion;
    u32 seq;
    f32 frame;

    keepHp(1);
    if ((isAttackHit(0)) && (m_WorkI[3] >= 3)) {
        m_WorkI[3] = 2;
    }
    switch (m_Rno2) {
    case 0:
        func_00124540(1);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (field_0x648 > 0) {
            field_0x648 = 45;
        }
        switch (m_Rno3) {
        default:
        case 0:
            setAttack1((int)(m_AttackRate * 15.0f), 4, 26, 0, 119);
            setAttack2((int)(m_AttackRate * 15.0f), 4, 26, 0, 119);
            motion = DATA(524);
            seq = DATA(525);
            frame = 2.0f;
            break;
        case 1:
            setAttack1((int)(m_AttackRate * 10.0f), 4, 26, 0, 119);
            setAttack2((int)(m_AttackRate * 10.0f), 4, 26, 0, 119);
            motion = DATA(391);
            seq = DATA(393);
            frame = 5.0f;
            break;
        case 2:
            setAttack1((int)(m_AttackRate * 10.0f), 3, 27, 0, 119);
            setAttack2((int)(m_AttackRate * 10.0f), 3, 27, 0, 119);
            motion = DATA(526);
            seq = DATA(527);
            frame = 2.0f;
            field_0x1603 = 15;
            break;
        }
        SetMotion(this, motion, seq, 3, frame, 0x40, 0);
        m_WorkF[0] = 1.0f;
        m_WorkF[1] = 0.0f;
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        m_WorkI[2] = 1;
        m_WorkI[3] = 999;
        m_WorkVec[0].z = 0.0f;
        m_StateTimer = 10;
        m_Rno2++;
    case 1:
        if (m_StateTimer) {
            m_StateTimer--;
            turnTarget(PI / 8.0f);
        }
        if (m_pTarget) {
            field_0x648 = 20;
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        if (m_pTarget && m_Rno3) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.9599999f) {
                field_0x330.x = 0.0f;
                field_0x330.z = 0.0f;
            }
        }
        if (field_0x3ac & 0x200) {
            field_0x330.z *= 1.5f;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_WorkI[3] > 0) {
        m_WorkI[3]--;
        moveAttack();
    }
    if (checkCommand(1)) {
        clearMotionCam(1, 0);
    }
}

void pl00::func_0010E230() {
    m_PlFlag |= 0x40000;
    keepHp(1);
    switch (m_Rno2) {
    case 0:
        m_WorkVec[0].z = 0.0f;
        if (m_pTarget) {
            f32 dist = capVu0MagnitudeXZ(*m_pPos, *m_pTarget->getLockOnPos()) - 1.2f;
            f32 max = 0.5f;
            if (m_ComboCnt == 0 && m_StickOnL) {
                max = 1.0f;
            }
            if (dist > max) {
                dist = max;
            }
            if (dist > 0.0f) {
                m_WorkVec[0].z = dist * 0.2f;
            }
            if (m_pTarget) {
                if (isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                    CoreSave.addGameLevelPoint(20);
                }
            }
        }
        func_00124540(0);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (field_0x648 > 0) {
            field_0x648 = 45;
        }
        setAttack1((int)(m_AttackRate * 8.0f), 2, 24, 0, 10);
        setAttack2((int)(m_AttackRate * 8.0f), 2, 24, 0, 10);
        SetMotion(this, DATA(107), DATA(109), 3, 0.0f, 0, 0);
        m_WorkF[0] = 1.0f;
        m_WorkF[1] = 0.0f;
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        m_WorkI[2] = 1;
        m_WorkVec[0].z = 0.0f;
        m_StateTimer = 50;
        field_0x1603 = 2;
        m_Rno2++;
    case 1:
        if (m_StateTimer) {
            m_StateTimer--;
            turnTarget(PI / 16.0f);
        }
        if (!(field_0x3ac & SEQ_NEXT)) {
            field_0x1603 = 2;
        }
        if (m_pTarget) {
            field_0x648 = 20;
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                field_0x330.x = 0.0f;
                field_0x330.z = 0.0f;
            }
        }
        field_0x330.z += m_WorkVec[0].z;
        m_WorkVec[0].z *= 0.9f;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (checkCommand(1)) {
        clearMotionCam(1, 0);
    }
}

void pl00::func_0010E5B8() {
    keepHp(1);
    switch (m_Rno2) {
    case 0:
        func_00124540(0);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (field_0x648 > 0) {
            field_0x648 = 45;
        }
        if (m_pTarget) {
            if (isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                CoreSave.addGameLevelPoint(20);
            }
        }
        setAttack1((int)(m_AttackRate * 10.0f), 8, 19, 0, 10);
        setAttack2((int)(m_AttackRate * 10.0f), 8, 19, 0, 10);
        SetMotion(this, DATA(99), DATA(101), 5, 0.0f, 0, 0);
        m_WorkF[0] = 1.0f;
        m_WorkF[1] = 0.0f;
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        m_WorkI[2] = 1;
        m_WorkVec[0].z = 0.0f;
        if (m_pTarget) {
            f32 dist = capVu0MagnitudeXZ(*m_pPos, *m_pTarget->getLockOnPos()) - 1.2f;
            if (m_ComboCnt == 0 && m_StickOnL) {
                if (dist > 1.0f) {
                    dist = 1.0f;
                }
            } else {
                if (dist > 0.5f) {
                    dist = 0.5f;
                }
            }
            if (dist > 0.0f) {
                m_WorkVec[0].z = dist * 0.15f;
            }
        }
        field_0x5f0 = 10;
        m_StateTimer = 50;
        m_Rno2++;
    case 1:
        if (m_StateTimer) {
            m_StateTimer--;
            turnTarget(PI / 16.0f);
        }
        if (m_pTarget) {
            field_0x648 = 20;
        }
        m_MotionSpeed = 1.0f;
        field_0x5dc = 1.0f;
        if ((field_0x3ac & 0x80) && m_WorkI[0] && (m_WorkF[1] <= 0.0f)) {
            m_WorkF[1] = 1.0f;
        }
        if (m_WorkF[1] > 0.0f && m_WorkI[0]) {
            if (m_WorkI[1] == 0) {
                m_WorkI[1] = 1;
                SetMotionEffect(this, eEffDataType_0, (eEffId)0x31, 2, (eEspEraseMode)2, 0);
            }
            if (Sys.m_Pad[0].m_On & 0xD0) {
                m_MotionSpeed = 0.025f;
                field_0x5dc = 0.025f;
                m_WorkF[1] -= 0.025f;
                SetMotionStep(this, 0.025f);
                m_WorkF[0] += 0.05f;
                if (m_WorkF[1] <= 0.0f) {
                    m_WorkF[0] += 1.0f;
                }
                if (m_WorkF[0] >= 1.1f && m_WorkI[2]) {
                    m_WorkI[2] = 0;
                    m_LoopSe = (eSndId)Snd.SeCall((eSeBlk)0, 283, *this, 0, 0, 0, 0);
                }
            } else {
                m_WorkF[1] = 0.0f;
                m_WorkI[0] = 0;
            }
            if (m_WorkF[1] <= 0.0f) {
                m_WorkI[0] = 0;
            }
        } else {
            if (field_0x3ac & SEQ_ATTACK) {
                KillEffect(Getplayer(), 2, (eEspEraseMode)2);
            }
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                if (m_WorkF[0] >= 2.5f) {
                    KillEffect(Getplayer(), 2, (eEspEraseMode)2);
                    SetEffect(eEffDataType_0, (eEffId)0x32, this, 0, -1, (cObj *)-1);
                }
                Snd.SeStop(m_LoopSe);
                m_LoopSe = SND_ID_0;
            }
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                field_0x330.x = 0.0f;
                field_0x330.z = 0.0f;
            }
        }
        field_0x330.z += m_WorkVec[0].z;
        m_WorkVec[0].z *= 0.9f;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    m_DamageRate = m_WorkF[0];
    if (m_DamageRate > 2.5f) {
        setAttack1(16, 8, 20, 0, 10);
        setAttack2(16, 8, 20, 0, 10);
    }
    moveAttack();
    if (field_0x3ac & SEQ_NEXT) {
        if (field_0x5f0) {
            field_0x5f0--;
            m_PlFlag |= 0x20000;
        } else {
            m_ComboCnt = 0;
            m_ComboNo = 0;
        }
    }
    if (checkCommand(1)) {
        clearMotionCam(1, 0);
    }
}

void pl00::func_0010EBF8() {
    keepHp(1);
    switch (m_Rno2) {
    case 0:
        func_00124540(0);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (field_0x648 > 0) {
            field_0x648 = 45;
        }
        if (m_pTarget) {
            if (isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                CoreSave.addGameLevelPoint(20);
            }
        }
        setAttack1((int)(m_AttackRate * 10.0f), 11, 10, 0, 10);
        setAttack2((int)(m_AttackRate * 10.0f), 11, 10, 0, 10);
        SetMotion(this, DATA(64), DATA(66), 5, 0.0f, 0, 0);
        m_WorkF[0] = 1.0f;
        m_WorkF[1] = 0.0f;
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        m_WorkI[2] = 1;
        m_WorkVec[0].z = 0.0f;
        m_StateTimer = 50;
        m_Rno2++;
    case 1:
        if (m_StateTimer) {
            m_StateTimer--;
            turnTarget(PI / 16.0f);
        }
        if (m_pTarget) {
            field_0x648 = 20;
        }
        if (moveMotion(this)) {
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
    if (checkCommand(1)) {
        clearMotionCam(1, 0);
    }
}

void pl00::func_0010EE80() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        setGodHandEffect();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        func_00124540(1);
        if (m_Rno3) {
            if (Sys.m_Language != cSys::LANGUAGE_JP) {
                setAttack1(230, 13, 29, 0, 291);
                setAttack2(230, 13, 29, 0, 291);
            } else {
                setAttack1(200, 13, 29, 0, 291);
                setAttack2(200, 13, 29, 0, 291);
            }
            motion = DATA(53);
            seq = DATA(55);
        } else {
            if (Sys.m_Language != cSys::LANGUAGE_JP) {
                setAttack1(100, 13, 29, 0, 291);
                setAttack2(100, 13, 29, 0, 291);
            } else {
                setAttack1(80, 13, 29, 0, 291);
                setAttack2(80, 13, 29, 0, 291);
            }
            motion = DATA(53);
            seq = DATA(54);
        }
        m_IsAttackStart = 1;
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        turnTarget(PI / 24.0f);
        if (moveMotion(this)) {
            endGodHandEffect();
            setRno(this, 0, 0, 0, 0);
            clearMotionCam(1, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    moveAttack();
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        stopAttackSe();
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::func_0010F1F0() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    switch (m_Rno2) {
    case 0:
        setGodHandEffect();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        if (m_Rno3) {
            setAttack1(400, 14, 28, 0, 291);
            setAttack2(400, 14, 28, 0, 291);
            CoreSave.useGodItem();
            CoreSave.useGodItem();
            motion = DATA(50);
            seq = DATA(52);
        } else {
            setAttack1(90, 14, 28, 0, 291);
            setAttack2(90, 14, 28, 0, 291);
            CoreSave.useGodItem();
            motion = DATA(50);
            seq = DATA(51);
        }
        m_IsAttackStart = 1;
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        turnTarget(PI / 24.0f);
        if (moveMotion(this)) {
            endGodHandEffect();
            setRno(this, 0, 0, 0, 0);
            clearMotionCam(1, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    moveAttack();
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        stopAttackSe();
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::func_0010F4B8() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        func_00124540(0);
        if (m_pTarget) {
            if (isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                CoreSave.addGameLevelPoint(20);
            }
        }
        if (m_Rno3) {
            setAttack1((int)(m_AttackRate * 20.0f), 25, 11, 0, 291);
            setAttack2((int)(m_AttackRate * 20.0f), 25, 11, 0, 291);
            m_IsAttackStart = 0;
            motion = DATA(114);
            seq = DATA(115);
        } else {
            setAttack1((int)(m_AttackRate * 20.0f), 24, 29, 0, 291);
            setAttack2((int)(m_AttackRate * 20.0f), 24, 29, 0, 291);
            m_IsAttackStart = 0;
            motion = DATA(105);
            seq = DATA(106);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_MutekiTime = 15.0f;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (m_pTarget) {
            field_0x648 = 20;
        }
        if (moveMotion(this)) {
            if (m_Rno3 == 0) {
                clearTarget();
            }
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (checkCommand(1)) {
        if (m_Rno3 == 0) {
            clearTarget();
        }
        clearMotionCam(1, 0);
    }
}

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
    if ((field_0x3ac & SEQ_ATTACK) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        func_00129EB0();
    }
    checkCommand(1);
}

INCLUDE_ASM(func_0010FF80__4pl00);

INCLUDE_ASM(func_001101A8__4pl00);

INCLUDE_ASM(func_00110B20__4pl00);

void pl00::R1_throwObj() {
    m_PlFlag |= 0x100000;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        func_00124540(4);
        if (m_pThrowObj) {
            SetMotion(m_pThrowObj, DATA(223), DATA(230), 3, 0.0f, 0, 0);
        }
        SetMotion(this, DATA(217), DATA(218), 3, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        if (m_pTarget) {
            field_0x648 = 20;
        }
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            clearTarget();
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_ATTACK1) {
        throwObj();
    }
    if (checkCommand(1)) {
        clearTarget();
    }
}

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
        CoreSave.addGameLevelPoint(100);
        m_MutekiTime = 15.0f;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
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
    if (checkCommand(1)) {
        clearMotionCam(1, 0);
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

void pl00::func_00111A20() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (m_Rno3) {
            if (Sys.m_Language != cSys::LANGUAGE_JP) {
                setAttack1(100, 21, 33, 0, 291);
                setAttack2(50, 21, 33, 0, 291);
            } else {
                setAttack1(60, 21, 33, 0, 291);
                setAttack2(60, 21, 33, 0, 291);
            }
            motion = DATA(131);
            seq = DATA(133);
        } else {
            setAttack1(35, 21, 33, 0, 291);
            setAttack2(35, 21, 33, 0, 291);
            motion = DATA(131);
            seq = DATA(132);
        }
        m_IsAttackStart = 1;
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        setGodHandEffect();
        g_EmManage.SetSpeedRate(0.1f);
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
        if (field_0x3ac & 0x100) {
            if (m_pTarget) {
                if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                    field_0x330.x = 0.0f;
                    field_0x330.z = 0.0f;
                }
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.05f);
    }
    if (field_0x3ac & SEQ_ATTACK) {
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
    if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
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
    if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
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
    if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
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

void pl00::func_00112A48() {
    u32 motion;
    u32 seq;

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
        if (m_Rno3) {
            motion = DATA(276);
            seq = DATA(278);
        } else {
            motion = DATA(276);
            seq = DATA(277);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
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
    if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        if (m_Rno3) {
            func_0012BC00(0x2D, 0);
            func_0012BC00(0x2D, 1);
            func_0012BC00(0x2D, 2);
        } else {
            func_0012BC00(0x2C, 0);
        }
    }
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

void pl00::func_00112CB8() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        switch (m_Rno3) {
        default:
        case 0:
            CoreSave.useGodItem();
            CoreSave.useGodItem();
            break;
        case 1:
            CoreSave.useGodItem();
            break;
        case 2:
            CoreSave.useGodItem();
            break;
        case 3:
            CoreSave.useGodItem();
            break;
        case 4:
            CoreSave.useGodItem();
            break;
        case 5:
            CoreSave.useGodItem();
            break;
        }
    }
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        switch (m_Rno3) {
        default:
        case 0:
            SetMotion(this, DATA(197), DATA(199), 3, 0.0f, 0, 0);
            setAttack1(225, 10, 35, 0, 291);
            setAttack2(225, 13, 29, 0, 291);
            break;
        case 1:
            SetMotion(this, DATA(508), DATA(509), 3, 0.0f, 0, 0);
            setAttack1(45, 10, 35, 0, 291);
            setAttack2(45, 13, 29, 0, 291);
            break;
        case 2:
            SetMotion(this, DATA(510), DATA(511), 3, 0.0f, 0, 0);
            setAttack1(60, 10, 35, 0, 291);
            setAttack2(100, 13, 29, 0, 291);
            break;
        case 3:
            SetMotion(this, DATA(518), DATA(519), 3, 0.0f, 0, 0);
            if (Sys.m_Language != cSys::LANGUAGE_JP) {
                setAttack1(45, 10, 36, 0, 291);
                setAttack2(50, 13, 29, 0, 291);
            } else {
                setAttack1(50, 10, 36, 0, 291);
                setAttack2(70, 13, 29, 0, 291);
            }
            break;
        case 4:
            SetMotion(this, DATA(520), DATA(521), 3, 0.0f, 0, 0);
            setAttack1(40, 10, 35, 0, 291);
            setAttack2(80, 13, 29, 0, 291);
            break;
        case 5:
            clearTarget();
            SetMotion(this, DATA(522), DATA(523), 3, 0.0f, 0, 0);
            setAttack1(160, 14, 39, 0, 291);
            setAttack2(160, 14, 39, 0, 291);
            break;
        }
        m_IsAttackStart = 1;
        setGodHandEffect();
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
            f32 dist = capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos());
            if (dist < 1.21f) {
                field_0x330.x = 0.0f;
                field_0x330.z = 0.0f;
            }
            if (dist < 9.0f) {
                turnTarget(PI / 16.0f);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (field_0x3ac & 0x100) {
        if (m_Rno3 == 4) {
            g_EmManage.SetSpeedRate(0.02f);
        } else {
            g_EmManage.SetSpeedRate(0.05f);
        }
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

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

void pl00::func_001134C8() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    if (m_Rno2 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(80, 6, 40, 0, 291);
        setAttack2(80, 6, 40, 0, 291);
        m_IsAttackStart = 1;
        setGodHandEffect();
        SetMotion(this, DATA(554), DATA(555), 3, 0.0f, 0, 0);
        g_EmManage.SetSpeedRate(0.1f);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        if (field_0x3ac & 0x200) {
            if (m_pTarget) {
                cGameObj *pObj = m_pTarget;
                if (!strcmp("cEm3f", pObj->m_pClassName)) {
                    pObj = ((cEm3f *)m_pTarget)->getParent();
                }
                setRno(pObj, 1, 6, 0, 0);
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

void pl00::R1_godHeat() {
    u32 motion;
    u32 seq;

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
        setGodHandEffect();
        setAttack1(5, 23, 42, 0, 10);
        setAttack2(5, 23, 42, 0, 10);
        m_IsAttackStart = 1;
        if (m_Rno3) {
            CoreSave.useGodItem();
            CoreSave.useGodItem();
            motion = DATA(28);
            seq = DATA(30);
        } else {
            CoreSave.useGodItem();
            motion = DATA(28);
            seq = DATA(29);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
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
    if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        if (m_Rno3) {
            g_HeatSys.AddHeatGage(80.0f, 1);
        } else {
            g_HeatSys.AddHeatGage(30.0f, 1);
        }
    }
    moveAttack();
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
        return;
    }
    g_EmManage.SetSpeedRate(0.1f);
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::R1_godHeal() {
    u32 motion;
    u32 seq;
    int heal;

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
        setGodHandEffect();
        setAttack1(5, 23, 42, 0, 10);
        setAttack2(5, 23, 42, 0, 10);
        m_IsAttackStart = 1;
        field_0x3ac |= 1;
        moveAttack();
        if (m_Rno3) {
            motion = DATA(165);
            seq = DATA(167);
        } else {
            motion = DATA(165);
            seq = DATA(166);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        if (m_Rno3) {
            heal = m_HpMax;
            CoreSave.useGodItem();
            CoreSave.useGodItem();
            CoreSave.useGodItem();
        } else {
            heal = (m_HpMax * 0.3f);
            CoreSave.useGodItem();
            CoreSave.useGodItem();
        }
        m_Hp += heal;
        if (m_Hp > m_HpMax) {
            m_Hp = m_HpMax;
        }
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
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
        return;
    }
    g_EmManage.SetSpeedRate(0.1f);
    field_0x3ac |= 0x800;
    field_0x674 = 0.05f;
}

void pl00::func_00113CF8() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= 0x200;
    switch (m_Rno2) {
    case 0:
        setOmBF();
        clearMotionCam(0, 0);
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        SetMotion(this, DATA(136), DATA(137), 3, 21.0f, 0, 0);
        m_WorkI[0] = 13;
        m_Rno2++;
    case 1:
        moveMotion(this);
        if (m_WorkI[0]) {
            m_WorkI[0]--;
        } else {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        g_EmManage.SetSpeedRate(0.1f);
        return;
    case 2:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        SetMotion(this, DATA(224), DATA(225), 0, 0.0f, 0, 0);
        m_Hp -= 10;
        if (m_Hp <= 1) {
            m_Hp = 1;
        }
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (checkCommand(1)) {
            clearMotionCam(0, 0);
        }
        break;
    }
}

void pl00::R1_godLevel() {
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
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
    }
}

void pl00::R1_heatStart() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 15.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        motion = DATA(4);
        seq = DATA(5);
        setAttack1(5, 23, 42, 0, 10);
        setAttack2(5, 23, 42, 0, 10);
        m_IsAttackStart = 1;
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        dropThrowObj();
        dropWeapon();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_ATTACK1) && (g_HeatSys.m_HeatMode == 0)) {
        g_HeatSys.SetHeatMode(1);
        m_PlFlag = (m_PlFlag | PLFLAG_HEAT) & ~PLFLAG_HEAT_END;
        dropWeapon();
        dropThrowObj();
    }
    moveAttack();
    if (!checkCommand(1)) {
        field_0x3ac |= 0x800;
        field_0x674 = 0.05f;
    }
}

void pl00::R1_heatEnd() {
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
            m_PlFlag = (m_PlFlag & ~PLFLAG_HEAT) | PLFLAG_HEAT_END;
        }
        field_0x3ac |= 0x800;
        field_0x674 = 0.05f;
    }
}

void pl00::R1_taunt() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (irand() & 1) {
            motion = DATA(140);
            seq = DATA(141);
        } else {
            motion = DATA(552);
            seq = DATA(553);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_StateTimer = 1;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_StateTimer) {
            m_StateTimer = 0;
            if (g_EmManage.SetEmAnger(*m_pPos, m_Rot.y, 15.0f, PI / 6.0f)) {
                if (CoreSave.getGameLevel() != 5) {
                    g_HeatSys.AddHeatGage(12.0f, 0);
                    CoreSave.addGameLevelPoint(250);
                } else {
                    g_HeatSys.AddHeatGage(6.0f, 0);
                }
            }
        }
        break;
    }
    checkCommand(1);
}

void pl00::func_00114608() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0: {
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        func_00124540(3);
        if (m_pTarget) {
            setPartsCam();
        }
        bool isFar = false;
        if (m_pTarget && capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) > 64.0f) {
            isFar = true;
        }
        if (isFar) {
            motion = DATA(138);
            seq = DATA(139);
        } else {
            motion = DATA(136);
            seq = DATA(137);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_WorkI[0] = 102;
        m_WorkI[1] = 1;
        m_WorkI[2] = 0;
        m_WorkI[3] = 1;
        m_StateTimer = 5;
        m_Rno2++;
        m_pActionButton = 0;
        m_AttackSe = SND_ID_0;
    }
    case 1:
        turnTarget(PI / 16.0f);
        if (m_pTarget) {
            field_0x648 = 20;
            setGodReelEffect();
            m_PlFlag |= 0x800000;
        }
        if (field_0x3ac & 0x100) {
            if (m_WorkI[1]) {
                if (m_pActionButton == 0) {
                    m_pActionButton = moveGodReel();
                }
                if (m_WorkI[0]) {
                    m_WorkI[0]--;
                    if (m_AttackSe == 0) {
                        m_AttackSe = (eSndId)Snd.SeCall((eSeBlk)0, 4, *this, 0, 0, 0, 0);
                    }
                    g_EmManage.SetSpeedRate(0.03f);
                    m_MotionSpeed = 0.03f;
                    SetMotionStep(this, 0.03f);
                    Snd.m_SuspendFlag2 |= cSnd::SUSPEND_START;
                    Snd.m_SuspendFlag |= cSnd::SUSPEND_START;
                    if (m_WorkI[3]) {
                        m_WorkI[3] = 0;
                        if (m_PlFlag & 0x20) {
                            switch (CoreSave.getCostumeNo()) {
                            default:
                            case 0:
                            case 2:
                            case 4:
                            case 6:
                                SetEffect(eEffDataType_0, (eEffId)14, this, 0, -1, (cObj *)-1);
                                break;
                            case 1:
                            case 3:
                            case 5:
                            case 7:
                                break;
                            }
                        }
                    }
                }
            }
            if (field_0x3ac & 0x100) {
                if (m_StateTimer) {
                    m_StateTimer--;
                } else if (m_PushAction && (m_WorkI[2] == 0)) {
                    m_PushAction = 0;
                    m_PushSquare = 0;
                    m_PushTriangle = 0;
                    m_PushCross = 0;
                    m_WorkI[2] = 1;
                    clearActionButton();
                    clearMotionCam(1, 0);
                    m_Rno2 = 2;
                }
            }
        }
        if ((m_WorkI[0] == 0) && (m_WorkI[2] == 0)) {
            okActionButton();
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            clearActionButton();
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & 0x100) {
            field_0x3ac |= 0x800;
            field_0x674 = 0.05f;
        }
        break;
    case 2:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        SetMotion(this, DATA(136), DATA(137), 10, 21.0f, 0, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            clearActionButton();
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (field_0x3ac & SEQ_NEXT) {
        m_PlFlag |= 0x400000;
    }
    if (checkCommand(1)) {
        clearActionButton();
        clearMotionCam(1, 0);
    }
}

void pl00::R1_goto() {
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        SetMotion(this, DATA(18), DATA(19), 3, 0.0f, 0, 0);
        SetTgtTurn(field_0x580, PI);
        m_WorkI[1] = 0;
        m_WorkVec[1].x = 99999.9f;
        m_WorkVec[1].y = 99999.9f;
        m_WorkVec[1].z = 99999.9f;
        m_Rno2++;
    case 1: {
        field_0x434 |= 8;
        moveMotion(this);
        if (capVu0MagnitudeSqXZ(m_WorkVec[1], m_PosOld) < (m_WorkVec[0].z * 0.5f) * (m_WorkVec[0].z * 0.5f)) {
            m_WorkI[1]++;
            if (m_WorkI[1] >= 2) {
                setRno(this, 0, 0, 0, 0);
            }
        } else {
            m_WorkI[1] = 0;
        }
        m_WorkVec[1] = m_PosOld;
        f32 dist = capVu0MagnitudeSqXZ(*m_pPos, field_0x580);
        if (dist < 4.0f) {
            setRno(this, 0, 0, 0, 0);
        }
        field_0x330.x = 0.0f;
        field_0x330.y = 0.0f;
        field_0x330.z = dist > 6.25f ? 2.0f : 1.0f;
        field_0x330.z = 2.0f;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    }
}

void pl00::R1_takeWeapon() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        clearActionButton();
        clearMotionCam(0, 0);
        motion = DATA(246);
        seq = DATA(247);
        Snd.SeCall((eSeBlk)0, 41, *this, 0, 0, 0, 0);
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_ATTACK1) && (m_pWeapon == 0)) {
        takeWeapon();
    }
    checkCommand(1);
}

INCLUDE_ASM(func_00114E28__4pl00);

INCLUDE_ASM(func_00115030__4pl00);

INCLUDE_ASM(func_00115310__4pl00);

void pl00::func_001156D8() {
    m_MutekiTime = 5.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        m_Rot.y = field_0x670;
        SetMotion(this, DATA(305), DATA(306), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        m_PlFlag |= PLFLAG_NO_GROUND;
        g_CollSolidManage.SetActive(this, 0);
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    case 2:
        *m_pPos = field_0x660;
        m_PosOld = *m_pPos;
        m_Rot.y = field_0x670;
        SetMotion(this, DATA(309), DATA(310), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

INCLUDE_ASM(func_001158E8__4pl00);

INCLUDE_ASM(R1_jump__4pl00);

void pl00::R1_ignition() {
    m_MutekiTime = 5.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        m_pPos->x = field_0x660.x;
        m_pPos->z = field_0x660.z;
        m_PosOld = *m_pPos;
        m_Rot.y = field_0x670;
        SetMotion(this, DATA(558), DATA(559), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::R1_lookCliff() {
    m_MutekiTime = 5.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        m_pPos->x = field_0x660.x;
        m_pPos->z = field_0x660.z;
        m_PosOld = *m_pPos;
        m_Rot.y = field_0x670;
        SetMotion(this, DATA(597), DATA(598), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::R1_pyramidIn() {
    m_MutekiTime = 5.0f;
    m_PlFlag |= PLFLAG_NO_WALL | PLFLAG_NO_GROUND;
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

void pl00::func_00117600() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(((1.0f / em->m_Scale.x) * -0.5842f), 0.0f, (1.0f / em->m_Scale.z) * 0.1376f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x38, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        field_0x56e = 30;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::func_001177F8() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.3293f, 0.0f, 1.6646f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x39, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::func_001179C8() {
    int wait;
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.1818f, 0.0f, 1.1786f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x3A, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(em, cVec(-0.2336f, 0.0f, 1.2152f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x3B, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            switch (m_WorkI[1]) {
            default:
                wait = 999;
                break;
            case 0:
                wait = 999;
                break;
            case 1:
                wait = 6;
                break;
            case 2:
                wait = 5;
                break;
            case 3:
                wait = 4;
                break;
            case 4:
                wait = 3;
                break;
            case 5:
                wait = 2;
                break;
            }
            if (m_WorkI[0] < wait) {
                m_WorkI[1]++;
            }
            if (m_WorkI[0] > wait) {
                m_WorkI[1]--;
            }
            if (m_WorkI[1] < 0) {
                m_WorkI[1] = 0;
            }
            if (m_WorkI[1] >= 5) {
                m_WorkI[1] = 4;
            }
            m_WorkI[0] = 0;
            m_WorkI[2] = 10;
        } else {
            if (m_WorkI[2] <= 0) {
                m_WorkI[2] = 5;
                m_WorkI[1]--;
                if (m_WorkI[1] < 0) {
                    m_WorkI[1] = 0;
                }
            }
        }
        switch (m_WorkI[1]) {
        default:
        case 0:
            m_MotionSpeed = 0.7f;
            break;
        case 1:
            m_MotionSpeed = 1.0f;
            break;
        case 2:
            m_MotionSpeed = 1.3f;
            break;
        case 3:
            m_MotionSpeed = 1.6f;
            break;
        case 4:
            m_MotionSpeed = 2.0f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        setPartsCam();
        if (moveMotion(this) && m_StateTimer <= 0) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        setCatchPos(em, cVec(-0.2542f, 0.0f, 1.1687f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x3C, 0.0f, 0.0f);
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_ATTACK1) && m_SeTimer) {
        cParts *pParts = getParts(23);
        if (pParts) {
            SetEffectPos(eEffDataType_0, (eEffId)0x4F, 0, *pParts->m_pPos, 1.0f, -1);
        }
        m_SeTimer = 0;
    } else {
        m_SeTimer = 1;
    }
}

void pl00::func_00117F78() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.5191f, 0.0f, 0.0427f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x3D, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        field_0x56e = 30;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::func_00118158() {
    int wait;
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(0.3382f, 0.0f, -0.3403f), 0, PI);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x3E, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x3F, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            switch (m_WorkI[1]) {
            default:
                wait = 999;
                break;
            case 0:
                wait = 999;
                break;
            case 1:
                wait = 6;
                break;
            case 2:
                wait = 5;
                break;
            case 3:
                wait = 4;
                break;
            case 4:
                wait = 3;
                break;
            case 5:
                wait = 2;
                break;
            }
            if (m_WorkI[0] < wait) {
                m_WorkI[1]++;
            }
            if (m_WorkI[0] > wait) {
                m_WorkI[1]--;
            }
            if (m_WorkI[1] < 0) {
                m_WorkI[1] = 0;
            }
            if (m_WorkI[1] >= 5) {
                m_WorkI[1] = 4;
            }
            m_WorkI[0] = 0;
            m_WorkI[2] = 10;
        } else {
            if (m_WorkI[2] <= 0) {
                m_WorkI[2] = 5;
                m_WorkI[1]--;
                if (m_WorkI[1] < 0) {
                    m_WorkI[1] = 0;
                }
            }
        }
        switch (m_WorkI[1]) {
        default:
        case 0:
            m_MotionSpeed = 0.7f;
            break;
        case 1:
            m_MotionSpeed = 1.0f;
            break;
        case 2:
            m_MotionSpeed = 1.4f;
            break;
        case 3:
            m_MotionSpeed = 1.8f;
            break;
        case 4:
            m_MotionSpeed = 2.2f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        setPartsCam();
        if (moveMotion(this) && m_StateTimer <= 0) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x41, 0.0f, 0.0f);
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x40, 0.0f, 0.0f);
        field_0x56e = 15;
        m_Rno2++;
    case 7:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::func_00118690() {
    int wait;
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(0.303f, 0.0f, 0.5846f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x42, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x43, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            switch (m_WorkI[1]) {
            default:
                wait = 999;
                break;
            case 0:
                wait = 999;
                break;
            case 1:
                wait = 6;
                break;
            case 2:
                wait = 5;
                break;
            case 3:
                wait = 4;
                break;
            case 4:
                wait = 3;
                break;
            case 5:
                wait = 2;
                break;
            }
            if (m_WorkI[0] < wait) {
                m_WorkI[1]++;
            }
            if (m_WorkI[0] > wait) {
                m_WorkI[1]--;
            }
            if (m_WorkI[1] < 0) {
                m_WorkI[1] = 0;
            }
            if (m_WorkI[1] >= 5) {
                m_WorkI[1] = 4;
            }
            m_WorkI[0] = 0;
            m_WorkI[2] = 10;
        } else {
            if (m_WorkI[2] <= 0) {
                m_WorkI[2] = 5;
                m_WorkI[1]--;
                if (m_WorkI[1] < 0) {
                    m_WorkI[1] = 0;
                }
            }
        }
        switch (m_WorkI[1]) {
        default:
        case 0:
            m_MotionSpeed = 1.0f;
            break;
        case 1:
            m_MotionSpeed = 1.5f;
            break;
        case 2:
            m_MotionSpeed = 2.0f;
            break;
        case 3:
            m_MotionSpeed = 2.5f;
            break;
        case 4:
            m_MotionSpeed = 3.0f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        setPartsCam();
        if (moveMotion(this) && m_StateTimer <= 0) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x44, 0.0f, 0.0f);
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_ATTACK1) && m_SeTimer) {
        cParts *pParts = getParts(10);
        if (pParts) {
            SetEffectPos(eEffDataType_0, (eEffId)0x4F, 0, *pParts->m_pPos, 1.0f, -1);
        }
        m_SeTimer = 0;
    } else {
        m_SeTimer = 1;
    }
}

void pl00::func_00118B68() {
    int wait;
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(0.005f, 0.0f, 1.5413f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x45, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(em, cVec(-0.051f, 0.0f, 0.1946f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x46, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            switch (m_WorkI[1]) {
            default:
                wait = 999;
                break;
            case 0:
                wait = 999;
                break;
            case 1:
                wait = 6;
                break;
            case 2:
                wait = 5;
                break;
            case 3:
                wait = 4;
                break;
            case 4:
                wait = 3;
                break;
            case 5:
                wait = 2;
                break;
            }
            if (m_WorkI[0] < wait) {
                m_WorkI[1]++;
            }
            if (m_WorkI[0] > wait) {
                m_WorkI[1]--;
            }
            if (m_WorkI[1] < 0) {
                m_WorkI[1] = 0;
            }
            if (m_WorkI[1] >= 5) {
                m_WorkI[1] = 4;
            }
            m_WorkI[0] = 0;
            m_WorkI[2] = 10;
        } else {
            if (m_WorkI[2] <= 0) {
                m_WorkI[2] = 5;
                m_WorkI[1]--;
                if (m_WorkI[1] < 0) {
                    m_WorkI[1] = 0;
                }
            }
        }
        switch (m_WorkI[1]) {
        default:
        case 0:
            m_MotionSpeed = 0.7f;
            break;
        case 1:
            m_MotionSpeed = 1.0f;
            break;
        case 2:
            m_MotionSpeed = 1.3f;
            break;
        case 3:
            m_MotionSpeed = 1.6f;
            break;
        case 4:
            m_MotionSpeed = 2.0f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        setPartsCam();
        if (moveMotion(this) && m_StateTimer <= 0) {
            m_Rno2 = 4;
            if (em && em->m_Hp <= 30) {
                m_Rno2 = 6;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        setCatchPos(em, cVec(-0.051f, 0.0f, 0.2174f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x47, 0.0f, 0.0f);
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        setCatchPos(em, cVec(-0.051f, 0.0f, 0.2174f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x48, 0.0f, 0.0f);
        field_0x56e = 15;
        m_Rno2++;
    case 7:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

INCLUDE_ASM(func_001191A0__4pl00);

void pl00::func_00119750() {
    int wait;
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(0.0085f, 0.0f, 3.0808f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x4C, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x4D, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (em) {
            *m_pPos += em->field_0x550;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            switch (m_WorkI[1]) {
            default:
                wait = 999;
                break;
            case 0:
                wait = 999;
                break;
            case 1:
                wait = 6;
                break;
            case 2:
                wait = 5;
                break;
            case 3:
                wait = 4;
                break;
            case 4:
                wait = 3;
                break;
            case 5:
                wait = 2;
                break;
            }
            if (m_WorkI[0] < wait) {
                m_WorkI[1]++;
            }
            if (m_WorkI[0] > wait) {
                m_WorkI[1]--;
            }
            if (m_WorkI[1] < 0) {
                m_WorkI[1] = 0;
            }
            if (m_WorkI[1] >= 5) {
                m_WorkI[1] = 4;
            }
            m_WorkI[0] = 0;
            m_WorkI[2] = 10;
        } else {
            if (m_WorkI[2] <= 0) {
                m_WorkI[2] = 5;
                m_WorkI[1]--;
                if (m_WorkI[1] < 0) {
                    m_WorkI[1] = 0;
                }
            }
        }
        switch (m_WorkI[1]) {
        default:
        case 0:
            m_MotionSpeed = 0.7f;
            break;
        case 1:
            m_MotionSpeed = 1.0f;
            break;
        case 2:
            m_MotionSpeed = 1.5f;
            break;
        case 3:
            m_MotionSpeed = 2.0f;
            break;
        case 4:
            m_MotionSpeed = 2.5f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        setPartsCam();
        if (moveMotion(this)) {
            if (m_StateTimer <= 0) {
                m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x4E, 0.0f, 0.0f);
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::func_00119BF0() {
    int wait;
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        if (em) {
            cVec pos;
            pos.x = -0.01001f;
            pos.y = 0.0f;
            pos.z = 0.86998f;
            sceVu0ApplyMatrix(pos, em->m_Mtx, pos);
            m_pPos->x = pos.x;
            m_pPos->z = pos.z;
            m_Rot.y = em->m_Rot.y + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        em->GetPlMotion((EM00_PLMOT_TYPE)0x4F, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x50, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            switch (m_WorkI[1]) {
            default:
                wait = 999;
                break;
            case 0:
                wait = 999;
                break;
            case 1:
                wait = 6;
                break;
            case 2:
                wait = 5;
                break;
            case 3:
                wait = 4;
                break;
            case 4:
                wait = 3;
                break;
            case 5:
                wait = 2;
                break;
            }
            if (m_WorkI[0] < wait) {
                m_WorkI[1]++;
            }
            if (m_WorkI[0] > wait) {
                m_WorkI[1]--;
            }
            if (m_WorkI[1] < 0) {
                m_WorkI[1] = 0;
            }
            if (m_WorkI[1] >= 5) {
                m_WorkI[1] = 4;
            }
            m_WorkI[0] = 0;
            m_WorkI[2] = 10;
        } else {
            if (m_WorkI[2] <= 0) {
                m_WorkI[2] = 5;
                m_WorkI[1]--;
                if (m_WorkI[1] < 0) {
                    m_WorkI[1] = 0;
                }
            }
        }
        switch (m_WorkI[1]) {
        default:
        case 0:
            m_MotionSpeed = 0.7f;
            break;
        case 1:
            m_MotionSpeed = 1.0f;
            break;
        case 2:
            m_MotionSpeed = 1.5f;
            break;
        case 3:
            m_MotionSpeed = 2.0f;
            break;
        case 4:
            m_MotionSpeed = 2.5f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        setPartsCam();
        if (moveMotion(this)) {
            if (m_StateTimer <= 0) {
                m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        em->GetPlMotion((EM00_PLMOT_TYPE)0x51, 0.0f, 0.0f);
        field_0x56e = 15;
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched39() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x200;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (em) {
            cVec pos;
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.99630004f;
            sceVu0ApplyMatrix(pos, em->m_Mtx, pos);
            m_pPos->x = pos.x;
            m_pPos->z = pos.z;
            m_Rot.y = em->m_Rot.y + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        em->GetPlMotion((EM00_PLMOT_TYPE)0x52, 0.0f, 0.0f);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        setAttack1(5, 0, 42, 0, 10);
        setAttack2(5, 0, 42, 0, 10);
        m_IsAttackStart = 1;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (checkCommand(1)) {
        clearMotionCam(0, 0);
    } else if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
}

void pl00::func_0011A2C0() {
    cEm00 *em = m_pCatchEm;

    m_ModelFlag |= MODEL_CLIP_OFF;
    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x200;
    if (isAttackHit(0)) {
        Snd.SeCall((eSeBlk)0, 50, *this, 0, 0, 0, 0);
    }
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(0.0f, 0.0f, 1.8f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0x53, 0.0f, 0.0f);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        setAttack1(5, 0, 42, 0, 10);
        setAttack2(5, 0, 42, 0, 10);
        m_IsAttackStart = 1;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (checkCommand(1)) {
        clearMotionCam(0, 0);
    } else if (field_0x3ac & 0x100) {
        g_EmManage.SetSpeedRate(0.1f);
    }
}

void pl00::R1_eventWait() {
    u32 motion;
    u32 seq;

    m_PlFlag |= PLFLAG_NO_GROUND;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        motion = DATA(10);
        seq = DATA(11);
        if (m_pThrowObj) {
            SetMotion(m_pThrowObj, DATA(219), DATA(226), 10, 0.0f, 0, 0);
            motion = DATA(209);
            seq = DATA(210);
            m_Rno3 = 3;
        }
        if (m_pWeapon) {
            motion = DATA(235);
            seq = DATA(236);
            m_Rno3 = 3;
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::R1_changePl03() {
    g_CollSolidManage.SetActive(this, 0);
    m_MutekiTime = 2.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        SetMotion(this, DATA(444), DATA(445), 3, 0.0f, 0, 0);
        dropWeapon();
        dropThrowObj();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            changePl03(1);
            m_Rno2++;
            m_ModelFlag |= MODEL_NO_CLIP_OUT;
            if (m_pHair) {
                m_pHair->m_ModelFlag |= MODEL_NO_CLIP_OUT;
            }
        }
        break;
    case 2:
        SetMotion(this, DATA(10), DATA(11), 3, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        m_PlFlag |= PLFLAG_PL03;
        m_ModelFlag |= MODEL_NO_CLIP_OUT;
        if (m_pHair) {
            m_pHair->m_ModelFlag |= MODEL_NO_CLIP_OUT;
        }
        break;
    case 4:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        SetMotion(this, DATA(446), DATA(447), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        break;
    }
}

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

void pl00::func_0011A8F8() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        switch (irand() % 3) {
        default:
        case 0:
            motion = DATA(80);
            seq = DATA(81);
            break;
        case 1:
            motion = DATA(311);
            seq = DATA(312);
            break;
        case 2:
            motion = DATA(313);
            seq = DATA(314);
            break;
        }
        SetMotion(this, motion, seq, 1, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_0, 0xCE, *this, 0, 0, 0, 0);
        setVib(0);
        clearMotionCam(0, 0);
        dropWeapon();
        dropThrowObj();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (checkCommand(1)) {
                return;
            }
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_MutekiTime <= 1.0f) {
        field_0x3ac |= 0x40;
    }
    checkCommand(1);
}

void pl00::func_0011AAA0() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        switch (irand() & 3) {
        default:
        case 0:
            motion = DATA(82);
            seq = DATA(83);
            break;
        case 1:
            motion = DATA(84);
            seq = DATA(85);
            break;
        case 2:
            motion = DATA(315);
            seq = DATA(316);
            break;
        case 3:
            motion = DATA(317);
            seq = DATA(318);
            break;
        }
        SetMotion(this, motion, seq, 1, 0.0f, 0, 0);
        if (irand() & 1) {
            Snd.SeCall(SE_BLK_0, 0xCF, *this, 0, 0, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_0, 0xD0, *this, 0, 0, 0, 0);
        }
        setVib(1);
        clearMotionCam(0, 0);
        dropWeapon();
        dropThrowObj();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_MutekiTime <= 1.0f) {
        field_0x3ac |= 0x40;
    }
    checkCommand(1);
}

void pl00::func_0011AC80() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        motion = DATA(542);
        seq = DATA(543);
        Snd.SeCall(SE_BLK_0, 0xCF, *this, 0, 0, 0, 0);
        m_MutekiTime = 10.0f;
        SetMotion(this, motion, seq, 1, 0.0f, 0, 0);
        clearMotionCam(0, 0);
        setVib(0);
        if (irand() & 1) {
            dropWeapon();
            dropThrowObj();
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    checkCommand(1);
}

void pl00::R1_damageDown() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 15.0f;
    switch (m_Rno2) {
    case 0:
        switch (m_Rno3) {
        default:
        case 0:
            switch (irand() % 5) {
            default:
            case 0:
                motion = DATA(86);
                seq = DATA(87);
                break;
            case 1:
                motion = DATA(319);
                seq = DATA(320);
                break;
            case 2:
                motion = DATA(89);
                seq = DATA(90);
                break;
            case 3:
                motion = DATA(321);
                seq = DATA(322);
                break;
            case 4:
                motion = DATA(323);
                seq = DATA(324);
                break;
            }
            break;
        case 1:
            motion = DATA(86);
            seq = DATA(87);
            break;
        case 2:
            motion = DATA(319);
            seq = DATA(320);
            break;
        case 3:
            motion = DATA(325);
            seq = DATA(326);
            break;
        case 4:
            motion = DATA(89);
            seq = DATA(90);
            break;
        case 5:
            motion = DATA(321);
            seq = DATA(322);
            break;
        case 6:
            motion = DATA(323);
            seq = DATA(324);
            break;
        }
        Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_0, 0x123, *this, 0, 0, 0, 0);
        clearMotionCam(0, 0);
        setVib(2);
        if (m_pDmgTake) {
            cVec dir = m_pDmgTake->m_HitVec;
            m_Rot.y = capVu0Atan2(dir.x, dir.z) + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        dropWeapon();
        dropThrowObj();
        SetMotion(this, motion, seq, 2, 0.0f, 0, 0);
        m_WorkI[0] = 0;
        m_WorkI[1] = 0;
        m_Rno2++;
    case 1:
        if (m_WorkI[1]) {
            m_WorkI[1]--;
        }
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            m_WorkI[1] = 10;
        }
        if (moveMotion(this)) {
            if (m_WorkI[1] > 0) {
                setRno(this, R0_DAMAGE, 4, 0, 1);
            } else {
                setRno(this, R0_DAMAGE, 4, 0, 0);
            }
            break;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & 0x20) {
            m_WorkI[0] = 1;
            if (m_StickPushR || (Sys.m_Pad[0].m_Push & 0xF0)) {
                m_MutekiTime = 5.0f;
                setRno(this, 0, 6, 0, 1);
            }
        } else if (m_WorkI[0]) {
            m_WorkI[0] = 0;
            addDamage(field_0x160c);
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
            field_0x160c = 0;
        }
        break;
    case 2:
        if (m_WorkI[1]) {
            motion = DATA(327);
            seq = DATA(328);
            setAttack1(10, 23, 42, 0, 10);
            setAttack2(10, 23, 42, 0, 10);
            m_IsAttackStart = 0;
        } else {
            motion = DATA(93);
            seq = DATA(94);
        }
        SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (!checkCommand(1)) {
            moveAttack();
        }
        break;
    }
}

void pl00::R1_damageStandUp() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 15.0f;
    switch (m_Rno2) {
    case 0:
        if (m_Rno3 || (Sys.m_Pad[0].m_On & 0xF0)) {
            motion = DATA(327);
            seq = DATA(328);
            setAttack1(10, 23, 42, 0, 10);
            setAttack2(10, 23, 42, 0, 10);
            m_IsAttackStart = 0;
        } else {
            motion = DATA(93);
            seq = DATA(94);
        }
        SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (!checkCommand(1)) {
            moveAttack();
        }
        break;
    }
}

void pl00::func_0011B3E8() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        motion = DATA(156);
        seq = DATA(157);
        Snd.SeCall(SE_BLK_0, 0xCF, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_0, 0x2D, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_0, 0x32, *this, 0, 0, 0, 0);
        m_MutekiTime = 5.0f;
        setVib(2);
        dropWeapon();
        dropThrowObj();
        SetMotion(this, motion, seq, 2, 15.0f, 0, 0);
        if (m_pDmgTake) {
            cGameObj *pObj = m_pDmgTake->m_pHitObj;
            if (pObj) {
                cVec dir;
                dir = *pObj->m_pPos - *m_pPos;
                m_Rot.y = capVu0Atan2(dir.x, dir.z);
            }
        }
        m_WorkI[0] = 30;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_damageDizzy() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        if (irand() & 1) {
            motion = DATA(82);
            seq = DATA(83);
            Snd.SeCall(SE_BLK_0, 0xCF, *this, 0, 0, 0, 0);
        } else {
            motion = DATA(84);
            seq = DATA(85);
            Snd.SeCall(SE_BLK_0, 0xD0, *this, 0, 0, 0, 0);
        }
        clearMotionCam(0, 0);
        SetMotion(this, motion, seq, 1, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_0, 0x8C, *this, 0, 0, 0, 0);
        setVib(0);
        dropWeapon();
        dropThrowObj();
        m_StateTimer = 15;
        m_WorkI[0] = 150;
        m_Rno2++;
    case 1:
        setEscapeActBtn();
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            m_WorkI[0] -= 5;
        }
        if (Sys.m_Pad[0].m_Push & 0xF00000) {
            m_WorkI[0] -= 20;
        }
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        } else {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        SetMotion(this, DATA(295), DATA(296), 10, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        setEscapeActBtn();
        moveMotion(this);
        m_WorkI[0]--;
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            m_WorkI[0] -= 5;
        }
        if (Sys.m_Pad[0].m_Push & 0xF00000) {
            m_WorkI[0] -= 20;
        }
        if (m_WorkI[0] <= 0) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::func_0011B900() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        switch (irand() & 3) {
        default:
        case 0:
            motion = DATA(82);
            seq = DATA(83);
            break;
        case 1:
            motion = DATA(84);
            seq = DATA(85);
            break;
        case 2:
            motion = DATA(315);
            seq = DATA(316);
            break;
        case 3:
            motion = DATA(317);
            seq = DATA(318);
            break;
        }
        SetMotion(this, motion, seq, 1, 0.0f, 0, 0);
        if (irand() & 1) {
            Snd.SeCall(SE_BLK_0, 0xCF, *this, 0, 0, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_0, 0xD0, *this, 0, 0, 0, 0);
        }
        setVib(1);
        clearMotionCam(0, 0);
        clearActionButton();
        dropWeapon();
        dropThrowObj();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                setRno(this, 0, 0, 0, 0);
            } else {
                setRno(this, R0_DIE, 0, 0, 0);
                return;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_Hp <= 0) {
        if (field_0x3ac & 0x10) {
            setRno(this, R0_DIE, 0, 0, 0);
        }
    } else {
        checkCommand(1);
    }
}

void pl00::R1_catched00() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_0, 0xCF, *this, 0, 0, 0, 0);
        setCatchPos(em, cVec(-0.167f, 0.0f, 1.0176f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)0, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 30;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)1, 3.0f, 0.0f);
        m_WorkI[0] = 25;
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            if (m_WorkI[0] == 0) {
                CoreSave.addGameLevelPoint(-320);
                if (em) {
                    addDamage(em->field_0x76c * 30.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    field_0x434 |= 8;
                } else {
                    Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
                }
                setVib(2);
            }
        }
        break;
    case 4:
        CoreSave.addGameLevelPoint(100);
        em->GetPlMotion((EM00_PLMOT_TYPE)2, 3.0f, 0.0f);
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((checkCommand(1)) || (field_0x3ac & 0x20)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        break;
    }
}

void pl00::R1_catched01() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_0, 0xCF, *this, 0, 0, 0, 0);
        setCatchPos(em, cVec(-0.0437f, 0.0f, 1.227f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)3, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 30;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)4, 3.0f, 0.0f);
        m_WorkI[0] = 5;
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            if (m_WorkI[0] == 0) {
                CoreSave.addGameLevelPoint(-320);
                if (em) {
                    addDamage(em->field_0x76c * 50.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    field_0x434 |= 8;
                } else {
                    Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
                }
                setVib(2);
            }
        }
        break;
    case 4:
        CoreSave.addGameLevelPoint(100);
        em->GetPlMotion((EM00_PLMOT_TYPE)5, 3.0f, 0.0f);
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((checkCommand(1)) || (field_0x3ac & 0x20)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        break;
    }
}

void pl00::R1_catched02() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        setCatchPos(em, cVec(-0.5068f, 0.0f, 0.1395f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)6, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        dropWeapon();
        dropThrowObj();
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (em->field_0x564 != 0x23B) {
                if (em) {
                    addDamage(em->field_0x76c * 50.0f);
                }
                CoreSave.addGameLevelPoint(-320);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
            setVib(2);
        }
        break;
    }
}

void pl00::R1_catched03() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        setCatchPos(em, cVec(-0.0746f, 0.0f, 0.6372f), 0, 0.0f);
        dropWeapon();
        dropThrowObj();
        em->GetPlMotion((EM00_PLMOT_TYPE)7, 0.0f, 0.0f);
        field_0x56e = 15;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(em, cVec(-0.0746f, 0.0f, 0.6372f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)8, 0.0f, 0.0f);
        m_WorkI[0] = 5;
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            m_WorkI[0] = 5;
        }
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            if (m_WorkI[0] == 0) {
                if (em) {
                    addDamage(em->field_0x76c * 10.0f);
                }
                setVib(0);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        em->GetPlMotion((EM00_PLMOT_TYPE)9, 3.0f, 0.0f);
        m_WorkI[0] = 30;
        Snd.DieDemoStart();
        CoreSave.addGameLevelPoint(-1000);
        m_Rno2++;
    case 5:
        setPartsCam();
        field_0x434 |= 8;
        if (moveMotion(this)) {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        em->GetPlMotion((EM00_PLMOT_TYPE)10, 3.0f, 0.0f);
        m_Rno2++;
    case 7:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void pl00::R1_catched04() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.0822f, 0.0f, 0.0009f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)11, 0.0f, 0.0f);
        switch (CoreSave.getGameLevel()) {
        case 5:
            break;
        default:
        case 1:
            m_WorkF[0] = 0.1f;
        case 2:
            m_WorkF[0] = 0.2f;
        case 3:
            m_WorkF[0] = 0.5f;
        case 4:
            m_WorkF[0] = 0.5f;
            break;
        }
        m_WorkF[0] = 1.0f;
        CoreSave.addGameLevelPoint(-320);
        m_WorkI[0] = 10;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        *m_pPos += em->field_0x550;
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(em, cVec(-0.0822f, 0.0f, 0.0009f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)12, 0.0f, 0.0f);
        switch (CoreSave.getGameLevel()) {
        case 5:
            break;
        default:
        case 1:
            m_WorkF[0] = 0.1f;
        case 2:
            m_WorkF[0] = 0.2f;
        case 3:
            m_WorkF[0] = 0.5f;
        case 4:
            m_WorkF[0] = 0.5f;
            break;
        }
        m_WorkI[0] = 10;
        m_WorkF[0] = 1.0f;
        field_0x56e = 15;
        m_Rno2++;
    case 3:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        moveMotion(this);
        g_HeatSys.SubHeatGage(m_WorkF[0], 0);
        if (m_WorkI[0]) {
            m_WorkI[0]--;
        } else {
            m_WorkI[0] = 10;
            if (em) {
                addDamage(2.0f * em->field_0x76c);
            }
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
        }
        setVib(4);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        setCatchPos(em, cVec(0.1133f, 0.0f, 0.7251f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)13, 3.0f, 0.0f);
        m_Rno2++;
    case 5:
        setPartsCam();
        field_0x434 |= 8;
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        setCatchPos(em, cVec(-0.1007f, 0.0f, 0.3456f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)14, 3.0f, 0.0f);
        m_Rno2++;
    case 7:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void pl00::R1_catched05() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(0.0464f, 0.0f, 0.6251f), 0, PI);
        em->GetPlMotion((EM00_PLMOT_TYPE)15, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (em) {
                addDamage(em->field_0x76c * 50.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
            setVib(2);
        }
        break;
    }
}

void pl00::R1_catched06() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.4165f, 0.0f, 1.1225f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)16, 0.0f, 0.0f);
        field_0x56e = 15;
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                if (em) {
                    addDamage(em->field_0x76c * 8.0f);
                }
                setVib(0);
            }
        } else {
            m_WorkI[0] = 1;
        }
        if (field_0x3ac & SEQ_ATTACK2) {
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                if (em) {
                    addDamage(em->field_0x76c * 16.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    field_0x434 |= 8;
                } else {
                    Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
                }
                setVib(2);
                return;
            }
        } else {
            m_WorkI[1] = 1;
            return;
        }
        break;
    }
}

void pl00::R1_catched07() {
    cEm00 *em = m_pCatchEm;
    cEmBase *pPartner = g_EmManage.m_pPairEm;

    if (pPartner && pPartner->m_Hp <= 0) {
        pPartner = 0;
    }
    m_ModelFlag |= 0x10000;
    m_PlFlag |= 0x2000;
    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (em) {
            cMatrix mtx;
            cVec ofs;
            cVec pos;
            if (Sys.m_RoomNo == 0x103) {
                pos.x = 5.5f;
                pos.y = 0.0f;
                pos.z = -94.5f;
                ofs.x = 0.0f;
                ofs.y = 0.0f;
                ofs.z = 4.0f;
            } else {
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                ofs.x = 0.0f;
                ofs.y = 0.0f;
                ofs.z = 4.0f;
            }
            MtxInitRotY(mtx, m_Rot.y);
            *m_pPos = mtx * ofs + pos;
            ofs.x = -0.605f;
            ofs.y = 0.0f;
            ofs.z = -0.0731f;
            *em->m_pPos = mtx * ofs + *m_pPos;
            em->m_Rot.y = m_Rot.y + PI;
            em->m_Rot.y = Adjust_theta(em->m_Rot.y);
        } else {
            setCatchPos(em, cVec(-0.605f, 0.0f, -0.0731f), 0, 0.0f);
        }
        if (pPartner) {
            cMatrix mtx;
            cVec ofs;
            MtxInitRotY(mtx, m_Rot.y);
            ofs.x = -2.1514f;
            ofs.y = 0.0f;
            ofs.z = -4.1014f;
            ofs *= mtx;
            *pPartner->m_pPos = *m_pPos + ofs;
            pPartner->m_Rot.y = m_Rot.y + PI / 2.0f;
            setRno(pPartner, 0, 82, 2, 0);
            em->GetPlMotion((EM00_PLMOT_TYPE)17, 0.0f, 0.0f);
            m_Rno3 = 1;
        } else {
            em->GetPlMotion((EM00_PLMOT_TYPE)18, 0.0f, 0.0f);
            m_Rno3 = 0;
        }
        CoreSave.addGameLevelPoint(-320);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (em) {
                if (m_Rno3) {
                    addDamage(em->field_0x76c * 40.0f);
                } else {
                    addDamage(em->field_0x76c * 25.0f);
                }
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
            setVib(2);
        }
        break;
    }
}

void pl00::R1_catched08() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.1148f, 0.0f, 1.013f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)19, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        field_0x56e = 15;
        CoreSave.addGameLevelPoint(-320);
        if (em) {
            addDamage(em->field_0x76c * 50.0f);
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
        }
        setVib(0);
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                CoreSave.addGameLevelPoint(-320);
                if (em) {
                    addDamage(em->field_0x76c * 50.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    field_0x434 |= 8;
                } else {
                    Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
                }
                setVib(2);
                return;
            }
            return;
        }
        m_WorkI[0] = 1;
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)20, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        field_0x56e = 15;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched12() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(0.1473f, 0.0f, 1.406f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)21, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        field_0x56e = 60;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_WorkI[1] > 0) {
            m_WorkI[1]--;
        }
        if ((field_0x3ac & SEQ_ATTACK1) && (m_WorkI[1] <= 0)) {
            m_WorkI[1] = 5;
            if (em) {
                addDamage(em->field_0x76c * 10.0f);
                if (m_Hp < 2) {
                    m_Hp = 1;
                }
            }
            setVib(2);
        }
        if ((field_0x3ac & SEQ_ATTACK2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (em) {
                addDamage(em->field_0x76c * 20.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            }
            setVib(2);
        }
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)22, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched13() {
    cEm00 *em = m_pCatchEm;
    cMatrix mtx;
    cVec pos;
    cVec ofs;

    m_ModelFlag |= 0x10000;
    m_MutekiTime = 5.0f;
    m_PlFlag |= 0x2000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        switch (Sys.m_RoomNo) {
        default:
            pos = *m_pPos;
            break;
        case 0x303:
            pos.x = 87.0f;
            pos.y = 3.0f;
            pos.z = -39.0f;
            break;
        case 0x804:
            pos.x = 0.0f;
            pos.y = 1.01f;
            pos.z = 0.0f;
            break;
        case 0x4F:
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            break;
        }
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = -2.8f;
        MtxInitRotY(mtx, m_Rot.y);
        ofs *= mtx;
        *m_pPos = pos + ofs;
        ofs.x = -0.1445f;
        ofs.y = 0.0f;
        ofs.z = 0.9874f;
        ofs *= mtx;
        *em->m_pPos = *m_pPos + ofs;
        em->m_Rot.y = m_Rot.y + PI;
        em->m_Rot.y = Adjust_theta(em->m_Rot.y);
        em->GetPlMotion((EM00_PLMOT_TYPE)23, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        field_0x56e = 60;
        m_Rno2++;
        m_WorkI[1] = 0;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && (m_WorkI[1] == 0)) {
            m_WorkI[1] = 1;
            CoreSave.addGameLevelPoint(-160);
            if (em) {
                addDamage(em->field_0x76c * 5.0f);
            }
            setVib(2);
        }
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)24, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        field_0x56e = 60;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && (m_WorkI[1] == 0)) {
            m_WorkI[1] = 1;
            CoreSave.addGameLevelPoint(-320);
            if (em) {
                addDamage(em->field_0x76c * 25.0f);
            }
            setVib(2);
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
        }
        break;
    }
}

void pl00::R1_catched14() {
    cEm00 *em = m_pCatchEm;
    cMatrix mtx;
    cVec pos;
    cVec ofs;

    m_ModelFlag |= 0x10000;
    m_MutekiTime = 5.0f;
    m_PlFlag |= 0x2000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        switch (Sys.m_RoomNo) {
        default:
            pos = *m_pPos;
            break;
        case 0x303:
            pos.x = 87.0f;
            pos.y = 3.0f;
            pos.z = -39.0f;
            break;
        case 0x804:
            pos.x = 0.0f;
            pos.y = 1.01f;
            pos.z = 0.0f;
            break;
        case 0x4F:
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            break;
        }
        ofs.x = 0.0f;
        ofs.y = 0.0f;
        ofs.z = -2.8f;
        MtxInitRotY(mtx, m_Rot.y);
        ofs *= mtx;
        *m_pPos = pos + ofs;
        ofs.x = -0.1445f;
        ofs.y = 0.0f;
        ofs.z = 0.9874f;
        ofs *= mtx;
        *em->m_pPos = *m_pPos + ofs;
        em->m_Rot.y = m_Rot.y + PI;
        em->m_Rot.y = Adjust_theta(em->m_Rot.y);
        em->GetPlMotion((EM00_PLMOT_TYPE)25, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        field_0x56e = 60;
        m_Rno2++;
        m_WorkI[1] = 0;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && (m_WorkI[1] == 0)) {
            m_WorkI[1] = 1;
            CoreSave.addGameLevelPoint(-160);
            if (em) {
                addDamage(em->field_0x76c * 5.0f);
            }
            setVib(2);
        }
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)26, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        field_0x56e = 60;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && (m_WorkI[1] == 0)) {
            m_WorkI[1] = 1;
            CoreSave.addGameLevelPoint(-320);
            if (em) {
                addDamage(em->field_0x76c * 50.0f);
            }
            setVib(2);
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
        }
        break;
    }
}

void pl00::R1_catched15() {
    cEm00 *em = m_pCatchEm;
    int isCenter = 0;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    m_PlFlag |= 0x2000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (Sys.m_RoomNo == 0x203 && em) {
            isCenter = 1;
        }
        if (Sys.m_RoomNo == 0x403 && em) {
            isCenter = 1;
        }
        if (Sys.m_RoomNo == 0x803 && em) {
            isCenter = 1;
        }
        if (Sys.m_RoomNo == 0x4F && em) {
            isCenter = 1;
        }
        if (isCenter) {
            cMatrix mtx;
            cVec ofs;
            cVec pos;
            pos.x = 0.0f;
            pos.y = m_pPos->y;
            pos.z = 0.0f;
            MtxInitRotY(mtx, m_Rot.y);
            *em->m_pPos = pos;
            ofs.x = 0.0706f;
            ofs.y = 0.0f;
            ofs.z = -3.9432f;
            *m_pPos = mtx * ofs + *em->m_pPos;
            em->m_Rot.y = m_Rot.y + PI;
            em->m_Rot.y = Adjust_theta(em->m_Rot.y);
        } else {
            setCatchPos(em, cVec(-0.0706f, 0.0f, 3.9432f), 0, 0.0f);
        }
        em->GetPlMotion((EM00_PLMOT_TYPE)27, 0.0f, 0.0f);
        m_WorkI[1] = 0;
        m_WorkI[0] = 1;
        field_0x56e = 60;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_WorkI[1] > 0) {
            m_WorkI[1]--;
        }
        if ((field_0x3ac & SEQ_ATTACK1) && (m_WorkI[1] <= 0)) {
            m_WorkI[1] = 5;
            if (em) {
                addDamage(em->field_0x76c * 12.0f);
            }
            setVib(2);
        }
        if ((field_0x3ac & SEQ_ATTACK2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (em) {
                addDamage(em->field_0x76c * 12.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            }
            setVib(2);
        }
        break;
    }
}

void pl00::R1_catched16() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(0.0969f, 0.0f, 0.6003f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)28, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        field_0x56e = 60;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            if (em) {
                addDamage(em->field_0x76c * 3.0f);
            }
            setVib(2);
        } else {
            m_WorkI[1] = 1;
        }
        if ((field_0x3ac & SEQ_ATTACK2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (em) {
                addDamage(em->field_0x76c * 8.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 1;
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            }
            setVib(2);
        }
        if ((field_0x3ac & 0x200) && (m_Hp < 9)) {
            m_Rno2 = 2;
            return;
        }
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)29, 0.0f, 0.0f);
        m_Hp = 0;
        setVib(2);
        Snd.DieDemoStart();
        CoreSave.addGameLevelPoint(-1000);
        m_Rno2++;
    case 3:
        field_0x434 |= 8;
        setPartsCam();
        if (moveMotion(this)) {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched17() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        setCatchPos(em, cVec(0.0392f, 0.0f, 0.0984f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)30, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        CoreSave.addGameLevelPoint(-320);
        if (em) {
            addDamage(em->field_0x76c * 20.0f);
        }
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        setVib(0);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (em) {
                addDamage(em->field_0x76c * 50.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
            setVib(2);
        }
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)31, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 3:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched18() {
    cEm00 *em = m_pCatchEm;
    cVec posTbl[2] = { cVec(-0.5f, 0.0f, -11.0f), cVec(-1.8f, 0.0f, -32.0f) };
    cVec place;
    cMatrix mtx;
    cVec ofs;

    m_ModelFlag |= 0x10000;
    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    m_PlFlag |= 0x2000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (Sys.m_RoomNo == 0x605) {
            place = posTbl[0];
            f32 distMin = 1e16f;
            for (u32 i = 0; i < 2; i++) {
                f32 dist = capVu0MagnitudeSqXZ(*em->m_pPos, posTbl[i]);
                if (dist > distMin) {
                    continue;
                }
                distMin = dist;
                place = posTbl[i];
            }
            *em->m_pPos = place;
            MtxInitRotY(mtx, em->m_Rot.y);
            ofs.x = -0.2067f;
            ofs.y = 0.0f;
            ofs.z = 4.6215f;
            *m_pPos = mtx * ofs + *em->m_pPos;
            m_Rot.y = em->m_Rot.y + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
        } else {
            setCatchPos(em, cVec(-0.2067f, 0.0f, 4.6215f), 0, PI);
        }
        if (em) {
            em->m_pPos->y = m_pPos->y + 3.7757f;
        }
        em->GetPlMotion((EM00_PLMOT_TYPE)32, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (em) {
                addDamage(em->field_0x76c * 100.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
            setVib(2);
        }
        break;
    }
}

void pl00::R1_catched19() {
    cEm00 *em = m_pCatchEm;
    u32 motion;
    u32 seq;

    field_0x648 = 30;
    m_pTarget = em;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        clearMotionCam(0, 0);
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.1f, 0.0f, 1.0f), 0, 0.0f);
        switch (irand() % 3) {
        default:
        case 0:
            motion = DATA(80);
            seq = DATA(81);
            break;
        case 1:
            motion = DATA(311);
            seq = DATA(312);
            break;
        case 2:
            motion = DATA(313);
            seq = DATA(314);
            break;
        }
        SetMotion(this, motion, seq, 0, 0.0f, 0, 0);
        m_SeTimer = 5;
        field_0x56e = 15;
        m_Rno2++;
        field_0x56c = 0;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        m_MutekiTime = 5.0f;
        setMashActBtn();
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (em) {
            if (em->field_0x3ac & 3) {
                switch (irand() % 3) {
                default:
                case 0:
                    motion = DATA(80);
                    seq = DATA(81);
                    break;
                case 1:
                    motion = DATA(311);
                    seq = DATA(312);
                    break;
                case 2:
                    motion = DATA(313);
                    seq = DATA(314);
                    break;
                }
                SetMotion(this, motion, seq, 0, 0.0f, 0, 0);
                moveMotion(this);
                addNullSpeed_Rotation(1.0f);
                addNullSpeed(1.0f);
            }
            setVib(0);
            cParts *pParts = getParts(4);
            if (pParts) {
                SetEffectPos((eEffDataType)0x58, (eEffId)0x10, 0, *pParts->m_pPos, 1.0f, -1);
            }
            Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
        }
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            setVib(2);
        } else {
            m_WorkI[1] = 1;
        }
        m_SeTimer--;
        if (m_SeTimer <= 0) {
            m_SeTimer = 10;
            if (em) {
                addDamage(em->field_0x76c * 12.0f);
            }
        }
        break;
    case 2:
        setCatchPos(em, cVec(-0.1f, 0.0f, 1.0f), 0, 0.0f);
        if (m_Rno3) {
            em->GetPlMotion((EM00_PLMOT_TYPE)38, 0.0f, 0.0f);
        } else {
            em->GetPlMotion((EM00_PLMOT_TYPE)39, 0.0f, 0.0f);
        }
        m_WorkI[0] = 0;
        m_WorkI[2] = 0;
        m_WorkI[1] = 4;
        setAttack1(10, 0, 44, 0, 10);
        setAttack2(100, 0, 29, 0, 10);
        m_Rno2++;
    case 3:
        m_MutekiTime = 5.0f;
        setMashActBtn();
        if (m_pTarget) {
            field_0x648 = 30;
        }
        turnTarget(PI / 8.0f);
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & 0xF0) {
            int wait;
            switch (m_WorkI[1]) {
            default:
            case 0:
                wait = 9;
                break;
            case 1:
                wait = 8;
                break;
            case 2:
                wait = 7;
                break;
            case 3:
                wait = 6;
                break;
            case 4:
                wait = 5;
                break;
            case 5:
                wait = 4;
                break;
            case 6:
                wait = 3;
                break;
            case 7:
                wait = 2;
                break;
            }
            if (m_WorkI[0] < wait) {
                m_WorkI[1]++;
            }
            if (wait < m_WorkI[0]) {
                m_WorkI[1]--;
            }
            if (m_WorkI[1] < 0) {
                m_WorkI[1] = 0;
            }
            if (m_WorkI[1] >= 8) {
                m_WorkI[1] = 7;
            }
            m_WorkI[0] = 0;
            m_WorkI[2] = 10;
        } else {
            if (m_WorkI[2] <= 0) {
                m_WorkI[2] = 5;
                m_WorkI[1]--;
                if (m_WorkI[1] < 0) {
                    m_WorkI[1] = 0;
                }
            }
        }
        switch (m_WorkI[1]) {
        default:
        case 0:
            m_MotionSpeed = 1.0f;
            break;
        case 1:
            m_MotionSpeed = 1.25f;
            break;
        case 2:
            m_MotionSpeed = 1.5f;
            break;
        case 3:
            m_MotionSpeed = 1.75f;
            break;
        case 4:
            m_MotionSpeed = 2.0f;
            break;
        case 5:
            m_MotionSpeed = 2.25f;
            break;
        case 6:
            m_MotionSpeed = 2.5f;
            break;
        case 7:
            m_MotionSpeed = 3.0f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        setPartsCam();
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_ATTACK) {
            Snd.SeCall(SE_BLK_0, 0x123, *this, 0, 0, 0, 0);
            cVec pos;
            pos.x = fRand1_1() * 0.2f;
            pos.y = fRand1_1() * 0.2f + 1.3f;
            pos.z = fRand1_1() * 0.2f + 0.6f;
            pos *= m_Mtx;
            SetEffectPos((eEffDataType)0, (eEffId)0x40, 0, pos, 1.0f, -1);
        }
        break;
    case 4:
        setCatchPos(em, cVec(-0.1f, 0.0f, 1.5f), 0, 0.0f);
        if (m_Rno3) {
            motion = DATA(427);
            seq = DATA(428);
        } else {
            motion = DATA(516);
            seq = DATA(517);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        field_0x56e = 15;
        m_MutekiTime = 2.0f;
        m_Rno2++;
    case 5:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        if (field_0x56c) {
            m_MutekiTime = 5.0f;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
}

void pl00::R1_catched20() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.1346f, 0.0f, 0.7623f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)35, 0.0f, 0.0f);
        field_0x56e = 60;
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2 = 4;
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
            clearMotionCam(0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            if (em) {
                addDamage(em->field_0x76c * 5.0f);
            }
            setVib(2);
        } else {
            m_WorkI[1] = 1;
        }
        if ((field_0x3ac & SEQ_ATTACK2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (em) {
                addDamage(em->field_0x76c * 10.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 1;
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            }
            setVib(2);
        }
        if ((field_0x3ac & 0x200) && (m_Hp < 11)) {
            m_Rno2 = 2;
            return;
        }
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)37, 0.0f, 0.0f);
        m_Hp = 0;
        setVib(2);
        CoreSave.addGameLevelPoint(-320);
        Snd.DieDemoStart();
        CoreSave.addGameLevelPoint(-1000);
        m_Rno2++;
    case 3:
        field_0x434 |= 8;
        setPartsCam();
        if (moveMotion(this)) {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        clearMotionCam(1, 0);
        em->GetPlMotion((EM00_PLMOT_TYPE)36, 0.0f, 0.0f);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched09() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (em) {
            addDamage(em->field_0x76c * 50.0f);
        }
        CoreSave.addGameLevelPoint(-320);
        setCatchPos(em, cVec(0.0631f, 0.0f, 1.1214f), 0, PI);
        em->GetPlMotion((EM00_PLMOT_TYPE)33, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            } else {
                clearMotionCam(1, 0);
                setRno(this, 0, 0, 0, 0);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
        setVib(2);
        m_WorkI[0] = 0;
    }
}

void pl00::R1_catched10() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (em) {
            addDamage(em->field_0x76c * 30.0f);
        }
        CoreSave.addGameLevelPoint(-320);
        setCatchPos(em, cVec(0.0273f, 0.0f, 1.369f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)34, 0.0f, 0.0f);
        if (m_Hp <= 0) {
            Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
            setVib(2);
        } else {
            Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            setVib(2);
        }
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            } else {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched11() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_0, 0xCF, *this, 0, 0, 0, 0);
        if (em) {
            addDamage(em->field_0x76c * 30.0f);
        }
        setCatchPos(em, cVec(-0.07f, 0.0f, 1.0074f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)40, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        CoreSave.addGameLevelPoint(-320);
        m_WorkI[0] = 30;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(em, cVec(-0.07f, 0.0f, 0.4842f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)41, 0.0f, 0.0f);
        m_Rno2++;
    case 3:
        setPartsCam();
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            if (em) {
                addDamage(em->field_0x76c * 30.0f);
            }
        } else {
            m_WorkI[1] = 1;
        }
        break;
    case 4:
        setCatchPos(em, cVec(-0.066f, 0.0f, 0.488f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)43, 0.0f, 0.0f);
        m_WorkI[0] = 40;
        m_Rno2++;
    case 5:
        setPartsCam();
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            if (m_WorkI[0] <= 0) {
                m_Hp = 0;
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
                setVib(2);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        setCatchPos(em, cVec(-0.066f, 0.0f, 0.488f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)42, 0.0f, 0.0f);
        m_Rno2++;
    case 7:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (checkCommand(1)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        break;
    }
}

void pl00::R1_catched21() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.2378f, 0.0f, 1.5403f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)44, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        field_0x56e = 15;
        if (em) {
            addDamage(em->field_0x76c * 15.0f);
        }
        setVib(2);
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                if (em) {
                    addDamage(em->field_0x76c * 15.0f);
                }
                setVib(2);
            }
        } else {
            m_WorkI[0] = 1;
        }
        if (field_0x3ac & SEQ_ATTACK2) {
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                if (em) {
                    addDamage(em->field_0x76c * 20.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    field_0x434 |= 8;
                }
                setVib(2);
                return;
            }
        } else {
            m_WorkI[1] = 1;
            return;
        }
        break;
    }
}

void pl00::R1_catched22() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(em, cVec(-0.2571f, 0.0f, 1.6413f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)45, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (checkCommand(1)) {
        clearMotionCam(0, 0);
    }
}

void pl00::R1_catched23() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= 0x10000;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        m_pPos->x = 0;
        m_pPos->z = 0;
        if (em) {
            *em->m_pPos = *m_pPos;
        }
        setCatchPos(em, cVec(-0.12813334f, 0.0f, 0.8702667f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)46, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                CoreSave.addGameLevelPoint(-320);
                if (em) {
                    addDamage(em->field_0x76c * 100.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    field_0x434 |= 8;
                }
                setVib(2);
            }
        } else {
            m_WorkI[0] = 1;
        }
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)47, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched24() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        setCatchPos(em, cVec(0.124f, 0.0f, 0.871f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)48, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (em) {
                addDamage(em->field_0x76c * 30.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
            setVib(2);
        }
        break;
    case 2:
        setCatchPos(em, cVec(-0.016f, 0.0f, 0.208f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)49, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (checkCommand(1)) {
            clearMotionCam(0, 0);
        }
        break;
    }
}

void pl00::R1_catched25() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        setCatchPos(em, cVec(-0.416f, 0.0f, -0.4255f), 0, PI);
        em->GetPlMotion((EM00_PLMOT_TYPE)50, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (em) {
                addDamage(em->field_0x76c * 30.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
            setVib(2);
        }
        break;
    }
}

void pl00::R1_catched26() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        setCatchPos(em, cVec(0.0174f, 0.0f, 0.5424f), 0, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)51, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 1;
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (em) {
                addDamage(em->field_0x76c * 30.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                field_0x434 |= 8;
            } else {
                Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
            }
            setVib(2);
        }
        break;
    }
}

void pl00::R1_catched27() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= 0x10000;
    switch (m_Rno2) {
    case 0:
        setCatchPos(em, cVec(-0.284f, 0.0f, 0.587f), 0, 0.0f);
        dropWeapon();
        dropThrowObj();
        em->GetPlMotion((EM00_PLMOT_TYPE)52, 0.0f, 0.0f);
        field_0x56e = 15;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(em, cVec(-0.17f, 0.0f, 0.414f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)53, 0.0f, 0.0f);
        m_WorkI[0] = 5;
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            m_WorkI[0] = 5;
        }
        if (field_0x3ac & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                if (em) {
                    addDamage(em->field_0x76c * 30.0f);
                }
                setVib(0);
            }
        } else {
            m_WorkI[0] = 1;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        setCatchPos(em, cVec(-0.18f, 0.0f, 0.4f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)54, 3.0f, 0.0f);
        m_WorkI[0] = 30;
        if (m_Hp <= 0) {
            m_Hp = 0;
            Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
            Snd.DieDemoStart();
            CoreSave.addGameLevelPoint(-1000);
            field_0x434 |= 8;
        } else {
            Snd.SeCall(SE_BLK_0, 0xD7, *this, 0, 0, 0, 0);
        }
        m_Rno2++;
    case 5:
        setPartsCam();
        field_0x434 |= 8;
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, 4, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        setCatchPos(em, cVec(-0.17f, 0.0f, 0.414f), 1, 0.0f);
        em->GetPlMotion((EM00_PLMOT_TYPE)55, 3.0f, 0.0f);
        m_WorkI[0] = 30;
        m_Rno2++;
    case 7:
        setPartsCam();
        field_0x434 |= 8;
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void pl00::R1_catched40() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        setCatchPos(em, cVec(0.5174f, 0.0f, 0.5303f), 0, 0.0f);
        ((cEma2 *)em)->GetPlMotion(0, 0.0f, 0.0f);
        field_0x56e = 15;
        m_Rno2++;
    case 1:
        if (field_0x56e && em) {
            field_0x56e--;
            *m_pPos += em->field_0x550;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched41() {
    cEm00 *em = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, 0);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= 0x80000;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (em) {
            *em->m_pPos = *m_pPos;
            em->m_Rot.y = m_Rot.y;
        }
        em->GetPlMotion((EM00_PLMOT_TYPE)84, 0.0f, 0.0f);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        em->GetPlMotion((EM00_PLMOT_TYPE)85, 0.0f, 0.0f);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        em->GetPlMotion((EM00_PLMOT_TYPE)86, 0.0f, 0.0f);
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        em->GetPlMotion((EM00_PLMOT_TYPE)87, 0.0f, 0.0f);
        m_Rno2++;
    case 7:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R0_die() {
    clearTarget();
    dropWeapon();
    dropThrowObj();
    if (m_Rno1 >= sizeof(R1DieTable) / sizeof(R1DieTable[0])) {
        m_Rno1 = 0;
    }
    (this->*R1DieTable[m_Rno1])();
}

void pl00::R1_die() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    switch (m_Rno2) {
    case 0:
        motion = DATA(91);
        seq = DATA(92);
        Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
        Snd.DieDemoStart();
        CoreSave.addGameLevelPoint(-1000);
        setVib(3);
        SetMotion(this, motion, seq, 2, 0.0f, 0, 0);
        m_WorkI[0] = 130;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (m_WorkI[0]) {
            m_WorkI[0]--;
        } else {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        if (moveMotion(this)) {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        break;
    }
}

void pl00::R1_dieBlow() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_0, 0xD6, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_0, 0x123, *this, 0, 0, 0, 0);
        setVib(3);
        Snd.DieDemoStart();
        CoreSave.addGameLevelPoint(-1000);
        switch (m_Rno3) {
        default:
        case 0:
            switch (irand() % 5) {
            default:
            case 0:
                motion = DATA(86);
                seq = DATA(87);
                break;
            case 1:
                motion = DATA(319);
                seq = DATA(320);
                break;
            case 2:
                motion = DATA(89);
                seq = DATA(90);
                break;
            case 3:
                motion = DATA(321);
                seq = DATA(322);
                break;
            case 4:
                motion = DATA(323);
                seq = DATA(324);
                break;
            }
            break;
        case 1:
            motion = DATA(86);
            seq = DATA(87);
            break;
        case 2:
            motion = DATA(319);
            seq = DATA(320);
            break;
        case 3:
            motion = DATA(325);
            seq = DATA(326);
            break;
        case 4:
            motion = DATA(89);
            seq = DATA(90);
            break;
        case 5:
            motion = DATA(321);
            seq = DATA(322);
            break;
        case 6:
            motion = DATA(323);
            seq = DATA(324);
            break;
        }
        if (m_pDmgTake) {
            cVec dir = m_pDmgTake->m_HitVec;
            m_Rot.y = capVu0Atan2(dir.x, dir.z) + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        SetMotion(this, motion, seq, 2, 0.0f, 0, 0);
        m_WorkI[0] = 40;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (m_WorkI[0]) {
            m_WorkI[0]--;
        } else {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        if (moveMotion(this)) {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

INCLUDE_ASM(func_00123160);

INCLUDE_ASM(func_00123460);

void pl00::setHandMesh() {
    if (!(m_PlFlag & 0x20)) {
        m_TransFlag |= TRANS_TEX_EXCHANGE;
        setTextureExchange((const u32 *)field_0x284, (const void *)DATA(3), 0);
        if (m_pMeshGodHand) {
            m_pMeshGodHand->m_Flag |= 1;
        }
    } else {
        switch (CoreSave.getCostumeNo()) {
        default:
        case 0:
        case 1:
        case 2:
        case 4:
        case 6:
            m_TransFlag &= ~TRANS_TEX_EXCHANGE;
            if (m_pMeshGodHand) {
                m_pMeshGodHand->m_Flag &= ~1;
            }
            break;
        case 3:
        case 5:
        case 7:
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)field_0x284, (const void *)DATA(3), 1);
            if (m_pMeshGodHand) {
                m_pMeshGodHand->m_Flag |= 1;
            }
            break;
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (m_pMeshHandR[i]) {
            m_pMeshHandR[i]->m_Flag |= 1;
        }
        if (m_pMeshHandL[i]) {
            m_pMeshHandL[i]->m_Flag |= 1;
        }
    }
    MESH *pMesh;
    u32 no = 0;
    if (field_0x3ac & 0x4000) {
        no |= 1;
    }
    if (field_0x3ac & 0x1000) {
        no |= 2;
    }
    switch (no) {
    default:
    case 0:
        pMesh = m_pMeshHandR[0];
        break;
    case 1:
        pMesh = m_pMeshHandR[1];
        break;
    case 2:
        pMesh = m_pMeshHandR[2];
        break;
    case 3:
        pMesh = m_pMeshHandR[3];
        break;
    }
    if (pMesh) {
        pMesh->m_Flag &= ~1;
    }
    no = 0;
    if (field_0x3ac & 0x8000) {
        no |= 1;
    }
    if (field_0x3ac & 0x2000) {
        no |= 2;
    }
    switch (no) {
    default:
    case 0:
        pMesh = m_pMeshHandL[0];
        break;
    case 1:
        pMesh = m_pMeshHandL[1];
        break;
    case 2:
        pMesh = m_pMeshHandL[2];
        break;
    case 3:
        pMesh = m_pMeshHandL[3];
        break;
    }
    if (pMesh) {
        pMesh->m_Flag &= ~1;
    }
}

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

INCLUDE_ASM(moveGodReel__4pl00);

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
            SetEffect(eEffDataType_0, (eEffId)0x19, this, 0, -1, (cObj *)-1);
            break;
        case 1:
        case 3:
        case 5:
        case 7:
            SetEffect(eEffDataType_0, (eEffId)0x75, this, 0, -1, (cObj *)-1);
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
            SetEffect(eEffDataType_0, (eEffId)0x2E, this, 0, -1, (cObj *)-1);
            break;
        case 1:
        case 3:
        case 5:
        case 7:
            SetEffect(eEffDataType_0, (eEffId)0x74, this, 0, -1, (cObj *)-1);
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

INCLUDE_ASM(setOmBF__4pl00);

INCLUDE_ASM(func_00129CC8);

INCLUDE_ASM(func_00129EB0__4pl00);

INCLUDE_ASM(func_0012A108);

INCLUDE_ASM(func_0012A2E0);

INCLUDE_ASM(func_0012A3C0);

INCLUDE_ASM(func_0012A578);

INCLUDE_ASM(func_0012A610);

INCLUDE_ASM(takeWeapon__4pl00);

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

INCLUDE_ASM(throwObj__4pl00);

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
    SetEffect(eEffDataType_0, (eEffId)0x4E, this, 0, 5, (cObj *)-1);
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

INCLUDE_ASM(setGodReelEffect__4pl00);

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
