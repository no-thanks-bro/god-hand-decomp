/* 81.64%, 4 runs. continueNum gets $fp, in the game it is on the stack (0x190) and $fp holds the address of the array for m_Skill.
   Excluded: int, u32 or u16 for the two numbers, the type of flag28, a pointer for the player. Next idea: a shorter life of skill, or a struct for the values that are kept. */
#include "cSaveManager.h"

void cSaveManager::continueGame() {
    s16 levelPoint = CoreSave.getGameLevelPoint();
    int gold = CoreSave.getGold();
    u16 continueNum = CoreSave.getContinueNum();
    int allContinueNum = CoreSave.getAllContinueNum();
    bool flag28 = bitCk(&CoreSave.m_pSave->m_Flag, 28);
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
    bool isPaper = ((pl00 *)Getplayer())->m_pHair != 0;

    getCheckPoint(false);

    CoreSave.m_pSave->m_Paper = isPaper;
    CoreSave.setGameLevelPoint(levelPoint);
    CoreSave.setGold(gold);
    CoreSave.setVital(CoreSave.getVitalMax());
    CoreSave.setContinueNum(continueNum);
    CoreSave.m_pSave->m_AllContinueNum = allContinueNum;
    CoreSave.m_pSave->m_GodReel = godReel;
    if (flag28) {
        bitOn(CoreSave.m_pSave->m_Flag, 28);
    } else {
        bitOff(CoreSave.m_pSave->m_Flag, 28);
    }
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
