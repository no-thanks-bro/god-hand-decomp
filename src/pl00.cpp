#include <new>
#include "pl00.h"
#include "Sys.h"
#include "cCollisionSolidManage.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cHeatSys.h"
#include "dbObj.h"
#include "include_asm.h"
#include "mesh.h"
#include "motion.h"
#include "pl01.h"
#include "stageData.h"

#define DATA(no) (m_pData[no] + (u32)m_pData)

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
    field_0x5e0 = 0;
    field_0x5e2 = 0;
    field_0x5f2 = 0;
    field_0x161c = 0;
    field_0x1620 = 0;
    field_0x5fc = 0;
    field_0x640 = 0;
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

INCLUDE_ASM(func_0010A2C8);

INCLUDE_ASM(func_0010A408);

INCLUDE_ASM(func_0010A420);

INCLUDE_ASM(func_0010A438);

INCLUDE_ASM(func_0010B2E8);

INCLUDE_ASM(func_0010B5B8);

INCLUDE_ASM(func_0010B5C8);

INCLUDE_ASM(func_0010B5F0);

INCLUDE_ASM(func_0010B620);

INCLUDE_ASM(func_0010B648);

INCLUDE_ASM(func_0010B670);

INCLUDE_ASM(func_0010B698);

INCLUDE_ASM(func_0010B6B0);

INCLUDE_ASM(func_0010B760);

INCLUDE_ASM(func_0010B780);

INCLUDE_ASM(SubscreenMode__4pl00Ui);

INCLUDE_ASM(SubscreenMotSet__4pl00Ui);

INCLUDE_ASM(func_0010B9C0);

INCLUDE_ASM(CannonGameMode__4pl00Ui);

INCLUDE_ASM(SetCannonReflect__4pl00Uc);

INCLUDE_ASM(SetCannonDamage__4pl00);

INCLUDE_ASM(func_0010BE10);

INCLUDE_ASM(func_0010BE18);

INCLUDE_ASM(func_0010C300);

INCLUDE_ASM(func_0010C5A8);

INCLUDE_ASM(func_0010C930);

INCLUDE_ASM(func_0010CB10);

INCLUDE_ASM(func_0010CC58);

INCLUDE_ASM(func_0010CD38);

INCLUDE_ASM(func_0010D0E0);

INCLUDE_ASM(func_0010D3A8);

INCLUDE_ASM(func_0010DE70);

INCLUDE_ASM(func_0010E230);

INCLUDE_ASM(func_0010E5B8);

INCLUDE_ASM(func_0010EBF8);

INCLUDE_ASM(func_0010EE80);

INCLUDE_ASM(func_0010F1F0);

INCLUDE_ASM(func_0010F4B8);

INCLUDE_ASM(func_0010F720);

INCLUDE_ASM(func_0010FE18);

INCLUDE_ASM(func_0010FF80);

INCLUDE_ASM(func_001101A8);

INCLUDE_ASM(func_00110B20);

INCLUDE_ASM(func_00110E98);

INCLUDE_ASM(func_00111010);

INCLUDE_ASM(func_00111210);

INCLUDE_ASM(func_001114B0);

INCLUDE_ASM(func_00111750);

INCLUDE_ASM(func_00111A20);

INCLUDE_ASM(func_00111DD8);

INCLUDE_ASM(func_001120A8);

INCLUDE_ASM(func_00112318);

INCLUDE_ASM(func_001125A0);

INCLUDE_ASM(func_001127F8);

INCLUDE_ASM(func_00112A48);

INCLUDE_ASM(func_00112CB8);

INCLUDE_ASM(func_00113228);

INCLUDE_ASM(func_001134C8);

INCLUDE_ASM(func_00113768);

INCLUDE_ASM(func_00113A20);

INCLUDE_ASM(func_00113CF8);

INCLUDE_ASM(func_00113F68);

INCLUDE_ASM(func_00114120);

INCLUDE_ASM(func_001142E0);

INCLUDE_ASM(func_00114460);

INCLUDE_ASM(func_00114608);

INCLUDE_ASM(func_00114AC0);

INCLUDE_ASM(func_00114CB8);

INCLUDE_ASM(func_00114E28);

INCLUDE_ASM(func_00115030);

INCLUDE_ASM(func_00115310);

INCLUDE_ASM(func_001156D8);

INCLUDE_ASM(func_001158E8);

INCLUDE_ASM(func_00115C00);

INCLUDE_ASM(func_00115F60);

INCLUDE_ASM(func_001160A0);

INCLUDE_ASM(func_001161E0);

INCLUDE_ASM(func_001162C0);

INCLUDE_ASM(func_001169D8);

INCLUDE_ASM(func_00116A88);

INCLUDE_ASM(func_00117600);

INCLUDE_ASM(func_001177F8);

INCLUDE_ASM(func_001179C8);

INCLUDE_ASM(func_00117F78);

INCLUDE_ASM(func_00118158);

INCLUDE_ASM(func_00118690);

INCLUDE_ASM(func_00118B68);

INCLUDE_ASM(func_001191A0);

INCLUDE_ASM(func_00119750);

INCLUDE_ASM(func_00119BF0);

INCLUDE_ASM(func_0011A060);

INCLUDE_ASM(func_0011A2C0);

INCLUDE_ASM(func_0011A530);

INCLUDE_ASM(func_0011A660);

INCLUDE_ASM(func_0011A820);

INCLUDE_ASM(func_0011A8F8);

INCLUDE_ASM(func_0011AAA0);

INCLUDE_ASM(func_0011AC80);

INCLUDE_ASM(func_0011ADD8);

INCLUDE_ASM(func_0011B280);

INCLUDE_ASM(func_0011B3E8);

INCLUDE_ASM(func_0011B5F8);

INCLUDE_ASM(func_0011B900);

INCLUDE_ASM(func_0011BAF8);

INCLUDE_ASM(func_0011BF20);

INCLUDE_ASM(func_0011C348);

INCLUDE_ASM(func_0011C608);

INCLUDE_ASM(func_0011C988);

INCLUDE_ASM(func_0011CEE8);

INCLUDE_ASM(func_0011D198);

INCLUDE_ASM(func_0011D4B0);

INCLUDE_ASM(func_0011DA30);

INCLUDE_ASM(func_0011DE30);

INCLUDE_ASM(func_0011E1E0);

INCLUDE_ASM(func_0011E748);

INCLUDE_ASM(func_0011ECB0);

INCLUDE_ASM(func_0011F0D0);

INCLUDE_ASM(func_0011F438);

INCLUDE_ASM(func_0011F810);

INCLUDE_ASM(func_0011FD10);

INCLUDE_ASM(func_001205D8);

INCLUDE_ASM(func_001209A0);

INCLUDE_ASM(func_00120BC0);

INCLUDE_ASM(func_00120E00);

INCLUDE_ASM(func_001212D0);

INCLUDE_ASM(func_001215C8);

INCLUDE_ASM(func_00121798);

INCLUDE_ASM(func_00121AC0);

INCLUDE_ASM(func_00121E88);

INCLUDE_ASM(func_00122140);

INCLUDE_ASM(func_001223F8);

INCLUDE_ASM(func_001228D8);

INCLUDE_ASM(func_00122A50);

INCLUDE_ASM(func_00122C48);

INCLUDE_ASM(func_00122D18);

INCLUDE_ASM(func_00122E90);

INCLUDE_ASM(func_00123160);

INCLUDE_ASM(func_00123460);

INCLUDE_ASM(func_001236E8);

INCLUDE_ASM(func_00123908);

INCLUDE_ASM(func_00123938);

INCLUDE_ASM(func_00124540);

INCLUDE_ASM(func_00124C30);

INCLUDE_ASM(func_00124E58);

INCLUDE_ASM(func_00124E68);

INCLUDE_ASM(setPartsCam__4pl00);

INCLUDE_ASM(clearMotionCam__4pl00UiUi);

INCLUDE_ASM(ckMotionCam__4pl00);

INCLUDE_ASM(func_00124FD8);

INCLUDE_ASM(func_00125048);

INCLUDE_ASM(func_00125F38);

INCLUDE_ASM(func_00126770);

INCLUDE_ASM(func_001267F8);

INCLUDE_ASM(func_00126820);

INCLUDE_ASM(func_001268B0);

INCLUDE_ASM(func_001268F0);

INCLUDE_ASM(func_00126918);

INCLUDE_ASM(func_001269E0);

INCLUDE_ASM(func_00129430);

INCLUDE_ASM(func_00129578);

INCLUDE_ASM(func_00129630);

INCLUDE_ASM(func_00129718__FP7cPlBaseP5cEm00i);

INCLUDE_ASM(func_001299F0);

INCLUDE_ASM(func_00129BA0);

INCLUDE_ASM(func_00129CC8);

INCLUDE_ASM(func_00129EB0);

INCLUDE_ASM(func_0012A108);

INCLUDE_ASM(func_0012A2E0);

INCLUDE_ASM(func_0012A3C0);

INCLUDE_ASM(func_0012A578);

INCLUDE_ASM(func_0012A610);

INCLUDE_ASM(func_0012A8D8);

INCLUDE_ASM(func_0012AC28);

INCLUDE_ASM(DiscardWeapon__4pl00);

INCLUDE_ASM(func_0012AC98);

INCLUDE_ASM(func_0012AFE8);

INCLUDE_ASM(func_0012B2E0);

INCLUDE_ASM(func_0012B328);

INCLUDE_ASM(func_0012B5C0);

INCLUDE_ASM(func_0012B618);

INCLUDE_ASM(func_0012B928);

INCLUDE_ASM(DiscardThrowObj__4pl00);

INCLUDE_ASM(CkSubScreen__4pl00);

INCLUDE_ASM(func_0012BAF0);

INCLUDE_ASM(func_0012BB38);

INCLUDE_ASM(Trans_Extra__4pl00);

INCLUDE_ASM(func_0012BC00);

INCLUDE_ASM(ckAtkActBtnEnable__4pl00);

INCLUDE_ASM(func_0012BFB8);

INCLUDE_ASM(func_0012C000);

INCLUDE_ASM(setEventWait__4pl00);

INCLUDE_ASM(addDamage__4pl00i);

INCLUDE_ASM(setVib__4pl00Ui);

INCLUDE_ASM(reset__4pl00);

INCLUDE_ASM(func_0012C4F0);

INCLUDE_ASM(func_0012C530);

INCLUDE_ASM(changePl03__4pl00i);

INCLUDE_ASM(func_0012C708);

INCLUDE_ASM(func_0012C748);

INCLUDE_ASM(func_0012C758);

INCLUDE_ASM(setSuspend__4pl00b);

INCLUDE_ASM(setPaper__4pl00);

INCLUDE_ASM(func_0012CA48);

INCLUDE_ASM(func_0012CA60);

INCLUDE_ASM(func_0012CAE0);

INCLUDE_ASM(func_0012CC00);

INCLUDE_ASM(func_0012CC70);

INCLUDE_ASM(setJump__4pl00f);

INCLUDE_ASM(setIgnition__4pl00RC4cVecf);

INCLUDE_ASM(setPyramidIn__4pl00);

INCLUDE_ASM(func_0012CDF0);

INCLUDE_ASM(lookCliff__4pl00RC4cVecf);

INCLUDE_ASM(setPos__4pl00RC4cVec);

INCLUDE_ASM(func_0012CED8);

INCLUDE_ASM(func_0012CEF0);
