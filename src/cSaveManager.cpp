#include <new>
#include "cSaveManager.h"
#include "CasinoWork.h"
#include "cCockpit.h"
#include "cHeatSys.h"
#include "cMc.h"
#include "cScenario.h"
#include "cWorldTime.h"
#include "pl00.h"
#include "string.h"
#include "Sys.h"

static cSaveManager SaveManagerWork;
cSaveManager *g_SaveManager = &SaveManagerWork;

void cSaveManager::systemInit() {
    memset(&m_Core, 0, sizeof(m_Core));
    memset(&m_Room, 0, sizeof(m_Room));
    memset(&m_CheckPoint, 0, sizeof(m_CheckPoint));
}

void cSaveManager::stageClear() {
    CoreSave.stageInit();
    g_RoomSave.systemInit();
}

void cSaveManager::roomInit() {
    if (!bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3) && !(Sys.m_Flag584 & cSys::MASK584_BATTLE_GAME)) {
        setCheckPoint(false, 0, 0);
    }
}

void cSaveManager::continueGame() {
    s16 levelPoint = CoreSave.getGameLevelPoint();
    int gold = CoreSave.getGold();
    u16 continueNum = CoreSave.getContinueNum();
    int allContinueNum = CoreSave.getAllContinueNum();
    bool isUfo = bitCk(&CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_UFO_END);
    u32 godReel = CoreSave.m_pSave->m_GodReel;
    COMBO_SAVE combo[6];
    memcpy(combo, CoreSave.m_pSave->m_Combo, sizeof(combo));
    s8 skill[128];
    memcpy(skill, CoreSave.m_pSave->m_Skill, sizeof(skill));
    s16 killEmNum[5];
    memcpy(killEmNum, CoreSave.m_pSave->m_KillEmNum, sizeof(killEmNum));
    u16 allKillEmNum[5];
    memcpy(allKillEmNum, CoreSave.m_pSave->m_AllKillEmNum, sizeof(allKillEmNum));
    u8 reelCommand[10];
    memcpy(reelCommand, CoreSave.m_pSave->m_ReelCommand, sizeof(reelCommand));
    int soundOutMode = CoreSave.m_pSave->m_SoundOutMode;
    int vibration = CoreSave.m_pSave->m_Vibration;
    int language = CoreSave.m_pSave->m_Language;
    int option = CoreSave.m_pSave->m_Option;
    bool isPaper = ((pl00 *)Getplayer())->m_pPaper != 0;

    getCheckPoint(false);

    CoreSave.m_pSave->m_Paper = isPaper;
    CoreSave.setGameLevelPoint(levelPoint);
    CoreSave.setGold(gold);
    CoreSave.setVital(CoreSave.getVitalMax());
    CoreSave.setContinueNum(continueNum);
    CoreSave.m_pSave->m_AllContinueNum = allContinueNum;
    CoreSave.m_pSave->m_GodReel = godReel;
    bitSet(CoreSave.m_pSave->m_Flag, CORE_SAVE::BIT_UFO_END, isUfo);
    if (CoreSave.getGodItemNum() == 0) {
        CoreSave.addGodItem(1);
    }
    memcpy(CoreSave.m_pSave->m_Combo, combo, sizeof(combo));
    memcpy(CoreSave.m_pSave->m_Skill, skill, sizeof(skill));
    memcpy(CoreSave.m_pSave->m_KillEmNum, killEmNum, sizeof(killEmNum));
    memcpy(CoreSave.m_pSave->m_AllKillEmNum, allKillEmNum, sizeof(allKillEmNum));
    memcpy(CoreSave.m_pSave->m_ReelCommand, reelCommand, sizeof(reelCommand));
    CoreSave.m_pSave->m_SoundOutMode = soundOutMode;
    CoreSave.m_pSave->m_Vibration = vibration;
    CoreSave.m_pSave->m_Language = language;
    CoreSave.m_pSave->m_Option = option;
}

void cSaveManager::endExtraGame() {
    s16 levelPoint = CoreSave.getGameLevelPoint();
    int gold = CoreSave.getGold();
    f32 heatGage = g_HeatSys.m_HeatGage;
    u32 godItemNum = CoreSave.getGodItemNum();
    pl00 *pPl = (pl00 *)Getplayer();
    int hp = pPl->m_Hp;
    cVec pos(*pPl->m_pPos);
    cVec posOld(pPl->m_PosOld);
    cVec rot(pPl->m_Rot);
    bool isPaper;
    u32 flag[2];
    memcpy(flag, &CoreSave.m_pSave->m_Flag, sizeof(flag));
    u32 godReel = CoreSave.m_pSave->m_GodReel;
    int soundOutMode = CoreSave.m_pSave->m_SoundOutMode;
    int vibration = CoreSave.m_pSave->m_Vibration;
    int language = CoreSave.m_pSave->m_Language;
    int option = CoreSave.m_pSave->m_Option;
    isPaper = pPl->m_pPaper != 0;
    COMBO_SAVE combo[6];
    memcpy(combo, CoreSave.m_pSave->m_Combo, sizeof(combo));
    u8 reelCommand[10];
    memcpy(reelCommand, CoreSave.m_pSave->m_ReelCommand, sizeof(reelCommand));
    s8 skill[128];
    memcpy(skill, CoreSave.m_pSave->m_Skill, sizeof(skill));

    getCheckPoint(false);

    if (Sce()->m_IsKeepState) {
        CoreSave.setGameLevelPoint(levelPoint);
        CoreSave.setGold(gold);
        CoreSave.setVital(hp);
        g_HeatSys.SetHeatGage(heatGage);
        CoreSave.clearGodItem();
        for (u32 i = 0; i < godItemNum; i++) {
            CoreSave.addGodItem(1);
        }
    } else {
        Getplayer()->setHp(CoreSave.getVital());
    }
    memcpy(&CoreSave.m_pSave->m_Flag, flag, sizeof(flag));
    *pPl->m_pPos = pos;
    pPl->m_PosOld = posOld;
    pPl->m_Rot = rot;
    CoreSave.m_pSave->m_Paper = isPaper;
    CoreSave.m_pSave->m_GodReel = godReel;
    memcpy(CoreSave.m_pSave->m_Combo, combo, sizeof(combo));
    memcpy(CoreSave.m_pSave->m_Skill, skill, sizeof(skill));
    memcpy(CoreSave.m_pSave->m_ReelCommand, reelCommand, sizeof(reelCommand));
    CoreSave.m_pSave->m_SoundOutMode = soundOutMode;
    CoreSave.m_pSave->m_Vibration = vibration;
    CoreSave.m_pSave->m_Language = language;
    CoreSave.m_pSave->m_Option = option;
}

void cSaveManager::endCasinoBattle() {
    u32 time = CoreSave.m_pSave->m_GlobalTime;
    int gold = CoreSave.getGold();
    u32 flag[2];
    memcpy(flag, &CoreSave.m_pSave->m_Flag, sizeof(flag));
    u32 ringClear[4];
    memcpy(ringClear, CoreSave.m_pSave->m_FightingRingClear, sizeof(ringClear));
    int ringEmListNo = CoreSave.m_pSave->m_FightingRingEmListNo;
    COMBO_SAVE combo[6];
    memcpy(combo, CoreSave.m_pSave->m_Combo, sizeof(combo));
    s8 skill[128];
    memcpy(skill, CoreSave.m_pSave->m_Skill, sizeof(skill));
    u8 reelCommand[10];
    memcpy(reelCommand, CoreSave.m_pSave->m_ReelCommand, sizeof(reelCommand));
    int soundOutMode = CoreSave.m_pSave->m_SoundOutMode;
    int vibration = CoreSave.m_pSave->m_Vibration;
    int option = CoreSave.m_pSave->m_Option;
    bool isPaper = ((pl00 *)Getplayer())->m_pPaper != 0;
    cVec pos(Sys.m_NextPos);
    f32 angY = Sys.m_NextAngY;

    getCheckPoint(false);

    CoreSave.m_pSave->m_GlobalTime = time;
    CoreSave.setGold(gold);
    memcpy(&CoreSave.m_pSave->m_Flag, flag, sizeof(flag));
    memcpy(CoreSave.m_pSave->m_FightingRingClear, ringClear, sizeof(ringClear));
    CoreSave.m_pSave->m_FightingRingEmListNo = ringEmListNo;
    memcpy(CoreSave.m_pSave->m_Combo, combo, sizeof(combo));
    memcpy(CoreSave.m_pSave->m_Skill, skill, sizeof(skill));
    memcpy(CoreSave.m_pSave->m_ReelCommand, reelCommand, sizeof(reelCommand));
    CoreSave.m_pSave->m_SoundOutMode = soundOutMode;
    CoreSave.m_pSave->m_Vibration = vibration;
    CoreSave.m_pSave->m_Paper = isPaper;
    CoreSave.m_pSave->m_Option = option;
    Sys.m_NextPos = pos;
    Sys.m_NextAngY = angY;
    getCockpit()->m_PlBar.initData();
}

void cSaveManager::endKurohukuBattle() {
    COMBO_SAVE combo[6];
    memcpy(combo, CoreSave.m_pSave->m_Combo, sizeof(combo));
    s8 skill[128];
    memcpy(skill, CoreSave.m_pSave->m_Skill, sizeof(skill));
    u8 reelCommand[10];
    memcpy(reelCommand, CoreSave.m_pSave->m_ReelCommand, sizeof(reelCommand));
    int soundOutMode = CoreSave.getSoundOutMode();
    int vibration = CoreSave.getVibration();
    int option = CoreSave.getOption();
    pl00 *pPl = (pl00 *)Getplayer();
    bool isPaper = false;
    if (pPl->m_pPaper) {
        isPaper = true;
    }
    cVec pos(*pPl->m_pPos);
    cVec posOld(pPl->m_PosOld);
    cVec rot(pPl->m_Rot);

    getCheckPoint(false);

    memcpy(CoreSave.m_pSave->m_Combo, combo, sizeof(combo));
    memcpy(CoreSave.m_pSave->m_Skill, skill, sizeof(skill));
    memcpy(CoreSave.m_pSave->m_ReelCommand, reelCommand, sizeof(reelCommand));
    CoreSave.m_pSave->m_SoundOutMode = soundOutMode;
    CoreSave.m_pSave->m_Vibration = vibration;
    CoreSave.m_pSave->m_Paper = isPaper;
    CoreSave.m_pSave->m_Option = option;
    if (!bitTest(g_CasinoWork.m_Flag, CasinoWork::BIT_KUROHUKU_WIN)) {
        CoreSave.setVital(1);
    }
    Getplayer()->cGameObj::setHp(CoreSave.getVital());
    *pPl->m_pPos = pos;
    pPl->m_PosOld = posOld;
    pPl->m_Rot = rot;
    getCockpit()->m_PlBar.initData();
}

void cSaveManager::setCheckPoint(bool all, const cVec *pos, const cVec *ang) {
    CoreSave.saveState(all);
    saveCheckPoint(pos, ang);
    memcpy(&m_Core, CoreSave.m_pSave, sizeof(m_Core));
    memcpy(&m_Room, &RoomSaveWork, sizeof(m_Room));
    memcpy(&m_CheckPoint, &CheckPoint, sizeof(m_CheckPoint));
}

void cSaveManager::getCheckPoint(bool all) {
    memcpy(CoreSave.m_pSave, &m_Core, sizeof(m_Core));
    memcpy(&RoomSaveWork, &m_Room, sizeof(m_Room));
    memcpy(&CheckPoint, &m_CheckPoint, sizeof(m_CheckPoint));
    loadCheckPoint();
    Sys.m_NextPos.x = Getplayer()->m_pPos->x;
    Sys.m_NextPos.y = Getplayer()->m_pPos->y;
    Sys.m_NextPos.z = Getplayer()->m_pPos->z;
    Sys.m_NextAngY = Getplayer()->m_Rot.y;
    CoreSave.loadState(all);
    if (all) {
        g_CasinoWork.init();
    }
}

void cSaveManager::restartGame() {
    CORE_SAVE save;
    memset(&save, 0, sizeof(save));
    save.m_ClearNum = m_Core.m_ClearNum;
    save.m_Difficulty = m_Core.m_Difficulty;
    save.m_MenuFlag = m_Core.m_MenuFlag;
    save.m_SoundOutMode = m_Core.m_SoundOutMode;
    save.m_Vibration = m_Core.m_Vibration;
    save.m_Language = m_Core.m_Language;
    CoreSave.systemInit();
    CoreSave.setGameDifficulty((eDifficulty)save.m_Difficulty);
    CoreSave.gameInit();
    WorldTime.gameInit();
    CoreSave.m_pSave->m_StartFlag.m_Flag |= 1 << CORE_SAVE_FLAG::START_STAGE_INIT;
    setCheckPoint(false, 0, 0);
    g_HeatSys.Initialize();
    m_Core.m_RoomNo = 0x100;
    m_Core.m_ClearNum = save.m_ClearNum;
    m_Core.m_Difficulty = save.m_Difficulty;
    m_Core.m_MenuFlag = save.m_MenuFlag;
    m_Core.m_SoundOutMode = save.m_SoundOutMode;
    m_Core.m_Vibration = save.m_Vibration;
    m_Core.m_Language = save.m_Language;
    memcpy(CoreSave.m_pSave, &m_Core, sizeof(m_Core));
}

void cSaveManager::execSave() {
    SaveTaskStart(2);
}

void cSaveManager::execLoad() {
    LoadTaskStart(2);
}
