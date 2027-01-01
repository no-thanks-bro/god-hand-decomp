#include "pl00.h"
#include "CasinoWork.h"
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
#include "cEm6b.h"
#include "cEm6c.h"
#include "cEma2.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cHeatSys.h"
#include "cOm60.h"
#include "cOmThrow.h"
#include "cOmWeapon.h"
#include "cOmbb.h"
#include "cOmbe.h"
#include "cSceAtManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "capVu0.h"
#include "cDataManager.h"
#include "cObjBaseArray.h"
#include "dbObj.h"
#include "fpu.h"
#include "manParts.h"
#include "math.h"
#include "mesh.h"
#include "moji.h"
#include "motion.h"
#include "mtx.h"
#include "pad.h"
#include "pl01.h"
#include "pl03.h"
#include "range.h"
#include "rnd.h"
#include "setScrollFlagScrollLayer.h"
#include "stageData.h"
#include "string.h"
#include "turn.h"

#define SYS_DATA(no) (Sys.m_pSysData[no] + (u32)Sys.m_pSysData)

/* the damage of the blows, by the number of the skill */
PL_SKILL_POWER pl_skill_power_tbl[PL_SKILL_NUM] = {
    {{3}}, /* PL_SKILL_LEFT_JAB_1 */
    {{6}}, /* PL_SKILL_LEFT_JAB_2 */
    {{10}}, /* PL_SKILL_LEFT_JAB_3 */
    {{3, 3, 3, 3, 3}}, /* PL_SKILL_MACH_SPEED_JAB_1 */
    {{4}}, /* PL_SKILL_STRAIGHT_1 */
    {{8}}, /* PL_SKILL_STRAIGHT_2 */
    {{15}}, /* PL_SKILL_STRAIGHT_3 */
    {{8}}, /* PL_SKILL_LONG_STRAIGHT_1 */
    {{16}}, /* PL_SKILL_LONG_STRAIGHT_2 */
    {{24}}, /* PL_SKILL_LONG_STRAIGHT_3 */
    {{4}}, /* PL_SKILL_LEFT_HOOK_1 */
    {{9}}, /* PL_SKILL_LEFT_HOOK_2 */
    {{15}}, /* PL_SKILL_LEFT_HOOK_3 */
    {{6}}, /* PL_SKILL_UPPERCUT_1 */
    {{12}}, /* PL_SKILL_UPPERCUT_2 */
    {{20}}, /* PL_SKILL_UPPERCUT_3 */
    {{10}}, /* PL_SKILL_CHOP */
    {{4, 4}}, /* PL_SKILL_ELBOW_SPIN_1 */
    {{8, 8}}, /* PL_SKILL_ELBOW_SPIN_2 */
    {{12, 12}}, /* PL_SKILL_ELBOW_SPIN_3 */
    {{10}}, /* PL_SKILL_PAY_UP */
    {{20}}, /* PL_SKILL_REALLY_PAY_UP */
    {{30}}, /* PL_SKILL_PAY_UP_NOW */
    {{9}}, /* PL_SKILL_PIMP_HAND */
    {{18}}, /* PL_SKILL_PIMP_SMACK */
    {{28}}, /* PL_SKILL_GODLY_SMACK */
    {{6}}, /* PL_SKILL_LOW_KICK_1 */
    {{12}}, /* PL_SKILL_LOW_KICK_2 */
    {{20}}, /* PL_SKILL_GODLY_LOW_KICK */
    {{12}}, /* PL_SKILL_RIGHT_ROUNDHOUSE_1 */
    {{20}}, /* PL_SKILL_RIGHT_ROUNDHOUSE_2 */
    {{28}}, /* PL_SKILL_RIGHT_ROUNDHOUSE_3 */
    {{18}}, /* PL_SKILL_LEFT_ROUNDHOUSE */
    {{4}}, /* PL_SKILL_SPINNING_BACKFIST */
    {{8}}, /* PL_SKILL_BACKFIST_STRIKE_1 */
    {{20, 20}}, /* PL_SKILL_DOUBLE_SPIN_KICK */
    {{15}}, /* PL_SKILL_MULE_KICK */
    {{10}}, /* PL_SKILL_HIGH_SIDE_KICK_1 */
    {{26}}, /* PL_SKILL_ROLLING_SOBAT */
    {{18}}, /* PL_SKILL_HAYMAKER_1 */
    {{16}}, /* PL_SKILL_HIGH_KICK */
    {{9}}, /* PL_SKILL_KNEE_STRIKE */
    {{5, 5, 5}}, /* PL_SKILL_HIGH_SNAP_KICK */
    {{6, 6, 6}}, /* PL_SKILL_TRIPLE_SIDE_KICK */
    {{8, 8, 8}}, /* PL_SKILL_FLYING_TRIPLE */
    {{25}}, /* PL_SKILL_STEP_BACK_KICK */
    {{16}}, /* PL_SKILL_FIST_OF_JUSTICE */
    {{6}}, /* PL_SKILL_REVERSE_SWEEP */
    {{36}}, /* PL_SKILL_BACK_ROUNDHOUSE */
    {{18}}, /* PL_SKILL_SPINNING_SOBAT */
    {{14}}, /* PL_SKILL_SOMERSAULT */
    {{16, 24}}, /* PL_SKILL_ONE_TWO_PUNCH */
    {{25}}, /* PL_SKILL_BARREL_ROLL_KICK */
    {{12}}, /* PL_SKILL_EXPERT_SOBAT */
    {{20}}, /* PL_SKILL_DASHING_SOBAT */
    {{20}}, /* PL_SKILL_HAND_PLANT_KICK */
    {{28}}, /* PL_SKILL_HIGH_CROSS_KICK */
    {{28}}, /* PL_SKILL_FLYING_KNEE */
    {{6, 6, 10}}, /* PL_SKILL_ELBOW_VORTEX */
    {{25}}, /* PL_SKILL_FOREARM_SMASH_1 */
    {{60}}, /* PL_SKILL_PALM_SMASH */
    {{30}}, /* PL_SKILL_REVERSE_HELL_KICK */
    {{5, 10}}, /* PL_SKILL_DOUBLE_SNAP_KICK */
    {{5, 5, 7}}, /* PL_SKILL_SUGAR_GENE_COMBO */
    {{6, 6, 10}}, /* PL_SKILL_FLOATING_BUTTERFLY */
    {{8, 8, 10}}, /* PL_SKILL_STINGING_BEE */
    {{4, 4, 6}}, /* PL_SKILL_PUNCH_RUSH */
    {{3, 4}}, /* PL_SKILL_CHIN_MUSIC */
    {{100}}, /* PL_SKILL_INVINCIBLE_FIST */
    {{10}}, /* PL_SKILL_RIGHT_HIGH_KNEE */
    {{18}}, /* PL_SKILL_DRUNKEN_TWIST */
    {{9}}, /* PL_SKILL_DRUNKEN_FIST_1 */
    {{10, 10, 10}}, /* PL_SKILL_DRUNKEN_SWEEP */
    {{35}}, /* PL_SKILL_TOE_TOUCH_KICK */
    {{25}}, /* PL_SKILL_DRUNKEN_FALL */
    {{25}}, /* PL_SKILL_HEEL_DROP */
    {{8}}, /* PL_SKILL_SIDE_SWIPE */
    {{8}}, /* PL_SKILL_CHIN_ROCKER */
    {{23}}, /* PL_SKILL_ROCKET_UPPERCUT */
    {{22}}, /* PL_SKILL_OVERHEAD_BLOW */
    {{19}}, /* PL_SKILL_STOMPING_FIST */
    {{15}}, /* PL_SKILL_RIGHT_TWISTER */
    {{12}}, /* PL_SKILL_LEFT_TWISTER */
    {{10, 15}}, /* PL_SKILL_HALF_MOON_KICK */
    {{2}}, /* PL_SKILL_GUARD_BREAKER_1 */
    {{6}}, /* PL_SKILL_CHARGED_PUNCH_1 */
    {{5}}, /* PL_SKILL_SHORT_UPPERCUT_1 */
    {{10}}, /* PL_SKILL_SHORT_UPPERCUT_2 */
    {{15}}, /* PL_SKILL_SHORT_UPPERCUT_3 */
    {{5}}, /* PL_SKILL_RIGHT_HOOK_1 */
    {{9}}, /* PL_SKILL_RIGHT_HOOK_2 */
    {{14}}, /* PL_SKILL_RIGHT_HOOK_3 */
    {{10}}, /* PL_SKILL_GRANNY_SMACKER */
    {{10}}, /* PL_SKILL_YES_MAN_KABLAAM */
    {{20}}, /* PL_SKILL_JAB_OF_GOD */
    {{25}}, /* PL_SKILL_GODLY_STRAIGHT */
    {{30}}, /* PL_SKILL_GOD_HOOK */
    {{35}}, /* PL_SKILL_GOD_UPPERCUT */
    {{20}}, /* PL_SKILL_GODLY_CHOP */
    {{40}}, /* PL_SKILL_FIST_OF_GOD */
    {{20}}, /* PL_SKILL_HIGH_SIDE_KICK_2 */
    {{30}}, /* PL_SKILL_HIGH_SIDE_KICK_3 */
    {{6, 6, 6, 6, 6}}, /* PL_SKILL_MACH_SPEED_JAB_2 */
    {{50}}, /* PL_SKILL_FOREARM_SMASH_2 */
    {{35}}, /* PL_SKILL_HAYMAKER_2 */
    {{50}}, /* PL_SKILL_HAYMAKER_OF_GOD */
    {{5}}, /* PL_SKILL_GUARD_BREAKER_2 */
    {{25}}, /* PL_SKILL_GOD_BREAKER */
    {{16}}, /* PL_SKILL_BACKFIST_STRIKE_2 */
    {{18}}, /* PL_SKILL_DRUNKEN_FIST_2 */
    {{8}}, /* PL_SKILL_CHARGED_PUNCH_2 */
    {{12}}, /* PL_SKILL_CHARGED_PUNCH_3 */
    {{16}}, /* PL_SKILL_CHARGED_PUNCH_4 */
    {{30}} /* PL_SKILL_GOD_CHARGED_PUNCH */
};

/* m_Rno0 */
static void (pl00::*R0Table[])() = {
    &pl00::R0_move, &pl00::R0_damage, &pl00::R0_die, &pl00::R0_toMove, &pl00::R0_event, &pl00::R0_subScreen, &pl00::R0_cannon
};

/* m_Rno1 */
static void (pl00::*R1MoveTable[])() = {
    &pl00::R1_wait, &pl00::R1_walk, &pl00::R1_run, &pl00::R1_walkBack,
    &pl00::R1_turnBack, &pl00::R1_turnToTarget, &pl00::R1_dodge, &pl00::R1_weave,
    &pl00::R1_heatStart, &pl00::R1_heatEnd, &pl00::R1_taunt, &pl00::R1_combo,
    &pl00::R1_runAttack, &pl00::R1_weaveAttack, &pl00::R1_downBlow, &pl00::R1_downBlowNext,
    &pl00::R1_airAttack, &pl00::R1_downAttack, &pl00::R1_kickBomb, &pl00::R1_clearFire,
    &pl00::R1_weaponAttack, &pl00::R1_weaponThrow, &pl00::R1_throwObj, &pl00::R1_backAttack,
    &pl00::R1_godHand24, &pl00::R1_godHand25, &pl00::R1_godHand26, &pl00::R1_godHand27,
    &pl00::R1_godHand28, &pl00::R1_godHand29, &pl00::R1_godHand30, &pl00::R1_godHand31,
    &pl00::R1_godHand32, &pl00::R1_godHand33, &pl00::R1_godHand34, &pl00::R1_godHand35,
    &pl00::R1_godHand36, &pl00::R1_godHand37, &pl00::R1_godHand38, &pl00::R1_godHeat,
    &pl00::R1_godHeal, &pl00::R1_godHand41, &pl00::R1_godLevel, &pl00::R1_godReel,
    &pl00::R1_goto, &pl00::R1_takeWeapon, &pl00::R1_createWeapon, &pl00::R1_takeNextWeapon,
    &pl00::R1_takeThrowObj, &pl00::R1_jumpUp, &pl00::R1_jumpDown, &pl00::R1_jump,
    &pl00::R1_ignition, &pl00::R1_lookCliff, &pl00::R1_pyramidIn, &pl00::R1_sucked,
    &pl00::R1_mashBlow, &pl00::R1_catched29, &pl00::R1_catched30, &pl00::R1_catched31,
    &pl00::R1_catched32, &pl00::R1_catched33, &pl00::R1_catched34, &pl00::R1_catched35,
    &pl00::R1_catched36, &pl00::R1_catched37, &pl00::R1_catched38, &pl00::R1_catched39,
    &pl00::R1_catchWeak, &pl00::R1_eventWait, &pl00::R1_changePl03
};

static void (pl00::*R1DamageTable[])() = {
    &pl00::R1_damageLight, &pl00::R1_damageHeavy, &pl00::R1_damageDrop, &pl00::R1_damageDown,
    &pl00::R1_damageStandUp, &pl00::R1_damageTurn, &pl00::R1_damageDizzy, &pl00::R1_fall,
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

/* GUESS: the names of all; for m_CamRate, and the most that he turns in a frame by the left stick */
static f32 MoveRate = 0.88f;
static f32 MoveRateSlow = 0.7f; /* when m_MoveType is 4 */
static f32 SlopeSink = 0.0f; /* how deep he stands in the ground on a slope */
static f32 WaitTurnMax = RAD(6.0f);
static f32 MoveTurnMax = 0.05026548355817795f;
static f32 WaitRate = 0.7f;
static f32 WalkRate = 0.7f;
static f32 RunRate = 0.7f;
static f32 TurnBackRate = 0.5f;
static f32 TurnToTargetRate = 0.5f;
static f32 AlphaNear1 = 1.0f; /* so near he cannot be seen, in the mode 1 of the camera */
static f32 AlphaFar1 = 6.0f;  /* so far he is not transparent */
static f32 AlphaNear = 0.3f;  /* the same two in the mode 0 */
static f32 AlphaFar = 2.1f;
static f32 HeatSpeed = 0.4f;  /* how much the gauge runs down in a frame */
/* the blows of the god reel by what they cost: 1 to 3 god items */
static int ReelCost1[] = {
    COMMAND_DIVINE_SMASH, COMMAND_DIVINE_SMASH_2, COMMAND_GOD_STOMP, COMMAND_GOD_STOMP_2,
    COMMAND_LA_BOMBA, COMMAND_BALL_BUSTER, COMMAND_KUNG_FU_SAMBA, COMMAND_KUNG_FU_TANGO,
    COMMAND_DISCOMBOBULATOR, COMMAND_FACE_RUNNER, COMMAND_TYPHOON_KICK, COMMAND_SHOCKWAVE,
    COMMAND_SHOCKWAVE_2, COMMAND_HEAD_SLICER, COMMAND_ONE_INCH_PUNCH, COMMAND_DEAD_PAN,
    COMMAND_GOD_CHARGE, COMMAND_CHAIN_YANKER, COMMAND_DAISY_CUTTER
};
static int ReelCost2[] = {
    COMMAND_CRESCENT_KICK, COMMAND_DRAGON_KICK, COMMAND_WILD_PITCH, COMMAND_LA_BOMBA_2,
    COMMAND_100_FISTS, COMMAND_ZEN_REVIVAL, COMMAND_HOME_RUN_GOD, COMMAND_SPIRIT_OF_GOD
};
static int ReelCost3[] = {
    COMMAND_SHAOLIN_BLAST, COMMAND_ENLIGHTENMENT
};

pl00::pl00() {
    m_pClassName = "pl00";
    m_pWeapon = 0;
    m_pThrowObj = 0;
    m_pNextWeapon = 0;
    m_pNextThrowObj = 0;
    m_pPaper = 0;
}

pl00::~pl00() {
    g_CollSolidManage.ReleaseUnit(this);
}

bool pl00::isClip() const {
    if (bitCkTop(&Sys.m_StopFlag2, cSys::NOSTOP2_PL)) {
        return true;
    }
    if (cGameObj::isClip()) {
        return true;
    }
    return false;
}

int pl00::Initialize() {
    cPlBase::Initialize();

    const SCR_HEADER *pModel = (const SCR_HEADER *)SearchData(m_pData, "MD", 0);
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
    setupModel(pModel, tex, false, isT3L);

    Sys.m_pPlayer = this;
    m_TransFlag |= TRANS_LIGHT;
    m_pHair = (pl01 *)CreateObj(OBJ_ID_PL01, OBJ_ID_NONE);
    if (m_pHair) {
        if (m_pHair->Initialize()) {
            m_pHair->SetParent(this, MAN_WAIST);
        } else {
            m_pHair = 0;
        }
    }
    setRotationOrder(4);
    KageInit(m_Kage, HUMAN_SHADOWLIST);
    cParts *pParts = getParts(MAN_CAMERA_EYE);
    if (pParts) {
        pParts->m_PartsFlag |= 1 << cParts::PARTS_NO_BLEND;
        pParts->m_PartsFlag |= 1 << cParts::PARTS_CAMERA_EYE;
    }
    pParts = getParts(MAN_CAMERA_TARGET);
    if (pParts) {
        pParts->m_PartsFlag |= 1 << cParts::PARTS_NO_BLEND;
        pParts->m_PartsFlag |= 1 << cParts::PARTS_CAMERA_TARGET;
    }

    g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIGURE, 0.2f);
    g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
    m_HpMax = CoreSave.getVitalMax();
    setHp(CoreSave.getVital());

    m_pDmgTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_PLAYER);
    if (m_pDmgTake) {
        m_DmgColl[0] = m_pDmgTake->AddDamageCollSphere(getParts(MAN_BELLY)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
        m_DmgColl[1] = m_pDmgTake->AddDamageCollSphere(getParts(MAN_NECK)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
        m_DmgColl[2] = m_pDmgTake->AddDamageCollSphere(getParts(MAN_KNEE_R)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
        m_DmgColl[3] = m_pDmgTake->AddDamageCollSphere(getParts(MAN_KNEE_L)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 0.25f);
    }
    m_DmgGive[0].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    m_DmgGive[0].m_Coll = m_DmgGive[0].m_pGive->AddDamageCollCylinder(m_Mtx, cVec(0.0f, 0.5f, 0.0f), cVec(0.0f, 0.0f, 0.0f), 1.0f, 1.0f);
    m_DmgGive[0].m_pGive->SetDamageCollActive(false);
    m_DmgGive[1].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    m_DmgGive[1].m_Coll = m_DmgGive[1].m_pGive->AddDamageCollCylinder(m_Mtx, cVec(0.0f, 1.3f, 0.2f), cVec(PI / 2, 0.0f, 0.0f), 0.5f, 0.2f);
    m_DmgGive[1].m_pGive->SetDamageCollActive(false);
    m_DmgGive[2].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    m_DmgGive[2].m_Coll = m_DmgGive[2].m_pGive->AddDamageCollCylinder(m_Mtx, cVec(0.0f, 0.8f, 0.2f), cVec(PI / 2, 0.0f, 0.0f), 0.5f, 0.2f);
    m_DmgGive[2].m_pGive->SetDamageCollActive(false);
    m_DmgGive[3].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    m_DmgGive[3].m_Coll = m_DmgGive[3].m_pGive->AddDamageCollCylinder(m_Mtx, cVec(0.0f, 1.0f, -0.2f), cVec(-PI / 2, 0.0f, 0.0f), 5.0f, 0.3f);
    m_DmgGive[3].m_pGive->SetDamageCollActive(false);
    m_DmgGive[4].m_pGive = g_DmgManage.CreateDamageGive(DMG_KIND_PLAYER, this);
    m_DmgGive[4].m_Coll = m_DmgGive[4].m_pGive->AddDamageCollBox(m_Mtx, cVec(0.0f, 1.3f, 0.0f), cVec(0.0f, 0.0f, 0.0f), cVec(1.0f, 0.5f, 1.0f));
    m_DmgGive[4].m_pGive->SetDamageCollActive(false);

    m_pMeshGodHand = 0;
    switch (CoreSave.getCostumeNo()) {
    default:
    case COSTUME_ORIGINAL:
    case COSTUME_DEVIL_HAND:
    case COSTUME_KARATE:
    case COSTUME_CARNIVAL:
        m_pMeshGodHand = getMeshPtr("GH_00");
        break;
    case COSTUME_ORIGINAL_END:
    case COSTUME_DEVIL_HAND_END:
    case COSTUME_KARATE_END:
    case COSTUME_CARNIVAL_END:
        m_pMeshGodHand = getMeshPtr("GH_00");
        if (m_pMeshGodHand) {
            m_pMeshGodHand->m_Flag |= MESH::NO_DISP;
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

    MESH *pMesh;
    switch (CoreSave.getCostumeNo()) {
    default:
    case COSTUME_ORIGINAL:
        pMesh = getMeshPtr("cort");
        if (pMesh) {
            pMesh->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[0]) {
            m_pMeshHandL[0]->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[1]) {
            m_pMeshHandL[1]->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[2]) {
            m_pMeshHandL[2]->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[3]) {
            m_pMeshHandL[3]->m_Flag2 |= MESH::TEX_KEEP;
        }
        break;
    case COSTUME_ORIGINAL_END:
    case COSTUME_DEVIL_HAND_END:
        break;
    case COSTUME_DEVIL_HAND:
        pMesh = getMeshPtr("L_arm");
        if (pMesh) {
            pMesh->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[0]) {
            m_pMeshHandL[0]->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[1]) {
            m_pMeshHandL[1]->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[2]) {
            m_pMeshHandL[2]->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[3]) {
            m_pMeshHandL[3]->m_Flag2 |= MESH::TEX_KEEP;
        }
        break;
    case COSTUME_KARATE:
    case COSTUME_CARNIVAL:
        pMesh = getMeshPtr("GHA_01");
        if (pMesh) {
            pMesh->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[0]) {
            m_pMeshHandL[0]->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[1]) {
            m_pMeshHandL[1]->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[2]) {
            m_pMeshHandL[2]->m_Flag2 |= MESH::TEX_KEEP;
        }
        if (m_pMeshHandL[3]) {
            m_pMeshHandL[3]->m_Flag2 |= MESH::TEX_KEEP;
        }
        pMesh = getMeshPtr("ZglabR");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case COSTUME_KARATE_END:
    case COSTUME_CARNIVAL_END:
        pMesh = getMeshPtr("ZglabR");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("ZglabL");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    }

    field_0x5dc = m_MotionSpeed;
    m_PlFlag |= PLFLAG_HEAT_END;
    m_Gravity = 0.02f;
    m_SpeedY = 0.0f;
    m_ComboCnt = 0;
    m_ComboNo = 0;
    m_HandEffNo = 0;
    m_AttackSe = SND_ID_0;
    m_LoopSe = SND_ID_0;
    m_PowerUpTime = 0;
    m_pTarget = 0;
    m_pGodReelEm = 0;
    setRno(this, R0_MOVE, R1_WAIT, 0, 0);
    SetMotion(this, DATA(10), DATA(10), 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    g_HeatSys.SetHeatMode(0);
    m_Skill = PL_SKILL_NUM;
    m_SkillOld = PL_SKILL_NUM;
    m_PosOld = *m_pPos;
    m_PosOld2 = m_PosOld;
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
    m_FloorMove.x = 0.0f;
    m_FloorMove.y = 0.0f;
    m_FloorMove.z = 0.0f;
    m_WindPow = 0.0f;
    m_pNearEm = 0;
    return 1;
}

void pl00::Move() {
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_PL)) {
        return;
    }
    if (g_DmgManage.CkHitStop()) {
        return;
    }
    f32 pow = m_StickPowL;
    m_StickPowL = Sys.m_Key.m_Lx * Sys.m_Key.m_Lx + Sys.m_Key.m_Ly * Sys.m_Key.m_Ly;
    m_StickAngL = capVu0Atan2(-Sys.m_Key.m_Lx, Sys.m_Key.m_Ly);
    m_StickAngAbsL = absF(m_StickAngL);
    if (pow <= 100.0f && m_StickPowL > 100.0f) {
        m_StickPushL = 1;
    } else {
        m_StickPushL = 0;
    }
    if (pow <= 10000.0f && m_StickPowL > 10000.0f) {
        m_StickPushFullL = 1;
    } else {
        m_StickPushFullL = 0;
    }
    if (m_StickPowL > 100.0f) {
        m_StickOnL = 1;
    } else {
        m_StickOnL = 0;
    }
    pow = m_StickPowR;
    m_StickPowR = Sys.m_Key.m_Rx * Sys.m_Key.m_Rx + Sys.m_Key.m_Ry * Sys.m_Key.m_Ry;
    m_StickAngR = capVu0Atan2(-Sys.m_Key.m_Rx, Sys.m_Key.m_Ry);
    m_StickAngAbsR = absF(m_StickAngR);
    if (pow <= 100.0f && m_StickPowR > 100.0f) {
        m_StickPushR = 1;
    } else {
        m_StickPushR = 0;
    }
    if (m_StickPowR > 100.0f) {
        m_StickOnR = 1;
    } else {
        m_StickOnR = 0;
    }
    if (m_DizzyTime) {
        m_DizzyTime--;
    } else {
        m_DizzyPoint = 0;
    }
    if (m_PushAction) {
        m_PushAction--;
    }
    if (m_PushSquare) {
        m_PushSquare--;
    }
    if (m_PushTriangle) {
        m_PushTriangle--;
    }
    if (m_PushCross) {
        m_PushCross--;
    }
    if (m_PushR1) {
        m_PushR1--;
    }
    if (m_PushCircle) {
        m_PushCircle--;
    }
    if (m_DoublePush) {
        m_DoublePush--;
    }
    if (m_DoublePushWait) {
        m_DoublePushWait--;
    }
    if (m_WorkTime != 0.0f) {
        m_WorkTime -= 1.0f;
    }
    m_WindPow = 0.0f;
    if (m_PowerUpTime) {
        m_PowerUpTime--;
        if (m_PowerUpTime <= 0) {
            KillEffect(Getplayer(), 5, eEspEraseMode_Both);
        }
    }
    int stage = Sys.m_Stage;
    if ((CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) || g_Sce->m_IsExtraGame) {
        stage = g_EmManage.m_LevelStage;
    }
    m_AttackRate = 1.0f;
    switch (stage) {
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
    if (Sys.m_Pad[0].m_Push & PAD_SQUARE) {
        m_PushSquare = 3;
    }
    if (Sys.m_Pad[0].m_Push & PAD_TRIANGLE) {
        m_PushTriangle = 3;
    }
    if (Sys.m_Pad[0].m_Push & PAD_CIRCLE) {
        m_PushCircle = 3;
    }
    if (Sys.m_Pad[0].m_Push & PAD_CROSS) {
        m_PushCross = 3;
    }
    if (Sys.m_Pad[0].m_Push & PAD_R1) {
        m_PushR1 = 3;
    }
    u32 push;
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        push = Sys.m_Pad[0].m_Push & PAD_CROSS;
    } else {
        push = Sys.m_Pad[0].m_Push & PAD_TRIANGLE;
    }
    if (push) {
        m_PushAction = 3;
    }
    if (m_StickPushFullL && m_StickAngAbsL < PI / 3.0f) {
        if (m_DoublePushWait) {
            m_DoublePushWait = 0;
            m_DoublePush = 2;
        } else {
            m_DoublePushWait = 10;
        }
    }
    checkPushLog();
    cVec dir;
    dir = pCamWork->m_Target - pCamWork->m_Pos;
    f32 z = dir.z;
    m_CamDir = capVu0Atan2(dir.x, z);
    if (m_StickOnL) {
        m_JoyDir = Adjust_theta(m_CamDir + m_StickAngL);
    }
    printf(8, 16, 40, 280, 0, 25, "CamDir = %f", m_CamDir);
    printf(8, 16, 40, 300, 0, 25, "JoyDir = %f", m_JoyDir);
    if (m_TargetTime) {
        m_TargetTime--;
    }
    if (m_StickOffTime) {
        m_StickOffTime--;
    }
    if (m_WalkTime) {
        m_WalkTime--;
    }
    if (m_RunTime) {
        m_RunTime--;
    }
    if (m_DodgeTime) {
        m_DodgeTime--;
    }
    if (m_SkillNoHitTime) {
        m_SkillNoHitTime--;
    }
    if (m_DmgCollOffTime) {
        m_DmgCollOffTime--;
    }
    checkTarget(0);
    if (m_pNearEm) {
        m_pNearEm = (cEmBase *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 26.0f, RAD(35.0f), 0, 0, 0);
        if (m_pNearEm == 0) {
            m_pNearEm = (cEmBase *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 10.0f, PI, 0, 0, 0);
        }
    } else {
        m_pNearEm = (cEmBase *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 24.0f, PI / 6.0f, 0, 0, 0);
        if (m_pNearEm == 0) {
            m_pNearEm = (cEmBase *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 8.0f, PI, 0, 0, 0);
        }
    }
    if (m_MoveType == 4) {
        m_CamRate = MoveRateSlow;
    } else {
        m_CamRate = MoveRate;
    }
    moveHeat();
    checkDamage();
    m_PlFlag &= PLFLAG_LAST;
    g_CollSolidManage.SetActive(this, true);
    m_ModelFlag &= ~MODEL_CLIP_OFF;
    clearAttackColl();
    m_DamageRate = 1.0f;
    (this->*R0Table[m_Rno0])();
    if (g_HeatSys.m_HeatMode) {
        m_MutekiTime = 5.0f;
    }
    if (m_pDmgTake) {
        if (m_DmgCollOffTime) {
            m_pDmgTake->SetDamageCollActive(m_DmgColl[0], false);
            m_pDmgTake->SetDamageCollActive(m_DmgColl[1], false);
            m_pDmgTake->SetDamageCollActive(m_DmgColl[2], false);
        } else {
            m_pDmgTake->SetDamageCollActive(m_DmgColl[0], true);
            m_pDmgTake->SetDamageCollActive(m_DmgColl[1], true);
            m_pDmgTake->SetDamageCollActive(m_DmgColl[2], true);
        }
    }
    moveDizzyEffect();
    setHandMesh();
    checkPlCamera();
    cVec pos;
    pos = *m_pPos;
    g_CollSolidManage.ChkHit(this);
    bool isWall = isFlagClear(m_PlFlag, PLFLAG_PL03);
    if (m_PlFlag & PLFLAG_NO_WALL) {
        isWall = false;
    }
    if (isWall) {
        cVec hit;
        AK_HIT_INFO *pInfo;
        if (ChkCollScrWall(*this, 0.4f, &hit, m_PlFlag & PLFLAG_NO_GROUND ? AK_HIT_INFO::FLAG_NO_PLAYER | AK_HIT_INFO::FLAG_FLY | AK_HIT_INFO::FLAG_CLIMB : AK_HIT_INFO::FLAG_NO_PLAYER, &pInfo, 0, 0)) {
            m_pPos->x = hit.x;
            m_pPos->z = hit.z;
        }
    }
    m_FloorAttr = 0;
    m_GroundNormal.x = 0.0f;
    m_GroundNormal.y = 1.0f;
    m_GroundNormal.z = 0.0f;
    if (!(m_PlFlag & PLFLAG_NO_GROUND)) {
        f32 y = m_pPos->y;
        cVec hit;
        AK_HIT_INFO *pInfo;
        if (ChkCollScrGround(*this, 20.0f, &hit, &m_GroundNormal, &pInfo)) {
            y = hit.y;
            m_FloorAttr = pInfo->m_Material;
        } else {
            m_GroundNormal.x = 0.0f;
            m_GroundNormal.y = 1.0f;
            m_GroundNormal.z = 0.0f;
        }
        if (m_SpeedY == 0.0f) {
            if (m_pPos->y < y + 0.4f) {
                m_pPos->y = y;
                m_SpeedY = 0.0f;
            } else {
                m_SpeedY -= m_Gravity;
                m_pPos->y += m_SpeedY;
            }
        } else {
            m_SpeedY -= m_Gravity;
            m_pPos->y += m_SpeedY;
        }
        if (m_pPos->y < y) {
            m_pPos->y = y;
            m_SpeedY = 0.0f;
        }
    }
    SetSeqEffect();
    m_IKFlag &= ~IK_OFF;
    if ((m_SeqFlag & (SEQ_AIR | SEQ_NO_IK)) || (m_PlFlag & PLFLAG_NO_GROUND)) {
        m_IKFlag |= IK_OFF;
    }
    m_IKFlag &= ~IK_NO_LIFT;
    if (m_PlFlag & PLFLAG_NO_LIFT) {
        m_IKFlag |= IK_NO_LIFT;
    }
    cParts *pRoot = getParts(0);
    if (pRoot) {
        m_GroundNormal = m_GroundNormal.normalize();
        f32 sink = (1.0f - m_GroundNormal.y) * 1.2f * 0.5f;
        if (sink > 0.06f) {
            sink = 0.06f;
        }
        if (m_SeqFlag & (SEQ_AIR | SEQ_DOWN)) {
            sink = 0.0f;
        }
        SlopeSink = SlopeSink * 0.85f + sink * 0.15f;
        if (SlopeSink < 0.0f) {
            SlopeSink = 0.0f;
        }
        pRoot->m_pLocalPos->y -= SlopeSink;
    }
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    moveAlpha();
    m_FramePosDiff = *m_pPos - pos;
    m_PosOld2 = m_PosOld;
    m_PosOld = *m_pPos;
    endGodReelEffect();
    CoreSave.calcVitalMax();
    m_HpMax = CoreSave.getVitalMax();
    CoreSave.setVital(m_Hp);
    g_HeatSys.SetHeatGageMax(120.0f);
    if (m_pWeapon || m_pThrowObj) {
        Cockpit->m_PrintData.setFlag1();
    }
    switch (CoreSave.getCostumeNo()) {
    case COSTUME_KARATE:
    case COSTUME_KARATE_END:
        m_WindPow = 0.0f;
        break;
    }
}

void pl00::checkDamage() {
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_PL_NO_DAMAGE) || checkFallDamage()) {
        return;
    }
    if (m_pDmgTake && flagTest(m_pDmgTake->m_TakeFlag, cDamageTake::TAKE_HIT) && !(m_MutekiTime > 0.0f)) {
        cGameObj *pEm = m_pDmgTake->m_pHitObj;
        m_DodgeTime = 0;
        int damage = m_pDmgTake->m_Damage;
        m_DownDamage = 0;
        switch (m_pDmgTake->getDamageNo()) {
        case DAMAGE_NO_PL_HEAVY:
        default:
            break;
        case DAMAGE_NO_PL_DOWN:
        case DAMAGE_NO_PL_DOWN_RANDOM:
        case DAMAGE_NO_PL_DOWN1:
        case DAMAGE_NO_PL_DOWN2:
        case DAMAGE_NO_PL_DOWN3:
        case DAMAGE_NO_PL_DOWN4:
        case DAMAGE_NO_PL_DOWN5:
        case DAMAGE_NO_PL_DOWN6:
        case DAMAGE_NO_BOMB1:
        case DAMAGE_NO_BOMB2:
        case DAMAGE_NO_BOMB3:
            m_DownDamage = damage / 4;
            damage -= m_DownDamage;
            break;
        case DAMAGE_NO_KILL:
            damage = 100;
            break;
        }
        addDamage(damage);
        if (damage > 0) {
            switch (m_pDmgTake->getDamageNo()) {
            case DAMAGE_NO_PL_HEAVY:
            case DAMAGE_NO_PL_HEAVY_SHOCK:
            case DAMAGE_NO_PL_LIGHT:
                CoreSave.addGameLevelPoint(-160);
                break;
            case DAMAGE_NO_PL_DOWN_SHOCK:
            case DAMAGE_NO_PL_DOWN6:
            default:
                CoreSave.addGameLevelPoint(-320);
                break;
            }
        }
        int blk = m_pDmgTake->m_SeBlk;
        s16 no = m_pDmgTake->m_SeNo;
        cGameObj *pObj = m_pDmgTake->m_pHitObj;
        if (~blk) {
            Snd.SeCall((eSeBlk)blk, no, *this, pObj, 0, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_CORE, 110, *this, 0, 0, 0, 0);
        }
        cGameObj *pHitObj = m_pDmgTake->m_pHitObj;
        switch (m_pDmgTake->getDamageNo()) {
        case DAMAGE_NO_PL_HEAVY_BLADE:
        case DAMAGE_NO_PL_DOWN_BLADE:
            if (pHitObj && strcmp("cEm00", pHitObj->m_pClassName) == 0) {
                cOmWeapon *pWeapon = ((cEm00 *)pHitObj)->m_pHandWeapon;
                if (pWeapon && (pWeapon->m_Id == OBJ_ID_OM63 || pWeapon->m_Id == OBJ_ID_OMB7)) {
                    Snd.SeCall(SE_BLK_CORE, SE_NO_HIT_OM63, *this, 0, 0, 0, 0);
                }
            }
            break;
        }
        Snd.SeStop(m_LoopSe);
        m_LoopSe = SND_ID_0;
        if (m_pDmgTake->m_DamageNo == DAMAGE_NO_BOMB3) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_SHOCK, *this, 0, 0, 0, 0);
        }
        switch (m_pDmgTake->getDamageNo()) {
        default: {
            cParts *pParts = getParts(MAN_HEAD);
            if (pParts) {
                SetEffectPos(eEffDataType_Core, eEffId_3, 0, *pParts->m_pPos, 1.0f, -1);
            }
            break;
        }
        case DAMAGE_NO_PL_HEAVY_SHOCK:
        case DAMAGE_NO_PL_DOWN_SHOCK:
            SetEffect(eEffDataType_Core, eEffId_4B, this, 0, -1, EFF_OWNER_SAME);
            Snd.SeCall(SE_BLK_CORE, SE_NO_SHOCK, *this, 0, 0, 0, 0);
            break;
        case DAMAGE_NO_PL_SCREEN1:
            SetEffect(eEffDataType_Em00, eEffId_2A, 0, 0, -1, EFF_OWNER_SAME);
            if (pEm) {
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(pEm) + 0x1F, *this, pObj, 0, 0, 0);
            }
            break;
        case DAMAGE_NO_PL_SCREEN2:
            SetEffect(eEffDataType_Em50, eEffId_0E, 0, 0, -1, EFF_OWNER_SAME);
            if (pEm) {
                Snd.SeCall(SE_BLK_EM, 54, *this, pObj, 0, 0, 0);
            }
            break;
        case DAMAGE_NO_PL_SCREEN3:
            SetEffect(eEffDataType_Em0b, eEffId_0E, 0, 0, -1, EFF_OWNER_SAME);
            if (pEm) {
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(pEm) + 0x1F, *this, pObj, 0, 0, 0);
            }
            break;
        case DAMAGE_NO_PL_SCREEN4:
            SetEffect(eEffDataType_Em65, eEffId_4, 0, 0, -1, EFF_OWNER_SAME);
            if (pEm) {
                Snd.SeCall(SE_BLK_EM, GetSeqSEBase(pEm) + 0x25, *this, pObj, 0, 0, 0);
            }
            break;
        }
        m_MutekiTime = 3.0f;
        clearActionButton();
        clearMotionCam(0, 0);
        switch (m_pDmgTake->getDamageNo()) {
        case DAMAGE_NO_BOMB1:
        case DAMAGE_NO_BOMB2:
        case DAMAGE_NO_BOMB3:
            g_EmManage.SetPlBombHit();
            break;
        }
        if (m_Hp <= 0) {
            switch (m_pDmgTake->getDamageNo()) {
            case DAMAGE_NO_PL_DOWN_BLADE:
            case DAMAGE_NO_PL_DOWN:
            case DAMAGE_NO_BOMB1:
            case DAMAGE_NO_BOMB2:
            case DAMAGE_NO_KILL:
            case DAMAGE_NO_BOMB3:
                setRno(this, R0_DIE, R1_DIE_BLOW, 0, 0);
                break;
            case DAMAGE_NO_PL_DOWN1:
                setRno(this, R0_DIE, R1_DIE_BLOW, 0, 1);
                break;
            case DAMAGE_NO_PL_DOWN2:
                setRno(this, R0_DIE, R1_DIE_BLOW, 0, 2);
                break;
            case DAMAGE_NO_PL_DOWN3:
                setRno(this, R0_DIE, R1_DIE_BLOW, 0, 3);
                break;
            case DAMAGE_NO_PL_DOWN4:
                setRno(this, R0_DIE, R1_DIE_BLOW, 0, 4);
                break;
            case DAMAGE_NO_PL_DOWN5:
                setRno(this, R0_DIE, R1_DIE_BLOW, 0, 5);
                break;
            case DAMAGE_NO_PL_DOWN6:
                setRno(this, R0_DIE, R1_DIE_BLOW, 0, 6);
                break;
            case DAMAGE_NO_PL_DOWN_RANDOM:
                setRno(this, R0_DIE, R1_DIE_BLOW, 0, irand() % 3 + 2);
                break;
            case DAMAGE_NO_PL_HEAVY:
            default:
                setRno(this, R0_DIE, R1_DIE, 0, 0);
                break;
            }
        } else if (!(m_PlFlag & PLFLAG_NO_FLINCH)) {
            switch (m_pDmgTake->getDamageNo()) {
            case DAMAGE_NO_PL_HEAVY_STUN:
            case DAMAGE_NO_PL_HEAVY_STUN2:
                m_DizzyPoint += 100;
                break;
            case DAMAGE_NO_PL_HEAVY_SHOCK:
            case DAMAGE_NO_PL_DOWN_SHOCK:
                m_DizzyPoint += 50;
                break;
            }
            switch (m_pDmgTake->getDamageNo()) {
            case DAMAGE_NO_PL_HEAVY:
            default:
                m_DizzyTime += 150;
                m_DizzyPoint += 40;
                if (m_DizzyPoint >= 130) {
                    m_DizzyPoint = 0;
                    setRno(this, R0_DAMAGE, R1_DAMAGE_DIZZY, 0, 0);
                } else {
                    setRno(this, R0_DAMAGE, R1_DAMAGE_HEAVY, 0, 0);
                }
                break;
            case DAMAGE_NO_PL_LIGHT:
                m_DizzyTime += 150;
                m_DizzyPoint += 20;
                if (m_DizzyPoint >= 130) {
                    m_DizzyPoint = 0;
                    setRno(this, R0_DAMAGE, R1_DAMAGE_DIZZY, 0, 0);
                } else {
                    setRno(this, R0_DAMAGE, R1_DAMAGE_LIGHT, 0, 0);
                }
                break;
            case DAMAGE_NO_PL_DROP:
                setRno(this, R0_DAMAGE, R1_DAMAGE_DROP, 0, 0);
                break;
            case DAMAGE_NO_PL_DOWN_SHOCK:
            case DAMAGE_NO_PL_DOWN_BLADE:
            case DAMAGE_NO_PL_DOWN:
            case DAMAGE_NO_BOMB1:
            case DAMAGE_NO_BOMB2:
            case DAMAGE_NO_KILL:
            case DAMAGE_NO_BOMB3:
                m_DizzyTime += 150;
                m_DizzyPoint += 100;
                setRno(this, R0_DAMAGE, R1_DAMAGE_DOWN, 0, 0);
                break;
            case DAMAGE_NO_PL_DOWN1:
                m_DizzyTime += 150;
                m_DizzyPoint += 100;
                setRno(this, R0_DAMAGE, R1_DAMAGE_DOWN, 0, 1);
                break;
            case DAMAGE_NO_PL_DOWN2:
                m_DizzyTime += 150;
                m_DizzyPoint += 100;
                setRno(this, R0_DAMAGE, R1_DAMAGE_DOWN, 0, 2);
                break;
            case DAMAGE_NO_PL_DOWN3:
                m_DizzyTime += 150;
                m_DizzyPoint += 100;
                setRno(this, R0_DAMAGE, R1_DAMAGE_DOWN, 0, 3);
                break;
            case DAMAGE_NO_PL_DOWN4:
                m_DizzyTime += 150;
                m_DizzyPoint += 100;
                setRno(this, R0_DAMAGE, R1_DAMAGE_DOWN, 0, 4);
                break;
            case DAMAGE_NO_PL_DOWN5:
                m_DizzyTime += 150;
                m_DizzyPoint += 100;
                setRno(this, R0_DAMAGE, R1_DAMAGE_DOWN, 0, 5);
                break;
            case DAMAGE_NO_PL_DOWN6:
                m_DizzyTime += 150;
                m_DizzyPoint += 100;
                setRno(this, R0_DAMAGE, R1_DAMAGE_DOWN, 0, 6);
                break;
            case DAMAGE_NO_PL_DOWN_RANDOM:
                m_DizzyTime += 150;
                m_DizzyPoint += 100;
                setRno(this, R0_DAMAGE, R1_DAMAGE_DOWN, 0, irand() % 3 + 3);
                break;
            case DAMAGE_NO_PL_SCREEN1:
            case DAMAGE_NO_PL_SCREEN2:
            case DAMAGE_NO_PL_SCREEN3:
            case DAMAGE_NO_PL_SCREEN4:
                setRno(this, R0_DAMAGE, R1_DAMAGE_HEAVY, 0, 0);
                break;
            case DAMAGE_NO_PL_TURN:
                m_DizzyPoint = 0;
                setRno(this, R0_DAMAGE, R1_DAMAGE_TURN, 0, 0);
                break;
            case DAMAGE_NO_FALLING:
                m_DizzyTime += 150;
                m_DizzyPoint += 100;
                setRno(this, R0_DAMAGE, R1_DAMAGE_HEAVY, 0, 0);
                break;
            case DAMAGE_NO_DIZZY:
                m_MutekiTime = 15.0f;
                m_DizzyPoint = 0;
                setRno(this, R0_DAMAGE, R1_DAMAGE_DIZZY, 0, 0);
                break;
            case DAMAGE_NO_PL03:
                setRno(this, R0_MOVE, R1_CHANGE_PL03, 0, 0);
                break;
            }
        }
    }
}

void pl00::clearAttackColl() {
    if (m_DmgGive[0].m_pGive && m_DmgGive[1].m_pGive && m_DmgGive[2].m_pGive && m_DmgGive[3].m_pGive && m_DmgGive[4].m_pGive) {
        m_DmgGive[0].m_pGive->m_DamageNo = 0;
        m_DmgGive[0].m_pGive->SetDamageCollActive(false);
        m_DmgGive[0].m_pGive->SetDamageCollRadius(m_DmgGive[0].m_Coll, 0.0f);
        m_DmgGive[0].m_pGive->m_Damage = 0;
        m_DmgGive[1].m_pGive->m_DamageNo = 0;
        m_DmgGive[1].m_pGive->SetDamageCollActive(false);
        m_DmgGive[1].m_pGive->SetDamageCollRadius(m_DmgGive[1].m_Coll, 0.0f);
        m_DmgGive[1].m_pGive->m_Damage = 0;
        m_DmgGive[2].m_pGive->m_DamageNo = 0;
        m_DmgGive[2].m_pGive->SetDamageCollActive(false);
        m_DmgGive[2].m_pGive->SetDamageCollRadius(m_DmgGive[2].m_Coll, 0.0f);
        m_DmgGive[2].m_pGive->m_Damage = 0;
        m_DmgGive[3].m_pGive->m_DamageNo = 0;
        m_DmgGive[3].m_pGive->SetDamageCollActive(false);
        m_DmgGive[3].m_pGive->SetDamageCollRadius(m_DmgGive[3].m_Coll, 0.0f);
        m_DmgGive[3].m_pGive->m_Damage = 0;
        m_DmgGive[4].m_pGive->m_DamageNo = 0;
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

void pl00::moveAttack() {
    cVec rot;
    cVec size;

    if (m_SeqFlag & SEQ_ATTACK) {
        u32 part;
        int damage;
        int type;
        if (m_SeqFlag & SEQ_ATTACK1) {
            part = m_AttackPart[0];
            damage = m_AttackDamage[0];
            type = m_AttackType[0];
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setHandOn(m_AttackSeBlk[0], m_AttackSeNo[0]);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->setHandOn(m_AttackSeBlk[0], m_AttackSeNo[0]);
            m_DmgGive[DMG_GIVE_SPHERE].m_pGive->setHandOn(m_AttackSeBlk[0], m_AttackSeNo[0]);
            m_DmgGive[DMG_GIVE_LONG].m_pGive->setHandOn(m_AttackSeBlk[0], m_AttackSeNo[0]);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setHandOn(m_AttackSeBlk[0], m_AttackSeNo[0]);
        } else {
            part = m_AttackPart[1];
            damage = m_AttackDamage[1];
            type = m_AttackType[1];
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setHandOn(m_AttackSeBlk[1], m_AttackSeNo[1]);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->setHandOn(m_AttackSeBlk[1], m_AttackSeNo[1]);
            m_DmgGive[DMG_GIVE_SPHERE].m_pGive->setHandOn(m_AttackSeBlk[1], m_AttackSeNo[1]);
            m_DmgGive[DMG_GIVE_LONG].m_pGive->setHandOn(m_AttackSeBlk[1], m_AttackSeNo[1]);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setHandOn(m_AttackSeBlk[1], m_AttackSeNo[1]);
        }
        cVec ofs;
        ofs.x = 0.0f;
        ofs.y = 1.3f;
        ofs.z = 0.2f;
        m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollOffset(ofs);
        ofs.x = 0.0f;
        ofs.y = 0.8f;
        ofs.z = 0.2f;
        m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollOffset(ofs);
        ofs.x = 0.0f;
        ofs.y = 1.3f;
        ofs.z = 0.0f;
        m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
        damage = damage * m_DamageRate;
        switch (part) {
        case BLOW_FRONT:
        default:
            ofs.x = 0.0f;
            ofs.y = 0.9f;
            ofs.z = 0.7f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 0.7f;
            size.y = 1.0f;
            size.z = 1.2f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_FRONT_WIDE:
            ofs.x = 0.0f;
            ofs.y = 0.5f;
            ofs.z = 0.7f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 1.8f;
            size.y = 1.5f;
            size.z = 1.8f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_FRONT_LOW:
            ofs.x = 0.1f;
            ofs.y = 0.0f;
            ofs.z = 0.7f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 1.4f;
            size.y = 0.8f;
            size.z = 1.5f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_FRONT_WIDE_GROUND:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.7f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 1.8f;
            size.y = 0.8f;
            size.z = 1.8f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_GROUND:
            ofs.x = 0.0f;
            ofs.y = 0.1f;
            ofs.z = 0.2f;
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_MIDDLE].m_Coll, 0.4f);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_MIDDLE:
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_MIDDLE].m_Coll, 0.7f);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_FRONT_SMALL:
            ofs.x = 0.0f;
            ofs.y = 0.9f;
            ofs.z = 0.5f;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.3f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_HIGH_5:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.5f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_HIGH_MIDDLE_7:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.7f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_MIDDLE].m_Coll, 0.7f);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_HIGH:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.7f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case 5:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.7f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_HIGH_KICK:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.7f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_HIGH_MIDDLE:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.7f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_MIDDLE].m_Coll, 0.5f);
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_MIDDLE].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case 9:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.5f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 0.8f;
            size.y = 2.2f;
            size.z = 1.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_FRONT_UPRIGHT:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.7f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 0.8f;
            size.y = 2.2f;
            size.z = 1.2f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_FRONT_UPRIGHT_10:
        case BLOW_FRONT_UPRIGHT_10_2:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.5f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 0.8f;
            size.y = 2.2f;
            size.z = 1.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_HIGH_10:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 1.0f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_CHEST:
            ofs.x = 0.0f;
            ofs.y = 1.0f;
            ofs.z = 0.2f;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.5f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_ABOVE_12:
            ofs.x = 0.0f;
            ofs.y = 2.3f;
            ofs.z = 0.2f;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 1.2f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_ABOVE_15:
            ofs.x = 0.0f;
            ofs.y = 2.6f;
            ofs.z = 0.2f;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 1.5f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_AROUND_60:
            m_DmgGive[DMG_GIVE_SPHERE].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_SPHERE].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_SPHERE].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_SPHERE].m_Coll, 6.0f);
            m_DmgGive[DMG_GIVE_SPHERE].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_SPHERE].m_pGive->SetDmgGiveHitVec(ZeroVec);
            break;
        case BLOW_HIGH_10_2:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 1.0f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_FRONT_SQUARE_20:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 1.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 2.0f;
            size.y = 2.2f;
            size.z = 2.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_FRONT_SQUARE_15:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.5f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 1.5f;
            size.y = 2.0f;
            size.z = 1.5f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case 18:
            m_DmgGive[DMG_GIVE_LONG].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_LONG].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_LONG].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_LONG].m_Coll, 1.0f);
            m_DmgGive[DMG_GIVE_LONG].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_LONG].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_BODY:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 0.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVec(ZeroVec);
            size.x = 2.0f;
            size.y = 2.0f;
            size.z = 2.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case 28:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.5f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_WEAPON:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 1.2f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 1.2f;
            size.y = 2.2f;
            size.z = 2.5f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_WEAPON_HIGH_15:
            ofs.x = 0.0f;
            ofs.y = 1.3f;
            ofs.z = 1.0f;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 1.5f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_HIGH_15:
        case 19:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 1.5f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        case BLOW_WEAPON_THIN_30:
            ofs.x = 0.0f;
            ofs.y = 1.0f;
            ofs.z = 1.5f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 0.5f;
            size.y = 1.0f;
            size.z = 3.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_WEAPON_LONG_40:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 2.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 1.0f;
            size.y = 2.0f;
            size.z = 4.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case 35:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 1.2f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 0.8f;
            size.y = 2.2f;
            size.z = 2.5f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case 36:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 1.2f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 0.8f;
            size.y = 2.2f;
            size.z = 2.5f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case BLOW_BEHIND:
            ofs.z = -0.5f;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.8f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            rot = m_Rot;
            rot.y += PI;
            rot.y = Adjust_theta(rot.y);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(rot);
            break;
        case BLOW_FRONT_LONG_20:
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = 1.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollOffset(ofs);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_BOX].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            size.x = 0.8f;
            size.y = 1.5f;
            size.z = 2.0f;
            m_DmgGive[DMG_GIVE_BOX].m_pGive->SetDamageCollSize(size);
            break;
        case 39:
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->setDamageNo(type);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollActive(true);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDamageCollRadius(m_DmgGive[DMG_GIVE_HIGH].m_Coll, 0.8f);
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->m_Damage = damage;
            m_DmgGive[DMG_GIVE_HIGH].m_pGive->SetDmgGiveHitVecDir(m_Rot);
            break;
        }
    }
}

int pl00::isAttackHit(int any) {
    cGameObj *pObj;
    pObj = m_DmgGive[0].m_pGive->m_pHitObj;
    if (pObj) {
        if (any) {
            return 1;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA2) {
            return 0;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA5) {
            return 0;
        }
        if (isIdInRange(pObj->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            return 1;
        }
        switch (pObj->m_Id) {
        case OBJ_ID_OM1F:
        case OBJ_ID_OM59:
        case OBJ_ID_OM5A:
        case OBJ_ID_OM5D:
        case OBJ_ID_OMB3:
        case OBJ_ID_OL40:
            return 1;
        }
    }
    pObj = m_DmgGive[1].m_pGive->m_pHitObj;
    if (pObj) {
        if (any) {
            return 1;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA2) {
            return 0;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA5) {
            return 0;
        }
        if (isIdInRange(pObj->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            return 1;
        }
        switch (pObj->m_Id) {
        case OBJ_ID_OM1F:
        case OBJ_ID_OM59:
        case OBJ_ID_OM5A:
        case OBJ_ID_OM5D:
        case OBJ_ID_OMB3:
        case OBJ_ID_OL40:
            return 1;
        }
    }
    pObj = m_DmgGive[2].m_pGive->m_pHitObj;
    if (pObj) {
        if (any) {
            return 1;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA2) {
            return 0;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA5) {
            return 0;
        }
        if (isIdInRange(pObj->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            return 1;
        }
        switch (pObj->m_Id) {
        case OBJ_ID_OM1F:
        case OBJ_ID_OM59:
        case OBJ_ID_OM5A:
        case OBJ_ID_OM5D:
        case OBJ_ID_OMB3:
        case OBJ_ID_OL40:
            return 1;
        }
    }
    pObj = m_DmgGive[3].m_pGive->m_pHitObj;
    if (pObj) {
        if (any) {
            return 1;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA2) {
            return 0;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA5) {
            return 0;
        }
        if (isIdInRange(pObj->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            return 1;
        }
        switch (pObj->m_Id) {
        case OBJ_ID_OM1F:
        case OBJ_ID_OM59:
        case OBJ_ID_OM5A:
        case OBJ_ID_OM5D:
        case OBJ_ID_OMB3:
        case OBJ_ID_OL40:
            return 1;
        }
    }
    pObj = m_DmgGive[4].m_pGive->m_pHitObj;
    if (pObj) {
        if (any) {
            return 1;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA2) {
            return 0;
        }
        if (pObj->m_EmKind == OBJ_ID_EMA5) {
            return 0;
        }
        if (isIdInRange(pObj->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            return 1;
        }
        switch (pObj->m_Id) {
        case OBJ_ID_OM1F:
        case OBJ_ID_OM59:
        case OBJ_ID_OM5A:
        case OBJ_ID_OM5D:
        case OBJ_ID_OMB3:
        case OBJ_ID_OL40:
            return 1;
        }
    }
    return 0;
}

bool pl00::isDamage() {
    return m_Rno0 == R0_DAMAGE;
}

bool pl00::isDodge() {
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    return m_Rno1 == R1_DODGE;
}

int pl00::isWaitOrTaunt() {
    if (m_Rno0 != R0_MOVE) {
        return 0;
    }
    if (m_Rno1 != R1_WAIT && m_Rno1 != R1_TAUNT) {
        return 0;
    }
    return 1;
}

bool pl00::isWalkBack() {
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    return m_Rno1 == R1_WALK_BACK;
}

bool pl00::isDownAttack() {
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    return m_Rno1 == R1_DOWN_ATTACK;
}

bool pl00::isWeave() {
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    return m_Rno1 == R1_WEAVE;
}

bool pl00::isGodReelEnd() {
    bool ret = false;
    if (m_PlFlag & PLFLAG_GOD_REEL_END) {
        ret = true;
    }
    return ret;
}

void pl00::R0_move() {
    if (m_Rno1 >= ARRAY_NUM(R1MoveTable)) {
        m_Rno1 = R1_WAIT;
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
    m_SeqFlag |= SEQ_AIR | SEQ_NO_IK;
}

void pl00::SubscreenMode(u32 mode) {
    if (mode) {
        m_SeqStop |= SEQ_STOP_EFFECT;
        m_MutekiTime = 5.0f;
        setRno(this, R0_SUB_SCREEN, 0, 0, 0);
    } else {
        m_SeqStop &= ~SEQ_STOP_EFFECT;
        clearMotionCam(0, 0);
        clearActionButton();
        setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        SetMotion(this, DATA(10), DATA(11), 0, 0.0f, 0, 0);
        moveMotion(this);
        calcParts();
        m_IK.InverseKinematics(this);
        calcWorldParts();
        if (m_pPaper) {
            m_pPaper->calcParentPos();
            m_pPaper->calcParts();
        }
    }
}

void pl00::SubscreenMotSet(u32 no) {
    setSkill(no, 1);
    setRno(this, R0_SUB_SCREEN, 0, 2, 0);
}

void pl00::R0_cannon() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    m_PlFlag |= PLFLAG_NO_WALL;
    m_MotionSpeed = 1.0f;
    SetMotionStep(this, 1.0f);
    switch (m_Rno2) {
    case 0:
        SetMotion(this, DATA(10), DATA(11), 5, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        moveMotion(this);
        break;
    case 2:
        switch (m_Rno3) {
        default:
        case 0:
            motion = DATA(595);
            seq = DATA(596);
            break;
        case 1:
            motion = DATA(595);
            seq = DATA(596);
            break;
        case 2:
            motion = DATA(595);
            seq = DATA(596);
            break;
        case 3:
            motion = DATA(595);
            seq = DATA(596);
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_StateTimer = 1;
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        if ((m_SeqFlag & SEQ_ATTACK) && m_StateTimer) {
            cVec pos;
            pos.x = fRand1_1() * 0.1f + -0.2f;
            pos.y = fRand1_1() * 0.1f + 1.5f;
            pos.z = fRand1_1() * 0.1f + 0.5f;
            pos *= m_Mtx;
            m_StateTimer = 0;
            SetEffectPos(eEffDataType_Core, eEffId_40, 0, pos, 1.0f, -1);
            Snd.SeCall(SE_BLK_CORE, 273, *this, 0, 0, 0, 0);
        }
        break;
    case 4:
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
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_LIGHT, *this, 0, 0, 0, 0);
        setVib(VIB_SHORT);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            m_Rno2 = 0;
        }
        break;
    }
}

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

void pl00::SetCannonDamage() {
    if (m_Hp > 0) {
        cParts *pParts = getParts(MAN_HEAD);
        if (pParts) {
            SetEffectPos(eEffDataType_Core, eEffId_3, 0, *pParts->m_pPos, 1.0f, -1);
        }
        Snd.SeCall(SE_BLK_CORE, SE_NO_HIT_HEAVY, *this, 0, 0, 0, 0);
        m_Hp -= 10;
        if (m_Hp <= 0) {
            m_Hp = 0;
            setRno(this, R0_DIE, R1_DIE_BLOW, 0, 1);
        } else {
            setRno(this, R0_CANNON, 0, 4, 0);
        }
    }
}

void pl00::R0_toMove() {
    m_Rno0 = R0_MOVE;
}

void pl00::R1_wait() {
    u32 motion;
    u32 seq;
    u32 type;

    if (m_Hp <= 0) {
        m_Hp = 1;
    }
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        type = 0;
        if (g_HeatSys.GetHeatLv()) {
            type = 1;
        }
        if (g_HeatSys.m_HeatMode) {
            type = 2;
        }
        m_WorkI[1] = 0;
        switch (type) {
        default:
        case 0:
            motion = DATA(10);
            seq = DATA(11);
            if (m_Rno3 == 2 || (m_Rno3 == 0 && (irand() & 1))) {
                motion = DATA(174);
                seq = DATA(175);
                m_Rno3 = 2;
                m_WorkI[1] = 2;
            }
            break;
        case 1:
            motion = DATA(168);
            seq = DATA(169);
            if (m_Rno3 == 2 || (m_Rno3 == 0 && (irand() & 1))) {
                u32 no = irand() % 3;
                if (no == 1 && m_pNearEm == 0) {
                    no = 0;
                }
                switch (no) {
                default:
                case 0:
                    motion = DATA(170);
                    seq = DATA(171);
                    break;
                case 1:
                    motion = DATA(172);
                    seq = DATA(173);
                    break;
                case 2:
                    motion = DATA(12);
                    seq = DATA(13);
                    break;
                }
                m_Rno3 = 2;
                m_WorkI[1] = 2;
            }
            break;
        case 2:
            motion = DATA(170);
            seq = DATA(171);
            if (m_Rno3 == 2 || (m_Rno3 == 0 && (irand() & 1))) {
                u32 no = irand() & 1;
                if (no == 1 && m_pNearEm == 0) {
                    no = 0;
                }
                switch (no) {
                default:
                case 0:
                    motion = DATA(12);
                    seq = DATA(13);
                    break;
                case 1:
                    motion = DATA(172);
                    seq = DATA(173);
                    break;
                }
                m_Rno3 = 2;
                m_WorkI[1] = 2;
            }
            break;
        }
        if (m_pThrowObj) {
            SetMotion(m_pThrowObj, DATA(219), DATA(226), 10, 0.0f, 0, 0);
            motion = DATA(209);
            seq = DATA(210);
            m_Rno3 = 3;
        }
        if (m_pWeapon) {
            switch (m_pWeapon->m_Id) {
            default:
                motion = DATA(235);
                seq = DATA(236);
                break;
            case OBJ_ID_OM77:
            case OBJ_ID_OM78:
                motion = DATA(577);
                seq = DATA(578);
                break;
            }
            m_Rno3 = 3;
        }
        SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
        m_WorkI[0] = 90;
        m_Rno2++;
    case 1:
        if (!(Sys.m_StopFlag[0] & cSys::STOPFLAG_KEY) && m_MoveType != 4 && m_StickOnL) {
            m_CamRate = WaitRate;
            if (m_TargetTime >= 11) {
                m_TargetTime = 10;
            }
            f32 ang = m_StickAngAbsL - PI / 6.0f;
            if (ang < 0.0f) {
                ang = 0.0f;
            }
            ang *= 0.2f;
            if (ang > WaitTurnMax) {
                ang = WaitTurnMax;
            }
            if (m_StickAngL < 0.0f) {
                ang = -ang;
            }
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            if (m_WorkI[1]) {
                m_WorkI[1]--;
            }
            switch (m_Rno3) {
            case 0:
            case 1:
                if (!(irand() & 3) && m_WorkI[1] <= 0) {
                    m_Rno3 = 2;
                    m_Rno2 = 0;
                }
                break;
            case 2:
                m_Rno3 = 1;
                m_Rno2 = 0;
                break;
            case 3:
                break;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 3.0f, PI, 0, 0, 0)) {
            if (m_WorkI[0]) {
                m_WorkI[0]--;
            }
        } else {
            m_WorkI[0] = 90;
        }
        break;
    }
    if (m_StickOnL == 0) {
        m_StickOffTime = 2;
    }
    if (!checkCommand(0)) {
        setJumpActBtn();
    }
}

void pl00::R1_walk() {
    u32 motion;
    u32 seq;

    if (m_Hp <= 0) {
        m_Hp = 1;
    }
    if (m_HandEffNo == 3) {
        m_MotionSpeed = 1.6f;
        SetMotionStep(this, 1.6f);
    } else {
        m_MotionSpeed = 1.3f;
        SetMotionStep(this, 1.3f);
    }
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (m_TargetTime >= 11) {
            m_TargetTime = 10;
        }
        motion = DATA(22);
        seq = DATA(23);
        if (m_pThrowObj) {
            SetMotion(m_pThrowObj, DATA(220), DATA(227), 10, 0.0f, 0, 0);
            motion = DATA(211);
            seq = DATA(212);
        }
        SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        m_CamRate = WalkRate;
        if (m_MoveType != 4) {
            if (m_StickOnL) {
                f32 ang = m_StickAngAbsL - PI / 6.0f;
                if (ang < 0.0f) {
                    ang = 0.0f;
                }
                ang *= 0.4f;
                if (ang > MoveTurnMax) {
                    ang = MoveTurnMax;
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
        } else {
            m_Rot.y += Turn_dest_dir(m_Rot.y, m_JoyDir, PI / 8.0f);
            m_Rot.y = Adjust_theta(m_Rot.y);
            moveMotion(this);
            calcNullPart();
            Add_nullspeedDir(this, m_JoyDir);
        }
        break;
    }
    if (m_StickOnL && m_StickPowL < 10000.0f) {
        m_WalkTime = 2;
    }
    if (!checkCommand(0)) {
        setJumpActBtn();
    }
}

void pl00::R1_run() {
    u32 motion;
    u32 seq;
    cVec move;

    if (m_Hp <= 0) {
        m_Hp = 1;
    }
    move = *m_pPos - m_PosOld2;
    m_WindPow = fpuSqrt(move.x * move.x + move.z * move.z) * 0.04f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        if (g_HeatSys.m_HeatMode || m_Rno3) {
            motion = DATA(429);
            seq = DATA(430);
            m_Rno3 = 1;
        } else {
            motion = DATA(26);
            seq = DATA(27);
        }
        if (m_pThrowObj) {
            SetMotion(m_pThrowObj, DATA(301), DATA(302), 10, 0.0f, 0, 0);
            motion = DATA(299);
            seq = DATA(300);
        }
        SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (g_HeatSys.m_HeatMode || m_Rno3) {
            m_MotionSpeed = 1.6f;
            SetMotionStep(this, 1.6f);
        }
        if (m_pThrowObj) {
            m_MotionSpeed = 1.3f;
            SetMotionStep(this, 1.3f);
        }
        m_CamRate = RunRate;
        if (m_MoveType != 4) {
            if (m_StickOnL) {
                f32 ang = m_StickAngAbsL - PI / 6.0f;
                if (ang < 0.0f) {
                    ang = 0.0f;
                }
                ang *= 0.4f;
                if (ang > MoveTurnMax) {
                    ang = MoveTurnMax;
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
        } else {
            m_Rot.y += Turn_dest_dir(m_Rot.y, m_JoyDir, PI / 8.0f);
            m_Rot.y = Adjust_theta(m_Rot.y);
            moveMotion(this);
            calcNullPart();
            Add_nullspeedDir(this, m_JoyDir);
        }
        break;
    }
    if (m_StickOnL) {
        if (m_StickPowL >= 10000.0f) {
            m_RunTime = 2;
        }
        if (m_Rno3 && g_HeatSys.m_HeatMode == 0) {
            m_PlFlag |= PLFLAG_RUN_ATTACK;
        }
    }
    if (!checkCommand(0)) {
        setJumpActBtn();
    }
}

void pl00::R1_walkBack() {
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
        if (m_TargetTime >= 11) {
            m_TargetTime = 10;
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
            if (ang > MoveTurnMax) {
                ang = MoveTurnMax;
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
        setJumpActBtn();
    }
}

void pl00::R1_turnBack() {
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
        m_CamRate = TurnBackRate;
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        checkCommand(1);
        break;
    }
}

void pl00::R1_turnToTarget() {
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        SetMotion(this, DATA(136), DATA(158), 3, 0.0f, 0, 0);
        m_WorkI[0] = 16;
        m_Rno2++;
    case 1:
        m_CamRate = TurnToTargetRate;
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            turnTarget(PI / 16.0f);
        }
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        break;
    }
    checkCommand(1);
}

void pl00::R1_dodge() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        if (m_Rno3 && m_pTarget && isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            CoreSave.addGameLevelPoint(8);
        }
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        m_WorkF[0] = 1.0f;
        Snd.SeStop(m_LoopSe);
        m_LoopSe = SND_ID_0;
        m_StateTimer = 0;
        switch (m_Rno3) {
        default:
        case 0:
            clearTarget();
            motion = DATA(18);
            seq = DATA(19);
            SetEffect(eEffDataType_Core, eEffId_17, this, 0, -1, EFF_OWNER_SAME);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DODGE, *this, 0, 0, 0, 0);
            m_StateTimer = 12;
            break;
        case 1:
            m_MutekiTime = 12.0f;
            clearTarget();
            motion = DATA(20);
            seq = DATA(21);
            SetEffect(eEffDataType_Core, eEffId_18, this, 0, -1, EFF_OWNER_SAME);
            break;
        case 2:
            m_MutekiTime = 5.0f;
            searchTarget(SEARCH_DODGE);
            motion = DATA(16);
            seq = DATA(17);
            SetEffect(eEffDataType_Core, eEffId_16, this, 0, -1, EFF_OWNER_SAME);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DODGE, *this, 0, 0, 0, 0);
            m_WorkF[0] = 1.2f;
            break;
        case 3:
            m_MutekiTime = 5.0f;
            searchTarget(SEARCH_DODGE);
            motion = DATA(14);
            seq = DATA(15);
            SetEffect(eEffDataType_Core, eEffId_15, this, 0, -1, EFF_OWNER_SAME);
            Snd.SeCall(SE_BLK_CORE, SE_NO_DODGE, *this, 0, 0, 0, 0);
            m_WorkF[0] = 1.2f;
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (m_pTarget) {
            m_TargetTime = 20;
        }
        if (m_Rno3 == 0) {
            m_PlFlag |= PLFLAG_DODGE_RUN;
        }
        switch (m_Rno3) {
        case 0:
        case 1:
            break;
        case 2:
        case 3:
            if (m_pTarget == 0) {
                searchTarget(SEARCH_DODGE);
            }
            break;
        }
        if (m_StateTimer > 0) {
            m_StateTimer--;
            if (m_StickOnL) {
                m_PlFlag |= PLFLAG_RUN_ATTACK;
            }
        }
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        m_MotionPosDiff.x *= m_WorkF[0];
        m_MotionPosDiff.z *= m_WorkF[0];
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    checkCommand(1);
}

void pl00::R1_weave() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        searchTarget(SEARCH_DODGE);
        Snd.SeStop(m_LoopSe);
        m_LoopSe = SND_ID_0;
        switch (m_WeaveNo) {
        default:
        case 0:
            motion = DATA(161);
            seq = DATA(162);
            if (irand() & 1) {
                m_WeaveNo = 1;
            } else {
                m_WeaveNo = 2;
            }
            break;
        case 1:
            motion = DATA(159);
            seq = DATA(160);
            if (irand() & 1) {
                m_WeaveNo = 0;
            } else {
                m_WeaveNo = 2;
            }
            break;
        case 2:
            motion = DATA(163);
            seq = DATA(164);
            if (irand() & 1) {
                m_WeaveNo = 0;
            } else {
                m_WeaveNo = 1;
            }
            break;
        }
        Snd.SeCall(SE_BLK_CORE, 65, *this, 0, 0, 0, 0);
        SetMotion(this, motion, seq, 3, 2.0f, 0, 0);
        m_WorkI[1] = 8;
        m_WorkI[0] = 0;
        m_Rno2++;
    case 1:
        if (m_pTarget) {
            m_TargetTime = 20;
        }
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        m_ComboNo = 0;
        if (m_WorkI[1]) {
            m_WorkI[1]--;
            m_PlFlag |= PLFLAG_WEAVE_ATTACK;
            m_DmgCollOffTime = 2;
            if (m_WorkI[0] == 0) {
                cVec pos = *m_pPos;
                pos.y += 1.0f;
                if (g_CollisionManager.checkNearCollision(COLLISION_LAYER_TAKE_PLAYER, pos, 1.5f)) {
                    m_WorkI[0] = 1;
                }
            }
            if (m_WorkI[1] == 0) {
                if (m_WorkI[0] == 1) {
                    m_WorkI[0] = 2;
                    addDodge();
                }
            }
        }
        break;
    }
    if (checkCommand(1)) {
        if (m_WorkI[0] == 1) {
            m_WorkI[0] = 2;
            addDodge();
        }
    }
}

void pl00::R1_combo() {
    f32 dist;
    f32 max;

    keepHp(1);
    if (isAttackHit(0) && m_Skill == PL_SKILL_YES_MAN_KABLAAM) {
        Snd.SeCall(SE_BLK_CORE, SE_NO_WIN, *this, 0, 0, 0, 0);
        g_HeatSys.AddHeatGage(16.0f, 0);
    }
    switch (m_Rno2) {
    case 0:
        searchTarget(SEARCH_BLOW);
        m_WorkVec[0].z = 0.0f;
        if (m_pTarget) {
            dist = capVu0MagnitudeXZ(*m_pPos, *m_pTarget->getLockOnPos()) - 1.2f;
            max = 0.5f;
            if (m_ComboCnt == 0 && m_StickOnL) {
                max = 1.0f;
            }
            if (dist > max) {
                dist = max;
            }
            if (dist > 0.0f) {
                m_WorkVec[0].z = dist * 0.15f;
            }
        }
        m_SkillOld = m_Skill;
        if (m_ComboCnt == 0) {
            m_SkillOld = PL_SKILL_NUM;
        }
        m_Skill = setNextCombo();
        m_Rno3 = 0;
        if (m_Skill == PL_SKILL_STEP_BACK_KICK) {
            m_Rno3 = 1;
            m_MutekiTime = 5.0f;
            m_WorkVec[0].z = 0.0f;
        }
        m_WorkF[0] = 1.0f;
        m_WorkF[1] = 0.0f;
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        m_WorkI[2] = 1;
        m_ComboWait = 10;
        m_StateTimer = 999;
        m_SeTimer = 0;
        switch (m_Skill) {
        case PL_SKILL_CHARGED_PUNCH_1:
        case PL_SKILL_CHARGED_PUNCH_2:
        case PL_SKILL_CHARGED_PUNCH_3:
        case PL_SKILL_CHARGED_PUNCH_4:
        case PL_SKILL_GOD_CHARGED_PUNCH:
            SetMotionEffect(this, eEffDataType_Core, eEffId_26, 2, eEspEraseMode_Both, 0);
            break;
        case PL_SKILL_INVINCIBLE_FIST:
            m_SeTimer = 999;
            SetMotionEffect(this, eEffDataType_Core, eEffId_43, 2, eEspEraseMode_Both, 0);
            break;
        }
        m_WorkVec[1].z = 0.5f;
        m_Rno2++;
    case 1:
        if (m_SeqFlag & SEQ_ATTACK1) {
            m_SeTimer = 0;
        }
        if (m_SeTimer) {
            m_SeTimer--;
            m_PlFlag |= PLFLAG_NO_FLINCH;
        }
        if (m_Skill == PL_SKILL_INVINCIBLE_FIST) {
            setPartsCam();
        }
        if (m_StateTimer) {
            m_StateTimer--;
            turnTarget(PI / 16.0f);
        }
        if (m_pTarget) {
            m_TargetTime = 20;
        }
        field_0x5dc = m_MotionSpeed = 1.0f;
        if ((m_SeqFlag & SEQ_CHARGE) && m_WorkI[0]) {
            switch (m_Skill) {
            default:
                break;
            case PL_SKILL_FIST_OF_JUSTICE:
            case PL_SKILL_INVINCIBLE_FIST:
            case PL_SKILL_FIST_OF_GOD:
                if (m_WorkF[1] <= 0.0f) {
                    m_WorkF[1] = 1.0f;
                }
                break;
            case PL_SKILL_CHARGED_PUNCH_1:
            case PL_SKILL_CHARGED_PUNCH_2:
            case PL_SKILL_CHARGED_PUNCH_3:
            case PL_SKILL_CHARGED_PUNCH_4:
            case PL_SKILL_GOD_CHARGED_PUNCH:
                if (m_WorkF[1] <= 0.0f) {
                    m_WorkF[1] = 4.0f;
                }
                break;
            }
        }
        if (m_WorkF[1] > 0.0f && m_WorkI[0]) {
            if (m_WorkI[1] == 0) {
                m_WorkI[1] = 1;
                switch (m_Skill) {
                case PL_SKILL_FIST_OF_JUSTICE:
                case PL_SKILL_FIST_OF_GOD:
                    SetMotionEffect(this, eEffDataType_Core, eEffId_26, 2, eEspEraseMode_Both, 0);
                    break;
                case PL_SKILL_INVINCIBLE_FIST:
                    SetMotionEffect(this, eEffDataType_Core, eEffId_26, 2, eEspEraseMode_Both, 0);
                    break;
                }
            }
            if (Sys.m_Pad[0].m_On & (PAD_TRIANGLE | PAD_CROSS | PAD_SQUARE)) {
                switch (m_Skill) {
                default:
                case PL_SKILL_FIST_OF_JUSTICE:
                case PL_SKILL_FIST_OF_GOD:
                    field_0x5dc = m_MotionSpeed = 0.025f;
                    m_WorkF[1] -= 0.025f;
                    break;
                case PL_SKILL_INVINCIBLE_FIST:
                    field_0x5dc = m_MotionSpeed = 0.1f;
                    m_WorkF[1] -= 0.025f;
                    break;
                case PL_SKILL_CHARGED_PUNCH_1:
                case PL_SKILL_CHARGED_PUNCH_2:
                case PL_SKILL_CHARGED_PUNCH_3:
                case PL_SKILL_CHARGED_PUNCH_4:
                case PL_SKILL_GOD_CHARGED_PUNCH:
                    field_0x5dc = m_MotionSpeed = 0.1f;
                    m_WorkF[1] -= 0.1f;
                    break;
                }
                SetMotionStep(this, m_MotionSpeed);
                m_WorkF[0] += 0.05f;
                if (m_WorkF[1] <= 0.0f) {
                    m_WorkF[0] += 1.0f;
                }
                if (m_WorkF[0] >= 1.1f && m_WorkI[2]) {
                    m_WorkI[2] = 0;
                    m_LoopSe = (eSndId)Snd.SeCall(SE_BLK_CORE, SE_NO_CHARGE, *this, 0, 0, 0, 0);
                }
            } else {
                m_WorkF[1] = 0.0f;
                m_WorkI[0] = 0;
            }
            if (m_WorkF[1] <= 0.0f) {
                m_WorkI[0] = 0;
            }
        } else {
            if (m_SeqFlag & SEQ_ATTACK) {
                KillEffect(Getplayer(), 2, eEspEraseMode_Both);
            }
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                if (m_WorkF[0] >= 2.5f) {
                    switch (m_Skill) {
                    case PL_SKILL_FIST_OF_JUSTICE:
                    case PL_SKILL_CHARGED_PUNCH_1:
                    case PL_SKILL_FIST_OF_GOD:
                    case PL_SKILL_CHARGED_PUNCH_2:
                    case PL_SKILL_CHARGED_PUNCH_3:
                    case PL_SKILL_CHARGED_PUNCH_4:
                        KillEffect(Getplayer(), 2, eEspEraseMode_Both);
                        SetEffect(eEffDataType_Core, eEffId_27, this, 0, -1, EFF_OWNER_SAME);
                        break;
                    case PL_SKILL_GOD_CHARGED_PUNCH:
                        KillEffect(Getplayer(), 2, eEspEraseMode_Both);
                        SetEffect(eEffDataType_Core, eEffId_65, this, 0, -1, EFF_OWNER_SAME);
                        break;
                    case PL_SKILL_INVINCIBLE_FIST:
                        break;
                    }
                }
                Snd.SeStop(m_LoopSe);
                m_LoopSe = SND_ID_0;
            }
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        m_MotionPosDiff.z += m_WorkVec[0].z;
        m_WorkVec[0].z *= 0.9f;
        if (m_Skill == PL_SKILL_FIST_OF_GOD && (m_SeqFlag & SEQ_MOMENT)) {
            m_MotionPosDiff.z += m_WorkVec[1].z;
            m_WorkVec[1].z *= 0.9f;
        }
        if (m_pTarget && m_Rno3 == 0) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                m_MotionPosDiff.x = 0.0f;
                m_MotionPosDiff.z = 0.0f;
            }
        }
        addNullSpeed_Rotation(1.0f);
        if (m_Rno3) {
            addNullSpeed(1.5f);
        } else {
            addNullSpeed(1.0f);
        }
        break;
    }
    if (m_SeqFlag & SEQ_NEXT) {
        if (m_ComboWait) {
            m_ComboWait--;
        } else {
            m_ComboCnt = 0;
            m_ComboNo = 0;
        }
    }
    m_DamageRate = m_WorkF[0];
    switch (m_Skill) {
    default:
        break;
    case PL_SKILL_FIST_OF_JUSTICE:
    case PL_SKILL_FIST_OF_GOD:
        if (m_WorkF[0] >= 2.5f) {
            setAttack1(m_AttackDamage[0], m_AttackPart[0], DAMAGE_NO_BLOW_FAR, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(m_AttackDamage[1], m_AttackPart[1], DAMAGE_NO_BLOW_FAR, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        }
        break;
    case PL_SKILL_CHARGED_PUNCH_1:
    case PL_SKILL_CHARGED_PUNCH_2:
    case PL_SKILL_CHARGED_PUNCH_3:
    case PL_SKILL_CHARGED_PUNCH_4:
    case PL_SKILL_GOD_CHARGED_PUNCH:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        if (m_DamageRate < 1.5f) {
            setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH, SE_BLK_CORE, SE_NO_HIT);
            setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH, SE_BLK_CORE, SE_NO_HIT);
        }
        if (m_DamageRate > 2.5f) {
            setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH_HIGH, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH_HIGH, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        }
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_ATTACK) {
        m_IsAttackMark = 1;
    } else {
        if (m_IsAttackMark) {
            m_AttackCnt++;
            if (m_AttackCnt >= 5) {
                m_AttackCnt = 4;
            }
            m_AttackDamage[0] = m_AttackDamage[1] = pl_skill_power_tbl[m_Skill].m_Power[m_AttackCnt];
        }
        m_IsAttackMark = 0;
    }
    if (checkCommand(1)) {
        clearMotionCam(1, 0);
    } else if (m_SkillNoHitTime) {
        m_DmgCollOffTime = 2;
    }
}

void pl00::R1_runAttack() {
    u32 motion;
    u32 seq;
    f32 frame;

    keepHp(1);
    if (isAttackHit(0) && m_WorkI[3] >= 3) {
        m_WorkI[3] = 2;
    }
    switch (m_Rno2) {
    case 0:
        searchTarget(SEARCH_RUN);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (m_TargetTime > 0) {
            m_TargetTime = 45;
        }
        switch (m_Rno3) {
        default:
        case 0:
            setAttack1((int)(m_AttackRate * 15.0f), BLOW_HIGH, DAMAGE_NO_RUN, SE_BLK_CORE, SE_NO_HIT_RUN);
            setAttack2((int)(m_AttackRate * 15.0f), BLOW_HIGH, DAMAGE_NO_RUN, SE_BLK_CORE, SE_NO_HIT_RUN);
            motion = DATA(524);
            seq = DATA(525);
            frame = 2.0f;
            break;
        case 1:
            setAttack1((int)(m_AttackRate * 10.0f), BLOW_HIGH, DAMAGE_NO_RUN, SE_BLK_CORE, SE_NO_HIT_RUN);
            setAttack2((int)(m_AttackRate * 10.0f), BLOW_HIGH, DAMAGE_NO_RUN, SE_BLK_CORE, SE_NO_HIT_RUN);
            motion = DATA(391);
            seq = DATA(393);
            frame = 5.0f;
            break;
        case 2:
            setAttack1((int)(m_AttackRate * 10.0f), BLOW_FRONT_LOW, DAMAGE_NO_RUN_SIDE, SE_BLK_CORE, SE_NO_HIT_RUN);
            setAttack2((int)(m_AttackRate * 10.0f), BLOW_FRONT_LOW, DAMAGE_NO_RUN_SIDE, SE_BLK_CORE, SE_NO_HIT_RUN);
            motion = DATA(526);
            seq = DATA(527);
            frame = 2.0f;
            m_DmgCollOffTime = 15;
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
            m_TargetTime = 20;
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        if (m_pTarget && m_Rno3) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.9599999f) {
                m_MotionPosDiff.x = 0.0f;
                m_MotionPosDiff.z = 0.0f;
            }
        }
        if (m_SeqFlag & SEQ_MOMENT) {
            m_MotionPosDiff.z *= 1.5f;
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

void pl00::R1_weaveAttack() {
    m_PlFlag |= PLFLAG_NO_LIFT;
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
        searchTarget(SEARCH_BLOW);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (m_TargetTime > 0) {
            m_TargetTime = 45;
        }
        setAttack1((int)(m_AttackRate * 8.0f), BLOW_FRONT_WIDE_GROUND, DAMAGE_NO_SIDE_STRONG2, SE_BLK_CORE, SE_NO_HIT);
        setAttack2((int)(m_AttackRate * 8.0f), BLOW_FRONT_WIDE_GROUND, DAMAGE_NO_SIDE_STRONG2, SE_BLK_CORE, SE_NO_HIT);
        SetMotion(this, DATA(107), DATA(109), 3, 0.0f, 0, 0);
        m_WorkF[0] = 1.0f;
        m_WorkF[1] = 0.0f;
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        m_WorkI[2] = 1;
        m_WorkVec[0].z = 0.0f;
        m_StateTimer = 50;
        m_DmgCollOffTime = 2;
        m_Rno2++;
    case 1:
        if (m_StateTimer) {
            m_StateTimer--;
            turnTarget(PI / 16.0f);
        }
        if (!(m_SeqFlag & SEQ_NEXT)) {
            m_DmgCollOffTime = 2;
        }
        if (m_pTarget) {
            m_TargetTime = 20;
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                m_MotionPosDiff.x = 0.0f;
                m_MotionPosDiff.z = 0.0f;
            }
        }
        m_MotionPosDiff.z += m_WorkVec[0].z;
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

void pl00::R1_downBlow() {
    keepHp(1);
    switch (m_Rno2) {
    case 0:
        searchTarget(SEARCH_BLOW);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (m_TargetTime > 0) {
            m_TargetTime = 45;
        }
        if (m_pTarget) {
            if (isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                CoreSave.addGameLevelPoint(20);
            }
        }
        setAttack1((int)(m_AttackRate * 10.0f), BLOW_HIGH_MIDDLE, DAMAGE_NO_SLAM, SE_BLK_CORE, SE_NO_HIT);
        setAttack2((int)(m_AttackRate * 10.0f), BLOW_HIGH_MIDDLE, DAMAGE_NO_SLAM, SE_BLK_CORE, SE_NO_HIT);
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
        m_ComboWait = 10;
        m_StateTimer = 50;
        m_Rno2++;
    case 1:
        if (m_StateTimer) {
            m_StateTimer--;
            turnTarget(PI / 16.0f);
        }
        if (m_pTarget) {
            m_TargetTime = 20;
        }
        m_MotionSpeed = 1.0f;
        field_0x5dc = 1.0f;
        if ((m_SeqFlag & SEQ_CHARGE) && m_WorkI[0] && m_WorkF[1] <= 0.0f) {
            m_WorkF[1] = 1.0f;
        }
        if (m_WorkF[1] > 0.0f && m_WorkI[0]) {
            if (m_WorkI[1] == 0) {
                m_WorkI[1] = 1;
                SetMotionEffect(this, eEffDataType_Core, eEffId_31, 2, eEspEraseMode_Both, 0);
            }
            if (Sys.m_Pad[0].m_On & (PAD_TRIANGLE | PAD_CROSS | PAD_SQUARE)) {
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
                    m_LoopSe = (eSndId)Snd.SeCall(SE_BLK_CORE, SE_NO_CHARGE, *this, 0, 0, 0, 0);
                }
            } else {
                m_WorkF[1] = 0.0f;
                m_WorkI[0] = 0;
            }
            if (m_WorkF[1] <= 0.0f) {
                m_WorkI[0] = 0;
            }
        } else {
            if (m_SeqFlag & SEQ_ATTACK) {
                KillEffect(Getplayer(), 2, eEspEraseMode_Both);
            }
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                if (m_WorkF[0] >= 2.5f) {
                    KillEffect(Getplayer(), 2, eEspEraseMode_Both);
                    SetEffect(eEffDataType_Core, eEffId_32, this, 0, -1, EFF_OWNER_SAME);
                }
                Snd.SeStop(m_LoopSe);
                m_LoopSe = SND_ID_0;
            }
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                m_MotionPosDiff.x = 0.0f;
                m_MotionPosDiff.z = 0.0f;
            }
        }
        m_MotionPosDiff.z += m_WorkVec[0].z;
        m_WorkVec[0].z *= 0.9f;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    m_DamageRate = m_WorkF[0];
    if (m_DamageRate > 2.5f) {
        setAttack1(16, BLOW_HIGH_MIDDLE, DAMAGE_NO_SLAM_NEXT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(16, BLOW_HIGH_MIDDLE, DAMAGE_NO_SLAM_NEXT, SE_BLK_CORE, SE_NO_HIT);
    }
    moveAttack();
    if (m_SeqFlag & SEQ_NEXT) {
        if (m_ComboWait) {
            m_ComboWait--;
            m_PlFlag |= PLFLAG_DOWN_BLOW_NEXT;
        } else {
            m_ComboCnt = 0;
            m_ComboNo = 0;
        }
    }
    if (checkCommand(1)) {
        clearMotionCam(1, 0);
    }
}

void pl00::R1_downBlowNext() {
    keepHp(1);
    switch (m_Rno2) {
    case 0:
        searchTarget(SEARCH_BLOW);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        if (m_TargetTime > 0) {
            m_TargetTime = 45;
        }
        if (m_pTarget) {
            if (isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                CoreSave.addGameLevelPoint(20);
            }
        }
        setAttack1((int)(m_AttackRate * 10.0f), BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        setAttack2((int)(m_AttackRate * 10.0f), BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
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
            m_TargetTime = 20;
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                m_MotionPosDiff.x = 0.0f;
                m_MotionPosDiff.z = 0.0f;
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

void pl00::R1_godHand24() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    if (m_Rno2 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        setGodHandEffect();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        searchTarget(SEARCH_RUN);
        if (m_Rno3) {
            if (Sys.m_Language != cSys::LANGUAGE_JP) {
                setAttack1(230, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
                setAttack2(230, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            } else {
                setAttack1(200, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
                setAttack2(200, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            }
            motion = DATA(53);
            seq = DATA(55);
        } else {
            if (Sys.m_Language != cSys::LANGUAGE_JP) {
                setAttack1(100, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
                setAttack2(100, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            } else {
                setAttack1(80, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
                setAttack2(80, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
            clearMotionCam(1, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    moveAttack();
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        stopAttackSe();
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand25() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    switch (m_Rno2) {
    case 0:
        setGodHandEffect();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        if (m_Rno3) {
            setAttack1(400, BLOW_AROUND_60, DAMAGE_NO_LAUNCH_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(400, BLOW_AROUND_60, DAMAGE_NO_LAUNCH_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            CoreSave.useGodItem();
            CoreSave.useGodItem();
            motion = DATA(50);
            seq = DATA(52);
        } else {
            setAttack1(90, BLOW_AROUND_60, DAMAGE_NO_LAUNCH_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(90, BLOW_AROUND_60, DAMAGE_NO_LAUNCH_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
            clearMotionCam(1, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    moveAttack();
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        stopAttackSe();
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_airAttack() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        searchTarget(SEARCH_BLOW);
        if (m_pTarget) {
            if (isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                CoreSave.addGameLevelPoint(20);
            }
        }
        if (m_Rno3) {
            setAttack1((int)(m_AttackRate * 20.0f), BLOW_ABOVE_15, DAMAGE_NO_LAUNCH_BIG_AIR, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2((int)(m_AttackRate * 20.0f), BLOW_ABOVE_15, DAMAGE_NO_LAUNCH_BIG_AIR, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            m_IsAttackStart = 0;
            motion = DATA(114);
            seq = DATA(115);
        } else {
            setAttack1((int)(m_AttackRate * 20.0f), BLOW_ABOVE_12, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2((int)(m_AttackRate * 20.0f), BLOW_ABOVE_12, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            m_TargetTime = 20;
        }
        if (moveMotion(this)) {
            if (m_Rno3 == 0) {
                clearTarget();
            }
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (checkCommand(1)) {
        if (m_Rno3 == 0) {
            clearTarget();
        }
        clearMotionCam(1, 0);
    }
}

void pl00::R1_downAttack() {
    int wait;
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1((int)(m_AttackRate * 5.0f), BLOW_GROUND, DAMAGE_NO_LYING, SE_BLK_CORE, SE_NO_HIT);
        setAttack2((int)(m_AttackRate * 5.0f), BLOW_GROUND, DAMAGE_NO_LYING, SE_BLK_CORE, SE_NO_HIT);
        m_IsAttackStart = 0;
        SetMotion(this, DATA(120), DATA(121), 3, 0.0f, 0, 0);
        m_WorkI[0] = 0;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
        m_WorkVec[0].z = 0.0f;
        if (m_pTarget) {
            f32 dist = capVu0MagnitudeXZ(*m_pPos, *m_pTarget->getLockOnPos()) - 0.5f;
            if (dist > 0.0f && dist < 2.5f) {
                m_WorkVec[0].z = dist * 0.15f;
            }
        }
        m_WorkI[3] = 90;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (m_pTarget) {
            m_TargetTime = 30;
        }
        turnTarget(PI / 24.0f);
        if (moveMotion(this)) {
            if (m_pTarget && m_WorkI[2] > 0 && isDownEm(m_pTarget)) {
                m_Rno2 = 2;
            } else {
                m_Rno2 = 4;
            }
        }
        m_MotionPosDiff.z += m_WorkVec[0].z;
        m_WorkVec[0].z *= 0.9f;
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 0.8f * 0.8f) {
                m_MotionPosDiff.z = 0.0f;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(5, BLOW_GROUND, DAMAGE_NO_LYING, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(5, BLOW_GROUND, DAMAGE_NO_LYING, SE_BLK_CORE, SE_NO_HIT);
        m_IsAttackStart = 0;
        if (m_StickOnL) {
            if (m_StickAngAbsL > PI / 2.0f) {
                motion = DATA(149);
                switch (m_WorkI[1]) {
                default:
                case 0:
                    seq = DATA(150);
                    break;
                case 1:
                    seq = DATA(151);
                    break;
                case 2:
                    seq = DATA(152);
                    break;
                case 3:
                    seq = DATA(153);
                    break;
                case 4:
                    seq = DATA(154);
                    break;
                case 5:
                    seq = DATA(155);
                    break;
                }
            } else {
                motion = DATA(142);
                switch (m_WorkI[1]) {
                default:
                case 0:
                    seq = DATA(143);
                    break;
                case 1:
                    seq = DATA(144);
                    break;
                case 2:
                    seq = DATA(145);
                    break;
                case 3:
                    seq = DATA(146);
                    break;
                case 4:
                    seq = DATA(147);
                    break;
                case 5:
                    seq = DATA(148);
                    break;
                }
            }
        } else {
            motion = DATA(122);
            switch (m_WorkI[1]) {
            default:
            case 0:
                seq = DATA(123);
                break;
            case 1:
                seq = DATA(124);
                break;
            case 2:
                seq = DATA(125);
                break;
            case 3:
                seq = DATA(126);
                break;
            case 4:
                seq = DATA(127);
                break;
            case 5:
                seq = DATA(128);
                break;
            }
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        setMashActBtn();
        setPartsCam();
        if (m_pTarget) {
            m_TargetTime = 30;
        }
        turnTarget(PI / 24.0f);
        if (moveMotion(this)) {
            if (m_WorkI[2] > 0) {
                m_Rno2 = 2;
            } else {
                m_Rno2 = 4;
            }
            if (m_pTarget) {
                if (!isDownEm(m_pTarget)) {
                    m_Rno2 = 4;
                }
            } else {
                m_Rno2 = 4;
            }
        }
        m_SeqFlag |= SEQ_CANCEL;
        break;
    case 4:
        clearMotionCam(0, 0);
        SetMotion(this, DATA(129), DATA(130), 3, 0.0f, 0, 0);
        m_WorkI[3] = 0;
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_WorkI[2]) {
        m_WorkI[2]--;
    }
    m_WorkI[0]++;
    if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
        switch (m_WorkI[1]) {
        default:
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
        if (m_WorkI[1] >= 6) {
            m_WorkI[1] = 5;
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
    if (checkCommand(1)) {
        clearMotionCam(0, 0);
        return;
    }
    if (m_WorkI[3]) {
        m_WorkI[3]--;
        if (m_WorkI[3] == 0) {
            Snd.SeCall(SE_BLK_CORE, 218, *this, 0, 0, 0, 0);
        }
    }
}

void pl00::R1_kickBomb() {
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        clearActionButton();
        clearMotionCam(0, 0);
        setAttack1(20, BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(20, BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        m_IsAttackStart = 0;
        SetMotion(this, DATA(64), DATA(66), 3, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if ((m_SeqFlag & SEQ_ATTACK) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        kickBomb();
    }
    checkCommand(1);
}

void pl00::R1_clearFire() {
    cVec move;

    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        clearActionButton();
        clearMotionCam(0, 0);
        m_StateVec = getFirePos();
        SetMotion(this, DATA(131), DATA(439), 3, 15.0f, 0, 0);
        m_StateVec2 = m_StateVec - *m_pPos;
        m_Rno2++;
    case 1:
        move = m_StateVec2 * 0.1f;
        *m_pPos += move;
        m_StateVec2 -= move;
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        if (!(m_SeqFlag & SEQ_AIR)) {
            addNullSpeed(1.0f);
        }
        break;
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        clearFire();
    }
    m_SeqFlag |= SEQ_MOMENT;
    checkCommand(1);
}

void pl00::R1_weaponAttack() {
    u32 motion;
    u32 seq;

    if (isAttackHit(0) && m_pWeapon) {
        switch (m_Rno3) {
        default:
        case 0:
            damageWeapon(10);
            break;
        case 1:
            damageWeapon(15);
            break;
        }
        if (m_pWeapon && (m_pWeapon->m_Id == OBJ_ID_OM63 || m_pWeapon->m_Id == OBJ_ID_OMB7)) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_HIT_OM63, *this, 0, 0, 0, 0);
        }
    }
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        searchTarget(SEARCH_BLOW);
        switch (m_Rno3) {
        default:
        case 0:
            m_IsAttackStart = 0;
            switch (m_pWeapon->m_Id) {
            default:
                motion = DATA(237);
                seq = DATA(238);
                break;
            case OBJ_ID_OM77:
            case OBJ_ID_OM78:
                motion = DATA(579);
                seq = DATA(580);
                break;
            case OBJ_ID_OM6D:
            case OBJ_ID_OMAA:
            case OBJ_ID_OMAB:
                motion = DATA(585);
                seq = DATA(586);
                break;
            }
            if (m_pWeapon) {
                switch (m_pWeapon->m_Id) {
                default:
                case OBJ_ID_OM61:
                    seq = DATA(238);
                    setAttack1(20, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON);
                    setAttack2(20, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON);
                    break;
                case OBJ_ID_OM62:
                case OBJ_ID_OM7B:
                case OBJ_ID_OM90:
                case OBJ_ID_OMA9:
                    seq = DATA(239);
                    setAttack1(15, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    setAttack2(15, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    break;
                case OBJ_ID_OMA8:
                    seq = DATA(239);
                    setAttack1(30, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    setAttack2(30, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    break;
                case OBJ_ID_OMAD:
                case OBJ_ID_OMAE:
                case OBJ_ID_OMB4:
                    seq = DATA(239);
                    setAttack1(30, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    setAttack2(30, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    break;
                case OBJ_ID_OM63:
                    seq = DATA(238);
                    setAttack1(25, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    setAttack2(25, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    break;
                case OBJ_ID_OM80:
                    seq = DATA(238);
                    setAttack1(4, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HIT_OM80);
                    setAttack2(4, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HIT_OM80);
                    break;
                case OBJ_ID_OMB7:
                    seq = DATA(238);
                    setAttack1(20, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    setAttack2(20, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    break;
                case OBJ_ID_OM68:
                    seq = DATA(238);
                    setAttack1(30, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON);
                    setAttack2(30, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON);
                    break;
                case OBJ_ID_OM79:
                    seq = DATA(238);
                    setAttack1(30, BLOW_WEAPON, DAMAGE_NO_WEAPON1_SHOCK, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    setAttack2(30, BLOW_WEAPON, DAMAGE_NO_WEAPON1_SHOCK, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    break;
                case OBJ_ID_OMAF:
                    seq = DATA(238);
                    setAttack1(1, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    setAttack2(1, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    break;
                case OBJ_ID_OM75:
                case OBJ_ID_OM77:
                case OBJ_ID_OM78:
                    setAttack1(50, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    setAttack2(50, BLOW_WEAPON, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    break;
                case OBJ_ID_OMAA:
                case OBJ_ID_OMAB:
                    setAttack1(20, BLOW_WEAPON_THIN_30, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    setAttack2(20, BLOW_WEAPON_THIN_30, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    break;
                case OBJ_ID_OM6D:
                    setAttack1(50, BLOW_WEAPON_THIN_30, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    setAttack2(50, BLOW_WEAPON_THIN_30, DAMAGE_NO_WEAPON1, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    break;
                }
            }
            break;
        case 1:
            m_IsAttackStart = 0;
            switch (m_pWeapon->m_Id) {
            default:
                motion = DATA(240);
                seq = DATA(241);
                break;
            case OBJ_ID_OM77:
            case OBJ_ID_OM78:
                motion = DATA(581);
                seq = DATA(582);
                break;
            case OBJ_ID_OM6D:
            case OBJ_ID_OMAA:
            case OBJ_ID_OMAB:
                motion = DATA(587);
                seq = DATA(588);
                break;
            }
            if (m_pWeapon) {
                switch (m_pWeapon->m_Id) {
                default:
                case OBJ_ID_OM61:
                    seq = DATA(241);
                    setAttack1(40, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON);
                    setAttack2(40, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON);
                    break;
                case OBJ_ID_OM62:
                    seq = DATA(242);
                    setAttack1(30, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    setAttack2(30, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    break;
                case OBJ_ID_OM7B:
                case OBJ_ID_OM90:
                case OBJ_ID_OMA9:
                    seq = DATA(242);
                    setAttack1(30, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    setAttack2(30, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    break;
                case OBJ_ID_OMA8:
                    seq = DATA(242);
                    setAttack1(60, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    setAttack2(60, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    break;
                case OBJ_ID_OMAD:
                case OBJ_ID_OMAE:
                case OBJ_ID_OMB4:
                    seq = DATA(242);
                    setAttack1(60, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    setAttack2(60, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    break;
                case OBJ_ID_OM63:
                    seq = DATA(241);
                    setAttack1(50, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    setAttack2(50, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    break;
                case OBJ_ID_OM80:
                    seq = DATA(241);
                    setAttack1(8, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HIT_OM80);
                    setAttack2(8, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HIT_OM80);
                    break;
                case OBJ_ID_OMB7:
                    seq = DATA(241);
                    setAttack1(40, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    setAttack2(40, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    break;
                case OBJ_ID_OM68:
                    seq = DATA(241);
                    setAttack1(60, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON);
                    setAttack2(60, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON);
                    break;
                case OBJ_ID_OM79:
                    seq = DATA(241);
                    setAttack1(60, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2_SHOCK, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    setAttack2(60, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2_SHOCK, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_2);
                    break;
                case OBJ_ID_OMAF:
                    seq = DATA(241);
                    setAttack1(2, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    setAttack2(2, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_BLADE);
                    break;
                case OBJ_ID_OM75:
                case OBJ_ID_OM77:
                case OBJ_ID_OM78:
                    setAttack1(100, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    setAttack2(100, BLOW_WEAPON_HIGH_15, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    break;
                case OBJ_ID_OMAA:
                case OBJ_ID_OMAB:
                    setAttack1(40, BLOW_WEAPON_LONG_40, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    setAttack2(40, BLOW_WEAPON_LONG_40, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    break;
                case OBJ_ID_OM6D:
                    setAttack1(100, BLOW_WEAPON_LONG_40, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    setAttack2(100, BLOW_WEAPON_LONG_40, DAMAGE_NO_WEAPON2, SE_BLK_CORE, cOmWeapon::SE_HAND_ON_STRONG);
                    break;
                }
            }
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        if (m_pTarget) {
            m_TargetTime = 20;
        }
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                m_MotionPosDiff.x = 0.0f;
                m_MotionPosDiff.z = 0.0f;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    checkCommand(1);
}

void pl00::R1_weaponThrow() {
    u32 motion;
    u32 seq;

    m_PlFlag |= PLFLAG_THROW;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        searchTarget(SEARCH_THROW);
        if (m_pWeapon && m_pWeapon->m_Id == OBJ_ID_OMAF) {
            clearTarget();
        }
        motion = DATA(243);
        seq = DATA(244);
        if (m_pWeapon) {
            switch (m_pWeapon->m_Id) {
            default:
                motion = DATA(243);
                seq = DATA(244);
                break;
            case OBJ_ID_OM6D:
            case OBJ_ID_OM77:
            case OBJ_ID_OM78:
            case OBJ_ID_OMAA:
            case OBJ_ID_OMAB:
                motion = DATA(583);
                seq = DATA(584);
                break;
            case OBJ_ID_OM7B:
            case OBJ_ID_OM90:
                motion = DATA(243);
                seq = DATA(244);
                if (m_pWeapon->getSubWeapon()) {
                    motion = DATA(589);
                    seq = DATA(590);
                    m_Rno3 = 1;
                }
                break;
            case OBJ_ID_OMAF:
                motion = DATA(560);
                seq = DATA(561);
                break;
            }
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        if (m_pTarget) {
            m_TargetTime = 20;
        }
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            clearTarget();
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        cOmWeapon *pSub = m_pWeapon->getSubWeapon();
        if (pSub) {
            if (m_pWeapon->m_Id == OBJ_ID_OM90) {
                cOmWeapon *pArrow = (cOmWeapon *)CreateObj(OBJ_ID_OM7C, OBJ_ID_NONE);
                if (pArrow) {
                    cVec pos;
                    cVec rot;
                    pArrow->Initialize();
                    *pArrow->m_pPos = *m_pPos;
                    pArrow->m_PosOld = *m_pPos;
                    pArrow->m_Rot.set(0.0f, 0.0f, 0.0f);
                    pos.set(0.0f, 0.0f, 0.0f);
                    rot.set(0.0f, 0.0f, 0.0f);
                    pArrow->setParent(m_pWeapon, 2, pos, rot);
                    throwWeapon(pArrow);
                    SetEffect(eEffDataType_Core, eEffId_67, m_pWeapon, 0, -1, EFF_OWNER_SAME);
                }
            } else {
                throwWeapon(pSub);
                m_pWeapon->clearSubWeapon();
                SetEffect(eEffDataType_Core, eEffId_67, m_pWeapon, 0, -1, EFF_OWNER_SAME);
            }
        } else {
            throwWeapon();
        }
    }
    if (m_Rno3) {
        m_PlFlag |= PLFLAG_THROW_SUB_WEAPON;
    }
    if (checkCommand(1)) {
        clearTarget();
    }
}

void pl00::R1_throwObj() {
    m_PlFlag |= PLFLAG_THROW;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        searchTarget(SEARCH_THROW);
        if (m_pThrowObj) {
            SetMotion(m_pThrowObj, DATA(223), DATA(230), 3, 0.0f, 0, 0);
        }
        SetMotion(this, DATA(217), DATA(218), 3, 0.0f, 0, 0);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        if (m_pTarget) {
            m_TargetTime = 20;
        }
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            clearTarget();
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        throwObj();
    }
    if (checkCommand(1)) {
        clearTarget();
    }
}

void pl00::R1_backAttack() {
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
            setAttack1(50, BLOW_FRONT_LONG_20, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(50, BLOW_FRONT_LONG_20, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        } else {
            motion = DATA(293);
            seq = DATA(294);
            setAttack1(50, BLOW_BEHIND, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(50, BLOW_BEHIND, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.05f);
    }
    if (checkCommand(1)) {
        clearMotionCam(1, 0);
    }
}

void pl00::R1_godHand26() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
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
        setAttack1(400, BLOW_HIGH_10_2, DAMAGE_NO_BLOW_AWAY, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(400, BLOW_HIGH_10_2, DAMAGE_NO_BLOW_AWAY, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand27() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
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
        setAttack1(700, BLOW_FRONT_SQUARE_20, DAMAGE_NO_BLOW_AWAY, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(700, BLOW_FRONT_SQUARE_20, DAMAGE_NO_BLOW_AWAY, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.05f);
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand28() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    if (m_Rno2 != 0 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(130, BLOW_FRONT_SQUARE_15, DAMAGE_NO_FLOAT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(130, BLOW_FRONT_SQUARE_15, DAMAGE_NO_FLOAT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        m_IsAttackStart = 1;
        SetMotion(this, DATA(112), DATA(113), 3, 0.0f, 0, 0);
        setGodHandEffect();
        g_EmManage.SetSpeedRate(0.1f);
        turnTarget(PI);
        m_WorkI[0] = 1;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (m_SeqFlag & SEQ_SLOW) {
            g_CollSolidManage.SetActive(this, false);
        }
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand29() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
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
                setAttack1(100, BLOW_MIDDLE, DAMAGE_NO_FLAT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
                setAttack2(50, BLOW_MIDDLE, DAMAGE_NO_FLAT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            } else {
                setAttack1(60, BLOW_MIDDLE, DAMAGE_NO_FLAT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
                setAttack2(60, BLOW_MIDDLE, DAMAGE_NO_FLAT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            }
            motion = DATA(131);
            seq = DATA(133);
        } else {
            setAttack1(35, BLOW_MIDDLE, DAMAGE_NO_FLAT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(35, BLOW_MIDDLE, DAMAGE_NO_FLAT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
        if (m_SeqFlag & SEQ_SLOW) {
            g_CollSolidManage.SetActive(this, false);
        }
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        if (m_SeqFlag & SEQ_SLOW) {
            if (m_pTarget) {
                if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                    m_MotionPosDiff.x = 0.0f;
                    m_MotionPosDiff.z = 0.0f;
                }
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.05f);
    }
    if (m_SeqFlag & SEQ_ATTACK) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(0, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand30() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        switch (CoreSave.getCostumeNo()) {
        default:
        case COSTUME_ORIGINAL:
        case COSTUME_DEVIL_HAND:
        case COSTUME_KARATE:
        case COSTUME_CARNIVAL:
            setOmBE(0x29, 0);
            break;
        case COSTUME_ORIGINAL_END:
        case COSTUME_DEVIL_HAND_END:
        case COSTUME_KARATE_END:
        case COSTUME_CARNIVAL_END:
            setOmBE(0x2A, 0);
            setOmBE(0x2B, 0);
            break;
        }
    }
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand31() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        setOmBE(0x2F, 0);
    }
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.05f);
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand32() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    if (m_Rno2 != 0 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(50, BLOW_FRONT_SMALL, DAMAGE_NO_ESCAPED, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(50, BLOW_FRONT_SMALL, DAMAGE_NO_ESCAPED, SE_BLK_CORE, SE_NO_HIT);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
        stopAttackSe();
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand33() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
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
        setAttack1(20, BLOW_HIGH_5, DAMAGE_NO_KEEP_UP, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(80, BLOW_HIGH_10_2, DAMAGE_NO_BLOW_AWAY, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand34() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(140, BLOW_HIGH_MIDDLE_7, DAMAGE_NO_HEAD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(140, BLOW_HIGH_MIDDLE_7, DAMAGE_NO_HEAD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        setOmBE(0x2E, 0);
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand35() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
        m_WorkI[0] = 0;
        if (m_Rno3) {
            setOmBE(0x2D, 0);
            setOmBE(0x2D, 1);
            setOmBE(0x2D, 2);
        } else {
            setOmBE(0x2C, 0);
        }
    }
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand36() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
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
            setAttack1(225, BLOW_FRONT_UPRIGHT, DAMAGE_NO_KEEP_UP, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(225, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            break;
        case 1:
            SetMotion(this, DATA(508), DATA(509), 3, 0.0f, 0, 0);
            setAttack1(45, BLOW_FRONT_UPRIGHT, DAMAGE_NO_KEEP_UP, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(45, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            break;
        case 2:
            SetMotion(this, DATA(510), DATA(511), 3, 0.0f, 0, 0);
            setAttack1(60, BLOW_FRONT_UPRIGHT, DAMAGE_NO_KEEP_UP, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(100, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            break;
        case 3:
            SetMotion(this, DATA(518), DATA(519), 3, 0.0f, 0, 0);
            if (Sys.m_Language != cSys::LANGUAGE_JP) {
                setAttack1(45, BLOW_FRONT_UPRIGHT, DAMAGE_NO_KEEP_UP_NO_KILL, SE_BLK_CORE, SE_NO_HIT_HEAVY);
                setAttack2(50, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            } else {
                setAttack1(50, BLOW_FRONT_UPRIGHT, DAMAGE_NO_KEEP_UP_NO_KILL, SE_BLK_CORE, SE_NO_HIT_HEAVY);
                setAttack2(70, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            }
            break;
        case 4:
            SetMotion(this, DATA(520), DATA(521), 3, 0.0f, 0, 0);
            setAttack1(40, BLOW_FRONT_UPRIGHT, DAMAGE_NO_KEEP_UP, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(80, BLOW_HIGH_10, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            break;
        case 5:
            clearTarget();
            SetMotion(this, DATA(522), DATA(523), 3, 0.0f, 0, 0);
            setAttack1(160, BLOW_AROUND_60, DAMAGE_NO_BLOW_BACK_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
            setAttack2(160, BLOW_AROUND_60, DAMAGE_NO_BLOW_BACK_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        if (m_pTarget) {
            f32 dist = capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos());
            if (dist < 1.21f) {
                m_MotionPosDiff.x = 0.0f;
                m_MotionPosDiff.z = 0.0f;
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
    if (m_SeqFlag & SEQ_SLOW) {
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
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand37() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    if (m_Rno2 != 0 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(200, BLOW_CHEST, DAMAGE_NO_FLOAT_NEXT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(200, BLOW_CHEST, DAMAGE_NO_FLOAT_NEXT, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 1.21f) {
                m_MotionPosDiff.x = 0.0f;
                m_MotionPosDiff.z = 0.0f;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand38() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    if (m_Rno2 && !m_IsAttackHit && isAttackHit(1)) {
        m_IsAttackHit = 1;
        CoreSave.useGodItem();
    }
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setAttack1(80, BLOW_HIGH_15, DAMAGE_NO_STUN, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(80, BLOW_HIGH_15, DAMAGE_NO_STUN, SE_BLK_CORE, SE_NO_HIT_HEAVY);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        if (m_SeqFlag & SEQ_MOMENT) {
            if (m_pTarget) {
                cGameObj *pObj = m_pTarget;
                if (!strcmp("cEm3f", pObj->m_pClassName)) {
                    pObj = ((cEm3f *)m_pTarget)->getParent();
                }
                setRno(pObj, cEm00::R0_DAMAGE, cEm00::R1_DAMAGE_PULLED, 0, 0);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
    if (checkCommand(1)) {
        endGodHandEffect();
        clearMotionCam(1, 0);
        return;
    }
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHeat() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setGodHandEffect();
        setAttack1(5, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(5, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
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
        if (m_SeqFlag & SEQ_SLOW) {
            g_CollSolidManage.SetActive(this, false);
        }
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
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
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHeal() {
    u32 motion;
    u32 seq;
    int heal;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    switch (m_Rno2) {
    case 0:
        clearTarget();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        setGodHandEffect();
        setAttack1(5, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(5, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        m_IsAttackStart = 1;
        m_SeqFlag |= SEQ_ATTACK1;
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
            heal = m_HpMax * 0.3f;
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
        if (m_SeqFlag & SEQ_SLOW) {
            g_CollSolidManage.SetActive(this, false);
        }
        if (moveMotion(this)) {
            endGodHandEffect();
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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
    m_SeqFlag |= SEQ_WIND;
    m_WindPow = 0.05f;
}

void pl00::R1_godHand41() {
    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_EmManage.SetBigHitEffWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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
        if (m_SeqFlag & SEQ_MOMENT) {
            g_EmManage.SetPlSorry();
        }
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_SeqFlag & SEQ_ATTACK1) {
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
        setAttack1(5, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(5, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        m_IsAttackStart = 1;
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        dropThrowObj();
        dropWeapon();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && g_HeatSys.m_HeatMode == 0) {
        g_HeatSys.SetHeatMode(1);
        m_PlFlag = (m_PlFlag | PLFLAG_HEAT) & ~PLFLAG_HEAT_END;
        dropWeapon();
        dropThrowObj();
    }
    moveAttack();
    if (!checkCommand(1)) {
        m_SeqFlag |= SEQ_WIND;
        m_WindPow = 0.05f;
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
        setAttack1(5, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(5, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        m_IsAttackStart = 1;
        m_SeqFlag |= SEQ_ATTACK1;
        moveAttack();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (!checkCommand(1)) {
        if (m_SeqFlag & SEQ_ATTACK1) {
            m_PlFlag = (m_PlFlag & ~PLFLAG_HEAT) | PLFLAG_HEAT_END;
        }
        m_SeqFlag |= SEQ_WIND;
        m_WindPow = 0.05f;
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_StateTimer) {
            m_StateTimer = 0;
            if (g_EmManage.SetEmAnger(*m_pPos, m_Rot.y, 15.0f, PI / 6.0f)) {
                if (CoreSave.getGameLevel() != GAME_LEVEL_MAX) {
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

void pl00::R1_godReel() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0: {
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        searchTarget(SEARCH_GOD_REEL);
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
            m_TargetTime = 20;
            setGodReelEffect();
            m_PlFlag |= PLFLAG_GOD_REEL;
        }
        if (m_SeqFlag & SEQ_SLOW) {
            if (m_WorkI[1]) {
                if (m_pActionButton == 0) {
                    m_pActionButton = moveGodReel();
                }
                if (m_WorkI[0]) {
                    m_WorkI[0]--;
                    if (m_AttackSe == 0) {
                        m_AttackSe = (eSndId)Snd.SeCall(SE_BLK_CORE, 4, *this, 0, 0, 0, 0);
                    }
                    g_EmManage.SetSpeedRate(0.03f);
                    m_MotionSpeed = 0.03f;
                    SetMotionStep(this, 0.03f);
                    Snd.m_SuspendFlag2 |= cSnd::SUSPEND_START;
                    Snd.m_SuspendFlag |= cSnd::SUSPEND_START;
                    if (m_WorkI[3]) {
                        m_WorkI[3] = 0;
                        if (m_PlFlag & PLFLAG_HEAT_END) {
                            switch (CoreSave.getCostumeNo()) {
                            default:
                            case COSTUME_ORIGINAL:
                            case COSTUME_DEVIL_HAND:
                            case COSTUME_KARATE:
                            case COSTUME_CARNIVAL:
                                SetEffect(eEffDataType_Core, eEffId_0E, this, 0, -1, EFF_OWNER_SAME);
                                break;
                            case COSTUME_ORIGINAL_END:
                            case COSTUME_DEVIL_HAND_END:
                            case COSTUME_KARATE_END:
                            case COSTUME_CARNIVAL_END:
                                break;
                            }
                        }
                    }
                }
            }
            if (m_SeqFlag & SEQ_SLOW) {
                if (m_StateTimer) {
                    m_StateTimer--;
                } else if (m_PushAction && m_WorkI[2] == 0) {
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
        if (m_WorkI[0] == 0 && m_WorkI[2] == 0) {
            okActionButton();
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            clearActionButton();
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeqFlag & SEQ_SLOW) {
            m_SeqFlag |= SEQ_WIND;
            m_WindPow = 0.05f;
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_SeqFlag & SEQ_NEXT) {
        m_PlFlag |= PLFLAG_GOD_REEL_END;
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
        SetTgtTurn(m_StateVec, PI);
        m_WorkI[1] = 0;
        m_WorkVec[1].x = 99999.9f;
        m_WorkVec[1].y = 99999.9f;
        m_WorkVec[1].z = 99999.9f;
        m_Rno2++;
    case 1: {
        m_MotionMode |= MOTION_NO_LOOP;
        moveMotion(this);
        if (capVu0MagnitudeSqXZ(m_WorkVec[1], m_PosOld) < (m_WorkVec[0].z * 0.5f) * (m_WorkVec[0].z * 0.5f)) {
            m_WorkI[1]++;
            if (m_WorkI[1] >= 2) {
                setRno(this, R0_MOVE, R1_WAIT, 0, 0);
            }
        } else {
            m_WorkI[1] = 0;
        }
        m_WorkVec[1] = m_PosOld;
        f32 dist = capVu0MagnitudeSqXZ(*m_pPos, m_StateVec);
        if (dist < 4.0f) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        m_MotionPosDiff.x = 0.0f;
        m_MotionPosDiff.y = 0.0f;
        m_MotionPosDiff.z = dist > 6.25f ? 2.0f : 1.0f; /* set again in the next line */
        m_MotionPosDiff.z = 2.0f;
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
        Snd.SeCall(SE_BLK_CORE, SE_NO_TAKE_WEAPON, *this, 0, 0, 0, 0);
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_pWeapon == 0) {
        takeWeapon();
    }
    checkCommand(1);
}

void pl00::R1_createWeapon() {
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
        Snd.SeCall(SE_BLK_CORE, SE_NO_TAKE_WEAPON, *this, 0, 0, 0, 0);
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_pWeapon == 0) {
        m_pWeapon = (cOmWeapon *)CreateObj(OBJ_ID_OMAF, OBJ_ID_NONE);
        if (m_pWeapon) {
            m_pWeapon->Initialize();
            *m_pWeapon->m_pPos = *m_pPos;
            m_pWeapon->m_PosOld = *m_pPos;
            m_pWeapon->m_Rot.set(0.0f, 0.0f, 0.0f);
            takeWeapon();
        }
    }
    checkCommand(1);
}

void pl00::R1_takeNextWeapon() {
    u32 motion;
    u32 seq;

    m_MutekiTime = 5.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    g_CollSolidManage.SetActive(this, false);
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        motion = DATA(562);
        seq = DATA(563);
        m_pWeapon = m_pNextWeapon;
        if (m_pWeapon) {
            cMatrix mtx;
            cVec ofs;
            MtxInitRotY(mtx, m_Rot.y);
            ofs.x = 0.0f;
            ofs.y = 0.0f;
            ofs.z = -1.0f;
            ofs *= mtx;
            m_pPos->x = m_pWeapon->m_pPos->x + ofs.x;
            m_pPos->z = m_pWeapon->m_pPos->z + ofs.z;
            m_pWeapon->setMotion();
            *m_pWeapon->m_pPos = *m_pPos;
            m_pWeapon->m_Rot = m_Rot;
            SetMotion(m_pWeapon, DATA(576), 0, 0, 0.0f, 0, 0);
        }
        SetMotion(this, motion, seq, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (m_pWeapon) {
            *m_pWeapon->m_pPos = *m_pPos;
            m_pWeapon->m_Rot = m_Rot;
        }
        turnTarget(PI / 16.0f);
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            takeWeapon();
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (checkCommand(1)) {
        clearMotionCam(0, 0);
        takeWeapon();
    }
}

void pl00::R1_takeThrowObj() {
    bool isBack;

    m_MutekiTime = 5.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    m_MotionSpeed = field_0x5dc = 1.25f;
    SetMotionStep(this, 1.25f);
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        isBack = false;
        clearPushLog();
        clearTarget();
        m_StateVec.x = 0.0f;
        m_StateVec.y = 0.0f;
        m_StateVec.z = 1.0f;
        m_StateVec *= m_Mtx;
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 40.0f, PI, 0, 0, 0);
        if (m_pTarget) {
            m_StateVec = *m_pTarget->getLockOnPos();
            f32 ang = Turn_dest(*m_pPos, m_Rot.y, *m_pTarget->getLockOnPos(), PI);
            ang = absF(ang);
            if (ang > PI * 0.75f) {
                isBack = true;
            }
        }
        m_WorkF[0] = m_Rot.y;
        if (isBack) {
            takeThrowObj();
            if (m_pThrowObj) {
                SetMotion(m_pThrowObj, DATA(222), DATA(229), 0, 0.0f, 0, 0);
                g_CollScr.SetCollEnable(m_pThrowObj->m_ScrName, false);
            }
            SetMotion(this, DATA(215), DATA(216), 0, 0.0f, 0, 0);
            m_WorkF[0] = m_Rot.y + PI;
            m_WorkF[0] = Adjust_theta(m_WorkF[0]);
        } else {
            takeThrowObj();
            if (m_pThrowObj) {
                SetMotion(m_pThrowObj, DATA(442), DATA(443), 0, 0.0f, 0, 0);
                g_CollScr.SetCollEnable(m_pThrowObj->m_ScrName, false);
            }
            SetMotion(this, DATA(440), DATA(441), 0, 0.0f, 0, 0);
        }
        clearTarget();
        m_Rno2++;
    case 1:
        setPartsCam();
        if (m_SeqFlag & SEQ_NEXT) {
            f32 ang = Turn_dest(*m_pPos, m_WorkF[0], m_StateVec, PI / 14.0f);
            m_WorkF[0] += ang;
            m_WorkF[0] = Adjust_theta(m_WorkF[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::R1_jumpUp() {
    m_MutekiTime = 5.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        m_Rot.y = m_ActionAngY;
        SetMotion(this, DATA(305), DATA(306), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        m_PlFlag |= PLFLAG_NO_GROUND;
        g_CollSolidManage.SetActive(this, false);
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    case 2:
        *m_pPos = m_ActionPos;
        m_PosOld = *m_pPos;
        m_Rot.y = m_ActionAngY;
        SetMotion(this, DATA(309), DATA(310), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::R1_jumpDown() {
    u32 motion;
    u32 seq;
    cVec from;
    cVec to;
    cVec hit;

    m_MutekiTime = 5.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        m_pPos->x = m_ActionPos.x;
        m_pPos->z = m_ActionPos.z;
        m_PosOld = *m_pPos;
        m_Rot.y = m_ActionAngY;
        SetMotion(this, DATA(307), DATA(308), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        m_PlFlag |= PLFLAG_NO_GROUND;
        g_CollSolidManage.SetActive(this, false);
        if (moveMotion(this)) {
            m_Rno2 = 2;
        }
        m_MotionPosDiff.z *= 2.0f;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeqFlag & SEQ_NEXT) {
            from = m_PosOld;
            to = *m_pPos;
            from.y += 0.5f;
            if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                m_pPos->y = hit.y;
                m_Rno2 = 2;
            }
        }
        break;
    case 2:
        motion = DATA(309);
        seq = DATA(310);
        SetEffectParts(eEffDataType_Core, eEffId_2D, this, 0, 0.0f, 0.0f, 0.0f, 1.0f, -1);
        SetMotion(this, motion, seq, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_jump() {
    u32 motion;
    u32 seq;
    cVec from;
    cVec to;
    cVec hit;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        m_Rot.y = m_ActionAngY;
        SetMotion(this, DATA(556), DATA(557), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        m_PlFlag |= PLFLAG_NO_GROUND | PLFLAG_NO_WALL;
        g_CollSolidManage.SetActive(this, false);
        m_MotionMode |= MOTION_NO_LOOP;
        if (moveMotion(this)) {
            bitOn(Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeqFlag & SEQ_NEXT) {
            from = *m_pPos;
            to = *m_pPos;
            from.y += 0.5f;
            to.y -= 1.0f;
            if (ChkLine(from, to, &hit, 0, AK_HIT_INFO::KIND_FLOOR, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                m_pPos->y = hit.y;
                m_Rno2 = 2;
                m_PlFlag &= ~PLFLAG_NO_GROUND;
                m_PlFlag &= ~PLFLAG_NO_WALL;
                g_CollSolidManage.SetActive(this, true);
                m_SeqFlag &= ~SEQ_AIR;
            }
        }
        if (m_SeqFlag & SEQ_ATTACK1) {
            m_Hp = 0;
            Snd.DieDemoStart();
            setVib(VIB_LONG);
        }
        return;
    case 2:
        motion = DATA(564);
        seq = DATA(565);
        SetEffectParts(eEffDataType_Core, eEffId_2D, this, 0, 0.0f, 0.0f, 0.0f, 1.0f, -1);
        SetMotion(this, motion, seq, 0, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_ignition() {
    m_MutekiTime = 5.0f;
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearPushLog();
        clearTarget();
        m_pPos->x = m_ActionPos.x;
        m_pPos->z = m_ActionPos.z;
        m_PosOld = *m_pPos;
        m_Rot.y = m_ActionAngY;
        SetMotion(this, DATA(558), DATA(559), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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
        m_pPos->x = m_ActionPos.x;
        m_pPos->z = m_ActionPos.z;
        m_PosOld = *m_pPos;
        m_Rot.y = m_ActionAngY;
        SetMotion(this, DATA(597), DATA(598), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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

void pl00::R1_sucked() {
    int wait;
    f32 speed;
    f32 dist;

    m_MutekiTime = 30.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    m_PlFlag |= PLFLAG_HEAT_STOP;
    g_CollSolidManage.SetActive(this, false);
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        SetMotion(this, DATA(568), DATA(569), 0, 0.0f, 0, 0);
        moveMotion(this);
        Snd.SeCall(SE_BLK_ROOM, 245, *this, 0, 0, 0, 0);
        m_Rno2++;
    case 1:
        m_Rot.y += Turn_dest(m_StateVec, m_Rot.y, *m_pPos, m_MotionSpeed * (PI / 8.0f));
        m_Rot.y = Adjust_theta(m_Rot.y);
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        m_MotionPosDiff.z = -0.1f;
        addNullSpeed(1.0f);
        return;
    case 2:
        SetMotion(this, DATA(570), DATA(571), 0, 0.0f, 0, 0);
        m_StateTimer = 10;
        m_WorkF[0] = 30.0f;
        m_WorkI[0] = 0;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
        m_Rno2++;
    case 3:
        setMashActBtn();
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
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
            if (m_WorkI[0] > wait) {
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
            m_MotionSpeed = 1.2f;
            break;
        case 2:
            m_MotionSpeed = 1.4f;
            break;
        case 3:
            m_MotionSpeed = 1.6f;
            break;
        case 4:
            m_MotionSpeed = 1.8f;
            break;
        case 5:
            m_MotionSpeed = 2.0f;
            break;
        case 6:
            m_MotionSpeed = 2.2f;
            break;
        case 7:
            m_MotionSpeed = 2.5f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        speed = (m_MotionSpeed - 1.5f) * 0.1f;
        if (capVu0MagnitudeSqXZ(*m_pPos, m_StateVec) < 0.09f && speed < 0.0f) {
            speed = 0.0f;
        }
        m_Rot.y += Turn_dest(m_StateVec, m_Rot.y, *m_pPos, m_MotionSpeed * (PI / 8.0f));
        m_Rot.y = Adjust_theta(m_Rot.y);
        setPartsCam();
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        m_MotionPosDiff.z = speed;
        addNullSpeed(1.0f);
        if (m_WorkF[0] > 0.0f) {
            m_WorkF[0] -= m_MotionSpeed;
        }
        dist = capVu0MagnitudeSqXZ(*m_pPos, m_StateVec);
        if (dist < 0.25f && m_WorkF[0] <= 0.0f) {
            m_Rno2 = 4;
            return;
        }
        if (dist > m_StateVec2.z * m_StateVec2.z) {
            m_Rno2 = 6;
            return;
        }
        m_StateTimer--;
        if (m_StateTimer <= 0) {
            m_StateTimer = 10;
            Snd.SeCall(SE_BLK_ROOM, 246, *this, 0, 0, 0, 0);
        }
        return;
    case 4:
        SetMotion(this, DATA(574), DATA(575), 0, 0.0f, 0, 0);
        Snd.DieDemoStart();
        setVib(VIB_LONG);
        Snd.SeCall(SE_BLK_ROOM, 247, *this, 0, 0, 0, 0);
        m_Rno2++;
    case 5:
        m_MotionMode |= MOTION_NO_LOOP;
        if (moveMotion(this)) {
            m_Hp = 0;
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    case 6:
        SetMotion(this, DATA(572), DATA(573), 0, 0.0f, 0, 0);
        m_Rno2++;
    case 7:
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

bool pl00::ckSucked() {
    cVec pos;
    f32 range;

    if (Sys.m_RoomNo != 0x700) {
        return false;
    }
    if (!g_SceAt.isHitAt12(*m_pPos, &pos, &range)) {
        return false;
    }
    if (g_HeatSys.m_HeatMode) {
        return false;
    }
    m_StateVec = pos;
    m_StateVec2.z = range;
    setRno(this, R0_MOVE, R1_SUCKED, 0, 0);
    return true;
}

void pl00::R1_mashBlow() {
    u32 motion;
    u32 seq;
    int wait;
    f32 dist;
    f32 min;
    f32 max;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        clearMotionCam(1, 0);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        m_Rno3 = irand() & 1;
        if (m_Rno3) {
            setAttack1((int)(m_AttackRate * 3.0f), BLOW_HIGH, DAMAGE_NO_MASH, SE_BLK_CORE, SE_NO_HIT);
            setAttack2((int)(m_AttackRate * 20.0f), BLOW_HIGH, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT);
            SetMotion(this, DATA(423), DATA(424), 3, 0.0f, 0, 0);
        } else {
            setAttack1((int)(m_AttackRate * 3.0f), BLOW_HIGH, DAMAGE_NO_MASH, SE_BLK_CORE, SE_NO_HIT);
            setAttack2((int)(m_AttackRate * 20.0f), BLOW_HIGH, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT);
            SetMotion(this, DATA(512), DATA(513), 3, 0.0f, 0, 0);
        }
        m_IsAttackStart = 0;
        m_WorkI[2] = 0;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (m_pTarget) {
            m_TargetTime = 30;
        }
        turnTarget(PI / 8.0f);
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            m_WorkI[2]++;
        }
        if (moveMotion(this)) {
            if (m_pTarget == 0) {
                m_Rno2 = 4;
            } else if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) > 16.0f) {
                setRno(this, R0_MOVE, R1_WAIT, 0, 0);
            } else {
                m_Rno2 = 2;
            }
        }
        if (m_pTarget) {
            cVec dir;
            dir = *m_pTarget->getLockOnPos() - *m_pPos;
            dir.y = 0.0f;
            dist = capVu0LengthSq(dir);
            dist = sqrtf(dist);
            if (dist < 4.0f) {
                if (m_Rno3) {
                    min = 1.1f;
                    max = 0.9f;
                } else {
                    min = 1.3f;
                    max = 1.1f;
                }
                if (dist > max) {
                    dir = dir.normalize();
                    dir *= 0.1f;
                    *m_pPos += dir;
                }
                if (dist < min) {
                    dir = dir.normalize();
                    dir *= 0.05f;
                    *m_pPos -= dir;
                }
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        if (m_Rno3) {
            motion = DATA(425);
            seq = DATA(426);
        } else {
            motion = DATA(514);
            seq = DATA(515);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
        if (m_pTarget) {
            if (capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos()) < 6.25f) {
                m_pTarget->m_Rot.y = m_Rot.y + PI;
                m_pTarget->m_Rot.y = Adjust_theta(m_pTarget->m_Rot.y);
            }
        }
        m_Rno2++;
    case 3:
        setMashActBtn();
        if (m_pTarget) {
            m_TargetTime = 30;
        }
        turnTarget(PI / 8.0f);
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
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
            if (m_WorkI[0] > wait) {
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
            m_MotionSpeed = 1.25f;
            break;
        case 1:
            m_MotionSpeed = 1.5f;
            break;
        case 2:
            m_MotionSpeed = 1.75f;
            break;
        case 3:
            m_MotionSpeed = 2.0f;
            break;
        case 4:
            m_MotionSpeed = 2.25f;
            break;
        case 5:
            m_MotionSpeed = 2.5f;
            break;
        case 6:
            m_MotionSpeed = 2.75f;
            break;
        case 7:
            m_MotionSpeed = 3.0f;
            break;
        }
        SetMotionStep(this, m_MotionSpeed);
        setPartsCam();
        moveMotion(this);
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_StateTimer <= 0) {
            m_Rno2++;
        }
        if (m_pTarget) {
            cVec dir;
            dir = *m_pTarget->getLockOnPos() - *m_pPos;
            dir.y = 0.0f;
            dist = capVu0LengthSq(dir);
            dist = sqrtf(dist);
            if (dist < 2.5f) {
                if (dist > 1.0f) {
                    dir = dir.normalize();
                    dir *= 0.05f;
                    *m_pPos += dir;
                }
                if (dist < 0.8f) {
                    dir = dir.normalize();
                    dir *= 0.05f;
                    *m_pPos -= dir;
                }
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        if (m_Rno3) {
            motion = DATA(427);
            seq = DATA(428);
        } else {
            motion = DATA(516);
            seq = DATA(517);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (checkCommand(1)) {
        clearMotionCam(0, 0);
    } else if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.05f);
    }
}

void pl00::R1_catched29() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(((1.0f / pEm->m_Scale.x) * -0.5842f), 0.0f, (1.0f / pEm->m_Scale.z) * 0.1376f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED29_1, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        m_StateCount = 30;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::R1_catched30() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.3293f, 0.0f, 1.6646f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED30_1, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::R1_catched31() {
    int wait;
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.1818f, 0.0f, 1.1786f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED31_1, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(pEm, cVec(-0.2336f, 0.0f, 1.2152f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED31_2, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            switch (m_WorkI[1]) {
            default:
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
        setCatchPos(pEm, cVec(-0.2542f, 0.0f, 1.1687f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED31_3, 0.0f, 0.0f);
        m_StateCount = 15;
        m_Rno2++;
    case 5:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_SeTimer) {
        cParts *pParts = getParts(MAN_KNEE_L);
        if (pParts) {
            SetEffectPos(eEffDataType_Core, eEffId_4F, 0, *pParts->m_pPos, 1.0f, -1);
        }
        m_SeTimer = 0;
    } else {
        m_SeTimer = 1;
    }
}

void pl00::R1_catched32() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.5191f, 0.0f, 0.0427f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED32_1, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        m_StateCount = 30;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}

void pl00::R1_catched33() {
    int wait;
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(0.3382f, 0.0f, -0.3403f), 0, PI);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED33_1, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED33_2, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            switch (m_WorkI[1]) {
            default:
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
        pEm->GetPlMotion(EM00_PLMOT_CATCHED33_3, 0.0f, 0.0f);
        m_StateCount = 15;
        m_Rno2++;
    case 5:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED33_4, 0.0f, 0.0f);
        m_StateCount = 15;
        m_Rno2++;
    case 7:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched34() {
    int wait;
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(0.303f, 0.0f, 0.5846f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED34_1, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED34_2, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            switch (m_WorkI[1]) {
            default:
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
        pEm->GetPlMotion(EM00_PLMOT_CATCHED34_3, 0.0f, 0.0f);
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_SeTimer) {
        cParts *pParts = getParts(MAN_HAND_R);
        if (pParts) {
            SetEffectPos(eEffDataType_Core, eEffId_4F, 0, *pParts->m_pPos, 1.0f, -1);
        }
        m_SeTimer = 0;
    } else {
        m_SeTimer = 1;
    }
}

void pl00::R1_catched35() {
    int wait;
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(0.005f, 0.0f, 1.5413f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED35_1, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(pEm, cVec(-0.051f, 0.0f, 0.1946f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED35_2, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            switch (m_WorkI[1]) {
            default:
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
            if (pEm && pEm->m_Hp <= 30) {
                m_Rno2 = 6;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        setCatchPos(pEm, cVec(-0.051f, 0.0f, 0.2174f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED35_3, 0.0f, 0.0f);
        m_StateCount = 15;
        m_Rno2++;
    case 5:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        setCatchPos(pEm, cVec(-0.051f, 0.0f, 0.2174f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED35_4, 0.0f, 0.0f);
        m_StateCount = 15;
        m_Rno2++;
    case 7:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched36() {
    int wait;
    cEm00 *pEm = m_pCatchEm;
    cMatrix mtx;
    cVec pos;
    cVec ofs;

    m_ModelFlag |= MODEL_CLIP_OFF;
    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        switch (Sys.m_RoomNo) {
        default:
            pos = *m_pPos;
            break;
        case 0x4E:
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            break;
        case 0x602:
            pos.x = 0.0f;
            pos.y = -13.575f;
            pos.z = -20.0f;
            break;
        }
        *pEm->m_pPos = pos;
        MtxInitRotY(mtx, m_Rot.y);
        ofs.x = 1.8033f;
        ofs.y = 0.0f;
        ofs.z = -4.3902f;
        ofs *= mtx;
        *m_pPos = *pEm->m_pPos + ofs;
        pEm->m_Rot.y = m_Rot.y + PI;
        pEm->m_Rot.y = Adjust_theta(pEm->m_Rot.y);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED36_1, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED36_2, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            switch (m_WorkI[1]) {
            default:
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
        if (moveMotion(this)) {
            if (m_StateTimer <= 0) {
                m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED36_3, 0.0f, 0.0f);
        m_StateCount = 15;
        m_Rno2++;
    case 5:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched37() {
    int wait;
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(0.0085f, 0.0f, 3.0808f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED37_1, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_SeTimer = 1;
        m_Rno2++;
    case 1:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED37_2, 0.0f, 0.0f);
        m_StateTimer = 90;
        m_WorkI[0] = 0;
        m_Rno2++;
        m_WorkI[1] = 0;
        m_WorkI[2] = 0;
    case 3:
        setMashActBtn();
        if (pEm) {
            *m_pPos += pEm->m_FramePosDiff;
        }
        if (m_StateTimer) {
            m_StateTimer--;
        }
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            switch (m_WorkI[1]) {
            default:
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
        pEm->GetPlMotion(EM00_PLMOT_CATCHED37_3, 0.0f, 0.0f);
        m_StateCount = 15;
        m_Rno2++;
    case 5:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched38() {
    int wait;
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        if (pEm) {
            cVec pos;
            pos.x = -0.01001f;
            pos.y = 0.0f;
            pos.z = 0.86998f;
            sceVu0ApplyMatrix(pos, pEm->m_Mtx, pos);
            m_pPos->x = pos.x;
            m_pPos->z = pos.z;
            m_Rot.y = pEm->m_Rot.y + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        pEm->GetPlMotion(EM00_PLMOT_CATCHED38_1, 0.0f, 0.0f);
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
        pEm->GetPlMotion(EM00_PLMOT_CATCHED38_2, 0.0f, 0.0f);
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
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            switch (m_WorkI[1]) {
            default:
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
        pEm->GetPlMotion(EM00_PLMOT_CATCHED38_3, 0.0f, 0.0f);
        m_StateCount = 15;
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched39() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (pEm) {
            cVec pos;
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.99630004f;
            sceVu0ApplyMatrix(pos, pEm->m_Mtx, pos);
            m_pPos->x = pos.x;
            m_pPos->z = pos.z;
            m_Rot.y = pEm->m_Rot.y + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        pEm->GetPlMotion(EM00_PLMOT_CATCHED39_1, 0.0f, 0.0f);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        setAttack1(5, BLOW_FRONT, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(5, BLOW_FRONT, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        m_IsAttackStart = 1;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (checkCommand(1)) {
        clearMotionCam(0, 0);
    } else if (m_SeqFlag & SEQ_SLOW) {
        g_EmManage.SetSpeedRate(0.1f);
    }
}

void pl00::R1_catchWeak() {
    cEm00 *pEm = m_pCatchEm;

    m_ModelFlag |= MODEL_CLIP_OFF;
    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_STOP;
    if (isAttackHit(0)) {
        Snd.SeCall(SE_BLK_CORE, 50, *this, 0, 0, 0, 0);
    }
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(0.0f, 0.0f, 1.8f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCH_WEAK_1, 0.0f, 0.0f);
        m_ComboCnt = 0;
        m_ComboNo = 0;
        clearTarget();
        setAttack1(5, BLOW_FRONT, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(5, BLOW_FRONT, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
        m_IsAttackStart = 1;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
    if (checkCommand(1)) {
        clearMotionCam(0, 0);
    } else if (m_SeqFlag & SEQ_SLOW) {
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
    g_CollSolidManage.SetActive(this, false);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        break;
    }
}

void pl00::R0_damage() {
    clearTarget();
    m_ComboCnt = 0;
    m_ComboNo = 0;
    m_DmgCollOffTime = 0;
    m_SkillNoHitTime = 0;
    dropThrowObj();
    if (m_Rno1 >= ARRAY_NUM(R1DamageTable)) {
        m_Rno1 = R1_DAMAGE_LIGHT;
    }
    (this->*R1DamageTable[m_Rno1])();
}

void pl00::R1_damageLight() {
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
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_LIGHT, *this, 0, 0, 0, 0);
        setVib(VIB_SHORT);
        clearMotionCam(0, 0);
        dropWeapon();
        dropThrowObj();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (checkCommand(1)) {
                return;
            }
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_MutekiTime <= 1.0f) {
        m_SeqFlag |= SEQ_CANCEL;
    }
    checkCommand(1);
}

void pl00::R1_damageHeavy() {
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
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_1, *this, 0, 0, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_2, *this, 0, 0, 0, 0);
        }
        setVib(VIB_MIDDLE);
        clearMotionCam(0, 0);
        dropWeapon();
        dropThrowObj();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_MutekiTime <= 1.0f) {
        m_SeqFlag |= SEQ_CANCEL;
    }
    checkCommand(1);
}

void pl00::R1_damageDrop() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        motion = DATA(542);
        seq = DATA(543);
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_1, *this, 0, 0, 0, 0);
        m_MutekiTime = 10.0f;
        SetMotion(this, motion, seq, 1, 0.0f, 0, 0);
        clearMotionCam(0, 0);
        setVib(VIB_SHORT);
        if (irand() & 1) {
            dropWeapon();
            dropThrowObj();
        }
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_CORE, SE_NO_HIT_HEAVY, *this, 0, 0, 0, 0);
        clearMotionCam(0, 0);
        setVib(VIB_LONG);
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
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            m_WorkI[1] = 10;
        }
        if (moveMotion(this)) {
            if (m_WorkI[1] > 0) {
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 1);
            } else {
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            }
            break;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeqFlag & SEQ_MOVE) {
            m_WorkI[0] = 1;
            if (m_StickPushR || (Sys.m_Pad[0].m_Push & PAD_ACTION)) {
                m_MutekiTime = 5.0f;
                setRno(this, R0_MOVE, R1_DODGE, 0, 1);
            }
        } else if (m_WorkI[0]) {
            m_WorkI[0] = 0;
            addDamage(m_DownDamage);
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
            m_DownDamage = 0;
        }
        break;
    case 2:
        if (m_WorkI[1]) {
            motion = DATA(327);
            seq = DATA(328);
            setAttack1(10, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
            setAttack2(10, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
            m_IsAttackStart = 0;
        } else {
            motion = DATA(93);
            seq = DATA(94);
        }
        SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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
        if (m_Rno3 || (Sys.m_Pad[0].m_On & PAD_ACTION)) {
            motion = DATA(327);
            seq = DATA(328);
            setAttack1(10, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
            setAttack2(10, BLOW_BODY, DAMAGE_NO_PUSH_OFF, SE_BLK_CORE, SE_NO_HIT);
            m_IsAttackStart = 0;
        } else {
            motion = DATA(93);
            seq = DATA(94);
        }
        SetMotion(this, motion, seq, 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (!checkCommand(1)) {
            moveAttack();
        }
        break;
    }
}

void pl00::R1_damageTurn() {
    u32 motion;
    u32 seq;

    switch (m_Rno2) {
    case 0:
        motion = DATA(156);
        seq = DATA(157);
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_1, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_CORE, 45, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_CORE, 50, *this, 0, 0, 0, 0);
        m_MutekiTime = 5.0f;
        setVib(VIB_LONG);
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
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_1, *this, 0, 0, 0, 0);
        } else {
            motion = DATA(84);
            seq = DATA(85);
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_2, *this, 0, 0, 0, 0);
        }
        clearMotionCam(0, 0);
        SetMotion(this, motion, seq, 1, 0.0f, 0, 0);
        Snd.SeCall(SE_BLK_CORE, SE_NO_DIZZY, *this, 0, 0, 0, 0);
        setVib(VIB_SHORT);
        dropWeapon();
        dropThrowObj();
        m_StateTimer = 15;
        m_WorkI[0] = 150;
        m_Rno2++;
    case 1:
        setEscapeActBtn();
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            m_WorkI[0] -= 5;
        }
        if (Sys.m_Pad[0].m_Push & PAD_LSTICK) {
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
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
            m_WorkI[0] -= 5;
        }
        if (Sys.m_Pad[0].m_Push & PAD_LSTICK) {
            m_WorkI[0] -= 20;
        }
        if (m_WorkI[0] <= 0) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_fall() {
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
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_1, *this, 0, 0, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_2, *this, 0, 0, 0, 0);
        }
        setVib(VIB_MIDDLE);
        clearMotionCam(0, 0);
        clearActionButton();
        dropWeapon();
        dropThrowObj();
        m_Rno2++;
    case 1:
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                setRno(this, R0_MOVE, R1_WAIT, 0, 0);
            } else {
                setRno(this, R0_DIE, R1_DIE, 0, 0);
                return;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (m_Hp <= 0) {
        if (m_SeqFlag & SEQ_NEXT) {
            setRno(this, R0_DIE, R1_DIE, 0, 0);
        }
    } else {
        checkCommand(1);
    }
}

void pl00::R1_catched00() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_1, *this, 0, 0, 0, 0);
        setCatchPos(pEm, cVec(-0.167f, 0.0f, 1.0176f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED00_1, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 30;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED00_2, 3.0f, 0.0f);
        m_WorkI[0] = 25;
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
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
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 30.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    m_MotionMode |= MOTION_NO_LOOP;
                } else {
                    Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
                }
                setVib(VIB_LONG);
            }
        }
        break;
    case 4:
        CoreSave.addGameLevelPoint(100);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED00_3, 3.0f, 0.0f);
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (checkCommand(1) || (m_SeqFlag & SEQ_MOVE)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        break;
    }
}

void pl00::R1_catched01() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_1, *this, 0, 0, 0, 0);
        setCatchPos(pEm, cVec(-0.0437f, 0.0f, 1.227f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED01_1, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 30;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED01_2, 3.0f, 0.0f);
        m_WorkI[0] = 5;
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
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
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 50.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    m_MotionMode |= MOTION_NO_LOOP;
                } else {
                    Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
                }
                setVib(VIB_LONG);
            }
        }
        break;
    case 4:
        CoreSave.addGameLevelPoint(100);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED01_3, 3.0f, 0.0f);
        m_Rno2++;
    case 5:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (checkCommand(1) || (m_SeqFlag & SEQ_MOVE)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        break;
    }
}

void pl00::R1_catched02() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        setCatchPos(pEm, cVec(-0.5068f, 0.0f, 0.1395f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED02_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        dropWeapon();
        dropThrowObj();
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (pEm->m_EmKind != OBJ_ID_EM3B) {
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 50.0f);
                }
                CoreSave.addGameLevelPoint(-320);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
            setVib(VIB_LONG);
        }
        break;
    }
}

void pl00::R1_catched03() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        setCatchPos(pEm, cVec(-0.0746f, 0.0f, 0.6372f), 0, 0.0f);
        dropWeapon();
        dropThrowObj();
        pEm->GetPlMotion(EM00_PLMOT_CATCHED03_1, 0.0f, 0.0f);
        m_StateCount = 15;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(pEm, cVec(-0.0746f, 0.0f, 0.6372f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED03_2, 0.0f, 0.0f);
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
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 10.0f);
                }
                setVib(VIB_SHORT);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED03_3, 3.0f, 0.0f);
        m_WorkI[0] = 30;
        Snd.DieDemoStart();
        CoreSave.addGameLevelPoint(-1000);
        m_Rno2++;
    case 5:
        setPartsCam();
        m_MotionMode |= MOTION_NO_LOOP;
        if (moveMotion(this)) {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED03_4, 3.0f, 0.0f);
        m_Rno2++;
    case 7:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void pl00::R1_catched04() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.0822f, 0.0f, 0.0009f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED04_1, 0.0f, 0.0f);
        switch (CoreSave.getGameLevel()) {
        case GAME_LEVEL_MAX:
            break;
        default:
        case GAME_LEVEL_1:
            m_WorkF[0] = 0.1f;
        case GAME_LEVEL_2:
            m_WorkF[0] = 0.2f;
        case GAME_LEVEL_3:
            m_WorkF[0] = 0.5f;
        case GAME_LEVEL_4:
            m_WorkF[0] = 0.5f;
            break;
        }
        m_WorkF[0] = 1.0f;
        CoreSave.addGameLevelPoint(-320);
        m_WorkI[0] = 10;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        *m_pPos += pEm->m_FramePosDiff;
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(pEm, cVec(-0.0822f, 0.0f, 0.0009f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED04_2, 0.0f, 0.0f);
        switch (CoreSave.getGameLevel()) {
        case GAME_LEVEL_MAX:
            break;
        default:
        case GAME_LEVEL_1:
            m_WorkF[0] = 0.1f;
        case GAME_LEVEL_2:
            m_WorkF[0] = 0.2f;
        case GAME_LEVEL_3:
            m_WorkF[0] = 0.5f;
        case GAME_LEVEL_4:
            m_WorkF[0] = 0.5f;
            break;
        }
        m_WorkI[0] = 10;
        m_WorkF[0] = 1.0f;
        m_StateCount = 15;
        m_Rno2++;
    case 3:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        moveMotion(this);
        g_HeatSys.SubHeatGage(m_WorkF[0], 0);
        if (m_WorkI[0]) {
            m_WorkI[0]--;
        } else {
            m_WorkI[0] = 10;
            if (pEm) {
                addDamage(2.0f * pEm->m_AttackRate);
            }
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
        }
        setVib(VIB_WEAK);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        setCatchPos(pEm, cVec(0.1133f, 0.0f, 0.7251f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED04_3, 3.0f, 0.0f);
        m_Rno2++;
    case 5:
        setPartsCam();
        m_MotionMode |= MOTION_NO_LOOP;
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        setCatchPos(pEm, cVec(-0.1007f, 0.0f, 0.3456f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED04_4, 3.0f, 0.0f);
        m_Rno2++;
    case 7:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void pl00::R1_catched05() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(0.0464f, 0.0f, 0.6251f), 0, PI);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED05_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_StateCount = 15;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 50.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
            setVib(VIB_LONG);
        }
        break;
    }
}

void pl00::R1_catched06() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.4165f, 0.0f, 1.1225f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED06_1, 0.0f, 0.0f);
        m_StateCount = 15;
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeqFlag & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 8.0f);
                }
                setVib(VIB_SHORT);
            }
        } else {
            m_WorkI[0] = 1;
        }
        if (m_SeqFlag & SEQ_ATTACK2) {
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 16.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    m_MotionMode |= MOTION_NO_LOOP;
                } else {
                    Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
                }
                setVib(VIB_LONG);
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
    cEm00 *pEm = m_pCatchEm;
    cEmBase *pPartner = g_EmManage.m_pPairEm;

    if (pPartner && pPartner->m_Hp <= 0) {
        pPartner = 0;
    }
    m_ModelFlag |= MODEL_CLIP_OFF;
    m_PlFlag |= PLFLAG_NO_WALL;
    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (pEm) {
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
            *pEm->m_pPos = mtx * ofs + *m_pPos;
            pEm->m_Rot.y = m_Rot.y + PI;
            pEm->m_Rot.y = Adjust_theta(pEm->m_Rot.y);
        } else {
            setCatchPos(pEm, cVec(-0.605f, 0.0f, -0.0731f), 0, 0.0f);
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
            setRno(pPartner, cEm00::R0_ACT, cEm00::R1_CATCH07, 2, 0);
            pEm->GetPlMotion(EM00_PLMOT_CATCHED07_1, 0.0f, 0.0f);
            m_Rno3 = 1;
        } else {
            pEm->GetPlMotion(EM00_PLMOT_CATCHED07_2, 0.0f, 0.0f);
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
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (pEm) {
                if (m_Rno3) {
                    addDamage(pEm->m_AttackRate * 40.0f);
                } else {
                    addDamage(pEm->m_AttackRate * 25.0f);
                }
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
            setVib(VIB_LONG);
        }
        break;
    }
}

void pl00::R1_catched08() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.1148f, 0.0f, 1.013f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED08_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        m_StateCount = 15;
        CoreSave.addGameLevelPoint(-320);
        if (pEm) {
            addDamage(pEm->m_AttackRate * 50.0f);
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
        }
        setVib(VIB_SHORT);
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeqFlag & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                CoreSave.addGameLevelPoint(-320);
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 50.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    m_MotionMode |= MOTION_NO_LOOP;
                } else {
                    Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
                }
                setVib(VIB_LONG);
                return;
            }
            return;
        }
        m_WorkI[0] = 1;
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED08_2, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        m_StateCount = 15;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched12() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(0.1473f, 0.0f, 1.406f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED12_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        m_StateCount = 60;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_WorkI[1] > 0) {
            m_WorkI[1]--;
        }
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1] <= 0) {
            m_WorkI[1] = 5;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 10.0f);
                if (m_Hp < 2) {
                    m_Hp = 1;
                }
            }
            setVib(VIB_LONG);
        }
        if ((m_SeqFlag & SEQ_ATTACK2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 20.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            }
            setVib(VIB_LONG);
        }
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED12_2, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched13() {
    cEm00 *pEm = m_pCatchEm;
    cMatrix mtx;
    cVec pos;
    cVec ofs;

    m_ModelFlag |= MODEL_CLIP_OFF;
    m_MutekiTime = 5.0f;
    m_PlFlag |= PLFLAG_NO_WALL;
    g_CollSolidManage.SetActive(this, false);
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
        *pEm->m_pPos = *m_pPos + ofs;
        pEm->m_Rot.y = m_Rot.y + PI;
        pEm->m_Rot.y = Adjust_theta(pEm->m_Rot.y);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED13_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_StateCount = 60;
        m_Rno2++;
        m_WorkI[1] = 0;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1] == 0) {
            m_WorkI[1] = 1;
            CoreSave.addGameLevelPoint(-160);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 5.0f);
            }
            setVib(VIB_LONG);
        }
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED13_2, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        m_StateCount = 60;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1] == 0) {
            m_WorkI[1] = 1;
            CoreSave.addGameLevelPoint(-320);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 25.0f);
            }
            setVib(VIB_LONG);
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
        }
        break;
    }
}

void pl00::R1_catched14() {
    cEm00 *pEm = m_pCatchEm;
    cMatrix mtx;
    cVec pos;
    cVec ofs;

    m_ModelFlag |= MODEL_CLIP_OFF;
    m_MutekiTime = 5.0f;
    m_PlFlag |= PLFLAG_NO_WALL;
    g_CollSolidManage.SetActive(this, false);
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
        *pEm->m_pPos = *m_pPos + ofs;
        pEm->m_Rot.y = m_Rot.y + PI;
        pEm->m_Rot.y = Adjust_theta(pEm->m_Rot.y);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED14_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_StateCount = 60;
        m_Rno2++;
        m_WorkI[1] = 0;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1] == 0) {
            m_WorkI[1] = 1;
            CoreSave.addGameLevelPoint(-160);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 5.0f);
            }
            setVib(VIB_LONG);
        }
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED14_2, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 0;
        m_StateCount = 60;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1] == 0) {
            m_WorkI[1] = 1;
            CoreSave.addGameLevelPoint(-320);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 50.0f);
            }
            setVib(VIB_LONG);
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
        }
        break;
    }
}

void pl00::R1_catched15() {
    cEm00 *pEm = m_pCatchEm;
    int isCenter = 0;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    m_PlFlag |= PLFLAG_NO_WALL;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= MODEL_CLIP_OFF;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (Sys.m_RoomNo == 0x203 && pEm) {
            isCenter = 1;
        }
        if (Sys.m_RoomNo == 0x403 && pEm) {
            isCenter = 1;
        }
        if (Sys.m_RoomNo == 0x803 && pEm) {
            isCenter = 1;
        }
        if (Sys.m_RoomNo == 0x4F && pEm) {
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
            *pEm->m_pPos = pos;
            ofs.x = 0.0706f;
            ofs.y = 0.0f;
            ofs.z = -3.9432f;
            *m_pPos = mtx * ofs + *pEm->m_pPos;
            pEm->m_Rot.y = m_Rot.y + PI;
            pEm->m_Rot.y = Adjust_theta(pEm->m_Rot.y);
        } else {
            setCatchPos(pEm, cVec(-0.0706f, 0.0f, 3.9432f), 0, 0.0f);
        }
        pEm->GetPlMotion(EM00_PLMOT_CATCHED15_1, 0.0f, 0.0f);
        m_WorkI[1] = 0;
        m_WorkI[0] = 1;
        m_StateCount = 60;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_WorkI[1] > 0) {
            m_WorkI[1]--;
        }
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1] <= 0) {
            m_WorkI[1] = 5;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 12.0f);
            }
            setVib(VIB_LONG);
        }
        if ((m_SeqFlag & SEQ_ATTACK2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 12.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            }
            setVib(VIB_LONG);
        }
        break;
    }
}

void pl00::R1_catched16() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(0.0969f, 0.0f, 0.6003f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED16_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        m_StateCount = 60;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 3.0f);
            }
            setVib(VIB_LONG);
        } else {
            m_WorkI[1] = 1;
        }
        if ((m_SeqFlag & SEQ_ATTACK2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 8.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 1;
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            }
            setVib(VIB_LONG);
        }
        if ((m_SeqFlag & SEQ_MOMENT) && m_Hp < 9) {
            m_Rno2 = 2;
            return;
        }
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED16_2, 0.0f, 0.0f);
        m_Hp = 0;
        setVib(VIB_LONG);
        Snd.DieDemoStart();
        CoreSave.addGameLevelPoint(-1000);
        m_Rno2++;
    case 3:
        m_MotionMode |= MOTION_NO_LOOP;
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
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        setCatchPos(pEm, cVec(0.0392f, 0.0f, 0.0984f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED17_1, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        CoreSave.addGameLevelPoint(-320);
        if (pEm) {
            addDamage(pEm->m_AttackRate * 20.0f);
        }
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        setVib(VIB_SHORT);
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 50.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
            setVib(VIB_LONG);
        }
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED17_2, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 3:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched18() {
    cEm00 *pEm = m_pCatchEm;
    cVec posTbl[2] = { cVec(-0.5f, 0.0f, -11.0f), cVec(-1.8f, 0.0f, -32.0f) };
    cVec place;
    cMatrix mtx;
    cVec ofs;

    m_ModelFlag |= MODEL_CLIP_OFF;
    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    m_PlFlag |= PLFLAG_NO_WALL;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (Sys.m_RoomNo == 0x605) {
            place = posTbl[0];
            f32 distMin = 1e16f;
            for (u32 i = 0; i < ARRAY_NUM(posTbl); i++) {
                f32 dist = capVu0MagnitudeSqXZ(*pEm->m_pPos, posTbl[i]);
                if (dist > distMin) {
                    continue;
                }
                distMin = dist;
                place = posTbl[i];
            }
            *pEm->m_pPos = place;
            MtxInitRotY(mtx, pEm->m_Rot.y);
            ofs.x = -0.2067f;
            ofs.y = 0.0f;
            ofs.z = 4.6215f;
            *m_pPos = mtx * ofs + *pEm->m_pPos;
            m_Rot.y = pEm->m_Rot.y + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
        } else {
            setCatchPos(pEm, cVec(-0.2067f, 0.0f, 4.6215f), 0, PI);
        }
        if (pEm) {
            pEm->m_pPos->y = m_pPos->y + 3.7757f;
        }
        pEm->GetPlMotion(EM00_PLMOT_CATCHED18_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 100.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
            setVib(VIB_LONG);
        }
        break;
    }
}

void pl00::R1_catched19() {
    cEm00 *pEm = m_pCatchEm;
    u32 motion;
    u32 seq;

    m_TargetTime = 30;
    m_pTarget = pEm;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        clearMotionCam(0, 0);
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.1f, 0.0f, 1.0f), 0, 0.0f);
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
        m_StateCount = 15;
        m_Rno2++;
        m_StateWork = 0;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        m_MutekiTime = 5.0f;
        setMashActBtn();
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (pEm) {
            if (pEm->m_SeqFlag & cEm00::SEQ_BLOW) {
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
            setVib(VIB_SHORT);
            cParts *pParts = getParts(MAN_HEAD);
            if (pParts) {
                SetEffectPos(eEffDataType_Em00, eEffId_10, 0, *pParts->m_pPos, 1.0f, -1);
            }
            Snd.SeCall(SE_BLK_CORE, SE_NO_HIT, *this, 0, 0, 0, 0);
        }
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            setVib(VIB_LONG);
        } else {
            m_WorkI[1] = 1;
        }
        m_SeTimer--;
        if (m_SeTimer <= 0) {
            m_SeTimer = 10;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 12.0f);
            }
        }
        break;
    case 2:
        setCatchPos(pEm, cVec(-0.1f, 0.0f, 1.0f), 0, 0.0f);
        if (m_Rno3) {
            pEm->GetPlMotion(EM00_PLMOT_CATCHED19_1, 0.0f, 0.0f);
        } else {
            pEm->GetPlMotion(EM00_PLMOT_CATCHED19_2, 0.0f, 0.0f);
        }
        m_WorkI[0] = 0;
        m_WorkI[2] = 0;
        m_WorkI[1] = 4;
        setAttack1(10, BLOW_FRONT, DAMAGE_NO_MASH, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(100, BLOW_FRONT, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT);
        m_Rno2++;
    case 3:
        m_MutekiTime = 5.0f;
        setMashActBtn();
        if (m_pTarget) {
            m_TargetTime = 30;
        }
        turnTarget(PI / 8.0f);
        if (m_WorkI[2]) {
            m_WorkI[2]--;
        }
        m_WorkI[0]++;
        if (Sys.m_Pad[0].m_Push & PAD_ACTION) {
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
        if (m_SeqFlag & SEQ_ATTACK) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_HIT_HEAVY, *this, 0, 0, 0, 0);
            cVec pos;
            pos.x = fRand1_1() * 0.2f;
            pos.y = fRand1_1() * 0.2f + 1.3f;
            pos.z = fRand1_1() * 0.2f + 0.6f;
            pos *= m_Mtx;
            SetEffectPos(eEffDataType_Core, eEffId_40, 0, pos, 1.0f, -1);
        }
        break;
    case 4:
        setCatchPos(pEm, cVec(-0.1f, 0.0f, 1.5f), 0, 0.0f);
        if (m_Rno3) {
            motion = DATA(427);
            seq = DATA(428);
        } else {
            motion = DATA(516);
            seq = DATA(517);
        }
        SetMotion(this, motion, seq, 3, 0.0f, 0, 0);
        m_StateCount = 15;
        m_MutekiTime = 2.0f;
        m_Rno2++;
    case 5:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        if (m_StateWork) {
            m_MutekiTime = 5.0f;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    moveAttack();
}

void pl00::R1_catched20() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.1346f, 0.0f, 0.7623f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED20_1, 0.0f, 0.0f);
        m_StateCount = 60;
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
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 5.0f);
            }
            setVib(VIB_LONG);
        } else {
            m_WorkI[1] = 1;
        }
        if ((m_SeqFlag & SEQ_ATTACK2) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 10.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 1;
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            }
            setVib(VIB_LONG);
        }
        if ((m_SeqFlag & SEQ_MOMENT) && m_Hp < 11) {
            m_Rno2 = 2;
            return;
        }
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED20_2, 0.0f, 0.0f);
        m_Hp = 0;
        setVib(VIB_LONG);
        CoreSave.addGameLevelPoint(-320);
        Snd.DieDemoStart();
        CoreSave.addGameLevelPoint(-1000);
        m_Rno2++;
    case 3:
        m_MotionMode |= MOTION_NO_LOOP;
        setPartsCam();
        if (moveMotion(this)) {
            bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        clearMotionCam(1, 0);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED20_3, 0.0f, 0.0f);
        m_Rno2++;
    case 5:
        if (moveMotion(this)) {
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched09() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (pEm) {
            addDamage(pEm->m_AttackRate * 50.0f);
        }
        CoreSave.addGameLevelPoint(-320);
        setCatchPos(pEm, cVec(0.0631f, 0.0f, 1.1214f), 0, PI);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED09_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            } else {
                clearMotionCam(1, 0);
                setRno(this, R0_MOVE, R1_WAIT, 0, 0);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
        setVib(VIB_LONG);
        m_WorkI[0] = 0;
    }
}

void pl00::R1_catched10() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (pEm) {
            addDamage(pEm->m_AttackRate * 30.0f);
        }
        CoreSave.addGameLevelPoint(-320);
        setCatchPos(pEm, cVec(0.0273f, 0.0f, 1.369f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED10_1, 0.0f, 0.0f);
        if (m_Hp <= 0) {
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
            setVib(VIB_LONG);
        } else {
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            setVib(VIB_LONG);
        }
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp <= 0) {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            } else {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched11() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_1, *this, 0, 0, 0, 0);
        if (pEm) {
            addDamage(pEm->m_AttackRate * 30.0f);
        }
        setCatchPos(pEm, cVec(-0.07f, 0.0f, 1.0074f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED11_1, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        CoreSave.addGameLevelPoint(-320);
        m_WorkI[0] = 30;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(pEm, cVec(-0.07f, 0.0f, 0.4842f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED11_2, 0.0f, 0.0f);
        m_Rno2++;
    case 3:
        setPartsCam();
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[1]) {
            m_WorkI[1] = 0;
            if (pEm) {
                addDamage(pEm->m_AttackRate * 30.0f);
            }
        } else {
            m_WorkI[1] = 1;
        }
        break;
    case 4:
        setCatchPos(pEm, cVec(-0.066f, 0.0f, 0.488f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED11_3, 0.0f, 0.0f);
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
                m_MotionMode |= MOTION_NO_LOOP;
                setVib(VIB_LONG);
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        setCatchPos(pEm, cVec(-0.066f, 0.0f, 0.488f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED11_4, 0.0f, 0.0f);
        m_Rno2++;
    case 7:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (checkCommand(1)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        break;
    }
}

void pl00::R1_catched21() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.2378f, 0.0f, 1.5403f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED21_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_WorkI[1] = 1;
        m_StateCount = 15;
        if (pEm) {
            addDamage(pEm->m_AttackRate * 15.0f);
        }
        setVib(VIB_LONG);
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeqFlag & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 15.0f);
                }
                setVib(VIB_LONG);
            }
        } else {
            m_WorkI[0] = 1;
        }
        if (m_SeqFlag & SEQ_ATTACK2) {
            if (m_WorkI[1]) {
                m_WorkI[1] = 0;
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 20.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    m_MotionMode |= MOTION_NO_LOOP;
                }
                setVib(VIB_LONG);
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
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        setCatchPos(pEm, cVec(-0.2571f, 0.0f, 1.6413f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED22_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_StateCount = 15;
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    m_ModelFlag |= MODEL_CLIP_OFF;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        m_pPos->x = 0.0f;
        m_pPos->z = 0.0f;
        if (pEm) {
            *pEm->m_pPos = *m_pPos;
        }
        setCatchPos(pEm, cVec(-0.12813334f, 0.0f, 0.8702667f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED23_1, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_SeqFlag & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                CoreSave.addGameLevelPoint(-320);
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 100.0f);
                }
                if (m_Hp <= 0) {
                    m_Hp = 0;
                    Snd.DieDemoStart();
                    CoreSave.addGameLevelPoint(-1000);
                    m_MotionMode |= MOTION_NO_LOOP;
                }
                setVib(VIB_LONG);
            }
        } else {
            m_WorkI[0] = 1;
        }
        break;
    case 2:
        pEm->GetPlMotion(EM00_PLMOT_CATCHED23_2, 0.0f, 0.0f);
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched24() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= MODEL_CLIP_OFF;
    switch (m_Rno2) {
    case 0:
        setCatchPos(pEm, cVec(0.124f, 0.0f, 0.871f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED24_1, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 30.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
            setVib(VIB_LONG);
        }
        break;
    case 2:
        setCatchPos(pEm, cVec(-0.016f, 0.0f, 0.208f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED24_2, 0.0f, 0.0f);
        CoreSave.addGameLevelPoint(100);
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= MODEL_CLIP_OFF;
    switch (m_Rno2) {
    case 0:
        setCatchPos(pEm, cVec(-0.416f, 0.0f, -0.4255f), 0, PI);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED25_1, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 30.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
            setVib(VIB_LONG);
        }
        break;
    }
}

void pl00::R1_catched26() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= MODEL_CLIP_OFF;
    switch (m_Rno2) {
    case 0:
        setCatchPos(pEm, cVec(0.0174f, 0.0f, 0.5424f), 0, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED26_1, 0.0f, 0.0f);
        dropWeapon();
        dropThrowObj();
        m_WorkI[0] = 1;
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((m_SeqFlag & SEQ_ATTACK1) && m_WorkI[0]) {
            m_WorkI[0] = 0;
            CoreSave.addGameLevelPoint(-320);
            if (pEm) {
                addDamage(pEm->m_AttackRate * 30.0f);
            }
            if (m_Hp <= 0) {
                m_Hp = 0;
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
                Snd.DieDemoStart();
                CoreSave.addGameLevelPoint(-1000);
                m_MotionMode |= MOTION_NO_LOOP;
            } else {
                Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
            }
            setVib(VIB_LONG);
        }
        break;
    }
}

void pl00::R1_catched27() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    m_ModelFlag |= MODEL_CLIP_OFF;
    switch (m_Rno2) {
    case 0:
        setCatchPos(pEm, cVec(-0.284f, 0.0f, 0.587f), 0, 0.0f);
        dropWeapon();
        dropThrowObj();
        pEm->GetPlMotion(EM00_PLMOT_CATCHED27_1, 0.0f, 0.0f);
        m_StateCount = 15;
        CoreSave.addGameLevelPoint(-320);
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        setCatchPos(pEm, cVec(-0.17f, 0.0f, 0.414f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED27_2, 0.0f, 0.0f);
        m_WorkI[0] = 5;
        m_Rno2++;
    case 3:
        setPartsCam();
        if (moveMotion(this)) {
            m_WorkI[0] = 5;
        }
        if (m_SeqFlag & SEQ_ATTACK1) {
            if (m_WorkI[0]) {
                m_WorkI[0] = 0;
                if (pEm) {
                    addDamage(pEm->m_AttackRate * 30.0f);
                }
                setVib(VIB_SHORT);
            }
        } else {
            m_WorkI[0] = 1;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        setCatchPos(pEm, cVec(-0.18f, 0.0f, 0.4f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED27_3, 3.0f, 0.0f);
        m_WorkI[0] = 30;
        if (m_Hp <= 0) {
            m_Hp = 0;
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
            Snd.DieDemoStart();
            CoreSave.addGameLevelPoint(-1000);
            m_MotionMode |= MOTION_NO_LOOP;
        } else {
            Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DAMAGE_DOWN, *this, 0, 0, 0, 0);
        }
        m_Rno2++;
    case 5:
        setPartsCam();
        m_MotionMode |= MOTION_NO_LOOP;
        if (moveMotion(this)) {
            if (m_Hp > 0) {
                clearMotionCam(0, 0);
                setRno(this, R0_DAMAGE, R1_DAMAGE_STAND_UP, 0, 0);
            } else {
                bitOn(&Sys.m_Flag584, cSys::FLAG584_GAME_OVER);
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 6:
        setCatchPos(pEm, cVec(-0.17f, 0.0f, 0.414f), 1, 0.0f);
        pEm->GetPlMotion(EM00_PLMOT_CATCHED27_4, 3.0f, 0.0f);
        m_WorkI[0] = 30;
        m_Rno2++;
    case 7:
        setPartsCam();
        m_MotionMode |= MOTION_NO_LOOP;
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
    }
}

void pl00::R1_catched40() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    switch (m_Rno2) {
    case 0:
        setCatchPos(pEm, cVec(0.5174f, 0.0f, 0.5303f), 0, 0.0f);
        ((cEma2 *)pEm)->GetPlMotion(0, 0.0f, 0.0f);
        m_StateCount = 15;
        m_Rno2++;
    case 1:
        if (m_StateCount && pEm) {
            m_StateCount--;
            *m_pPos += pEm->m_FramePosDiff;
        }
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
}

void pl00::R1_catched41() {
    cEm00 *pEm = m_pCatchEm;

    m_MutekiTime = 5.0f;
    g_CollSolidManage.SetActive(this, false);
    g_EmManage.SetPlCatched();
    g_EmManage.SetSlotWait(2);
    m_PlFlag |= PLFLAG_HEAT_SLOW;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        dropThrowObj();
        if (pEm) {
            *pEm->m_pPos = *m_pPos;
            pEm->m_Rot.y = m_Rot.y;
        }
        pEm->GetPlMotion(EM00_PLMOT_CATCHED41_1, 0.0f, 0.0f);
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
        pEm->GetPlMotion(EM00_PLMOT_CATCHED41_2, 0.0f, 0.0f);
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
        pEm->GetPlMotion(EM00_PLMOT_CATCHED41_3, 0.0f, 0.0f);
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
        pEm->GetPlMotion(EM00_PLMOT_CATCHED41_4, 0.0f, 0.0f);
        m_Rno2++;
    case 7:
        setPartsCam();
        if (moveMotion(this)) {
            clearMotionCam(0, 0);
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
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
    if (m_Rno1 >= ARRAY_NUM(R1DieTable)) {
        m_Rno1 = R1_DIE;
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
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
        Snd.DieDemoStart();
        CoreSave.addGameLevelPoint(-1000);
        setVib(VIB_LONGEST);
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
        Snd.SeCall(SE_BLK_CORE, SE_NO_PL_DIE, *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_CORE, SE_NO_HIT_HEAVY, *this, 0, 0, 0, 0);
        setVib(VIB_LONGEST);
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

void pl00::moveAlpha() {
    if (m_PlFlag & PLFLAG_PL03) {
        m_ModelFlag |= MODEL_FADE;
        m_Color.w = 0.0f;
        if (m_pHair) {
            m_pHair->m_Color.w = m_Color.w;
            m_pHair->m_ModelFlag |= MODEL_FADE;
        }
        return;
    }
    if (CamManager.isCk_CamClass(1)) {
        cPlCamera *pCam = &CamManager.m_PlCamera;
        if (pCam) {
            if (pCam->m_Mode == 1) {
                cVec d = pCam->m_Pos - *m_pPos;
                m_Color.w = limit2((fpuSqrt(d.x * d.x + d.z * d.z) - AlphaNear1) / (AlphaFar1 - AlphaNear1), 0.0f, 1.0f);
                if (m_Color.w <= 0.99f) {
                    m_ModelFlag |= MODEL_FADE;
                    if (m_pHair) {
                        m_pHair->m_Color.w = m_Color.w;
                        m_pHair->m_ModelFlag |= MODEL_FADE;
                    }
                } else {
                    m_ModelFlag &= ~MODEL_FADE;
                    if (m_pHair) {
                        m_pHair->m_Color.w = m_Color.w;
                        m_pHair->m_ModelFlag &= ~MODEL_FADE;
                    }
                }
            } else if (pCam->m_Mode == 0) {
                if (bitTest(pCam->m_PlFlag, 1)) {
                    cVec d = pCam->m_Pos - *m_pPos;
                    m_Color.w = (fpuSqrt(d.x * d.x + d.z * d.z) - AlphaNear) / (AlphaFar - AlphaNear);
                    m_Color.w = limit2(m_Color.w, 0.0f, 1.0f);
                    if (m_Color.w <= 0.99f) {
                        m_ModelFlag |= MODEL_FADE;
                        if (m_pHair) {
                            m_pHair->m_Color.w = m_Color.w;
                            m_pHair->m_ModelFlag |= MODEL_FADE;
                        }
                    } else {
                        m_ModelFlag &= ~MODEL_FADE;
                        if (m_pHair) {
                            m_pHair->m_Color.w = m_Color.w;
                            m_pHair->m_ModelFlag &= ~MODEL_FADE;
                        }
                    }
                } else {
                    m_Color.w = 1.0f;
                    m_ModelFlag &= ~MODEL_FADE;
                    if (m_pHair) {
                        m_pHair->m_Color.w = 1.0f;
                        m_pHair->m_ModelFlag &= ~MODEL_FADE;
                    }
                }
            }
        }
    } else {
        m_Color.w = 1.0f;
        m_ModelFlag &= ~MODEL_FADE;
        if (m_pHair) {
            m_pHair->m_Color.w = 1.0f;
            m_pHair->m_ModelFlag &= ~MODEL_FADE;
        }
    }
}

void pl00::moveHeat() {
    f32 speed = HeatSpeed;
    if (m_pPaper && !(m_PlFlag & PLFLAG_HEAT_END)) {
        m_pPaper->setFly();
        m_pPaper = 0;
        CoreSave.clearPaper();
    }
    if (m_Rno0 == R0_SUB_SCREEN) {
        return;
    }
    if (m_Rno0 == R0_CANNON) {
        return;
    }
    if (Sys.m_Flag58c[0] & cSys::MASK58C_KEEP_GOD_ITEM) {
        g_HeatSys.SetHeatGage(g_HeatSys.m_HeatGageMax);
        if (CoreSave.getGodItemNum() < 3u) {
            CoreSave.addGodItem(1);
        }
    }
    bool isDec = isFlagClear(m_PlFlag, PLFLAG_HEAT_STOP);
    if (g_HeatSys.m_HeatMode && isDec) {
        if (m_PlFlag & PLFLAG_HEAT_SLOW) {
            speed *= 0.25f;
        }
        g_HeatSys.SubHeatGage(speed * m_MotionSpeed, 1);
    }
    if (m_PlFlag & PLFLAG_HEAT_END) {
        if (g_HeatSys.GetHeatLv() == 0) {
            if (m_HandEffNo != 0) {
                KillEffect(this, 3, eEspEraseMode_Both);
                m_HandEffNo = 0;
            }
        } else if (m_HandEffNo != 1) {
            KillEffect(this, 3, eEspEraseMode_Both);
            m_HandEffNo = 1;
            switch (CoreSave.getCostumeNo()) {
            default:
            case COSTUME_ORIGINAL:
            case COSTUME_DEVIL_HAND:
            case COSTUME_KARATE:
            case COSTUME_CARNIVAL:
                SetEffect(eEffDataType_Core, eEffId_25, Getplayer(), 0, 3, EFF_OWNER_SAME);
                break;
            case COSTUME_ORIGINAL_END:
            case COSTUME_DEVIL_HAND_END:
            case COSTUME_KARATE_END:
            case COSTUME_CARNIVAL_END:
                SetEffect(eEffDataType_Core, eEffId_73, Getplayer(), 0, 3, EFF_OWNER_SAME);
                break;
            }
        }
    } else {
        if (m_HandEffNo != 3) {
            m_HandEffNo = 3;
            switch (CoreSave.getCostumeNo()) {
            default:
            case COSTUME_ORIGINAL:
            case COSTUME_DEVIL_HAND:
            case COSTUME_KARATE:
            case COSTUME_CARNIVAL:
                SetEffect(eEffDataType_Core, eEffId_21, this, 0, 3, EFF_OWNER_SAME);
                break;
            case COSTUME_ORIGINAL_END:
            case COSTUME_DEVIL_HAND_END:
            case COSTUME_KARATE_END:
            case COSTUME_CARNIVAL_END:
                SetEffect(eEffDataType_Core, eEffId_72, Getplayer(), 0, 3, EFF_OWNER_SAME);
                break;
            }
        }
    }
    field_0x5dc = 1.0f;
    m_MotionSpeed = 1.0f;
    SetMotionStep(this, 1.0f);
}

void pl00::setHandMesh() {
    if (!(m_PlFlag & PLFLAG_HEAT_END)) {
        m_TransFlag |= TRANS_TEX_EXCHANGE;
        setTextureExchange((const u32 *)m_TexFile, (const void *)DATA(3), 0);
        if (m_pMeshGodHand) {
            m_pMeshGodHand->m_Flag |= MESH::NO_DISP;
        }
    } else {
        switch (CoreSave.getCostumeNo()) {
        default:
        case COSTUME_ORIGINAL:
        case COSTUME_ORIGINAL_END:
        case COSTUME_DEVIL_HAND:
        case COSTUME_KARATE:
        case COSTUME_CARNIVAL:
            m_TransFlag &= ~TRANS_TEX_EXCHANGE;
            if (m_pMeshGodHand) {
                m_pMeshGodHand->m_Flag &= ~MESH::NO_DISP;
            }
            break;
        case COSTUME_DEVIL_HAND_END:
        case COSTUME_KARATE_END:
        case COSTUME_CARNIVAL_END:
            m_TransFlag |= TRANS_TEX_EXCHANGE;
            setTextureExchange((const u32 *)m_TexFile, (const void *)DATA(3), 1);
            if (m_pMeshGodHand) {
                m_pMeshGodHand->m_Flag |= MESH::NO_DISP;
            }
            break;
        }
    }
    for (u32 i = 0; i < HAND_MESH_NUM; i++) {
        if (m_pMeshHandR[i]) {
            m_pMeshHandR[i]->m_Flag |= MESH::NO_DISP;
        }
        if (m_pMeshHandL[i]) {
            m_pMeshHandL[i]->m_Flag |= MESH::NO_DISP;
        }
    }
    MESH *pMesh;
    u32 no = 0;
    if (m_SeqFlag & SEQ_HAND_R1) {
        no |= 1;
    }
    if (m_SeqFlag & SEQ_HAND_R2) {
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
        pMesh->m_Flag &= ~MESH::NO_DISP;
    }
    no = 0;
    if (m_SeqFlag & SEQ_HAND_L1) {
        no |= 1;
    }
    if (m_SeqFlag & SEQ_HAND_L2) {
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
        pMesh->m_Flag &= ~MESH::NO_DISP;
    }
}

void pl00::checkPlCamera() {
    if (CamManager.isCk_CamClass(cCamManager::CAM_CLASS_PL)) {
        /* FAKE: a statement without effect; the game keeps the address of the object as if one stood here, which member it names is not known */
        CamManager.m_PlCamera.m_Mode = CamManager.m_PlCamera.m_Mode;
    }
}

int pl00::checkCommand(int isInAction) {
    if (m_PlFlag & PLFLAG_HEAT) {
        bool isDec = true;
        if (m_PlFlag & PLFLAG_HEAT_STOP) {
            isDec = false;
        }
        if (m_PlFlag & PLFLAG_HEAT_SLOW) {
            isDec = false;
        }
        if (g_HeatSys.SubHeatGage(0.0f, 1) && isDec && !(m_Rno0 == R0_MOVE && m_Rno1 == R1_HEAT_END) &&
            (!isInAction || m_SeqFlag & (SEQ_CANCEL | SEQ_MOVE | SEQ_NEXT)) && !(m_SeqFlag & (SEQ_AIR | SEQ_DOWN))) {
            g_HeatSys.SetHeatMode(0);
            m_MutekiTime = 3.0f;
            setRno(this, R0_MOVE, R1_HEAT_END, 0, 0);
            return 1;
        }
    }
    if (!isInAction) {
        if (!(m_PlFlag & PLFLAG_HEAT) && !g_HeatSys.m_HeatMode && !(m_PlFlag & PLFLAG_HEAT_END)) {
            m_PlFlag |= PLFLAG_HEAT_END;
            SetEffect(eEffDataType_Core, eEffId_2E, this, 0, -1, EFF_OWNER_SAME);
        }
    }
    if (!isInAction || m_SeqFlag & SEQ_CANCEL) {
        if (ckSucked()) {
            return 1;
        }
    }
    if (!isInAction || m_SeqFlag & SEQ_CANCEL) {
        if (Sys.m_StopFlag[0] & cSys::STOPFLAG_KEY) {
            if (m_Rno0 == R0_MOVE && m_Rno1 == R1_WAIT) {
                return 0;
            }
            setJumpActBtn();
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
            return 1;
        }
    }
    if (!isInAction || m_SeqFlag & SEQ_NEXT) {
        m_PlFlag |= PLFLAG_EVENT_OK;
        if (Sys.m_Pad[0].m_Push & PAD_R2 && !g_HeatSys.m_HeatMode && g_HeatSys.GetHeatLv()) {
            setRno(this, R0_MOVE, R1_HEAT_START, 0, 0);
            return 1;
        }
        if (m_PushR1 && !m_pThrowObj && CoreSave.getGodItem()) {
            setRno(this, R0_MOVE, R1_GOD_REEL, 0, 0);
            return 1;
        }
        if (m_pWeapon) {
            if (m_PushTriangle) {
                setRno(this, R0_MOVE, R1_WEAPON_ATTACK, 0, 1);
                return 1;
            }
            if (m_PushSquare) {
                setRno(this, R0_MOVE, R1_WEAPON_ATTACK, 0, 0);
                return 1;
            }
            if (m_PushCross) {
                setRno(this, R0_MOVE, R1_WEAPON_THROW, 0, 0);
                return 1;
            }
        }
        if (m_pThrowObj) {
            if (m_PushSquare || m_PushTriangle || m_PushCross) {
                setRno(this, R0_MOVE, R1_THROW_OBJ, 0, 0);
                return 1;
            }
        }
        if (m_ComboCnt == 0) {
            cGameObj *pObj = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 2.5f, PI / 2.0f, 0, 0, 0);
            if (pObj) {
                f32 diff = m_pPos->y - pObj->getLockOnPos()->y;
                diff = absF(diff);
                if (isDownEm(pObj) && diff < 0.5f) {
                    if (m_PushTriangle && m_StickOnL && m_StickAngAbsL < PI / 4.0f) {
                        m_pTarget = pObj;
                        m_TargetTime = 60;
                        setRno(this, R0_MOVE, R1_DOWN_BLOW, 0, 0);
                        return 1;
                    }
                    if (!m_pThrowObj && !m_pWeapon) {
                        SetActionStamp(pObj);
                    }
                }
            }
        }
        if (m_PushTriangle) {
            searchTarget(SEARCH_BLOW);
            if (m_pTarget) {
                f32 diff = m_pTarget->getLockOnPos()->y - m_pPos->y;
                f32 dist = capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos());
                if (diff > 1.2f && dist < 4.0f && m_StickOnL) {
                    if (m_StickAngAbsL > RAD(135.0f)) {
                        setRno(this, R0_MOVE, R1_AIR_ATTACK, 0, 1);
                        return 1;
                    }
                    setRno(this, R0_MOVE, R1_AIR_ATTACK, 0, 0);
                    return 1;
                }
            }
        }
        checkKickBomb();
        checkClearFire();
        if (m_PushCross) {
            if (m_StickOnL && m_StickAngAbsL > RAD(135.0f)) {
                if (isComboEnd(COMBO_BACK_CROSS) && isInAction && !(m_SeqFlag & SEQ_MOVE)) {
                    return 0;
                }
                m_ComboNo = COMBO_BACK_CROSS;
                m_ComboCnt = 0;
                setRno(this, R0_MOVE, R1_COMBO, 0, 0);
                return 1;
            }
            if (m_PlFlag & PLFLAG_RUN_ATTACK) {
                setRno(this, R0_MOVE, R1_RUN_ATTACK, 0, 2);
                return 1;
            }
            if (isComboEnd(COMBO_CROSS) && isInAction && !(m_SeqFlag & SEQ_MOVE)) {
                return 0;
            }
            m_ComboNo = COMBO_CROSS;
            m_ComboCnt = 0;
            setRno(this, R0_MOVE, R1_COMBO, 0, 0);
            return 1;
        }
        if (m_PushTriangle) {
            if (m_StickOnL && m_StickAngAbsL > RAD(135.0f)) {
                if (isComboEnd(COMBO_BACK_TRIANGLE) && isInAction && !(m_SeqFlag & SEQ_MOVE)) {
                    return 0;
                }
                m_ComboNo = COMBO_BACK_TRIANGLE;
                m_ComboCnt = 0;
                setRno(this, R0_MOVE, R1_COMBO, 0, 0);
                return 1;
            }
            if (m_PlFlag & PLFLAG_RUN_ATTACK) {
                setRno(this, R0_MOVE, R1_RUN_ATTACK, 0, 1);
                return 1;
            }
            if (m_PlFlag & PLFLAG_WEAVE_ATTACK) {
                setRno(this, R0_MOVE, R1_WEAVE_ATTACK, 0, 0);
                return 1;
            }
            if (m_PlFlag & PLFLAG_DOWN_BLOW_NEXT) {
                setRno(this, R0_MOVE, R1_DOWN_BLOW_NEXT, 0, 0);
                return 1;
            }
            if (isComboEnd(COMBO_TRIANGLE) && isInAction && !(m_SeqFlag & SEQ_MOVE)) {
                return 0;
            }
            m_ComboNo = COMBO_TRIANGLE;
            m_ComboCnt = 0;
            setRno(this, R0_MOVE, R1_COMBO, 0, 0);
            return 1;
        }
        if (m_PushSquare) {
            if (m_StickOnL && m_StickAngAbsL > RAD(135.0f)) {
                if (isComboEnd(COMBO_BACK_SQUARE) && isInAction && !(m_SeqFlag & SEQ_MOVE)) {
                    return 0;
                }
                m_ComboNo = COMBO_BACK_SQUARE;
                m_ComboCnt = 0;
                setRno(this, R0_MOVE, R1_COMBO, 0, 0);
                return 1;
            }
            if (m_PlFlag & PLFLAG_RUN_ATTACK) {
                setRno(this, R0_MOVE, R1_RUN_ATTACK, 0, 0);
                return 1;
            }
            if (isComboEnd(COMBO_SQUARE) && isInAction && !(m_SeqFlag & SEQ_MOVE)) {
                return 0;
            }
            if (m_ComboNo != COMBO_SQUARE) {
                m_ComboNo = COMBO_SQUARE;
                m_ComboCnt = 0;
            }
            setRno(this, R0_MOVE, R1_COMBO, 0, 0);
            return 1;
        }
        if (Sys.m_Pad[0].m_Push & PAD_L2 && !m_pThrowObj) {
            if (m_Rno0 == R0_MOVE && m_Rno1 == R1_TAUNT) {
                return 0;
            }
            setRno(this, R0_MOVE, R1_TAUNT, 0, 0);
            return 1;
        }
    }
    if ((!isInAction || m_SeqFlag & SEQ_CANCEL) && !m_pThrowObj) {
        m_PlFlag |= PLFLAG_EVENT_OK;
        if (m_DoublePush) {
            setRno(this, R0_MOVE, R1_DODGE, 0, 0);
            return 1;
        }
        if (m_StickPushR) {
            if (CamManager.isCk_CamClass(1)) {
                cPlCamera *pCam = &CamManager.m_PlCamera;
                if (pCam && pCam->m_Mode != 0) {
                    return 0;
                }
            }
            if (m_StickAngAbsR < PI / 4.0f) {
                m_DmgCollOffTime = 2;
                setRno(this, R0_MOVE, R1_WEAVE, 0, 0);
                return 1;
            }
            if (m_StickAngAbsR > RAD(135.0f)) {
                m_MutekiTime = 5.0f;
                setRno(this, R0_MOVE, R1_DODGE, 0, 1);
                return 1;
            }
            if (m_StickAngR > 0.0f) {
                m_MutekiTime = 5.0f;
                setRno(this, R0_MOVE, R1_DODGE, 0, 2);
                return 1;
            }
            m_MutekiTime = 5.0f;
            setRno(this, R0_MOVE, R1_DODGE, 0, 3);
            return 1;
        }
    }
    if (!isInAction || m_SeqFlag & SEQ_NEXT) {
        m_PlFlag |= PLFLAG_EVENT_OK;
        if (Sys.m_Pad[0].m_Push & PAD_L1) {
            if (m_Rno0 == R0_MOVE && m_Rno1 == R1_TURN_BACK) {
                return 0;
            }
            setRno(this, R0_MOVE, R1_TURN_BACK, 0, 0);
            return 1;
        }
    }
    if ((!isInAction || m_SeqFlag & SEQ_CANCEL) && !m_pThrowObj && !m_pWeapon) {
        m_PlFlag |= PLFLAG_ACT_BTN;
    }
    if (!isInAction || m_SeqFlag & SEQ_MOVE) {
        m_PlFlag |= PLFLAG_EVENT_OK;
        if (m_PlFlag & PLFLAG_HEAT_END) {
            if (!m_pThrowObj) {
                if (!m_pWeapon) {
                    m_pNextWeapon = searchWeapon();
                    if (m_pNextWeapon) {
                        if (m_pNextWeapon->isOnGround()) {
                            SetActionTakeNextWeapon(*m_pNextWeapon->m_pPos);
                        } else {
                            SetActionTakeWeapon(*m_pNextWeapon->m_pPos);
                        }
                    }
                }
                if (!m_pThrowObj && !m_pWeapon) {
                    m_pNextThrowObj = searchThrowObj();
                    if (m_pNextThrowObj) {
                        SetActionTakeThrowObj(*m_pNextThrowObj->m_pPos);
                    }
                }
            }
            checkSceAt13();
        }
        if (!m_StickOnL) {
            if (isInAction) {
                return 0;
            }
            if (m_WalkTime > 0) {
                return 0;
            }
            if (m_RunTime > 0) {
                return 0;
            }
            if (m_Rno0 == R0_MOVE && m_Rno1 == R1_WAIT) {
                return 0;
            }
            setJumpActBtn();
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
            return 1;
        } else {
            if (m_StickAngAbsL < RAD(70.0f)) {
                if (m_StickPowL < 10000.0f) {
                    if (m_Rno0 == R0_MOVE && m_Rno1 == R1_WALK) {
                        return 0;
                    }
                    setJumpActBtn();
                    setRno(this, R0_MOVE, R1_WALK, 0, 0);
                    return 1;
                }
                if (m_Rno0 == R0_MOVE && m_Rno1 == R1_RUN) {
                    return 0;
                }
                setJumpActBtn();
                if (m_PlFlag & PLFLAG_DODGE_RUN) {
                    setRno(this, R0_MOVE, R1_RUN, 0, 1);
                } else {
                    setRno(this, R0_MOVE, R1_RUN, 0, 0);
                }
                return 1;
            }
            if (m_StickAngAbsL > RAD(120.0f)) {
                if (m_Rno0 == R0_MOVE && m_Rno1 == R1_WALK_BACK) {
                    return 0;
                }
                setJumpActBtn();
                setRno(this, R0_MOVE, R1_WALK_BACK, 0, 0);
                return 1;
            }
            if (m_Rno0 == R0_MOVE && m_Rno1 == R1_WAIT) {
                return 0;
            }
            setJumpActBtn();
            setRno(this, R0_MOVE, R1_WAIT, 0, 0);
            return 1;
        }
    }
    return 0;
}

int pl00::searchTarget(int type) {
    cGameObj *pObj;

    if (type != SEARCH_OTHER) {
        checkTarget(1);
        if (m_pTarget) {
            m_TargetTime = 20;
            return 1;
        }
    }
    switch (type) {
    default:
    case SEARCH_BLOW:
        if (m_MoveType != 4) {
            m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 2.0f, PI / 2.0f, 0, 0, 0);
            if (m_pTarget) {
                break;
            }
            m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 4.0f, PI / 6.0f, 0, 0, 0);
            if (m_pTarget) {
                break;
            }
            m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 6.0f, PI / 6.0f, 0, 0, 0);
            if (m_pTarget) {
                break;
            }
            m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 4.0f, RAD(135.0f), 0, 0, 0);
            if (m_pTarget) {
                break;
            }
            m_pTarget = (cGameObj *)g_EmManage.GetTargetNear(*m_pPos, m_Rot.y, 3.0f, PI / 3.0f, 0, 0);
        } else {
            m_pTarget = (cGameObj *)g_EmManage.GetTargetNear(*m_pPos, m_Rot.y, 2.0f, PI / 6.0f, 0, 0);
            if (m_pTarget) {
                break;
            }
            m_pTarget = (cGameObj *)g_EmManage.GetTargetNear(*m_pPos, m_Rot.y, 4.0f, PI / 6.0f, 0, 0);
            if (m_pTarget) {
                break;
            }
            m_pTarget = (cGameObj *)g_EmManage.GetTargetNear(*m_pPos, m_Rot.y, 4.0f, PI, 0, 0);
        }
        break;
    case SEARCH_RUN:
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 8.0f, PI / 4.0f, 0, 0, 1);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 3.0f, PI / 2.0f, 0, 0, 1);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.GetTargetNear(*m_pPos, m_Rot.y, 3.0f, PI / 2.0f, 0, 0);
        break;
    case SEARCH_OTHER:
        m_pTarget = (cGameObj *)g_EmManage.GetTargetNear(*m_pPos, m_Rot.y, 4.0f, PI / 6.0f, 0, 0);
        pObj = (cGameObj *)g_EmManage.GetTargetNear(*m_pPos, m_Rot.y, 5.5f, PI, m_pTarget, 0);
        if (pObj) {
            m_pTarget = pObj;
        }
        break;
    case SEARCH_GOD_REEL:
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 2.0f, PI / 4.0f, 0, 0, 1);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 4.0f, PI, 0, 0, 1);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 30.0f, PI, 0, 0, 1);
        break;
    case SEARCH_THROW:
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 3.0f, PI / 4.0f, 0, 2, 1);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 6.0f, PI / 4.0f, 0, 2, 1);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 9.0f, PI / 4.0f, 0, 2, 1);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 12.0f, PI / 4.0f, 0, 2, 1);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 20.0f, PI / 6.0f, 0, 2, 1);
        break;
    case SEARCH_DODGE:
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 2.0f, PI / 6.0f, 0, 0, 0);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 4.0f, PI / 6.0f, 0, 0, 0);
        if (m_pTarget) {
            break;
        }
        m_pTarget = (cGameObj *)g_EmManage.searchNearTarget(*m_pPos, m_Rot.y, 4.0f, RAD(135.0f), 0, 0, 0);
        break;
    }
    if (m_pTarget) {
        m_TargetTime = 20;
        return 1;
    }
    return 0;
}

void pl00::checkTarget(int isDistance) {
    if (m_TargetTime <= 0) {
        clearTarget();
        return;
    }
    if (m_pTarget) {
        if (isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
            cEmBase *pEm = (cEmBase *)m_pTarget;
            if (!g_EmManage.ChkActiveEm(pEm)) {
                clearTarget();
                return;
            }
            if (pEm->m_LockOff) {
                clearTarget();
                return;
            }
            if (pEm->m_Hp <= 0 && !pEm->isDeadHit()) {
                clearTarget();
                return;
            }
        }
        if (isIdInRange(m_pTarget->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            if (m_pTarget->m_ModelFlag & MODEL_SUSPEND || m_pTarget->m_ModelFlag & MODEL_RELEASED) {
                clearTarget();
                return;
            }
            if (!((cOmBase *)m_pTarget)->canTarget()) {
                clearTarget();
                return;
            }
        }
    }
    if (isDistance && m_pTarget) {
        f32 dist = capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos());
        if (dist > 0.25f) {
            f32 diff = Turn_dest(*m_pPos, m_Rot.y, *m_pTarget->getLockOnPos(), PI);
            diff = absF(diff);
            if (diff > PI / 2.0f) {
                clearTarget();
                return;
            }
        }
        if (dist > 36.0f) {
            clearTarget();
        }
    }
}

void pl00::clearTarget() {
    m_pTarget = 0;
    m_TargetTime = 0;
}

void pl00::turnTarget(f32 speed) {
    if (m_pTarget) {
        SetTgtTurn(*m_pTarget->getLockOnPos(), speed);
    }
}

void pl00::setPartsCam() {
    CamManager.setPartsCamera(0);
    CamManager.m_PartsCamera.SetParts(this, getParts(MAN_CAMERA_EYE), getParts(MAN_CAMERA_TARGET));
    m_PlFlag |= PLFLAG_PARTS_CAM;
}

void pl00::clearMotionCam(u32 keep, u32 force) {
    if (!(force & 1)) {
        if (!(m_PlFlag & PLFLAG_PARTS_CAM)) {
            return;
        }
        m_PlFlag &= ~PLFLAG_PARTS_CAM;
    }
    cPlCamera *pCam = &CamManager.m_PlCamera;
    if (pCam) {
        pCam->setCamUpdate(keep);
    }
    CamManager.setPlCamera(0);
}

bool pl00::ckMotionCam() {
    bool ret = false;
    if (m_PlFlag & PLFLAG_PARTS_CAM) {
        ret = true;
    }
    return ret;
}

bool pl00::isDownEm(cGameObj *pObj) {
    if (isIdInRange(pObj->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(pObj->m_Id, OBJ_ID_EMA0, OBJ_ID_OM)) {
        return ((cEm00 *)pObj)->ckDown() != 0;
    }
    return false;
}

inline int &langR() { return Sys.m_Language; }

cActionButtonUnit *pl00::moveGodReel() {
    COMMAND_LIST list[32];
    COMMAND_LIST list1[32];
    COMMAND_LIST list2[32];
    COMMAND_LIST list3[32];
    u32 num1 = 0;
    u32 num;
    u32 i;
    u32 j;
    int old;
    int no;

    for (i = 0; i < ARRAY_NUM(ReelCost1); i++) {
        no = ReelCost1[i];
        int skill = no;
        if (langR() != 0 && no == COMMAND_DEAD_PAN) {
            continue;
        }
        if (isSame(COMMAND_DEAD_PAN, no) || CoreSave.isReelCommand((eCommandNo)no) || bitCk(Sys.m_Flag58c, cSys::FLAG58C_KEEP_GOD_ITEM) ||
            flagTest(Sys.m_Flag58c, cSys::FLAG58C_ALL_GOD_REEL)) {
            list1[num1].m_Skill = skill;
            num1++;
        }
    }
    if (!CoreSave.isHard() && CoreSave.getGameLevel() >= GAME_LEVEL_2 &&
        (Sys.m_Stage != 0 || (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM && bitTest(g_CasinoWork.m_Flag, CasinoWork::BIT_LAST_BATTLE)))) {
        list1[num1].m_Skill = COMMAND_GROVEL;
        num1++;
    }
    u32 num2 = 0;
    for (i = 0; i < ARRAY_NUM(ReelCost2); i++) {
        no = ReelCost2[i];
        int skill = no;
        if (langR() != 0 && no == COMMAND_DEAD_PAN) {
            continue;
        }
        if (isSame(COMMAND_DEAD_PAN, no) || CoreSave.isReelCommand((eCommandNo)no) || bitCk(Sys.m_Flag58c, cSys::FLAG58C_KEEP_GOD_ITEM) ||
            flagTest(Sys.m_Flag58c, cSys::FLAG58C_ALL_GOD_REEL)) {
            list2[num2].m_Skill = skill;
            num2++;
        }
    }
    u32 num3 = 0;
    for (i = 0; i < ARRAY_NUM(ReelCost3); i++) {
        no = ReelCost3[i];
        int skill = no;
        if (langR() != 0 && no == COMMAND_DEAD_PAN) {
            continue;
        }
        switch (CoreSave.getCostumeNo()) {
        case COSTUME_ORIGINAL_END:
        case COSTUME_DEVIL_HAND_END:
        case COSTUME_KARATE_END:
        case COSTUME_CARNIVAL_END:
            if (no == COMMAND_SHAOLIN_BLAST) {
                continue;
            }
            break;
        case COSTUME_ORIGINAL:
        case COSTUME_DEVIL_HAND:
        case COSTUME_KARATE:
        case COSTUME_CARNIVAL:
        default:
            break;
        }
        if (isSame(COMMAND_DEAD_PAN, no) || CoreSave.isReelCommand((eCommandNo)no) || bitCk(Sys.m_Flag58c, cSys::FLAG58C_KEEP_GOD_ITEM) ||
            flagTest(Sys.m_Flag58c, cSys::FLAG58C_ALL_GOD_REEL)) {
            list3[num3].m_Skill = skill;
            num3++;
        }
    }
    if (Sys.m_Language == cSys::LANGUAGE_JP && CoreSave.getGameLevel() >= GAME_LEVEL_3) {
        list3[num3].m_Skill = COMMAND_DEAD_PAN;
        num3++;
    }
    switch (CoreSave.getCostumeNo()) {
    case COSTUME_ORIGINAL_END:
    case COSTUME_DEVIL_HAND_END:
    case COSTUME_KARATE_END:
    case COSTUME_CARNIVAL_END:
        list3[num3].m_Skill = COMMAND_DOUBLE_SHAOLIN;
        num3++;
        break;
    case COSTUME_ORIGINAL:
    case COSTUME_DEVIL_HAND:
    case COSTUME_KARATE:
    case COSTUME_CARNIVAL:
    default:
        break;
    }
    if (!(bitCk(Sys.m_Flag58c, cSys::FLAG58C_KEEP_GOD_ITEM))) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < num1; j++) {
                no = irand() % num1;
                old = list1[j].m_Skill;
                list1[j].m_Skill = list1[no].m_Skill;
                list1[no].m_Skill = old;
            }
        }
        for (i = 0; i < 10; i++) {
            for (j = 0; j < num2; j++) {
                no = irand() % num2;
                old = list2[j].m_Skill;
                list2[j].m_Skill = list2[no].m_Skill;
                list2[no].m_Skill = old;
            }
        }
        for (i = 0; i < 10; i++) {
            for (j = 0; j < num3; j++) {
                no = irand() % num3;
                old = list3[j].m_Skill;
                list3[j].m_Skill = list3[no].m_Skill;
                list3[no].m_Skill = old;
            }
        }
    }
    num = 0;
    for (i = 0; i < num1; i++) {
        list[num].m_Skill = list1[i].m_Skill;
        num++;
    }
    for (i = 0; i < num2; i++) {
        list[num].m_Skill = list2[i].m_Skill;
        num++;
    }
    for (i = 0; i < num3; i++) {
        list[num].m_Skill = list3[i].m_Skill;
        num++;
    }
    for (i = 0; i < num; i++) {
        switch (list[i].m_Skill) {
        default:
        case COMMAND_GOD_CHARGE:
            list[i].m_pTex = (u32 *)SYS_DATA(1);
            break;
        case COMMAND_DIVINE_SMASH:
            list[i].m_pTex = (u32 *)SYS_DATA(3);
            break;
        case COMMAND_GOD_STOMP:
            list[i].m_pTex = (u32 *)SYS_DATA(4);
            break;
        case COMMAND_LA_BOMBA:
            list[i].m_pTex = (u32 *)SYS_DATA(5);
            break;
        case COMMAND_DAISY_CUTTER:
            list[i].m_pTex = (u32 *)SYS_DATA(6);
            break;
        case COMMAND_DRAGON_KICK:
            list[i].m_pTex = (u32 *)SYS_DATA(7);
            break;
        case COMMAND_SHAOLIN_BLAST:
            list[i].m_pTex = (u32 *)SYS_DATA(8);
            break;
        case COMMAND_BALL_BUSTER:
            list[i].m_pTex = (u32 *)SYS_DATA(9);
            break;
        case COMMAND_ZEN_REVIVAL:
            list[i].m_pTex = (u32 *)SYS_DATA(10);
            break;
        case COMMAND_ENLIGHTENMENT:
            list[i].m_pTex = (u32 *)SYS_DATA(11);
            break;
        case COMMAND_100_FISTS:
            list[i].m_pTex = (u32 *)SYS_DATA(12);
            break;
        case COMMAND_DEAD_PAN:
            list[i].m_pTex = (u32 *)SYS_DATA(13);
            break;
        case COMMAND_CRESCENT_KICK:
            list[i].m_pTex = (u32 *)SYS_DATA(14);
            break;
        case COMMAND_HEAD_SLICER:
            list[i].m_pTex = (u32 *)SYS_DATA(15);
            break;
        case COMMAND_SHOCKWAVE:
            list[i].m_pTex = (u32 *)SYS_DATA(16);
            break;
        case COMMAND_GROVEL:
            list[i].m_pTex = (u32 *)SYS_DATA(18);
            break;
        case COMMAND_ONE_INCH_PUNCH:
            list[i].m_pTex = (u32 *)SYS_DATA(17);
            break;
        case COMMAND_HOME_RUN_GOD:
            list[i].m_pTex = (u32 *)SYS_DATA(19);
            break;
        case COMMAND_KUNG_FU_SAMBA:
            list[i].m_pTex = (u32 *)SYS_DATA(21);
            break;
        case COMMAND_KUNG_FU_TANGO:
            list[i].m_pTex = (u32 *)SYS_DATA(22);
            break;
        case COMMAND_DISCOMBOBULATOR:
            list[i].m_pTex = (u32 *)SYS_DATA(23);
            break;
        case COMMAND_FACE_RUNNER:
            list[i].m_pTex = (u32 *)SYS_DATA(24);
            break;
        case COMMAND_TYPHOON_KICK:
            list[i].m_pTex = (u32 *)SYS_DATA(25);
            break;
        case COMMAND_WILD_PITCH:
            list[i].m_pTex = (u32 *)SYS_DATA(26);
            break;
        case COMMAND_DOUBLE_SHAOLIN:
            list[i].m_pTex = (u32 *)SYS_DATA(27);
            break;
        case COMMAND_CHAIN_YANKER:
            list[i].m_pTex = (u32 *)SYS_DATA(31);
            break;
        case COMMAND_DIVINE_SMASH_2:
            list[i].m_pTex = (u32 *)SYS_DATA(28);
            break;
        case COMMAND_GOD_STOMP_2:
            list[i].m_pTex = (u32 *)SYS_DATA(20);
            break;
        case COMMAND_LA_BOMBA_2:
            list[i].m_pTex = (u32 *)SYS_DATA(29);
            break;
        case COMMAND_SHOCKWAVE_2:
            list[i].m_pTex = (u32 *)SYS_DATA(30);
            break;
        case COMMAND_SPIRIT_OF_GOD:
            list[i].m_pTex = (u32 *)SYS_DATA(2);
            break;
        }
        list[i].m_Used = 0;
        f32 dist;
        if (m_pTarget) {
            dist = capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos());
        } else {
            dist = 999.9f * 999.9f;
        }
        switch (list[i].m_Skill) {
        default:
        case COMMAND_DIVINE_SMASH:
        case COMMAND_GOD_STOMP:
        case COMMAND_LA_BOMBA:
        case COMMAND_DAISY_CUTTER:
        case COMMAND_DRAGON_KICK:
        case COMMAND_BALL_BUSTER:
        case COMMAND_100_FISTS:
        case COMMAND_CRESCENT_KICK:
        case COMMAND_GROVEL:
        case COMMAND_ONE_INCH_PUNCH:
        case COMMAND_HOME_RUN_GOD:
        case COMMAND_KUNG_FU_SAMBA:
        case COMMAND_KUNG_FU_TANGO:
        case COMMAND_DISCOMBOBULATOR:
        case COMMAND_FACE_RUNNER:
        case COMMAND_TYPHOON_KICK:
        case COMMAND_DIVINE_SMASH_2:
        case COMMAND_GOD_STOMP_2:
        case COMMAND_LA_BOMBA_2: {
            f32 range = 25.0f;
            if (m_pTarget) {
                switch (m_pTarget->m_EmKind) {
                default:
                    range = 25.0f;
                    break;
                case OBJ_ID_EM60:
                case OBJ_ID_EM64:
                    range = 49.0f;
                    break;
                case OBJ_ID_EM65:
                    range = 49.0f;
                    break;
                case OBJ_ID_EM6A:
                    range = 100.0f;
                    break;
                }
                if (m_pTarget->m_Hp <= 0) {
                    list[i].m_Used = 1;
                }
            }
            if (dist > range) {
                list[i].m_Used = 1;
            }
            break;
        }
        case COMMAND_CHAIN_YANKER:
            if (!m_pTarget || m_pTarget->m_Hp <= 0) {
                list[i].m_Used = 1;
            }
            break;
        case COMMAND_GOD_CHARGE:
        case COMMAND_SHAOLIN_BLAST:
        case COMMAND_ZEN_REVIVAL:
        case COMMAND_ENLIGHTENMENT:
        case COMMAND_DEAD_PAN:
        case COMMAND_HEAD_SLICER:
        case COMMAND_SHOCKWAVE:
        case COMMAND_WILD_PITCH:
        case COMMAND_DOUBLE_SHAOLIN:
        case COMMAND_SHOCKWAVE_2:
        case COMMAND_SPIRIT_OF_GOD:
            break;
        }
        switch (list[i].m_Skill) {
        case COMMAND_DRAGON_KICK:
        case COMMAND_ZEN_REVIVAL:
        case COMMAND_100_FISTS:
        case COMMAND_CRESCENT_KICK:
        case COMMAND_HOME_RUN_GOD:
        case COMMAND_WILD_PITCH:
        case COMMAND_LA_BOMBA_2:
        case COMMAND_SPIRIT_OF_GOD:
            if (CoreSave.getGodItemNum() < 2u) {
                list[i].m_Used = 1;
            }
            break;
        case COMMAND_SHAOLIN_BLAST:
        case COMMAND_ENLIGHTENMENT:
        case COMMAND_DOUBLE_SHAOLIN:
            if (CoreSave.getGodItemNum() < 3u) {
                list[i].m_Used = 1;
            }
            break;
        case COMMAND_GOD_CHARGE:
        case COMMAND_DIVINE_SMASH:
        case COMMAND_GOD_STOMP:
        case COMMAND_LA_BOMBA:
        case COMMAND_DAISY_CUTTER:
        case COMMAND_BALL_BUSTER:
        case COMMAND_DEAD_PAN:
        case COMMAND_HEAD_SLICER:
        case COMMAND_SHOCKWAVE:
        case COMMAND_GROVEL:
        case COMMAND_ONE_INCH_PUNCH:
        case COMMAND_KUNG_FU_SAMBA:
        case COMMAND_KUNG_FU_TANGO:
        case COMMAND_DISCOMBOBULATOR:
        case COMMAND_FACE_RUNNER:
        case COMMAND_TYPHOON_KICK:
        case COMMAND_CHAIN_YANKER:
        case COMMAND_DIVINE_SMASH_2:
        case COMMAND_GOD_STOMP_2:
        case COMMAND_SHOCKWAVE_2:
            break;
        }
        if (m_pTarget && list[i].m_Skill == COMMAND_CHAIN_YANKER) {
            cVec from;
            cVec to;
            from = *m_pPos;
            to = *m_pTarget->getLockOnPos();
            from.y += 1.0f;
            to.y += 1.0f;
            if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::FLAG_FLY | AK_HIT_INFO::FLAG_CLIMB, 0, 0, 0, 0, 0, 0, true)) {
                list[i].m_Used = 1;
            }
            if (ChkLine(to, from, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::FLAG_FLY | AK_HIT_INFO::FLAG_CLIMB, 0, 0, 0, 0, 0, 0, true)) {
                list[i].m_Used = 1;
            }
        }
        switch (list[i].m_Skill) {
        case COMMAND_ZEN_REVIVAL:
        case COMMAND_ENLIGHTENMENT:
            if (m_Hp >= m_HpMax) {
                list[i].m_Used = 1;
            }
            break;
        case COMMAND_GOD_CHARGE:
        case COMMAND_SPIRIT_OF_GOD:
            if (g_HeatSys.m_HeatGage >= g_HeatSys.m_HeatGageMax) {
                list[i].m_Used = 1;
            }
            break;
        }
        if (m_pTarget) {
            switch (m_pTarget->m_EmKind) {
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
                switch (list[i].m_Skill) {
                case COMMAND_GOD_STOMP:
                case COMMAND_BALL_BUSTER:
                case COMMAND_GOD_STOMP_2:
                    list[i].m_Used = 1;
                    break;
                }
                break;
            case OBJ_ID_EM6A:
                switch (list[i].m_Skill) {
                case COMMAND_GOD_STOMP:
                case COMMAND_BALL_BUSTER:
                case COMMAND_CHAIN_YANKER:
                case COMMAND_GOD_STOMP_2:
                    list[i].m_Used = 1;
                    break;
                }
                break;
            }
            if (!isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                switch (list[i].m_Skill) {
                case COMMAND_GOD_STOMP:
                case COMMAND_DAISY_CUTTER:
                case COMMAND_BALL_BUSTER:
                case COMMAND_CHAIN_YANKER:
                case COMMAND_GOD_STOMP_2:
                    list[i].m_Used = 1;
                    break;
                }
            }
        }
    }
    return g_ActBtn.setCommandList(SCE_PRIORITY_13, m_Mtx, list, num);
}

void pl00::startSkill() {
    cVec ofs;
    bool isTurn = false;

    if (!m_pActionButton) {
        return;
    }
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 2.5f;
    int no = m_pActionButton->m_Skill;
    switch (no) {
    case COMMAND_DIVINE_SMASH:
    case COMMAND_GOD_STOMP:
    case COMMAND_LA_BOMBA:
    case COMMAND_DAISY_CUTTER:
    case COMMAND_DRAGON_KICK:
    case COMMAND_BALL_BUSTER:
    case COMMAND_100_FISTS:
    case COMMAND_CRESCENT_KICK:
    case COMMAND_GROVEL:
    case COMMAND_ONE_INCH_PUNCH:
    case COMMAND_HOME_RUN_GOD:
    case COMMAND_KUNG_FU_SAMBA:
    case COMMAND_KUNG_FU_TANGO:
    case COMMAND_DISCOMBOBULATOR:
    case COMMAND_FACE_RUNNER:
    case COMMAND_TYPHOON_KICK: {
        if (!m_pTarget) {
            return;
        }
        f32 dist = capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos());
        f32 max = 49.0f;
        if (m_pTarget) {
            switch (m_pTarget->m_EmKind) {
            default:
                max = 49.0f;
                break;
            case OBJ_ID_EM60:
                max = 81.0f;
                break;
            case OBJ_ID_EM64:
                max = 81.0f;
                break;
            case OBJ_ID_EM65:
                max = 81.0f;
                break;
            case OBJ_ID_EM6A:
                max = 144.0f;
                break;
            }
        }
        if (dist > max) {
            return;
        }
        break;
    }
    case COMMAND_GOD_CHARGE:
    case COMMAND_SHAOLIN_BLAST:
    case COMMAND_ZEN_REVIVAL:
    case COMMAND_ENLIGHTENMENT:
    case COMMAND_DEAD_PAN:
    case COMMAND_HEAD_SLICER:
    case COMMAND_SHOCKWAVE:
    case COMMAND_WILD_PITCH:
    case COMMAND_DOUBLE_SHAOLIN:
    case COMMAND_CHAIN_YANKER:
    case COMMAND_DIVINE_SMASH_2:
    case COMMAND_GOD_STOMP_2:
    case COMMAND_LA_BOMBA_2:
    case COMMAND_SHOCKWAVE_2:
    case COMMAND_SPIRIT_OF_GOD:
        break;
    case cActionButtonUnit::SKILL_NONE:
    default:
        return;
    }
    switch (no) {
    case COMMAND_GOD_CHARGE:
        m_pTarget = 0;
        setRno(this, R0_MOVE, R1_GOD_HEAT, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_SPIRIT_OF_GOD:
        m_pTarget = 0;
        setRno(this, R0_MOVE, R1_GOD_HEAT, 0, 1);
        stopAttackSe();
        break;
    case COMMAND_DIVINE_SMASH:
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND24, 0, 0);
        break;
    case COMMAND_DIVINE_SMASH_2:
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND24, 0, 1);
        break;
    case COMMAND_GOD_STOMP:
        ofs.z = 3.3f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND29, 0, 0);
        break;
    case COMMAND_GOD_STOMP_2:
        ofs.z = 3.3f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND29, 0, 1);
        break;
    case COMMAND_LA_BOMBA:
        setRno(this, R0_MOVE, R1_GOD_HAND25, 0, 0);
        break;
    case COMMAND_LA_BOMBA_2:
        setRno(this, R0_MOVE, R1_GOD_HAND25, 0, 1);
        break;
    case COMMAND_DAISY_CUTTER:
        ofs.z = 4.5f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND28, 0, 0);
        break;
    case COMMAND_DRAGON_KICK:
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND26, 0, 0);
        break;
    case COMMAND_SHAOLIN_BLAST:
    case COMMAND_DOUBLE_SHAOLIN:
        setRno(this, R0_MOVE, R1_GOD_HAND30, 0, 0);
        break;
    case COMMAND_BALL_BUSTER:
        ofs.x = -0.14f;
        ofs.z = 1.34f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND32, 0, 0);
        break;
    case COMMAND_ZEN_REVIVAL:
        m_pTarget = 0;
        setRno(this, R0_MOVE, R1_GOD_HEAL, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_ENLIGHTENMENT:
        m_pTarget = 0;
        setRno(this, R0_MOVE, R1_GOD_HEAL, 0, 1);
        stopAttackSe();
        break;
    case COMMAND_100_FISTS:
        ofs.z = 1.34f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND33, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_DEAD_PAN:
        ofs.z = 1.34f;
        setRno(this, R0_MOVE, R1_GOD_HAND41, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_CRESCENT_KICK:
        ofs.z = 1.34f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND36, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_HEAD_SLICER:
        setRno(this, R0_MOVE, R1_GOD_HAND34, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_SHOCKWAVE:
        setRno(this, R0_MOVE, R1_GOD_HAND35, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_SHOCKWAVE_2:
        setRno(this, R0_MOVE, R1_GOD_HAND35, 0, 1);
        stopAttackSe();
        break;
    case COMMAND_GROVEL:
        ofs.z = 2.0f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_LEVEL, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_ONE_INCH_PUNCH:
        ofs.z = 2.0f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND37, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_HOME_RUN_GOD:
        ofs.z = 1.5f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND27, 0, 0);
        break;
    case COMMAND_KUNG_FU_SAMBA:
        ofs.z = 1.34f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND36, 0, 1);
        stopAttackSe();
        break;
    case COMMAND_KUNG_FU_TANGO:
        ofs.z = 1.34f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND36, 0, 2);
        stopAttackSe();
        break;
    case COMMAND_DISCOMBOBULATOR:
        ofs.z = 1.34f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND36, 0, 3);
        stopAttackSe();
        break;
    case COMMAND_FACE_RUNNER:
        ofs.z = 1.34f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND36, 0, 4);
        stopAttackSe();
        break;
    case COMMAND_TYPHOON_KICK:
        ofs.z = 1.34f;
        isTurn = true;
        setRno(this, R0_MOVE, R1_GOD_HAND36, 0, 5);
        stopAttackSe();
        break;
    case COMMAND_WILD_PITCH:
        setRno(this, R0_MOVE, R1_GOD_HAND31, 0, 0);
        stopAttackSe();
        break;
    case COMMAND_CHAIN_YANKER:
        if (!m_pTarget || strcmp("cEm00", m_pTarget->m_pClassName)) {
            return;
        }
        setRno(this, R0_MOVE, R1_GOD_HAND38, 0, 0);
        stopAttackSe();
        break;
    case cActionButtonUnit::SKILL_NONE:
    default:
        return;
    }
    m_pActionButton = 0;
    m_MutekiTime = 30.0f;
    dropWeapon();
    dropThrowObj();
    if (m_pTarget) {
        m_TargetTime = 90;
        if (isTurn) {
            m_Rot.y += Turn_dest(*m_pPos, m_Rot.y, *m_pTarget->getLockOnPos(), PI);
            m_Rot.y = Adjust_theta(m_Rot.y);
            if (isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                switch (m_pTarget->m_EmKind) {
                case OBJ_ID_EM64:
                case OBJ_ID_EM65:
                case OBJ_ID_EM6A:
                    break;
                default:
                    m_pTarget->m_Rot.y += Turn_dest(*m_pTarget->getLockOnPos(), m_pTarget->m_Rot.y, *m_pPos, PI);
                    m_pTarget->m_Rot.y = Adjust_theta(m_pTarget->m_Rot.y);
                    break;
                }
            }
            cMatrix mtx;
            cVec rot;
            cVec dir;
            dir = *m_pPos - *m_pTarget->getLockOnPos();
            rot.x = 0.0f;
            rot.y = capVu0Atan2(dir.x, dir.z);
            rot.z = 0.0f;
            MtxInitRotVec(mtx, rot, 0);
            sceVu0ApplyMatrix(ofs, mtx, ofs);
            ofs += cVec(*m_pTarget->getLockOnPos());
            m_pPos->x = ofs.x;
            m_pPos->z = ofs.z;
        }
    }
}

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
    if (!(Sys.m_Pad[0].m_Push & (PAD_TRIANGLE | PAD_SQUARE))) {
        if (m_PushLogTime) {
            m_PushLogTime--;
        } else {
            clearPushLog();
        }
    } else if (Sys.m_Pad[0].m_Push & PAD_TRIANGLE) {
        clearPushLog();
        addPushLog(2);
    } else if (Sys.m_Pad[0].m_Push & PAD_SQUARE) {
        addPushLog(1);
    }
}

void pl00::addPushLog(int no) {
    for (u32 i = 0; i < PUSH_LOG_NUM; i++) {
        if (m_PushLog[i] == 0) {
            m_PushLog[i] = no;
            m_PushLogTime = 15;
            return;
        }
    }
}

void pl00::clearPushLog() {
    for (u32 i = 0; i < PUSH_LOG_NUM; i++) {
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
    m_AttackCnt = 0;
    m_IsAttackMark = 0;
    m_AttackDamage[0] = m_AttackDamage[1] = pl_skill_power_tbl[no].m_Power[0];
    setSkill(no, 0);
    m_ComboCnt++;
    return no;
}

void pl00::setSkill(int no, int isSubScreen) {
    u32 motion;
    u32 seq;
    f32 frame = 0.0f;
    int level = m_HandEffNo;
    if (isSubScreen) {
        level = 1;
    }
    f32 blend = 7.0f;
    if (level == 3) {
        blend = 5.0f;
    }
    m_IsAttackStart = 0;
    switch (no) {
    default:
    case PL_SKILL_LEFT_JAB_1:
    case PL_SKILL_LEFT_JAB_2:
    case PL_SKILL_LEFT_JAB_3:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(56);
            seq = DATA(57);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(56);
            seq = DATA(58);
            break;
        case 3:
            motion = DATA(56);
            seq = DATA(59);
            break;
        }
        break;
    case PL_SKILL_JAB_OF_GOD:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(56);
            seq = DATA(609);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(56);
            seq = DATA(609);
            break;
        case 3:
            motion = DATA(56);
            seq = DATA(610);
            break;
        }
        break;
    case PL_SKILL_MACH_SPEED_JAB_1:
    case PL_SKILL_MACH_SPEED_JAB_2:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(536);
            seq = DATA(537);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(536);
            seq = DATA(538);
            break;
        case 3:
            motion = DATA(536);
            seq = DATA(539);
            break;
        }
        break;
    case PL_SKILL_STRAIGHT_1:
    case PL_SKILL_STRAIGHT_2:
    case PL_SKILL_STRAIGHT_3:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(33);
            seq = DATA(34);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(33);
            seq = DATA(35);
            break;
        case 3:
            motion = DATA(33);
            seq = DATA(36);
            break;
        }
        break;
    case PL_SKILL_GODLY_STRAIGHT:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(33);
            seq = DATA(599);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(33);
            seq = DATA(599);
            break;
        case 3:
            motion = DATA(33);
            seq = DATA(600);
            break;
        }
        break;
    case PL_SKILL_LONG_STRAIGHT_1:
    case PL_SKILL_LONG_STRAIGHT_2:
    case PL_SKILL_LONG_STRAIGHT_3:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(37);
            seq = DATA(38);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(37);
            seq = DATA(39);
            break;
        case 3:
            motion = DATA(37);
            seq = DATA(40);
            break;
        }
        break;
    case PL_SKILL_SHORT_UPPERCUT_1:
    case PL_SKILL_SHORT_UPPERCUT_2:
    case PL_SKILL_SHORT_UPPERCUT_3:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        frame = 1.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(528);
            seq = DATA(529);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(528);
            seq = DATA(530);
            break;
        case 3:
            motion = DATA(528);
            seq = DATA(531);
            break;
        }
        break;
    case PL_SKILL_RIGHT_HOOK_1:
    case PL_SKILL_RIGHT_HOOK_2:
    case PL_SKILL_RIGHT_HOOK_3:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(532);
            seq = DATA(533);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(532);
            seq = DATA(534);
            break;
        case 3:
            motion = DATA(532);
            seq = DATA(535);
            break;
        }
        break;
    case PL_SKILL_LEFT_HOOK_1:
    case PL_SKILL_LEFT_HOOK_2:
    case PL_SKILL_LEFT_HOOK_3:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(60);
            seq = DATA(61);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(60);
            seq = DATA(62);
            break;
        case 3:
            motion = DATA(60);
            seq = DATA(63);
            break;
        }
        break;
    case PL_SKILL_GOD_HOOK:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(60);
            seq = DATA(611);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(60);
            seq = DATA(611);
            break;
        case 3:
            motion = DATA(60);
            seq = DATA(612);
            break;
        }
        break;
    case PL_SKILL_UPPERCUT_1:
    case PL_SKILL_UPPERCUT_2:
    case PL_SKILL_UPPERCUT_3:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        frame = 1.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(252);
            seq = DATA(253);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(252);
            seq = DATA(254);
            break;
        case 3:
            motion = DATA(252);
            seq = DATA(255);
            break;
        }
        break;
    case PL_SKILL_GOD_UPPERCUT:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        frame = 1.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(252);
            seq = DATA(613);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(252);
            seq = DATA(613);
            break;
        case 3:
            motion = DATA(252);
            seq = DATA(614);
            break;
        }
        break;
    case PL_SKILL_CHOP:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(116);
            seq = DATA(117);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(116);
            seq = DATA(118);
            break;
        case 3:
            motion = DATA(116);
            seq = DATA(119);
            break;
        }
        break;
    case PL_SKILL_GODLY_CHOP:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(116);
            seq = DATA(603);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(116);
            seq = DATA(603);
            break;
        case 3:
            motion = DATA(116);
            seq = DATA(604);
            break;
        }
        break;
    case PL_SKILL_ELBOW_SPIN_1:
    case PL_SKILL_ELBOW_SPIN_2:
    case PL_SKILL_ELBOW_SPIN_3:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(95);
            seq = DATA(96);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(95);
            seq = DATA(97);
            break;
        case 3:
            motion = DATA(95);
            seq = DATA(98);
            break;
        }
        break;
    case PL_SKILL_PAY_UP:
    case PL_SKILL_REALLY_PAY_UP:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(279);
            seq = DATA(280);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(279);
            seq = DATA(281);
            break;
        case 3:
            motion = DATA(279);
            seq = DATA(282);
            break;
        }
        break;
    case PL_SKILL_PAY_UP_NOW:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(279);
            seq = DATA(605);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(279);
            seq = DATA(605);
            break;
        case 3:
            motion = DATA(279);
            seq = DATA(606);
            break;
        }
        break;
    case PL_SKILL_PIMP_HAND:
    case PL_SKILL_PIMP_SMACK:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(283);
            seq = DATA(284);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(283);
            seq = DATA(285);
            break;
        case 3:
            motion = DATA(283);
            seq = DATA(286);
            break;
        }
        break;
    case PL_SKILL_GODLY_SMACK:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(283);
            seq = DATA(615);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(283);
            seq = DATA(615);
            break;
        case 3:
            motion = DATA(283);
            seq = DATA(616);
            break;
        }
        break;
    case PL_SKILL_LOW_KICK_1:
    case PL_SKILL_LOW_KICK_2:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_LOW, DAMAGE_NO_SIDE1, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_LOW, DAMAGE_NO_SIDE1, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(76);
            seq = DATA(77);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(76);
            seq = DATA(78);
            break;
        case 3:
            motion = DATA(76);
            seq = DATA(79);
            break;
        }
        break;
    case PL_SKILL_GODLY_LOW_KICK:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_LOW, DAMAGE_NO_SIDE_STRONG1, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_LOW, DAMAGE_NO_SIDE_STRONG1, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(76);
            seq = DATA(617);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(76);
            seq = DATA(617);
            break;
        case 3:
            motion = DATA(76);
            seq = DATA(618);
            break;
        }
        break;
    case PL_SKILL_RIGHT_ROUNDHOUSE_1:
    case PL_SKILL_RIGHT_ROUNDHOUSE_2:
    case PL_SKILL_RIGHT_ROUNDHOUSE_3:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_WIDE, DAMAGE_NO_SIDE_HEAVY1, SE_BLK_CORE, SE_NO_HIT);
        frame = 5.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT_WIDE, DAMAGE_NO_SIDE_HEAVY1, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(68);
            seq = DATA(69);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(68);
            seq = DATA(70);
            break;
        case 3:
            motion = DATA(68);
            seq = DATA(71);
            break;
        }
        break;
    case PL_SKILL_BACK_ROUNDHOUSE:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_WIDE, DAMAGE_NO_SIDE_HEAVY2, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_WIDE, DAMAGE_NO_SIDE_HEAVY2, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(341);
            seq = DATA(342);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(341);
            seq = DATA(343);
            break;
        case 3:
            motion = DATA(341);
            seq = DATA(344);
            break;
        }
        break;
    case PL_SKILL_LEFT_ROUNDHOUSE:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_WIDE, DAMAGE_NO_SIDE_HEAVY2, SE_BLK_CORE, SE_NO_HIT);
        frame = 5.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT_WIDE, DAMAGE_NO_SIDE_HEAVY2, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(268);
            seq = DATA(269);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(268);
            seq = DATA(270);
            break;
        case 3:
            motion = DATA(268);
            seq = DATA(271);
            break;
        }
        break;
    case PL_SKILL_REVERSE_SWEEP:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_WIDE_GROUND, DAMAGE_NO_SIDE_STRONG1, SE_BLK_CORE, SE_NO_HIT);
        frame = 3.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT_WIDE_GROUND, DAMAGE_NO_SIDE_STRONG1, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(337);
            seq = DATA(338);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(337);
            seq = DATA(339);
            break;
        case 3:
            motion = DATA(337);
            seq = DATA(340);
            break;
        }
        m_SkillNoHitTime = 20;
        break;
    case PL_SKILL_BACKFIST_STRIKE_1:
    case PL_SKILL_BACKFIST_STRIKE_2:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(178);
            seq = DATA(179);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(178);
            seq = DATA(180);
            break;
        case 3:
            motion = DATA(178);
            seq = DATA(181);
            break;
        }
        break;
    case PL_SKILL_SPINNING_BACKFIST:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(248);
            seq = DATA(249);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(248);
            seq = DATA(250);
            break;
        case 3:
            motion = DATA(248);
            seq = DATA(251);
            break;
        }
        break;
    case PL_SKILL_HIGH_SIDE_KICK_1:
    case PL_SKILL_HIGH_SIDE_KICK_2:
    case PL_SKILL_HIGH_SIDE_KICK_3:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_KICK, DAMAGE_NO_BLOW_BACK_WEAK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_KICK, DAMAGE_NO_BLOW_BACK_WEAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(190);
            seq = DATA(191);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(190);
            seq = DATA(192);
            break;
        case 3:
            motion = DATA(190);
            seq = DATA(193);
            break;
        }
        break;
    case PL_SKILL_MULE_KICK:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        frame = 3.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        m_DmgCollOffTime = 10;
        switch (level) {
        default:
            motion = DATA(186);
            seq = DATA(187);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(186);
            seq = DATA(188);
            break;
        case 3:
            motion = DATA(186);
            seq = DATA(189);
            break;
        }
        break;
    case PL_SKILL_HAND_PLANT_KICK:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        frame = 2.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        m_DmgCollOffTime = 10;
        switch (level) {
        default:
            motion = DATA(361);
            seq = DATA(362);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(361);
            seq = DATA(363);
            break;
        case 3:
            motion = DATA(361);
            seq = DATA(364);
            break;
        }
        m_SkillNoHitTime = 28;
        break;
    case PL_SKILL_SOMERSAULT:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT_10, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(333);
            seq = DATA(334);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(333);
            seq = DATA(335);
            break;
        case 3:
            motion = DATA(333);
            seq = DATA(336);
            break;
        }
        break;
    case PL_SKILL_ROLLING_SOBAT:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            frame = 5.0f;
            motion = DATA(72);
            seq = DATA(73);
            break;
        case 0:
        case 1:
        case 2:
            frame = 5.0f;
            motion = DATA(72);
            seq = DATA(74);
            break;
        case 3:
            frame = 5.0f;
            motion = DATA(72);
            seq = DATA(75);
            break;
        }
        break;
    case PL_SKILL_SPINNING_SOBAT:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_15, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        frame = 2.0f;
        setAttack2(m_AttackDamage[1], BLOW_HIGH_15, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(329);
            seq = DATA(330);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(329);
            seq = DATA(331);
            break;
        case 3:
            motion = DATA(329);
            seq = DATA(332);
            break;
        }
        break;
    case PL_SKILL_EXPERT_SOBAT:
        frame = 3.0f;
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            setAttack1(m_AttackDamage[0], BLOW_HIGH_15, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
            setAttack2(m_AttackDamage[1], BLOW_HIGH_15, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        } else {
            setAttack1(m_AttackDamage[0], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
            setAttack2(m_AttackDamage[1], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        }
        switch (level) {
        default:
            motion = DATA(353);
            seq = DATA(354);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(353);
            seq = DATA(355);
            break;
        case 3:
            motion = DATA(353);
            seq = DATA(356);
            break;
        }
        break;
    case PL_SKILL_REVERSE_HELL_KICK:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        frame = 2.0f;
        setAttack2(m_AttackDamage[1], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(395);
            seq = DATA(396);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(395);
            seq = DATA(397);
            break;
        case 3:
            motion = DATA(395);
            seq = DATA(398);
            break;
        }
        break;
    case PL_SKILL_FLYING_KNEE:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT_10_2, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        frame = 3.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT_10_2, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(369);
            seq = DATA(370);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(369);
            seq = DATA(371);
            break;
        case 3:
            motion = DATA(369);
            seq = DATA(372);
            break;
        }
        break;
    case PL_SKILL_DASHING_SOBAT:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(357);
            seq = DATA(358);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(357);
            seq = DATA(359);
            break;
        case 3:
            motion = DATA(357);
            seq = DATA(360);
            break;
        }
        break;
    case PL_SKILL_BARREL_ROLL_KICK:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK_STRONG2, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK_STRONG2, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(349);
            seq = DATA(350);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(349);
            seq = DATA(351);
            break;
        case 3:
            motion = DATA(349);
            seq = DATA(352);
            break;
        }
        break;
    case PL_SKILL_HAYMAKER_1:
        setAttack1(m_AttackDamage[0], BLOW_HIGH, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(41);
            seq = DATA(42);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(41);
            seq = DATA(43);
            break;
        case 3:
            motion = DATA(41);
            seq = DATA(44);
            break;
        }
        break;
    case PL_SKILL_HAYMAKER_2:
        setAttack1(m_AttackDamage[0], BLOW_HIGH, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(41);
            seq = DATA(42);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(41);
            seq = DATA(43);
            break;
        case 3:
            motion = DATA(41);
            seq = DATA(44);
            break;
        }
        break;
    case PL_SKILL_HAYMAKER_OF_GOD:
        setAttack1(m_AttackDamage[0], BLOW_HIGH, DAMAGE_NO_BLOW_FAR, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH, DAMAGE_NO_BLOW_FAR, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(41);
            seq = DATA(601);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(41);
            seq = DATA(601);
            break;
        case 3:
            motion = DATA(41);
            seq = DATA(602);
            break;
        }
        break;
    case PL_SKILL_FOREARM_SMASH_1:
    case PL_SKILL_FOREARM_SMASH_2:
        setAttack1(m_AttackDamage[0], BLOW_HIGH, DAMAGE_NO_BLOW_BACK_STRONG1, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(m_AttackDamage[1], BLOW_HIGH, DAMAGE_NO_BLOW_BACK_STRONG1, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        switch (level) {
        default:
            motion = DATA(377);
            seq = DATA(378);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(377);
            seq = DATA(379);
            break;
        case 3:
            motion = DATA(377);
            seq = DATA(380);
            break;
        }
        break;
    case PL_SKILL_PALM_SMASH:
        setAttack1(m_AttackDamage[0], BLOW_HIGH, DAMAGE_NO_BLOW_FAR, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(m_AttackDamage[1], BLOW_HIGH, DAMAGE_NO_BLOW_FAR, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        switch (level) {
        default:
            motion = DATA(381);
            seq = DATA(382);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(381);
            seq = DATA(383);
            break;
        case 3:
            motion = DATA(381);
            seq = DATA(384);
            break;
        }
        break;
    case PL_SKILL_INVINCIBLE_FIST:
        setAttack1(m_AttackDamage[0], BLOW_HIGH, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        setAttack2(m_AttackDamage[1], BLOW_HIGH, DAMAGE_NO_BLOW_FAR_GOD, SE_BLK_CORE, SE_NO_HIT_HEAVY);
        switch (level) {
        default:
            motion = DATA(435);
            seq = DATA(436);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(435);
            seq = DATA(437);
            break;
        case 3:
            motion = DATA(435);
            seq = DATA(438);
            break;
        }
        break;
    case PL_SKILL_ELBOW_VORTEX:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(373);
            seq = DATA(374);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(373);
            seq = DATA(375);
            break;
        case 3:
            motion = DATA(373);
            seq = DATA(376);
            break;
        }
        break;
    case PL_SKILL_DOUBLE_SPIN_KICK:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        frame = 7.0f;
        setAttack2(m_AttackDamage[1], BLOW_HIGH, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(182);
            seq = DATA(183);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(182);
            seq = DATA(183);
            break;
        case 3:
            motion = DATA(182);
            seq = DATA(183);
            break;
        }
        break;
    case PL_SKILL_DOUBLE_SNAP_KICK:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(399);
            seq = DATA(400);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(399);
            seq = DATA(401);
            break;
        case 3:
            motion = DATA(399);
            seq = DATA(402);
            break;
        }
        break;
    case PL_SKILL_ONE_TWO_PUNCH:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT_10_2, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(345);
            seq = DATA(346);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(345);
            seq = DATA(347);
            break;
        case 3:
            setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT_10_2, DAMAGE_NO_LAUNCH, SE_BLK_CORE, SE_NO_HIT);
            motion = DATA(345);
            seq = DATA(348);
            break;
        }
        break;
    case PL_SKILL_SUGAR_GENE_COMBO:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(403);
            seq = DATA(404);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(403);
            seq = DATA(405);
            break;
        case 3:
            motion = DATA(403);
            seq = DATA(406);
            break;
        }
        break;
    case PL_SKILL_FLOATING_BUTTERFLY:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(407);
            seq = DATA(408);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(407);
            seq = DATA(409);
            break;
        case 3:
            motion = DATA(407);
            seq = DATA(410);
            break;
        }
        break;
    case PL_SKILL_STINGING_BEE:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(411);
            seq = DATA(412);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(411);
            seq = DATA(413);
            break;
        case 3:
            motion = DATA(411);
            seq = DATA(414);
            break;
        }
        break;
    case PL_SKILL_PUNCH_RUSH:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(415);
            seq = DATA(416);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(415);
            seq = DATA(417);
            break;
        case 3:
            motion = DATA(415);
            seq = DATA(418);
            break;
        }
        break;
    case PL_SKILL_CHIN_MUSIC:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(419);
            seq = DATA(420);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(419);
            seq = DATA(421);
            break;
        case 3:
            motion = DATA(419);
            seq = DATA(422);
            break;
        }
        break;
    case PL_SKILL_HIGH_KICK:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_KICK, DAMAGE_NO_BLOW_BACK_WEAK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_KICK, DAMAGE_NO_BLOW_BACK_WEAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(201);
            seq = DATA(202);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(201);
            seq = DATA(203);
            break;
        case 3:
            motion = DATA(201);
            seq = DATA(204);
            break;
        }
        break;
    case PL_SKILL_HIGH_CROSS_KICK:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_KICK, DAMAGE_NO_BLOW_BACK_WEAK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_KICK, DAMAGE_NO_BLOW_BACK_WEAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(365);
            seq = DATA(366);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(365);
            seq = DATA(367);
            break;
        case 3:
            motion = DATA(365);
            seq = DATA(368);
            break;
        }
        break;
    case PL_SKILL_KNEE_STRIKE:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(205);
            seq = DATA(206);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(205);
            seq = DATA(207);
            break;
        case 3:
            motion = DATA(205);
            seq = DATA(208);
            break;
        }
        break;
    case PL_SKILL_RIGHT_HIGH_KNEE:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        frame = 4.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(448);
            seq = DATA(449);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(448);
            seq = DATA(450);
            break;
        case 3:
            motion = DATA(448);
            seq = DATA(451);
            break;
        }
        break;
    case PL_SKILL_FLYING_TRIPLE:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_KICK, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_KICK, DAMAGE_NO_LAUNCH, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(264);
            seq = DATA(264);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(264);
            seq = DATA(266);
            break;
        case 3:
            motion = DATA(264);
            seq = DATA(267);
            break;
        }
        break;
    case PL_SKILL_TRIPLE_SIDE_KICK:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_KICK, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_KICK, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(260);
            seq = DATA(261);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(260);
            seq = DATA(262);
            break;
        case 3:
            motion = DATA(260);
            seq = DATA(263);
            break;
        }
        break;
    case PL_SKILL_HIGH_SNAP_KICK:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_KICK, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_KICK, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(256);
            seq = DATA(257);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(256);
            seq = DATA(258);
            break;
        case 3:
            motion = DATA(256);
            seq = DATA(259);
            break;
        }
        break;
    case PL_SKILL_STEP_BACK_KICK:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_KICK, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_KICK, DAMAGE_NO_BLOW_BACK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(272);
            seq = DATA(273);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(272);
            seq = DATA(274);
            break;
        case 3:
            motion = DATA(272);
            seq = DATA(275);
            break;
        }
        m_MutekiTime = 5.0f;
        break;
    case PL_SKILL_FIST_OF_JUSTICE:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        blend = 5.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(287);
            seq = DATA(288);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(287);
            seq = DATA(289);
            break;
        case 3:
            motion = DATA(287);
            seq = DATA(290);
            break;
        }
        break;
    case PL_SKILL_FIST_OF_GOD:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_BLOW_BACK_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        blend = 5.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_BLOW_BACK_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(287);
            seq = DATA(291);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(287);
            seq = DATA(291);
            break;
        case 3:
            motion = DATA(287);
            seq = DATA(292);
            break;
        }
        break;
    case PL_SKILL_DRUNKEN_TWIST:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(452);
            seq = DATA(453);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(452);
            seq = DATA(454);
            break;
        case 3:
            motion = DATA(452);
            seq = DATA(455);
            break;
        }
        m_SkillNoHitTime = 23;
        break;
    case PL_SKILL_DRUNKEN_FIST_1:
    case PL_SKILL_DRUNKEN_FIST_2:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(456);
            seq = DATA(457);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(456);
            seq = DATA(458);
            break;
        case 3:
            motion = DATA(456);
            seq = DATA(459);
            break;
        }
        break;
    case PL_SKILL_SIDE_SWIPE:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(476);
            seq = DATA(477);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(476);
            seq = DATA(478);
            break;
        case 3:
            motion = DATA(476);
            seq = DATA(479);
            break;
        }
        break;
    case PL_SKILL_CHIN_ROCKER:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_LIGHT, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(480);
            seq = DATA(481);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(480);
            seq = DATA(482);
            break;
        case 3:
            motion = DATA(480);
            seq = DATA(483);
            break;
        }
        m_SkillNoHitTime = 14;
        break;
    case PL_SKILL_ROCKET_UPPERCUT:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(484);
            seq = DATA(485);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(484);
            seq = DATA(486);
            break;
        case 3:
            motion = DATA(484);
            seq = DATA(487);
            break;
        }
        break;
    case PL_SKILL_DRUNKEN_SWEEP:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_LOW, DAMAGE_NO_SIDE2, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_LOW, DAMAGE_NO_SIDE2, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(460);
            seq = DATA(461);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(460);
            seq = DATA(462);
            break;
        case 3:
            motion = DATA(460);
            seq = DATA(463);
            break;
        }
        m_SkillNoHitTime = 55;
        break;
    case PL_SKILL_TOE_TOUCH_KICK:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_15, DAMAGE_NO_BLOW_BACK_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(464);
            seq = DATA(465);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(464);
            seq = DATA(466);
            break;
        case 3:
            motion = DATA(464);
            seq = DATA(467);
            break;
        }
        break;
    case PL_SKILL_DRUNKEN_FALL:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_BLOW_BACK_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_BLOW_BACK_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(468);
            seq = DATA(469);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(468);
            seq = DATA(470);
            break;
        case 3:
            motion = DATA(468);
            seq = DATA(471);
            break;
        }
        m_SkillNoHitTime = 50;
        break;
    case PL_SKILL_HEEL_DROP:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_LOW, DAMAGE_NO_SLAM, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_LOW, DAMAGE_NO_SLAM, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(472);
            seq = DATA(473);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(472);
            seq = DATA(474);
            break;
        case 3:
            motion = DATA(472);
            seq = DATA(475);
            break;
        }
        break;
    case PL_SKILL_OVERHEAD_BLOW:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(488);
            seq = DATA(489);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(488);
            seq = DATA(490);
            break;
        case 3:
            motion = DATA(488);
            seq = DATA(491);
            break;
        }
        break;
    case PL_SKILL_STOMPING_FIST:
        setAttack1(m_AttackDamage[0], BLOW_HIGH_MIDDLE, DAMAGE_NO_SLAM, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_HIGH_MIDDLE, DAMAGE_NO_SLAM, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(492);
            seq = DATA(493);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(492);
            seq = DATA(494);
            break;
        case 3:
            motion = DATA(492);
            seq = DATA(495);
            break;
        }
        break;
    case PL_SKILL_RIGHT_TWISTER:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(496);
            seq = DATA(497);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(496);
            seq = DATA(498);
            break;
        case 3:
            motion = DATA(496);
            seq = DATA(499);
            break;
        }
        m_SkillNoHitTime = 11;
        break;
    case PL_SKILL_LEFT_TWISTER:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY_NO_DODGE, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(500);
            seq = DATA(501);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(500);
            seq = DATA(502);
            break;
        case 3:
            motion = DATA(500);
            seq = DATA(503);
            break;
        }
        m_SkillNoHitTime = 16;
        break;
    case PL_SKILL_HALF_MOON_KICK:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_LOW, DAMAGE_NO_SIDE_HEAVY1, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH_BIG, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(504);
            seq = DATA(505);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(504);
            seq = DATA(506);
            break;
        case 3:
            motion = DATA(504);
            seq = DATA(507);
            break;
        }
        m_SkillNoHitTime = 28;
        break;
    case PL_SKILL_GUARD_BREAKER_1:
    case PL_SKILL_GUARD_BREAKER_2:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        frame = 4.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(591);
            seq = DATA(592);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(591);
            seq = DATA(593);
            break;
        case 3:
            motion = DATA(591);
            seq = DATA(594);
            break;
        }
        break;
    case PL_SKILL_GOD_BREAKER:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        frame = 4.0f;
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_GUARD_BREAK, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(591);
            seq = DATA(607);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(591);
            seq = DATA(607);
            break;
        case 3:
            motion = DATA(591);
            seq = DATA(608);
            break;
        }
        break;
    case PL_SKILL_CHARGED_PUNCH_1:
    case PL_SKILL_CHARGED_PUNCH_2:
    case PL_SKILL_CHARGED_PUNCH_3:
    case PL_SKILL_CHARGED_PUNCH_4:
    case PL_SKILL_GOD_CHARGED_PUNCH:
        setAttack1(m_AttackDamage[0], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH, SE_BLK_CORE, SE_NO_HIT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT_UPRIGHT, DAMAGE_NO_LAUNCH, SE_BLK_CORE, SE_NO_HIT);
        switch (level) {
        default:
            motion = DATA(45);
            seq = DATA(46);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(45);
            seq = DATA(47);
            break;
        case 3:
            motion = DATA(45);
            seq = DATA(48);
            break;
        }
        break;
    case PL_SKILL_GRANNY_SMACKER:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_HEAVY_BREAK1, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY_BREAK1, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(544);
            seq = DATA(545);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(544);
            seq = DATA(546);
            break;
        case 3:
            motion = DATA(544);
            seq = DATA(547);
            break;
        }
        break;
    case PL_SKILL_YES_MAN_KABLAAM:
        setAttack1(m_AttackDamage[0], BLOW_FRONT, DAMAGE_NO_HEAVY_BREAK2, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        setAttack2(m_AttackDamage[1], BLOW_FRONT, DAMAGE_NO_HEAVY_BREAK2, SE_BLK_CORE, SE_NO_HIT_LIGHT);
        switch (level) {
        default:
            motion = DATA(548);
            seq = DATA(549);
            break;
        case 0:
        case 1:
        case 2:
            motion = DATA(548);
            seq = DATA(550);
            break;
        case 3:
            motion = DATA(548);
            seq = DATA(551);
            break;
        }
        break;
    }
    if (motion && seq) {
        if (isSubScreen) {
            blend = 0.0f;
        }
        SetMotion(this, motion, seq, blend, frame, 0x40, 0);
    }
}

void pl00::addDodge() {
    if (m_DodgeTime == 0) {
        m_DodgeCnt = 0;
    }
    m_DodgeTime = 45;
    m_DodgeCnt++;
    if (m_DodgeCnt == 5) {
        Snd.SeCall(SE_BLK_CORE, 54, *this, 0, 0, 0, 0);
        CoreSave.addGameLevelPoint(100);
    }
    f32 gage = 1.5f;
    if (m_DodgeCnt > 1) {
        gage = 0.5f;
    }
    if (CoreSave.getGameLevel() == GAME_LEVEL_MAX) {
        gage *= 0.5f;
    }
    g_HeatSys.AddHeatGage(gage, 0);
    if (m_DodgeCnt % 3 == 1) {
        Snd.SeCall(SE_BLK_CORE, 238, *this, 0, 0, 0, 0);
    }
    CoreSave.addGameLevelPoint(50);
}

void pl00::setGodHandEffect() {
    if (m_PlFlag & PLFLAG_HEAT_END) {
        m_PlFlag &= ~PLFLAG_HEAT_END;
        switch (CoreSave.getCostumeNo()) {
        default:
        case COSTUME_ORIGINAL:
        case COSTUME_DEVIL_HAND:
        case COSTUME_KARATE:
        case COSTUME_CARNIVAL:
            SetEffect(eEffDataType_Core, eEffId_19, this, 0, -1, EFF_OWNER_SAME);
            break;
        case COSTUME_ORIGINAL_END:
        case COSTUME_DEVIL_HAND_END:
        case COSTUME_KARATE_END:
        case COSTUME_CARNIVAL_END:
            SetEffect(eEffDataType_Core, eEffId_75, this, 0, -1, EFF_OWNER_SAME);
            break;
        }
    }
    m_IsAttackHit = 0;
}

void pl00::endGodHandEffect() {
    if (!(m_PlFlag & PLFLAG_HEAT)) {
        m_PlFlag |= PLFLAG_HEAT_END;
        switch (CoreSave.getCostumeNo()) {
        default:
        case COSTUME_ORIGINAL:
        case COSTUME_DEVIL_HAND:
        case COSTUME_KARATE:
        case COSTUME_CARNIVAL:
            SetEffect(eEffDataType_Core, eEffId_2E, this, 0, -1, EFF_OWNER_SAME);
            break;
        case COSTUME_ORIGINAL_END:
        case COSTUME_DEVIL_HAND_END:
        case COSTUME_KARATE_END:
        case COSTUME_CARNIVAL_END:
            SetEffect(eEffDataType_Core, eEffId_74, this, 0, -1, EFF_OWNER_SAME);
            break;
        }
    }
    Snd.m_SuspendFlag2 &= ~cSnd::SUSPEND_START;
    Snd.m_SuspendFlag &= ~cSnd::SUSPEND_START;
}

/* Chooses one of six sizes with L1 and R1. GUESS: nothing calls this function, all that is left of it in the game are its texts, not what the sizes are for */
void pl00::selectSize() {
    static int param[4] = {0, 0, 0, 0}; /* the first is the size. GUESS: that these 16 bytes, the last of the file's variables, belong here */

    if (Sys.m_Pad[0].m_Push & PAD_L1) {
        param[0]--;
    }
    if (Sys.m_Pad[0].m_Push & PAD_R1) {
        param[0]++;
    }
    DebugPrintf(0, param[0], 0, "%s", ">");
    DebugPrintf(1, 0, 0, "%d:%s", 0, "Small");
    DebugPrintf(1, 1, 0, "%d:%s", 1, "Middle");
    DebugPrintf(1, 2, 0, "%d:%s", 2, "Big");
    DebugPrintf(1, 3, 0, "%d:%s", 3, "Under Small");
    DebugPrintf(1, 4, 0, "%d:%s", 4, "Under Middle");
    DebugPrintf(1, 5, 0, "%d:%s", 5, "Under Big");
    DebugPrintf(1, 6, 0, "Change <-L1 - R1->");
}

void pl00::setCatched(cEm00 *pEm, int no) {
    switch (no) {
    case 0:
        setRno(this, R0_DAMAGE, R1_CATCHED00, 0, 0);
        break;
    case 1:
        setRno(this, R0_DAMAGE, R1_CATCHED01, 0, 0);
        break;
    case 2:
        setRno(this, R0_DAMAGE, R1_CATCHED02, 0, 0);
        break;
    case 3:
        setRno(this, R0_DAMAGE, R1_CATCHED03, 0, 0);
        break;
    case 4:
        setRno(this, R0_DAMAGE, R1_CATCHED04, 0, 0);
        break;
    case 5:
        setRno(this, R0_DAMAGE, R1_CATCHED05, 0, 0);
        break;
    case 6:
        setRno(this, R0_DAMAGE, R1_CATCHED06, 0, 0);
        break;
    case 7:
        setRno(this, R0_DAMAGE, R1_CATCHED07, 0, 0);
        break;
    case 8:
        setRno(this, R0_DAMAGE, R1_CATCHED08, 0, 0);
        break;
    case 12:
        setRno(this, R0_DAMAGE, R1_CATCHED12, 0, 0);
        break;
    case 13:
        setRno(this, R0_DAMAGE, R1_CATCHED13, 0, 0);
        break;
    case 14:
        setRno(this, R0_DAMAGE, R1_CATCHED14, 0, 0);
        break;
    case 15:
        setRno(this, R0_DAMAGE, R1_CATCHED15, 0, 0);
        break;
    case 16:
        setRno(this, R0_DAMAGE, R1_CATCHED16, 0, 0);
        break;
    case 17:
        setRno(this, R0_DAMAGE, R1_CATCHED17, 0, 0);
        break;
    case 18:
        setRno(this, R0_DAMAGE, R1_CATCHED18, 0, 0);
        break;
    case 19:
        setRno(this, R0_DAMAGE, R1_CATCHED19, 0, 0);
        break;
    case 20:
        setRno(this, R0_DAMAGE, R1_CATCHED20, 0, 0);
        break;
    case 9:
        setRno(this, R0_DAMAGE, R1_CATCHED09, 0, 0);
        break;
    case 10:
        setRno(this, R0_DAMAGE, R1_CATCHED10, 0, 0);
        break;
    case 11:
        setRno(this, R0_DAMAGE, R1_CATCHED11, 0, 0);
        break;
    case 21:
        setRno(this, R0_DAMAGE, R1_CATCHED21, 0, 0);
        break;
    case 22:
        setRno(this, R0_DAMAGE, R1_CATCHED22, 0, 0);
        break;
    case 23:
        setRno(this, R0_DAMAGE, R1_CATCHED23, 0, 0);
        break;
    case 24:
        setRno(this, R0_DAMAGE, R1_CATCHED24, 0, 0);
        break;
    case 25:
        setRno(this, R0_DAMAGE, R1_CATCHED25, 0, 0);
        break;
    case 26:
        setRno(this, R0_DAMAGE, R1_CATCHED26, 0, 0);
        break;
    case 27:
        setRno(this, R0_DAMAGE, R1_CATCHED27, 0, 0);
        break;
    case 28:
        setRno(this, R0_MOVE, R1_MASH_BLOW, 0, 0);
        break;
    case 29:
        setRno(this, R0_MOVE, R1_CATCHED29, 0, 0);
        break;
    case 30:
        setRno(this, R0_MOVE, R1_CATCHED30, 0, 0);
        break;
    case 31:
        setRno(this, R0_MOVE, R1_CATCHED31, 0, 0);
        break;
    case 32:
        setRno(this, R0_MOVE, R1_CATCHED32, 0, 0);
        break;
    case 33:
        setRno(this, R0_MOVE, R1_CATCHED33, 0, 0);
        break;
    case 34:
        setRno(this, R0_MOVE, R1_CATCHED34, 0, 0);
        break;
    case 35:
        setRno(this, R0_MOVE, R1_CATCHED35, 0, 0);
        break;
    case 36:
        setRno(this, R0_MOVE, R1_CATCHED36, 0, 0);
        break;
    case 37:
        setRno(this, R0_MOVE, R1_CATCHED37, 0, 0);
        break;
    case 38:
        setRno(this, R0_MOVE, R1_CATCHED38, 0, 0);
        break;
    case 39:
        setRno(this, R0_MOVE, R1_CATCHED39, 0, 0);
        break;
    case 40:
        setRno(this, R0_DAMAGE, R1_CATCHED40, 0, 0);
        break;
    case 41:
        setRno(this, R0_DAMAGE, R1_CATCHED41, 0, 0);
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
    m_pCatchEm = pEm;
}

void pl00::setCatchPos(cEm00 *pEm, const cVec &ofs, int mode, f32 angY) {
    if (pEm) {
        switch (mode) {
        default:
        case 0:
            m_Rot.y += Turn_dest(*m_pPos, m_Rot.y, *pEm->m_pPos, PI);
            m_Rot.y = Adjust_theta(m_Rot.y);
            pEm->m_Rot.y = m_Rot.y + PI;
            pEm->m_Rot.y = Adjust_theta(pEm->m_Rot.y);
            m_Rot.y += angY;
            m_Rot.y = Adjust_theta(m_Rot.y);
            break;
        case 1:
            pEm->m_Rot.y = m_Rot.y + PI;
            pEm->m_Rot.y = Adjust_theta(pEm->m_Rot.y);
            break;
        }
        cMatrix mtx;
        cVec pos;
        MtxInitRotY(mtx, pEm->m_Rot.y);
        pos.x = ofs.x * pEm->m_Scale.x;
        pos.y = 0.0f;
        pos.z = ofs.z * pEm->m_Scale.z;
        pos = mtx * pos;
        pos += *pEm->m_pPos;
        m_pPos->x = pos.x;
        m_pPos->z = pos.z;
        pEm->m_FramePosDiff.x = 0.0f;
        pEm->m_FramePosDiff.y = 0.0f;
        pEm->m_FramePosDiff.z = 0.0f;
        m_FramePosDiff.x = 0.0f;
        m_FramePosDiff.y = 0.0f;
        m_FramePosDiff.z = 0.0f;
    }
}

void pl00::setOmBF() {
    g_DataManager.setData(OBJ_ID_OMBF, (void *)DATA(196));
    cGameObj *pObj = (cGameObj *)CreateObj(OBJ_ID_OMBF, OBJ_ID_NONE);
    if (pObj) {
        cVec ofs;
        ofs.set(0.0f, 3.0f, -0.3f);
        pObj->Initialize();
        *pObj->m_pPos = m_Mtx * ofs;
        pObj->m_Rot = m_Rot;
        pObj->m_Rot.z = pObj->m_Rot.x = RAD(-10.0f);
    }
}

int pl00::checkKickBomb() {
    cVec pos;
    cMatrix inv;
    if (m_pThrowObj) {
        return 0;
    }
    MtxInverse(inv, m_Mtx);
    cObjBase **pEnd = objbaseArray.end();
    for (cObjBase **p = objbaseArray.begin(); p != pEnd;) {
        cObjBase **pNow = p++;
        cOm60 *pBomb = (cOm60 *)*pNow;
        if (pBomb->m_ModelFlag & MODEL_SUSPEND) {
            continue;
        }
        if (pBomb->m_ModelFlag & MODEL_RELEASED) {
            continue;
        }
        if (!isIdInRange(pBomb->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        if (!pBomb->isId(OBJ_ID_OM64)) {
            continue;
        }
        if (pBomb->ckParent()) {
            continue;
        }
        pos = inv * *pBomb->m_pPos;
        if (pos.x < -0.5f) {
            continue;
        }
        if (pos.x > 0.5f) {
            continue;
        }
        if (pos.z < -0.5f) {
            continue;
        }
        if (pos.z > 2.0f) {
            continue;
        }
        if (pos.y < -0.5f) {
            continue;
        }
        if (pos.y > 1.5f) {
            continue;
        }
        SetActionKickBomb();
        return 1;
    }
    return 0;
}

/* FAKE: pBomb is set twice to the same object; set once, the compiler keeps one pointer where the game has two */
void pl00::kickBomb() {
    cVec pos;
    cVec speed;
    cObjBase **pEnd = objbaseArray.end();
    for (cObjBase **p = objbaseArray.begin(); p != pEnd;) {
        cObjBase **pNow = p++;
        cObj *pObj = (cObj *)*pNow;
        if (pObj->m_ModelFlag & MODEL_SUSPEND) {
            continue;
        }
        if (pObj->m_ModelFlag & MODEL_RELEASED) {
            continue;
        }
        if (!isIdInRange(pObj->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        if (!pObj->isId(OBJ_ID_OM64)) {
            continue;
        }
        cOm60 *pBomb = (cOm60 *)pObj;
        if (pBomb->ckParent()) {
            continue;
        }
        cMatrix inv;
        MtxInverse(inv, m_Mtx);
        pos = inv * *pBomb->m_pPos;
        if (pos.x < -0.8f) {
            continue;
        }
        if (pos.x > 0.8f) {
            continue;
        }
        if (pos.z < -0.8f) {
            continue;
        }
        if (pos.z > 2.5f) {
            continue;
        }
        if (pos.y < -0.7f) {
            continue;
        }
        if (pos.y > 2.0f) {
            continue;
        }
        speed.x = 0.0f;
        speed.y = 0.3f;
        speed.z = 0.3f;
        capVu0ApplyMatrixXYZ(speed, m_Mtx, speed);
        pBomb = (cOm60 *)pObj;
        pBomb->setThrow(speed, 0.0f);
        Snd.SeCall(SE_BLK_CORE, 281, *this, 0, 0, 0, 0);
    }
}

void pl00::checkClearFire() {
    if (m_pThrowObj) {
        return;
    }
    for (u32 i = 0; i < cEmManage::OMBB_NUM; i++) {
        cOmbb *pFire = (cOmbb *)g_EmManage.GetOmbb(i);
        if (!pFire) {
            continue;
        }
        if (!pFire->isFire()) {
            continue;
        }
        cVec pos;
        cMatrix inv;
        MtxInverse(inv, m_Mtx);
        pos = inv * pFire->getPartsPos();
        if (pos.x < -1.0f) {
            continue;
        }
        if (pos.x > 1.0f) {
            continue;
        }
        if (pos.z < -0.8f) {
            continue;
        }
        if (pos.z > 3.0f) {
            continue;
        }
        if (pos.y < -0.5f) {
            continue;
        }
        if (pos.y > 0.5f) {
            continue;
        }
        SetActionClearFire();
        return;
    }
}

const cVec &pl00::getFirePos() {
    cVec pos;
    for (u32 i = 0; i < cEmManage::OMBB_NUM; i++) {
        cOmbb *pFire = (cOmbb *)g_EmManage.GetOmbb(i);
        if (!pFire) {
            continue;
        }
        if (!pFire->isFire()) {
            continue;
        }
        pos = pFire->getPartsPos();
        if (capVu0MagnitudeSqXZ(pos, *m_pPos) > 12.25f) {
            continue;
        }
        return pFire->getPartsPos();
    }
    return *m_pPos;
}

void pl00::clearFire() {
    for (u32 i = 0; i < cEmManage::OMBB_NUM; i++) {
        cOmbb *pFire = (cOmbb *)g_EmManage.GetOmbb(i);
        if (!pFire) {
            continue;
        }
        if (!pFire->isFire()) {
            continue;
        }
        cVec pos;
        cMatrix inv;
        MtxInverse(inv, m_Mtx);
        pos = inv * pFire->getPartsPos();
        if (pos.x < -32.0f) {
            continue;
        }
        if (pos.x > 3.0f) {
            continue;
        }
        if (pos.z < -3.0f) {
            continue;
        }
        if (pos.z > 3.0f) {
            continue;
        }
        if (pos.y < -0.5f) {
            continue;
        }
        if (pos.y > 0.5f) {
            continue;
        }
        pFire->clearFire();
        return;
    }
}

cVec pl00::getFuturePos(f32 rate) {
    cVec pos;
    pos = *m_pPos - m_PosOld2;
    pos *= rate;
    pos += *m_pPos;
    return pos;
}

cOmWeapon *pl00::searchWeapon() {
    cVec center;
    cObjBase **p = objbaseArray.begin();
    cObjBase **pEnd = objbaseArray.end();
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    center *= m_Mtx;
    while (p != pEnd) {
        cObjBase **pNow = p++;
        cObj *pObj = (cObj *)*pNow;
        if (pObj->m_ModelFlag & MODEL_SUSPEND) {
            continue;
        }
        if (pObj->m_ModelFlag & MODEL_RELEASED) {
            continue;
        }
        if (!isIdInRange(pObj->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        switch (pObj->m_Id) {
        case OBJ_ID_OM61:
        case OBJ_ID_OM62:
        case OBJ_ID_OM63:
        case OBJ_ID_OM68:
        case OBJ_ID_OM6D:
        case OBJ_ID_OM75:
        case OBJ_ID_OM77:
        case OBJ_ID_OM78:
        case OBJ_ID_OM79:
        case OBJ_ID_OM7B:
        case OBJ_ID_OM80:
        case OBJ_ID_OM90:
        case OBJ_ID_OMA8:
        case OBJ_ID_OMA9:
        case OBJ_ID_OMAA:
        case OBJ_ID_OMAB:
        case OBJ_ID_OMAD:
        case OBJ_ID_OMAE:
        case OBJ_ID_OMAF:
        case OBJ_ID_OMB4:
        case OBJ_ID_OMB7: {
            cOmWeapon *pWeapon = (cOmWeapon *)*pNow;
            if (!pWeapon->ckGetEnable()) {
                continue;
            }
            if (capVu0MagnitudeSqXZ(center, *pWeapon->m_pPos) > 4.0f) {
                continue;
            }
            f32 height = pWeapon->m_pPos->y - m_pPos->y;
            if (pWeapon->isOnGround()) {
                height -= 1.0f;
            }
            if (height > 1.7f) {
                continue;
            }
            if (height < -0.5f) {
                continue;
            }
            if (pWeapon->isOnGround()) {
                f32 diff = Turn_dest(*m_pPos, m_Rot.y, *pWeapon->m_pPos, PI);
                diff = absF(diff);
                if (diff > PI / 6.0f) {
                    continue;
                }
            }
            cVec from;
            cVec to;
            from = *m_pPos;
            to = *pWeapon->m_pPos;
            from.y += 0.5f;
            to.y += 0.5f;
            if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::FLAG_SEE_THROUGH | AK_HIT_INFO::FLAG_OBJECT, 0, 0, 0, 0, 0, 0, true)) {
                continue;
            }
            return pWeapon;
        }
        }
    }
    return 0;
}

void pl00::takeWeapon() {
    if (!m_pWeapon) {
        m_pWeapon = searchWeapon();
    }
    if (m_pWeapon) {
        cVec pos;
        cVec rot;
        switch (m_pWeapon->m_Id) {
        default:
        case OBJ_ID_OM61:
        case OBJ_ID_OM62:
        case OBJ_ID_OMB7:
            pos.set(-0.2f, -0.03f, 0.3f);
            break;
        case OBJ_ID_OM68:
        case OBJ_ID_OM79:
            pos.set(-0.24f, -0.03f, 0.42f);
            break;
        case OBJ_ID_OMAF:
            pos.set(-0.13f, -0.03f, 0.15f);
            break;
        case OBJ_ID_OM75:
            pos.set(-0.25f, -0.03f, 0.45f);
            break;
        case OBJ_ID_OM77:
        case OBJ_ID_OM78:
            pos.set(-0.24f, -0.02f, 0.46f);
            break;
        case OBJ_ID_OMAD:
        case OBJ_ID_OMB4:
            pos.set(-0.31f, -0.05f, 0.6f);
            break;
        case OBJ_ID_OMA9:
            pos.set(-0.37f, -0.05f, 0.8f);
            break;
        case OBJ_ID_OMAA:
        case OBJ_ID_OMAB:
            pos.set(-0.38f, -0.03f, 0.83f);
            break;
        case OBJ_ID_OM6D:
        case OBJ_ID_OMAE:
            pos.set(-0.23f, -0.03f, 0.4f);
            break;
        case OBJ_ID_OM63:
            pos.set(-0.3f, -0.07f, 0.4f);
            break;
        case OBJ_ID_OMA8:
            pos.set(-0.37f, -0.04f, 0.81f);
            break;
        case OBJ_ID_OM7B:
        case OBJ_ID_OM90:
            pos.set(-0.11f, -0.05f, 0.04f);
            break;
        }
        switch (m_pWeapon->m_Id) {
        default:
            rot.x = 0.0f;
            rot.y = RAD(-20.0f);
            rot.z = 0.0f;
            break;
        case OBJ_ID_OM77:
        case OBJ_ID_OM78:
            rot.x = 0.0f;
            rot.y = RAD(20.0f);
            rot.z = PI;
            break;
        case OBJ_ID_OM7B:
        case OBJ_ID_OM90:
            rot.x = 0.3f;
            rot.y = PI;
            rot.z = 1.5f;
            break;
        }
        m_pWeapon->setParent(this, 10, pos, rot);
    }
}

void pl00::dropWeapon() {
    if (m_pWeapon) {
        m_pWeapon->setFall();
        m_pWeapon = 0;
    }
}

void pl00::DiscardWeapon() {
    if (m_pWeapon) {
        m_pWeapon->setDiscard();
        m_pWeapon = 0;
    }
}

void pl00::throwWeapon() {
    if (m_pWeapon) {
        cParts *pHand = getParts(MAN_HAND_R);
        if (pHand) {
            cVec speed;
            cVec pos;
            pos = *pHand->m_pPos;
            if (m_pTarget) {
                cVec to;
                if (!isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                    const cVec *lock = m_pTarget->getLockOnPos();
                    to.x = lock->x;
                    to.y = lock->y;
                    to.z = lock->z;
                    to.y += 1.0f;
                } else {
                    cParts *pBody = m_pTarget->getParts(0);
                    if (pBody) {
                        to = *pBody->m_pPos;
                        to.y += 0.5f;
                    } else {
                        const cVec *lock = m_pTarget->getLockOnPos();
                        to.x = lock->x;
                        to.y = lock->y;
                        to.z = lock->z;
                        to.y += 1.6f;
                    }
                }
                speed = to - pos;
                speed = speed.normalize();
                speed *= 0.7f;
            } else {
                speed.x = 0.0f;
                speed.y = 0.01f;
                speed.z = 0.7f;
                capVu0ApplyMatrixXYZ(speed, m_Mtx, speed);
            }
            if (m_pWeapon->m_Id == OBJ_ID_OMAF) {
                speed.x = 0.0f;
                speed.y = 0.3f;
                speed.z = 0.34f;
                capVu0ApplyMatrixXYZ(speed, m_Mtx, speed);
            }
            *m_pWeapon->m_pPos = pos;
            m_pWeapon->m_PosOld = pos;
            m_pWeapon->setThrowPL(speed);
            m_pWeapon = 0;
        }
    }
}

void pl00::throwWeapon(cOmWeapon *pWeapon) {
    if (pWeapon) {
        cParts *pBody = pWeapon->getParts(0);
        if (pBody) {
            cVec speed;
            cVec pos;
            pos = *pBody->m_pPos;
            if (m_pTarget) {
                cVec to;
                cParts *pParts = m_pTarget->getParts(0);
                if (pParts) {
                    to = *pParts->m_pPos;
                    to.y += 0.5f;
                } else {
                    const cVec *lock = m_pTarget->getLockOnPos();
                    to.x = lock->x;
                    to.y = lock->y;
                    to.z = lock->z;
                    to.y += 1.6f;
                }
                speed = to - pos;
                speed = speed.normalize();
                speed *= 0.7f;
            } else {
                speed.x = 0.0f;
                speed.y = 0.0f;
                speed.z = 0.7f;
                capVu0ApplyMatrixXYZ(speed, m_Mtx, speed);
            }
            *pWeapon->m_pPos = pos;
            pWeapon->m_PosOld = pos;
            pWeapon->setThrowPL(speed);
            Snd.SeCall(SE_BLK_CORE, 302, *this, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_CORE, SE_NO_SHOT, *this, 0, 0, 0, 0);
        }
    }
}

void pl00::damageWeapon(int damage) {
    if (m_pWeapon && m_pWeapon->SetDamage(damage)) {
        m_pWeapon->SetBreak();
        m_pWeapon = 0;
    }
}

cOmThrow *pl00::searchThrowObj() {
    cVec center;
    cObjBase **p = objbaseArray.begin();
    cObjBase **pEnd = objbaseArray.end();
    cOmThrow *pNear = 0;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.8f;
    center *= m_Mtx;
    f32 distMin = 2.25f;
    while (p != pEnd) {
        cObjBase **pNow = p++;
        cOmBase *pObj = (cOmBase *)*pNow;
        if (pObj->m_ModelFlag & MODEL_SUSPEND) {
            continue;
        }
        if (pObj->m_ModelFlag & MODEL_RELEASED) {
            continue;
        }
        if (!isIdInRange(pObj->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        if (!pObj->canCarry()) {
            continue;
        }
        if (m_Rno0 != R0_MOVE) {
            continue;
        }
        f32 dist = capVu0MagnitudeSqXZ(center, *((cOmBase *)*pNow)->m_pPos);
        if (dist > distMin) {
            continue;
        }
        f32 height = m_pPos->y - pObj->m_pPos->y;
        height = absF(height);
        if (height > 0.5f) {
            continue;
        }
        f32 diff = Turn_dest(*m_pPos, m_Rot.y, *pObj->m_pPos, PI);
        diff = absF(diff);
        if (diff > PI / 3.0f) {
            continue;
        }
        cVec from;
        cVec to;
        from = m_PosOld;
        to = *pObj->m_pPos;
        from.y += 0.5f;
        to.y += 0.5f;
        if (ChkLine(from, to, 0, 0, AK_HIT_INFO::KIND_ANY, AK_HIT_INFO::FLAG_OBJECT, 0, 0, 0, 0, 0, 0, true)) {
            continue;
        }
        pNear = (cOmThrow *)pObj;
        distMin = dist;
    }
    return pNear;
}

void pl00::takeThrowObj() {
    if (m_pNextThrowObj) {
        m_pThrowObj = m_pNextThrowObj;
    }
    if (!m_pThrowObj) {
        m_pThrowObj = searchThrowObj();
    }
    if (m_pThrowObj) {
        m_pThrowObj->SetParent(this);
    }
}

void pl00::throwObj() {
    if (m_pThrowObj) {
        cVec speed;
        cVec pos;
        pos = *m_pPos;
        pos.y += 1.6f;
        if (m_pTarget) {
            cVec to;
            if (!isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, OBJ_ID_OM)) {
                const cVec *lock = m_pTarget->getLockOnPos();
                to.x = lock->x;
                to.y = lock->y;
                to.z = lock->z;
                to.y += 1.0f;
            } else {
                cParts *pBody = m_pTarget->getParts(0);
                if (pBody) {
                    to = *pBody->m_pPos;
                    to.y += 0.5f;
                } else {
                    const cVec *lock = m_pTarget->getLockOnPos();
                    to.x = lock->x;
                    to.y = lock->y;
                    to.z = lock->z;
                    to.y += 1.6f;
                }
            }
            speed = to - pos;
            speed = speed.normalize();
            speed *= 0.7f;
        } else {
            speed.set(0.0f, 0.01f, 0.7f);
            capVu0ApplyMatrixXYZ(speed, m_Mtx, speed);
        }
        m_pThrowObj->SetThrow(speed);
        *m_pThrowObj->m_pPos = pos;
        m_pThrowObj->m_PosOld = pos;
        m_pThrowObj = 0;
    }
}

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
        m_pThrowObj->SetDiscard();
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

bool pl00::isEventStartOk() {
    if (m_PlFlag & PLFLAG_EVENT_OK) {
        return true;
    }
    if (m_Rno0 != R0_MOVE) {
        return false;
    }
    switch (m_Rno1) {
    default:
        return false;
    case 0:
    case 1:
    case 2:
    case 3:
        return true;
    }
}

void pl00::moveDizzyEffect() {
    if (m_Rno0 == R0_DAMAGE && m_Rno1 == R1_DAMAGE_DIZZY) {
        if (!(m_PlFlag & PLFLAG_DIZZY)) {
            m_PlFlag |= PLFLAG_DIZZY;
            SetEffectParts(eEffDataType_Core, eEffId_4, this, 4, 0.0f, 0.0f, 0.0f, 1.0f, 4);
        }
    } else if (m_PlFlag & PLFLAG_DIZZY) {
        m_PlFlag &= ~PLFLAG_DIZZY;
        KillEffect(this, 4, eEspEraseMode_Both);
    }
}

void pl00::Trans_Extra() {
    KageDraw();
}

void pl00::setOmBE(int type, u32 no) {
    cOmbe *pObj = (cOmbe *)CreateObj(OBJ_ID_OMBE, OBJ_ID_NONE);
    if (pObj) {
        cMatrix mtx;
        cVec pos;
        cVec speed;
        speed.x = 0.0f;
        speed.y = 0.0f;
        switch (type) {
        default:
        case OMBE_TYPE_41:
            speed.z = 0.8f;
            MtxInitRotY(mtx, m_Rot.y);
            speed *= mtx;
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.0f;
            pos *= m_Mtx;
            break;
        case OMBE_TYPE_42:
            speed.z = 0.8f;
            MtxInitRotY(mtx, m_Rot.y);
            speed *= mtx;
            pos.x = 1.0f;
            pos.y = 1.3f;
            pos.z = 0.0f;
            pos *= m_Mtx;
            break;
        case OMBE_TYPE_43:
            speed.z = 0.8f;
            MtxInitRotY(mtx, m_Rot.y);
            speed *= mtx;
            pos.x = -1.0f;
            pos.y = 1.3f;
            pos.z = 0.0f;
            pos *= m_Mtx;
            break;
        case OMBE_TYPE_47: {
            speed.z = 1.5f;
            MtxInitRotY(mtx, m_Rot.y);
            speed *= mtx;
            pos.x = -1.0f;
            pos.y = 1.3f;
            pos.z = 0.0f;
            pos *= m_Mtx;
            cParts *pHand = getParts(MAN_HAND_R);
            if (pHand) {
                pos = *pHand->m_pPos;
            }
            break;
        }
        case OMBE_TYPE_44:
            speed.z = 1.5f;
            MtxInitRotY(mtx, m_Rot.y);
            speed *= mtx;
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.0f;
            pos *= m_Mtx;
            break;
        case OMBE_TYPE_45:
            switch (no) {
            default:
            case 0:
                speed.x = 0.0f;
                break;
            case 1:
                speed.x = 0.1f;
                break;
            case 2:
                speed.x = -0.1f;
                break;
            }
            speed.z = 1.5f;
            MtxInitRotY(mtx, m_Rot.y);
            speed *= mtx;
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.0f;
            pos *= m_Mtx;
            break;
        case OMBE_TYPE_46:
            speed.z = 1.5f;
            MtxInitRotY(mtx, m_Rot.y);
            speed *= mtx;
            pos.x = 0.0f;
            pos.y = 1.3f;
            pos.z = 0.0f;
            pos *= m_Mtx;
            break;
        }
        pObj->Initialize();
        *pObj->m_pPos = pos;
        pObj->m_PosOld = *pObj->m_pPos;
        pObj->m_Rot.set(0.0f, 0.0f, 0.0f);
        pObj->SetSpeed(this, speed, (OMBE_TYPE)type);
    }
}

int pl00::ckAtkActBtnEnable() {
    if (m_pThrowObj) {
        return 0;
    }
    if (m_Hp <= 0) {
        return 0;
    }
    if (isGodReelEnd()) {
        return 0;
    }
    if (g_EmManage.CkPlCatched()) {
        return 0;
    }
    if (m_PlFlag & PLFLAG_ACT_BTN) {
        return 1;
    }
    return 0;
}

void pl00::setJumpActBtn() {
    if (!m_pThrowObj) {
        SetActionJumpUp();
        SetActionJumpDown();
        m_PlFlag |= PLFLAG_ACT_BTN;
    }
}

int pl00::isComboEnd(int no) {
    switch (no) {
    default:
    case COMBO_SQUARE:
        if (g_HeatSys.m_HeatMode) {
            return 0;
        }
        if (m_ComboNo == COMBO_SQUARE && m_ComboCnt >= CoreSave.getComboMax(m_ComboNo)) {
            return 1;
        }
        return 0;
    case COMBO_TRIANGLE:
        if (m_ComboNo == COMBO_TRIANGLE && m_ComboCnt >= CoreSave.getComboMax(m_ComboNo)) {
            return 1;
        }
        return 0;
    case COMBO_CROSS:
        if (m_ComboNo == COMBO_CROSS && m_ComboCnt >= CoreSave.getComboMax(m_ComboNo)) {
            return 1;
        }
        return 0;
    case COMBO_BACK_SQUARE:
        if (m_ComboNo == COMBO_BACK_SQUARE && m_ComboCnt >= CoreSave.getComboMax(m_ComboNo)) {
            return 1;
        }
        return 0;
    case COMBO_BACK_TRIANGLE:
        if (m_ComboNo == COMBO_BACK_TRIANGLE && m_ComboCnt >= CoreSave.getComboMax(m_ComboNo)) {
            return 1;
        }
        return 0;
    case COMBO_BACK_CROSS:
        if (m_ComboNo == COMBO_BACK_CROSS && m_ComboCnt >= CoreSave.getComboMax(m_ComboNo)) {
            return 1;
        }
        return 0;
    }
}

void pl00::setEventWait() {
    setRno(this, R0_MOVE, R1_EVENT_WAIT, 0, 0);
}

int pl00::addDamage(int damage) {
    int hpOld = m_Hp;
    int damageOld = damage;
    f32 rate;
    switch (CoreSave.getGameLevel()) {
    default:
    case GAME_LEVEL_1:
        rate = 0.6f;
        break;
    case GAME_LEVEL_2:
        rate = 0.8f;
        break;
    case GAME_LEVEL_3:
    case GAME_LEVEL_4:
        rate = 1.0f;
        break;
    case GAME_LEVEL_MAX:
        rate = 1.2f;
        break;
    }
    if (CoreSave.getGameDifficulty() == DIFFICULTY_EASY && !(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM)) {
        rate *= 0.5f;
    } else {
        rate *= 0.75f;
    }
    if (!CoreSave.isHard() && Game.getContinueNum() >= 2) {
        if (Game.getContinueNum() >= 4) {
            rate *= 0.7f;
        } else if (Game.getContinueNum() >= 3) {
            rate *= 0.8f;
        } else {
            rate *= 0.9f;
        }
    }
    damage = (int)(damage * rate + 0.5f);
    if (damage > 32000) {
        damage = 32000;
    }
    if (damageOld > 0 && damage <= 0) {
        damage = 1;
    }
    m_Hp -= damage;
    if (m_Hp <= 0) {
        m_Hp = 0;
    }
    if (hpOld > 10 && m_Hp <= 0) {
        m_Hp = 1;
    }
    if (damage > 0) {
        f32 gage = damage * (1.0f / m_HpMax) * 10.0f;
        if (gage > 10.0f) {
            gage = 10.0f;
        }
        g_HeatSys.AddHeatGage(gage, 0);
    }
    return m_Hp;
}

void pl00::setVib(u32 no) {
    if (bitCkTop(Sys.m_Flag58c, cSys::NO58C_NO_VIB)) {
        return;
    }
    switch (no) {
    default:
    case VIB_SHORT:
        g_ps2.Pad_act_set(0x3FF0000, 0x40000 << Sys.m_FrameShift);
        break;
    case VIB_MIDDLE:
        g_ps2.Pad_act_set(0x3FF0000, 0x60000 << Sys.m_FrameShift);
        break;
    case VIB_LONG:
        g_ps2.Pad_act_set(0x3FF0000, 0xA0000 << Sys.m_FrameShift);
        break;
    case VIB_LONGEST:
        g_ps2.Pad_act_set(0x3FF0000, 0xE0000 << Sys.m_FrameShift);
        break;
    case VIB_WEAK:
        g_ps2.Pad_act_set(0x3280000, 0x20000 << Sys.m_FrameShift);
        break;
    }
}

void pl00::reset() {
    clearMotionCam(0, 0);
    clearActionButton();
    setRno(this, R0_MOVE, R1_WAIT, 0, 0);
    SetMotion(this, DATA(10), DATA(11), 0, 0.0f, 0, 0);
    moveMotion(this);
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    if (m_pPaper) {
        m_pPaper->calcParentPos();
        m_pPaper->calcParts();
    }
    m_PlFlag &= ~PLFLAG_HEAT;
    m_PlFlag |= PLFLAG_HEAT_END;
    g_HeatSys.SetHeatMode(0);
    m_pTarget = 0;
}

int pl00::isDizzy() {
    if (m_Rno0 == R0_DAMAGE && m_Rno1 == R1_DAMAGE_DIZZY) {
        return 1;
    }
    if (m_Rno0 == R0_DAMAGE && m_Rno1 == R1_DAMAGE_TURN) {
        return 1;
    }
    return 0;
}

bool pl00::isPl03() {
    bool ret = false;
    if (m_PlFlag & PLFLAG_PL03) {
        ret = true;
    }
    return ret;
}

void pl00::changePl03(int on) {
    pl03 *pPl = g_EmManage.m_pPl03;
    m_MutekiTime = 15.0f;
    SetEffectPos(eEffDataType_Em52, eEffId_0B, 0, *m_pPos, 1.0f, -1);
    Snd.SeCall(SE_BLK_ROOM, 209, *this, 0, 0, 0, 0);
    setVib(VIB_SHORT);
    switch (on) {
    default:
    case 0:
        m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
        if (m_pHair) {
            m_pHair->m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
        }
        m_PlFlag &= ~PLFLAG_PL03;
        reset();
        setRno(this, R0_MOVE, R1_CHANGE_PL03, 4, 0);
        SetMotion(this, DATA(446), DATA(447), 0, 0.0f, 0, 0);
        moveMotion(this);
        calcParts();
        m_IK.InverseKinematics(this);
        calcWorldParts();
        if (pPl) {
            pPl->change(0);
        }
        break;
    case 1:
        if (pPl) {
            m_PlFlag &= ~PLFLAG_PL03;
            clearMotionCam(0, 0);
            clearActionButton();
            m_ModelFlag |= MODEL_NO_CLIP_OUT;
            pPl->change(1);
            pPl->m_MutekiTime = 15.0f;
        }
        break;
    }
}

void pl00::setPowerUp() {
    m_PowerUpTime = 600;
    SetEffect(eEffDataType_Core, eEffId_4E, this, 0, 5, EFF_OWNER_SAME);
}

bool pl00::isPowerUp() {
    return m_PowerUpTime != 0;
}

int pl00::checkSceAt13() {
    if (Sys.m_RoomNo != 0x608) {
        return 0;
    }
    if (m_pWeapon) {
        return 0;
    }
    if (m_pThrowObj) {
        return 0;
    }
    if (g_SceAt.isHitAt13(*m_pPos, 0) == 1) {
        SetActionCreateWeapon();
        return 1;
    }
    return 0;
}

void pl00::setSuspend(bool suspend) {
    cPlBase::setSuspend(suspend);
    if (GetJacket()) {
        ((cGameObj *)GetJacket())->setSuspend(suspend);
    }
    if (m_pWeapon) {
        m_pWeapon->setSuspend(suspend);
    }
    if (m_pThrowObj) {
        m_pThrowObj->setSuspend(suspend);
    }
    if (m_pPaper) {
        m_pPaper->setSuspend(suspend);
    }
}

void pl00::setPaper() {
    if (!m_pPaper) {
        CoreSave.setPaper();
        m_pPaper = (cOmWeapon *)CreateObj(OBJ_ID_OM76, OBJ_ID_NONE);
        if (m_pPaper) {
            m_pPaper->Initialize();
            *m_pPaper->m_pPos = *m_pPos;
            m_pPaper->m_PosOld = *m_pPos;
            m_pPaper->m_Rot.set(0.0f, 0.0f, 0.0f);
            cVec pos;
            cVec rot;
            pos.set(0.0f, 0.047f, -0.14f);
            switch (CoreSave.getCostumeNo()) {
            case COSTUME_ORIGINAL:
            case COSTUME_ORIGINAL_END:
            case COSTUME_CARNIVAL:
            case COSTUME_CARNIVAL_END:
                break;
            case COSTUME_DEVIL_HAND:
            case COSTUME_DEVIL_HAND_END:
            case COSTUME_KARATE:
            case COSTUME_KARATE_END:
                pos.z = -0.155f;
                break;
            }
            rot.set(0.0f, 0.0f, 0.0f);
            m_pPaper->setParent(this, 2, pos, rot);
        }
    }
}

bool pl00::isThrow() {
    bool ret = false;
    if (m_PlFlag & PLFLAG_THROW) {
        ret = true;
    }
    return ret;
}

int pl00::isLow() {
    if (m_PlFlag & PLFLAG_LOW) {
        return 1;
    }
    cParts *pBody = getParts(0);
    if (pBody && pBody->m_pPos->y < m_pPos->y + 0.8f) {
        return 1;
    }
    return 0;
}

int pl00::checkFallDamage() {
    if (m_WorkTime > 0.0f) {
        return 0;
    }
    if (m_MutekiTime > 0.0f) {
        return 0;
    }
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_PL_NO_DAMAGE)) {
        return 0;
    }
    if (g_SceAt.isHitFall(*m_pPos, &m_FallPos) == 1) {
        m_WorkTime = 90.0f;
        if (Sys.m_Stage == 5) {
            SetEffect(eEffDataType_Core, eEffId_4B, this, 0, -1, EFF_OWNER_SAME);
        }
        if (m_Hp > 10) {
            m_Hp -= 25;
            if (m_Hp <= 0) {
                m_Hp = 1;
            }
        } else {
            m_Hp = 0;
        }
        setRno(this, R0_DAMAGE, R1_FALL, 0, 0);
        return 1;
    }
    return 0;
}

void pl00::endGodReelEffect() {
    if (m_pGodReelEm && !(m_PlFlag & PLFLAG_GOD_REEL)) {
        if (m_pGodReelEm->m_EmKind == OBJ_ID_EM6A) {
            KillEffect(eEffDataType_Core, eEffId_79, eEspEraseMode_Both);
        }
        KillEffect(eEffDataType_Core, eEffId_61, eEspEraseMode_Both);
        m_pGodReelEm = 0;
    }
}

void pl00::setGodReelEffect() {
    if (!m_pGodReelEm && m_pTarget) {
        m_pGodReelEm = m_pTarget;
        m_PlFlag |= PLFLAG_GOD_REEL;
        if (m_pGodReelEm->m_EmKind != OBJ_ID_EM6A) {
            SetEffect(eEffDataType_Core, eEffId_61, m_pGodReelEm, 0, 6, EFF_OWNER_SAME);
        } else {
            SetEffect(eEffDataType_Core, eEffId_79, m_pGodReelEm, 0, 6, EFF_OWNER_SAME);
            cEm00 *pEm = (cEm00 *)m_pGodReelEm;
            if (pEm->m_pEm6b) {
                SetEffect(eEffDataType_Core, eEffId_79, pEm->m_pEm6b, 0, 6, EFF_OWNER_SAME);
            }
            if (pEm->m_pEm6c) {
                SetEffect(eEffDataType_Core, eEffId_79, pEm->m_pEm6c, 0, 6, EFF_OWNER_SAME);
            }
            if (pEm->m_pEm6c2) {
                SetEffect(eEffDataType_Core, eEffId_79, pEm->m_pEm6c2, 0, 6, EFF_OWNER_SAME);
            }
        }
    }
}

void pl00::setJump(f32 angY) {
    m_ActionAngY = angY;
    setRno(this, R0_MOVE, R1_JUMP, 0, 0);
}

void pl00::setIgnition(const cVec &pos, f32 angY) {
    m_ActionPos = pos;
    m_ActionAngY = angY;
    setRno(this, R0_MOVE, R1_IGNITION, 0, 0);
}

void pl00::setPyramidIn() {
    setRno(this, R0_MOVE, R1_PYRAMID_IN, 0, 0);
}

void pl00::setFloorMove(const cVec &pos) {
    m_FloorMove = pos;
}

void pl00::lookCliff(const cVec &pos, f32 angY) {
    m_ActionPos = pos;
    m_ActionAngY = angY;
    setRno(this, R0_MOVE, R1_LOOK_CLIFF, 0, 0);
}

void pl00::setPos(const cVec &pos) {
    *m_pPos = pos;
    m_PosOld = pos;
    m_Mtx.m[3][0] = pos.x;
    m_Mtx.m[3][1] = pos.y;
    m_Mtx.m[3][2] = pos.z;
    if (m_pHair) {
        m_pHair->m_ObjFlag |= CLOTH_RESET;
    }
}

bool pl00::isThrowSubWeapon() {
    bool ret = false;
    if (m_PlFlag & PLFLAG_THROW_SUB_WEAPON) {
        ret = true;
    }
    return ret;
}

bool pl00::isNoGround() {
    if (m_PlFlag & PLFLAG_NO_GROUND) {
        return true;
    }
    return false;
}
