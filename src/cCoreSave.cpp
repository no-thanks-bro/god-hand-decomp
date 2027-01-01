#include <new>
#include "cCoreSave.h"
#include "bit.h"
#include "CasinoWork.h"
#include "cDoor.h"
#include "cGame.h"
#include "cOmItem.h"
#include "cPlBase.h"
#include "cWorldTime.h"
#include "dbObj.h"
#include "mtx.h"
#include "pad.h"
#include "sde_system.h"
#include "string.h"
#include "Sys.h"

#define GOLD_MAX 999999
#define SAVE_COUNT_MAX 999
#define CLEAR_NUM_MAX 99
#define KEY_NUM_MAX 9
#define VITAL_ITEM_MAX 13
#define TENSION_ITEM_MAX 5
#define REEL_ITEM_MAX 6
#define COMBO_ST_MAX 6
#define SHOP_ITEM_MAX 255
#define VITAL_START 100
#define VITAL_ADD 20 /* for each item */
#define STAGE_NUM 8
#define COMBO_NUM 6
#define COMBO_SKILL_NUM 6
#define GAME_LEVEL_NUM 5
#define SAVE_ITEM_NUM 128
#define SAVE_ITEM_FREE 0xFFFF

/* with so many points a level ends */
static int GameLevelPoint[GAME_LEVEL_NUM] = {1000, 3000, 4000, 4000, 5000};
/* and so many points the player gets when the level is set */
static int GameLevelStartPoint[GAME_LEVEL_NUM] = {0, 2000, 3500, 3500, 5000};

static CORE_SAVE CoreSaveWork;
cCoreSave CoreSave;

void cCoreSave::systemInit() {
    memset(&CoreSaveWork, 0, sizeof(CoreSaveWork));
    CoreSave.m_pSave = &CoreSaveWork;
    initSaveItem();
    for (u32 i = 0; i < CORE_SAVE::SKILL_MAX; i++) {
        m_pSave->m_Skill[i] = -1;
    }
    clearPaper();
    setGameDifficulty(DIFFICULTY_NORMAL);
}

void cCoreSave::gameInit() {
    clearGodItem();
    setGold(0);
    setGameLevel(GAME_LEVEL_1);
    calcVitalMax();
    setVital(getVitalMax());
    initCombo();
    setField0x88(128);
    setComboST(4);
    setKeyItemNum(0, 0);
    setKeyItemNum(1, 0);
    setKeyItemNum(2, 0);
    setKeyItemNum(3, 0);
    setClearNum(0);
    clearKillEmNum();
    clearKillNpcNum();
    initAddGold();
    initContinueNum();
    clearClearStage();
    initCostumeNo(COSTUME_ORIGINAL);
    clearEventReserve();
    initReelCommand();
    clearMenuFlag();
    setReelItem(2);
    clearFightingRingClearFlag();
    clearAllContinueNum();
    clearAllKillEmNum();
    clearAllKillNpcNum();
    clearAllStageTime();
    switch (getGameDifficulty()) {
    case DIFFICULTY_NORMAL:
    default:
        gameInitNormal();
        break;
    case DIFFICULTY_EASY:
        gameInitEasy();
        break;
    case DIFFICULTY_HARD:
        gameInitHard();
        break;
    }
    addGodItem(1);
    addGodItem(1);
    addGodItem(1);
}

void cCoreSave::gameInitEasy() {
    setReelItem(3);
    setGameLevel(GAME_LEVEL_1);
}

void cCoreSave::gameInitNormal() {
    setGameLevel(GAME_LEVEL_1);
}

void cCoreSave::gameInitHard() {
    setGameLevel(GAME_LEVEL_MAX);
}

void cCoreSave::stageInit() {
    clearKillEmNum();
    clearKillNpcNum();
    initContinueNum();
    initSaveItem();
    WorldTime.setStageTime(0);
    if (Sys.m_RoomNo != ROOM_TITLE) {
        setVital(getVitalMax());
    }
}

void cCoreSave::saveState(bool all) {
    saveRoomNo();
    if (all) {
        saveCasinoJump();
        saveWorldTime();
        countSave();
        saveVibration();
        saveSoundOutMode();
        saveLanguage();
    }
    calcVitalMax();
    if (Getplayer()->m_Hp > 0) {
        setVital(Getplayer()->m_Hp);
    } else {
        setVital(1);
    }
}

void cCoreSave::saveWorldTime() {
    u32 time = WorldTime.m_GlobalTime;
    m_pSave->m_GlobalTime = time;
    u32 stageTime = WorldTime.m_StageTime;
    m_pSave->m_StageTime = stageTime;
}

void cCoreSave::countSave() {
    if (++m_pSave->m_SaveCount > SAVE_COUNT_MAX) {
        m_pSave->m_SaveCount = SAVE_COUNT_MAX;
    }
}

void cCoreSave::saveRoomNo() {
    m_pSave->m_RoomNo = Sys.m_RoomNo;
    m_pSave->m_LastRoomNo = Sys.m_LastRoomNo;
}

void cCoreSave::loadState(bool all) {
    if (all) {
        Sys.m_NextRoomNo = m_pSave->m_RoomNo;
        Sys.m_LastRoomNo = m_pSave->m_LastRoomNo;
        loadCasinoJump();
        WorldTime.setGlobalTime(m_pSave->m_GlobalTime);
        WorldTime.setStageTime(m_pSave->m_StageTime);
        Getplayer()->m_HpMax = getVitalMax();
        if (getVital() > 0) {
            Getplayer()->setHp(getVital());
        } else {
            Getplayer()->setHp(1);
        }
        loadVibration();
        loadSoundOutMode();
        loadLanguage();
    }
}

void cCoreSave::saveVibration() {
    if (m_pSave) {
        if (g_ps2.m_ActOn) {
            m_pSave->m_Vibration = 1;
        } else {
            m_pSave->m_Vibration = 0;
        }
    }
}

void cCoreSave::loadVibration() {
    if (m_pSave->m_Vibration) {
        g_ps2.m_ActOn = 1;
    } else {
        g_ps2.m_ActOn = 0;
    }
}

void cCoreSave::saveSoundOutMode() {
    if (m_pSave) {
        m_pSave->m_SoundOutMode = SdeSystemOutModeGet();
    }
}

void cCoreSave::loadSoundOutMode() {
    if (m_pSave) {
        SdeSystemOutModeSet(m_pSave->m_SoundOutMode);
    }
}

void cCoreSave::saveLanguage() {
    if (m_pSave) {
        m_pSave->m_Language = Sys.m_Language;
    }
}

void cCoreSave::loadLanguage() {
    if (m_pSave) {
        Sys.m_Language = m_pSave->m_Language;
    }
}

void cCoreSave::saveCasinoJump() {
    if (m_pSave) {
        const DOOR_JUMP *pJump = Door.getCasinoJump();
        m_pSave->m_CasinoRoomNo = pJump->m_RoomNo;
        m_pSave->m_CasinoPosX = pJump->m_Pos[0];
        m_pSave->m_CasinoPosY = pJump->m_Pos[1];
        m_pSave->m_CasinoPosZ = pJump->m_Pos[2];
        m_pSave->m_CasinoAngY = pJump->m_AngY;
        m_pSave->m_CasinoDoorNo = pJump->m_DoorNo;
        m_pSave->m_CasinoKind = pJump->m_Kind;
        m_pSave->m_CasinoFlag = pJump->m_Flag;
    }
}

void cCoreSave::loadCasinoJump() {
    if (m_pSave) {
        DOOR_JUMP jump;
        jump.m_RoomNo = m_pSave->m_CasinoRoomNo;
        jump.m_Pos[0] = m_pSave->m_CasinoPosX;
        jump.m_Pos[1] = m_pSave->m_CasinoPosY;
        jump.m_Pos[2] = m_pSave->m_CasinoPosZ;
        jump.m_AngY = m_pSave->m_CasinoAngY;
        jump.m_DoorNo = m_pSave->m_CasinoDoorNo;
        jump.m_Kind = m_pSave->m_CasinoKind;
        jump.m_Flag = m_pSave->m_CasinoFlag;
        Door.setCasinoJump(&jump);
    }
}

void cCoreSave::clearEventReserve() {
    if (m_pSave) {
        memset(&m_pSave->m_EventReserve, 0, sizeof(m_pSave->m_EventReserve));
    }
}

EVENT_RESERVE *cCoreSave::getEventReserve() {
    if (!m_pSave) {
        return 0;
    }
    return &m_pSave->m_EventReserve;
}

int cCoreSave::getGameLevel() {
    if (!m_pSave) {
        return 0;
    }
    int no;
    for (no = 0; no < GAME_LEVEL_NUM; no++) {
        if (m_pSave->m_GameLevelPoint < GameLevelPoint[no]) {
            break;
        }
    }
    int level;
    if (no >= 3) {
        level = 4;
    } else {
        level = no;
    }
    return level + 1;
}

f32 cCoreSave::getGameLevelRate() {
    if (!m_pSave) {
        return 0.0f;
    }
    int level = getGameLevel() - 1;
    int end = GameLevelPoint[level];
    int start;
    if (level <= 0) {
        start = 0;
    } else {
        start = GameLevelPoint[level - 1];
    }
    f32 range = end - start;
    int now = m_pSave->m_GameLevelPoint - start;
    if (range <= 0.0f) {
        range = 1000.0f;
    }
    f32 rate = now / range;
    return rate;
}

void cCoreSave::setGameLevel(int level) {
    if (m_pSave) {
        level--;
        if (level < 0) {
            level = 0;
        }
        if (level >= GAME_LEVEL_NUM) {
            level = GAME_LEVEL_NUM - 1;
        }
        m_pSave->m_GameLevelPoint = GameLevelStartPoint[level];
        m_pSave->m_LevelKeep = 2;
    }
}

void cCoreSave::lowerGameLevel() {
    if (!m_pSave) {
        return;
    }
    if (getGameDifficulty() == DIFFICULTY_HARD) {
        return;
    }
    if ((CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) && !bitTest(g_CasinoWork.m_Flag, CasinoWork::BIT_LEVEL)) {
        return;
    }
    switch (getGameLevel()) {
    case GAME_LEVEL_1:
    default:
        m_pSave->m_GameLevelPoint = 0;
        break;
    case GAME_LEVEL_2:
        setGameLevel(GAME_LEVEL_1);
        break;
    case GAME_LEVEL_3:
    case GAME_LEVEL_4:
        setGameLevel(GAME_LEVEL_2);
        break;
    case GAME_LEVEL_MAX:
        setGameLevel(GAME_LEVEL_3);
        break;
    }
}

void cCoreSave::addGameLevelPoint(int point) {
    if (!m_pSave) {
        return;
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_KEEP_LEVEL)) {
        return;
    }
    if (getGameDifficulty() == DIFFICULTY_HARD) {
        return;
    }
    if ((CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) && !bitTest(g_CasinoWork.m_Flag, CasinoWork::BIT_LEVEL)) {
        return;
    }
    int level = getGameLevel();
    f32 rate;
    if (point > 0) {
        switch (getGameLevel()) {
        case GAME_LEVEL_1:
        default:
            rate = 1.5f;
            break;
        case GAME_LEVEL_2:
            rate = 1.2f;
            break;
        case GAME_LEVEL_3:
            rate = 1.0f;
            break;
        case GAME_LEVEL_4:
            rate = 0.7f;
            break;
        case GAME_LEVEL_MAX:
            rate = 0.5f;
            break;
        }
        if (Game.getContinueNum() >= 2) {
            rate *= 0.8f;
        }
    } else {
        switch (getGameLevel()) {
        case GAME_LEVEL_1:
        default:
            rate = 1.0f;
            break;
        case GAME_LEVEL_2:
            rate = 1.0f;
            break;
        case GAME_LEVEL_3:
            rate = 1.0f;
            break;
        case GAME_LEVEL_4:
            rate = 1.0f;
            break;
        case GAME_LEVEL_MAX:
            rate = 1.0f;
            break;
        }
        if (Sys.m_RoomNo == 0x801) {
            rate *= 0.8f;
        }
    }
    point = point * rate;
    if (point < -1000) {
        point = -1000;
    }
    m_pSave->m_GameLevelPoint += point;
    if (m_pSave->m_GameLevelPoint < 0) {
        m_pSave->m_GameLevelPoint = 0;
    }
    if (getGameDifficulty() == DIFFICULTY_EASY) {
        if (m_pSave->m_GameLevelPoint > GameLevelPoint[1] - 1) {
            m_pSave->m_GameLevelPoint = GameLevelPoint[1] - 1;
        }
    } else {
        if (m_pSave->m_GameLevelPoint > GameLevelPoint[4] - 1) {
            m_pSave->m_GameLevelPoint = GameLevelPoint[4] - 1;
        }
    }
    int next = getGameLevel();
    if (next < level - 1) {
        next = level - 1;
    }
    if (next == GAME_LEVEL_4) {
        next = GAME_LEVEL_3;
    }
    if (next > level) {
        m_pSave->m_LevelKeep = 1;
    }
    if (next < level) {
        next--;
        if (next < 0) {
            next = 0;
        }
        if (m_pSave->m_LevelKeep != 0) {
            m_pSave->m_LevelKeep--;
            m_pSave->m_GameLevelPoint = GameLevelPoint[next];
        }
    }
}

void cCoreSave::GameLevelUp() {
    if (!m_pSave) {
        return;
    }
    if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_KEEP_LEVEL)) {
        return;
    }
    switch (getGameLevel()) {
    case GAME_LEVEL_1:
    default:
        setGameLevel(GAME_LEVEL_2);
        break;
    case GAME_LEVEL_2:
        setGameLevel(GAME_LEVEL_3);
        break;
    case GAME_LEVEL_3:
        setGameLevel(GAME_LEVEL_MAX);
        break;
    case GAME_LEVEL_4:
        setGameLevel(GAME_LEVEL_MAX);
        break;
    case GAME_LEVEL_MAX:
        return;
    }
    m_pSave->m_LevelKeep = 2;
}

s16 cCoreSave::getGameLevelPoint() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_GameLevelPoint;
}

void cCoreSave::setGameLevelPoint(s16 point) {
    if (m_pSave) {
        m_pSave->m_GameLevelPoint = point;
    }
}

void cCoreSave::setGameDifficulty(eDifficulty difficulty) {
    if (m_pSave) {
        if ((u32)difficulty <= DIFFICULTY_HARD) {
            m_pSave->m_Difficulty = difficulty;
        }
    }
}

int cCoreSave::getGameDifficulty() {
    if (!m_pSave) {
        return DIFFICULTY_NORMAL;
    }
    return m_pSave->m_Difficulty;
}

void cCoreSave::setClearNum(u16 num) {
    if (m_pSave) {
        m_pSave->m_ClearNum = num;
        if (m_pSave->m_ClearNum > CLEAR_NUM_MAX) {
            m_pSave->m_ClearNum = CLEAR_NUM_MAX;
        }
    }
}

u16 cCoreSave::getClearNum() {
    if (!m_pSave) {
        return 0;
    }
    if (!(Sys.m_Flag58c[4] & cSys::FLAG59C_CLEAR_GAME)) {
        return m_pSave->m_ClearNum;
    }
    if (m_pSave->m_ClearNum == 0) {
        return 1;
    }
    return m_pSave->m_ClearNum;
}

void cCoreSave::setGold(int gold) {
    if (m_pSave) {
        m_pSave->m_Gold = gold;
    }
}

int cCoreSave::getGold() {
    if (!m_pSave) {
        return 0;
    }
    if (Sys.m_Flag58c[2] & cSys::FLAG594_GOLD_MAX) {
        m_pSave->m_Gold = GOLD_MAX;
    }
    return m_pSave->m_Gold;
}

void cCoreSave::addGold(int gold, bool clear) {
    if (m_pSave) {
        if (m_pSave->m_AddGoldNum < CORE_SAVE::ADD_GOLD_MAX) {
            m_pSave->m_AddGold[m_pSave->m_AddGoldNum] = gold;
            m_pSave->m_AddGoldNum++;
        }
        if (clear == true) {
            initAddGold();
        }
        m_pSave->m_Gold += gold;
        if (m_pSave->m_Gold > GOLD_MAX) {
            m_pSave->m_Gold = GOLD_MAX;
        }
        if (m_pSave->m_Gold < 0) {
            m_pSave->m_Gold = 0;
        }
        if (Sys.m_Flag58c[2] & cSys::FLAG594_GOLD_MAX) {
            m_pSave->m_Gold = GOLD_MAX;
        }
    }
}

void cCoreSave::initAddGold() {
    if (m_pSave) {
        m_pSave->m_AddGoldNum = 0;
    }
}

int cCoreSave::getAddGold(int no) {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_AddGold[no];
}

int cCoreSave::getAddGoldNum() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_AddGoldNum;
}

void cCoreSave::subGold(int gold) {
    if (m_pSave) {
        m_pSave->m_Gold -= gold;
        if (m_pSave->m_Gold > GOLD_MAX) {
            m_pSave->m_Gold = GOLD_MAX;
        }
        if (m_pSave->m_Gold < 0) {
            m_pSave->m_Gold = 0;
        }
        if (Sys.m_Flag58c[2] & cSys::FLAG594_GOLD_MAX) {
            m_pSave->m_Gold = GOLD_MAX;
        }
    }
}

int cCoreSave::isGoldMax() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_Gold >= GOLD_MAX;
}

void cCoreSave::setKeyCardNum(int num) {
    if (m_pSave) {
        m_pSave->m_KeyCardNum = num;
        if (m_pSave->m_KeyCardNum > KEY_NUM_MAX) {
            m_pSave->m_KeyCardNum = KEY_NUM_MAX;
        }
        if (m_pSave->m_KeyCardNum < 0) {
            m_pSave->m_KeyCardNum = 0;
        }
    }
}

int cCoreSave::getKeyCardNum() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_KeyCardNum;
}

void cCoreSave::addKeyCard(int num) {
    if (m_pSave) {
        m_pSave->m_KeyCardNum += num;
        if (m_pSave->m_KeyCardNum > KEY_NUM_MAX) {
            m_pSave->m_KeyCardNum = KEY_NUM_MAX;
        }
        if (m_pSave->m_KeyCardNum < 0) {
            m_pSave->m_KeyCardNum = 0;
        }
    }
}

void cCoreSave::setKeyNum(int num) {
    if (m_pSave) {
        m_pSave->m_KeyNum = num;
        if (m_pSave->m_KeyNum > KEY_NUM_MAX) {
            m_pSave->m_KeyNum = KEY_NUM_MAX;
        }
        if (m_pSave->m_KeyNum < 0) {
            m_pSave->m_KeyNum = 0;
        }
    }
}

int cCoreSave::getKeyNum() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_KeyNum;
}

void cCoreSave::addKey(int num) {
    if (m_pSave) {
        m_pSave->m_KeyNum += num;
        if (m_pSave->m_KeyNum > KEY_NUM_MAX) {
            m_pSave->m_KeyNum = KEY_NUM_MAX;
        }
        if (m_pSave->m_KeyNum < 0) {
            m_pSave->m_KeyNum = 0;
        }
    }
}

void cCoreSave::setKeyItemNum(int no, int num) {
    if (m_pSave) {
        if ((u32)no > CORE_SAVE::KEY_ITEM_NUM) {
            no = 0;
        }
        if (num > KEY_NUM_MAX) {
            num = KEY_NUM_MAX;
        }
        if (num < 0) {
            num = 0;
        }
        m_pSave->m_KeyItemNum[no] = num;
    }
}

void cCoreSave::addKeyItem(int no, int num) {
    if (m_pSave) {
        if ((u32)no > CORE_SAVE::KEY_ITEM_NUM) {
            no = 0;
        }
        m_pSave->m_KeyItemNum[no] += num;
        if (m_pSave->m_KeyItemNum[no] > KEY_NUM_MAX) {
            m_pSave->m_KeyItemNum[no] = KEY_NUM_MAX;
        }
        if (m_pSave->m_KeyItemNum[no] < 0) {
            m_pSave->m_KeyItemNum[no] = 0;
        }
    }
}

void cCoreSave::clearGodItem() {
    for (int i = 0; i < REEL_ITEM_MAX; i++) {
        m_pSave->m_GodItem[i] = 0;
    }
}

int cCoreSave::addGodItem(u8 item) {
    for (u32 i = 0; i < REEL_ITEM_MAX && i < m_pSave->m_ReelItem; i++) {
        if (m_pSave->m_GodItem[i] == 0) {
            m_pSave->m_GodItem[i] = item;
            return 1;
        }
    }
    return 0;
}

int cCoreSave::getGodItemNum() {
    int num = 0;
    for (u32 i = 0; i < REEL_ITEM_MAX && i < m_pSave->m_ReelItem; i++) {
        if (m_pSave->m_GodItem[i] != 0) {
            num++;
        }
    }
    return num;
}

void cCoreSave::useGodItem() {
    if (!(Sys.m_Flag58c[0] & cSys::MASK58C_KEEP_GOD_ITEM)) {
        for (u32 i = 0; i < REEL_ITEM_MAX - 1; i++) {
            m_pSave->m_GodItem[i] = m_pSave->m_GodItem[i + 1];
        }
        m_pSave->m_GodItem[REEL_ITEM_MAX - 1] = 0;
    }
}

int cCoreSave::getGodItem() {
    return m_pSave->m_GodItem[0];
}

int cCoreSave::getVital() {
    if (!m_pSave) {
        return VITAL_START;
    }
    return m_pSave->m_Vital;
}

int cCoreSave::getVitalMax() {
    if (!m_pSave) {
        return VITAL_START;
    }
    return m_pSave->m_VitalMax;
}

void cCoreSave::setVital(int vital) {
    if (m_pSave) {
        m_pSave->m_Vital = vital;
    }
}

void cCoreSave::calcVitalMax() {
    if (m_pSave) {
        m_pSave->m_VitalMax = getVitalItem() * VITAL_ADD + VITAL_START;
    }
}

int cCoreSave::addShopItem(int no, int num) {
    u32 sum = m_pSave->m_ShopItem[no] + num;
    if (sum <= SHOP_ITEM_MAX) {
        m_pSave->m_ShopItem[no] = sum;
        return 1;
    }
    m_pSave->m_ShopItem[no] = SHOP_ITEM_MAX;
    return 0;
}

int cCoreSave::getShopItem(int no) {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_ShopItem[no];
}

void cCoreSave::setVitalItem(u8 num) {
    if (m_pSave) {
        m_pSave->m_VitalItem = num;
        if (m_pSave->m_VitalItem > VITAL_ITEM_MAX) {
            m_pSave->m_VitalItem = VITAL_ITEM_MAX;
        }
    }
}

void cCoreSave::addVitalItem(u8 num) {
    if (m_pSave) {
        m_pSave->m_VitalItem += num;
        if (m_pSave->m_VitalItem > VITAL_ITEM_MAX) {
            m_pSave->m_VitalItem = VITAL_ITEM_MAX;
        }
    }
}

void cCoreSave::setTensionItem(u8 num) {
    if (m_pSave) {
        m_pSave->m_TensionItem = num;
        if (m_pSave->m_TensionItem > TENSION_ITEM_MAX) {
            m_pSave->m_TensionItem = TENSION_ITEM_MAX;
        }
    }
}

void cCoreSave::addTensionItem(u8 num) {
    if (m_pSave) {
        m_pSave->m_TensionItem += num;
        if (m_pSave->m_TensionItem > TENSION_ITEM_MAX) {
            m_pSave->m_TensionItem = TENSION_ITEM_MAX;
        }
    }
}

void cCoreSave::setReelItem(u8 num) {
    if (m_pSave) {
        m_pSave->m_ReelItem = num;
    }
}

void cCoreSave::addReelItem(u8 num) {
    if (m_pSave) {
        m_pSave->m_ReelItem += num;
    }
}

int cCoreSave::getVitalItem() {
    if (!m_pSave) {
        return 0;
    }
    if (Sys.m_Flag58c[3] & cSys::FLAG598_ITEM_MAX) {
        m_pSave->m_VitalItem = VITAL_ITEM_MAX;
    }
    return m_pSave->m_VitalItem;
}

int cCoreSave::getTensionItem() {
    if (!m_pSave) {
        return 0;
    }
    if (Sys.m_Flag58c[3] & cSys::FLAG598_ITEM_MAX) {
        m_pSave->m_TensionItem = TENSION_ITEM_MAX;
    }
    return m_pSave->m_TensionItem;
}

s16 cCoreSave::getReelItem() {
    if (!m_pSave) {
        return 0;
    }
    if (Sys.m_Flag58c[3] & cSys::FLAG598_ITEM_MAX) {
        m_pSave->m_ReelItem = REEL_ITEM_MAX;
    }
    return m_pSave->m_ReelItem;
}

void cCoreSave::setSkill(PL_SKILL skill, s8 value) {
    if (m_pSave) {
        if (skill >= CORE_SAVE::SKILL_MAX) {
            return;
        }
        if (skill >= PL_SKILL_NUM) {
            return;
        }
        m_pSave->m_Skill[skill] = value;
    }
}

int cCoreSave::getSkill(PL_SKILL skill) {
    if (!m_pSave) {
        return -1;
    }
    if (skill >= CORE_SAVE::SKILL_MAX) {
        return -1;
    }
    if (skill >= PL_SKILL_NUM) {
        return -1;
    }
    if (Sys.m_Flag58c[2] & cSys::FLAG594_ALL_SKILL) {
        return 0;
    }
    return m_pSave->m_Skill[skill];
}

void cCoreSave::initSaveItem() {
    if (m_pSave) {
        for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
            (m_pSave->m_Item + i)->m_RoomNo = SAVE_ITEM_FREE;
        }
        m_pSave->m_ItemNo = 1;
    }
}

int cCoreSave::addSaveItem(eObjId id, const cVec *pos, const cVec *ang, int dropItem, const ITEM_FLAG &flag) {
    if (!m_pSave) {
        return 0;
    }
    if (Sys.getStage() == 0) {
        return 0;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getRoomNo() == SAVE_ITEM_FREE) {
            u16 no = m_pSave->m_ItemNo++;
            m_pSave->m_Item[i].setNo(no);
            m_pSave->m_Item[i].setRoomNo(Sys.getRoomNo());
            m_pSave->m_Item[i].setObjId(id);
            m_pSave->m_Item[i].setPosX(pos->x);
            m_pSave->m_Item[i].setPosY(pos->y);
            m_pSave->m_Item[i].setPosZ(pos->z);
            m_pSave->m_Item[i].setAngY(ang->y);
            m_pSave->m_Item[i].setDropItem(dropItem);
            m_pSave->m_Item[i].setFlag(flag);
            return no;
        }
    }
    /* all are used: the oldest one goes */
    u32 oldNo = m_pSave->m_ItemNo;
    u32 old = 0;
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getNo() < oldNo) {
            oldNo = m_pSave->m_Item[i].getNo();
            old = i;
        }
    }
    m_pSave->m_Item[old].setRoomNo(SAVE_ITEM_FREE);
    int no = addSaveItem(id, pos, ang, dropItem, flag);
    return no;
}

void cCoreSave::updateSaveItem(u16 no, const cVec *pos, const cVec *ang, int dropItem, const ITEM_FLAG &flag) {
    if (Sys.getStage() == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getRoomNo() == SAVE_ITEM_FREE) {
            continue;
        }
        if (m_pSave->m_Item[i].getNo() == no) {
            m_pSave->m_Item[i].setPosX(pos->x);
            m_pSave->m_Item[i].setPosY(pos->y);
            m_pSave->m_Item[i].setPosZ(pos->z);
            m_pSave->m_Item[i].setAngY(ang->y);
            m_pSave->m_Item[i].setDropItem(dropItem);
            m_pSave->m_Item[i].setFlag(flag);
            return;
        }
    }
}

void cCoreSave::deleteSaveItem(u16 no) {
    if (Sys.getStage() == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getNo() == no) {
            m_pSave->m_Item[i].setRoomNo(SAVE_ITEM_FREE);
            return;
        }
    }
}

void cCoreSave::createSaveItem() {
    if (Sys.getStage() == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getRoomNo() != Sys.m_RoomNo) {
            continue;
        }
        cOmItem *pItem = (cOmItem *)CreateObj((eObjId)m_pSave->m_Item[i].getObjId(), OBJ_ID_NONE);
        if (!pItem) {
            continue;
        }
        pItem->m_ItemNo = m_pSave->m_Item[i].getNo();
        pItem->Initialize();
        pItem->m_DropItem = m_pSave->m_Item[i].getDropItem();
        pItem->m_pPos->x = m_pSave->m_Item[i].getPosX();
        pItem->m_pPos->y = m_pSave->m_Item[i].getPosY();
        pItem->m_pPos->z = m_pSave->m_Item[i].getPosZ();
        pItem->m_Rot.y = m_pSave->m_Item[i].getAngY();
        pItem->m_ItemFlag = m_pSave->m_Item[i].m_Flag;
    }
}

void cCoreSave::translateSaveItem(u16 roomTo, u16 roomFrom, const cMatrix &mtx) {
    if (Sys.getStage() == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getRoomNo() == roomFrom) {
            m_pSave->m_Item[i].setRoomNo(roomTo);
            cVec pos(m_pSave->m_Item[i].getPosX(), m_pSave->m_Item[i].getPosY(),
                     m_pSave->m_Item[i].getPosZ());
            pos = mtx * pos;
            m_pSave->m_Item[i].setPosX(pos.x);
            m_pSave->m_Item[i].setPosY(pos.y);
            m_pSave->m_Item[i].setPosZ(pos.z);
        }
    }
}

int cCoreSave::getCombo(u32 combo, u32 no) {
    if (!m_pSave) {
        return 0;
    }
    if (no >= COMBO_SKILL_NUM) {
        return 0;
    }
    if (no >= getComboMax(combo)) {
        return 0;
    }
    if (combo >= COMBO_NUM) {
        return 0;
    }
    return m_pSave->m_Combo[combo].m_Skill[no];
}

int cCoreSave::getComboLv(u32 combo, u32 no) {
    if (!m_pSave) {
        return 0;
    }
    if (no >= COMBO_SKILL_NUM) {
        return 0;
    }
    if (no >= getComboMax(combo)) {
        return 0;
    }
    if (combo >= COMBO_NUM) {
        return 0;
    }
    return m_pSave->m_Combo[combo].m_Lv[no];
}

void cCoreSave::setCombo(u32 combo, u32 no, PL_SKILL skill, s8 lv) {
    if (m_pSave && no < COMBO_SKILL_NUM && combo < COMBO_NUM) {
        m_pSave->m_Combo[combo].m_Skill[no] = skill;
        m_pSave->m_Combo[combo].m_Lv[no] = lv;
    }
}

int cCoreSave::getComboMax(u32 combo) {
    if (!m_pSave) {
        return 0;
    }
    if (combo >= COMBO_NUM) {
        return 0;
    }
    return m_pSave->m_Combo[combo].m_Max;
}

void cCoreSave::setComboMax(u32 combo, int max) {
    if (m_pSave && combo < COMBO_NUM) {
        if (max < 0) {
            max = 0;
        }
        if (max > COMBO_SKILL_NUM) {
            max = COMBO_SKILL_NUM;
        }
        m_pSave->m_Combo[combo].m_Max = max;
    }
}

void cCoreSave::setGodReel(eCommandNo no) {
    if (m_pSave && no < COMMAND_NO_NUM) {
        m_pSave->m_GodReel |= 1 << no;
        int reel = getReelCommandFree();
        if (reel != -1) {
            setReelCommand(reel, no);
        }
    }
}

int cCoreSave::ckGodReel(eCommandNo no) {
    if (!m_pSave) {
        return 0;
    }
    if (no >= COMMAND_NO_NUM) {
        return 0;
    }
    if (flagTest(Sys.m_Flag58c, cSys::FLAG58C_ALL_GOD_REEL)) {
        return 1;
    }
    if (m_pSave->m_GodReel & (1 << no)) {
        return 1;
    }
    return 0;
}

void cCoreSave::initCombo() {
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < COMBO_NUM; i++) {
        for (u32 j = 0; j < COMBO_SKILL_NUM; j++) {
            setCombo(i, j, PL_SKILL_LEFT_JAB_1, 0);
        }
        setComboMax(i, 0);
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3)) {
        setCombo(COMBO_SQUARE, 0, PL_SKILL_LEFT_JAB_1, 0);
        setCombo(COMBO_SQUARE, 1, PL_SKILL_STRAIGHT_1, 0);
        setCombo(COMBO_SQUARE, 2, PL_SKILL_UPPERCUT_1, 0);
        setCombo(COMBO_SQUARE, 3, PL_SKILL_HAYMAKER_1, 0);
        setComboMax(COMBO_SQUARE, 4);
        setCombo(COMBO_TRIANGLE, 0, PL_SKILL_RIGHT_ROUNDHOUSE_1, 0);
        setComboMax(COMBO_TRIANGLE, 1);
        setCombo(COMBO_CROSS, 0, PL_SKILL_HIGH_SIDE_KICK_1, 0);
        setComboMax(COMBO_CROSS, 1);
        setCombo(COMBO_BACK_SQUARE, 0, PL_SKILL_GUARD_BREAKER_1, 0);
        setComboMax(COMBO_BACK_SQUARE, 1);
        setCombo(COMBO_BACK_TRIANGLE, 0, PL_SKILL_CHARGED_PUNCH_1, 0);
        setComboMax(COMBO_BACK_TRIANGLE, 1);
        setCombo(COMBO_BACK_CROSS, 0, PL_SKILL_BARREL_ROLL_KICK, 0);
        setComboMax(COMBO_BACK_CROSS, 1);
    } else {
        setCombo(COMBO_SQUARE, 0, PL_SKILL_LEFT_JAB_1, 0);
        setCombo(COMBO_SQUARE, 1, PL_SKILL_STRAIGHT_1, 0);
        setCombo(COMBO_SQUARE, 2, PL_SKILL_LEFT_HOOK_1, 0);
        setCombo(COMBO_SQUARE, 3, PL_SKILL_UPPERCUT_1, 0);
        setComboMax(COMBO_SQUARE, 4);
        setCombo(COMBO_TRIANGLE, 0, PL_SKILL_RIGHT_ROUNDHOUSE_1, 0);
        setComboMax(COMBO_TRIANGLE, 1);
        setCombo(COMBO_CROSS, 0, PL_SKILL_HIGH_SIDE_KICK_1, 0);
        setComboMax(COMBO_CROSS, 1);
        setCombo(COMBO_BACK_SQUARE, 0, PL_SKILL_GUARD_BREAKER_1, 0);
        setComboMax(COMBO_BACK_SQUARE, 1);
        setCombo(COMBO_BACK_TRIANGLE, 0, PL_SKILL_CHARGED_PUNCH_1, 0);
        setComboMax(COMBO_BACK_TRIANGLE, 1);
        setCombo(COMBO_BACK_CROSS, 0, PL_SKILL_BARREL_ROLL_KICK, 0);
        setComboMax(COMBO_BACK_CROSS, 1);
    }
    setGodReel(COMMAND_DIVINE_SMASH);
    setGodReel(COMMAND_GOD_STOMP);
    setGodReel(COMMAND_LA_BOMBA);
    setGodReel(COMMAND_BALL_BUSTER);
    setGodReel(COMMAND_DEAD_PAN);
    setGodReel(COMMAND_SHOCKWAVE);
    setGodReel(COMMAND_GROVEL);
    setGodReel(COMMAND_WILD_PITCH);
}

void cCoreSave::setComboST(u8 num) {
    if (m_pSave) {
        if (num >= 1 && num <= COMBO_ST_MAX) {
            m_pSave->m_ComboST = num;
        }
    }
}

void cCoreSave::addComboST(u8 num) {
    if (m_pSave) {
        m_pSave->m_ComboST += num;
        if (m_pSave->m_ComboST > COMBO_ST_MAX) {
            m_pSave->m_ComboST = COMBO_ST_MAX;
        }
    }
}

int cCoreSave::getComboST() {
    if (!m_pSave) {
        return 0;
    }
    if (Sys.m_Flag58c[2] & cSys::FLAG594_COMBO_ST_MAX) {
        m_pSave->m_ComboST = COMBO_ST_MAX;
    }
    return m_pSave->m_ComboST;
}

void cCoreSave::setField0x88(s16 value) {
    if ((u16)value < 1000) {
        m_pSave->field_0x88 = value;
    }
}

void cCoreSave::clearKillEmNum() {
    if (m_pSave) {
        for (u32 i = 0; i < GAME_LEVEL_NUM; i++) {
            m_pSave->m_KillEmNum[i] = 0;
        }
    }
}

s16 cCoreSave::getKillEmNum(int level) {
    if (!m_pSave) {
        return 0;
    }
    level--;
    if (level < 0) {
        return 0;
    }
    if (level >= GAME_LEVEL_NUM) {
        return 0;
    }
    return m_pSave->m_KillEmNum[level];
}

void cCoreSave::addKillEmNum() {
    if (m_pSave) {
        int level = getGameLevel() - 1;
        if (level < 0) {
            return;
        }
        if (level >= GAME_LEVEL_NUM) {
            return;
        }
        m_pSave->m_KillEmNum[level]++;
        m_pSave->m_AllKillEmNum[level]++;
    }
}

void cCoreSave::clearKillNpcNum() {
    if (m_pSave) {
        m_pSave->m_KillNpcNum = 0;
    }
}

s16 cCoreSave::getKillNpcNum() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_KillNpcNum;
}

void cCoreSave::addKillNpcNum() {
    if (m_pSave) {
        m_pSave->m_KillNpcNum++;
        m_pSave->m_AllKillNpcNum++;
    }
}

void cCoreSave::addContinueNum() {
    if (m_pSave) {
        m_pSave->m_ContinueNum++;
        m_pSave->m_AllContinueNum++;
    }
}

u16 cCoreSave::getContinueNum() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_ContinueNum;
}

void cCoreSave::initContinueNum() {
    if (m_pSave) {
        m_pSave->m_ContinueNum = 0;
    }
}

void cCoreSave::setContinueNum(u16 num) {
    if (m_pSave) {
        m_pSave->m_ContinueNum = num;
    }
}

void cCoreSave::setClearStage(u16 stage) {
    if (m_pSave) {
        u32 clear = 0;
        for (u32 i = 0; i <= stage; i++) {
            clear |= 1 << i;
        }
        m_pSave->m_ClearStage = clear;
    }
}

int cCoreSave::ckClearStage(u16 stage) {
    if (!m_pSave) {
        return 0;
    }
    if (stage > STAGE_NUM) {
        return 0;
    }
    if (Sys.m_Flag58c[4] & cSys::FLAG59C_CLEAR_STAGE) {
        return 1;
    }
    if (m_pSave->m_ClearStage & (1 << stage)) {
        return 1;
    }
    return 0;
}

s8 cCoreSave::getNextStage() {
    if (!m_pSave) {
        return 0;
    }
    u8 stage;
    for (stage = 1; stage < STAGE_NUM; stage++) {
        if (!CoreSave.ckClearStage(stage)) {
            break;
        }
    }
    return stage;
}

void cCoreSave::clearClearStage() {
    if (m_pSave) {
        m_pSave->m_ClearStage = 0;
    }
}

u8 cCoreSave::getCostumeNo() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_CostumeNo;
}

u8 cCoreSave::getCostumeNoOld() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_CostumeNoOld;
}

void cCoreSave::setCostumeNo(u8 no) {
    if (m_pSave) {
        m_pSave->m_CostumeNoOld = m_pSave->m_CostumeNo;
        m_pSave->m_CostumeNo = no;
    }
}

void cCoreSave::initCostumeNo(u8 no) {
    if (m_pSave) {
        m_pSave->m_CostumeNo = no;
        m_pSave->m_CostumeNoOld = no;
    }
}

void cCoreSave::setPaper() {
    if (m_pSave) {
        m_pSave->m_Paper = 1;
    }
}

void cCoreSave::clearPaper() {
    if (m_pSave) {
        m_pSave->m_Paper = 0;
    }
}

int cCoreSave::ckPaper() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_Paper != 0;
}

void cCoreSave::setReelCommand(u8 no, eCommandNo command) {
    if (m_pSave && no < CORE_SAVE::REEL_COMMAND_NUM) {
        m_pSave->m_ReelCommand[no] = command;
    }
}

int cCoreSave::getReelCommand(u8 no) {
    if (!m_pSave) {
        return COMMAND_NO_NUM;
    }
    if (no >= CORE_SAVE::REEL_COMMAND_NUM) {
        return COMMAND_NO_NUM;
    }
    return m_pSave->m_ReelCommand[no];
}

int cCoreSave::isReelCommand(eCommandNo command) {
    if (!m_pSave) {
        return 0;
    }
    for (u32 i = 0; i < CORE_SAVE::REEL_COMMAND_NUM; i++) {
        if (m_pSave->m_ReelCommand[i] == command) {
            return 1;
        }
    }
    return 0;
}

int cCoreSave::getReelCommandFree() {
    if (!m_pSave) {
        return -1;
    }
    s8 i;
    for (i = 0; i < CORE_SAVE::REEL_COMMAND_NUM; i++) {
        if (m_pSave->m_ReelCommand[i] == COMMAND_NO_NUM) {
            break;
        }
    }
    if (i == CORE_SAVE::REEL_COMMAND_NUM) {
        return -1;
    }
    return i;
}

void cCoreSave::initReelCommand() {
    if (m_pSave) {
        for (u32 i = 0; i < CORE_SAVE::REEL_COMMAND_NUM; i++) {
            m_pSave->m_ReelCommand[i] = COMMAND_NO_NUM;
        }
        setReelCommand(0, COMMAND_DIVINE_SMASH);
        setReelCommand(1, COMMAND_GOD_STOMP);
        setReelCommand(2, COMMAND_LA_BOMBA);
        setReelCommand(3, COMMAND_BALL_BUSTER);
        setReelCommand(4, COMMAND_SHOCKWAVE);
        setReelCommand(5, COMMAND_WILD_PITCH);
    }
}

void cCoreSave::clearMenuFlag() {
    if (m_pSave) {
        m_pSave->m_MenuFlag = 0;
    }
}

void cCoreSave::setMenuFlag(int no) {
    if (m_pSave) {
        m_pSave->m_MenuFlag |= 1 << no;
    }
}

int cCoreSave::ckMenuFlag(int no) {
    if (!m_pSave) {
        return 0;
    }
    if (m_pSave->m_MenuFlag & (1 << no)) {
        return 1;
    }
    return 0;
}

void cCoreSave::setCasinoTicketNum(int num) {
    if (m_pSave) {
        m_pSave->m_CasinoTicketNum = num;
        if (m_pSave->m_CasinoTicketNum > KEY_NUM_MAX) {
            m_pSave->m_CasinoTicketNum = KEY_NUM_MAX;
        }
        if (m_pSave->m_CasinoTicketNum < 0) {
            m_pSave->m_CasinoTicketNum = 0;
        }
    }
}

int cCoreSave::getCasinoTicketNum() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_CasinoTicketNum;
}

void cCoreSave::addCasinoTicket(int num) {
    if (m_pSave) {
        m_pSave->m_CasinoTicketNum += num;
        if (m_pSave->m_CasinoTicketNum > KEY_NUM_MAX) {
            m_pSave->m_CasinoTicketNum = KEY_NUM_MAX;
        }
        if (m_pSave->m_CasinoTicketNum < 0) {
            m_pSave->m_CasinoTicketNum = 0;
        }
    }
}

void cCoreSave::clearFightingRingClearFlag() {
    if (m_pSave) {
        memset(m_pSave->m_FightingRingClear, 0, sizeof(m_pSave->m_FightingRingClear));
    }
}

void cCoreSave::SetFightingRingClearFlag(u32 no, bool clear) {
    if (m_pSave) {
        u32 word = no >> 5;
        u32 bit = no & 31;
        if (word < CORE_SAVE::FIGHTING_RING_WORD_NUM) {
            if (clear) {
                m_pSave->m_FightingRingClear[word] |= 1 << bit;
            } else {
                m_pSave->m_FightingRingClear[word] &= ~(1 << bit);
            }
        }
    }
}

int cCoreSave::CkFightingRingClearFlag(u32 no) {
    if (!m_pSave) {
        return 0;
    }
    u32 word = no >> 5;
    u32 bit = no & 31;
    if (word >= CORE_SAVE::FIGHTING_RING_WORD_NUM) {
        return 0;
    }
    return (m_pSave->m_FightingRingClear[word] & (1 << bit)) != 0;
}

void cCoreSave::SetFightingRingEmListNo(int no) {
    if (m_pSave) {
        m_pSave->m_FightingRingEmListNo = no;
    }
}

int cCoreSave::GetFightingRingEmListNo() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_FightingRingEmListNo;
}

void cCoreSave::clearAllKillEmNum() {
    if (m_pSave) {
        for (u32 i = 0; i < GAME_LEVEL_NUM; i++) {
            m_pSave->m_AllKillEmNum[i] = 0;
        }
    }
}

u16 cCoreSave::getAllKillEmNum(int level) {
    if (!m_pSave) {
        return 0;
    }
    level--;
    if (level < 0) {
        return 0;
    }
    if (level >= GAME_LEVEL_NUM) {
        return 0;
    }
    return m_pSave->m_AllKillEmNum[level];
}

void cCoreSave::clearAllKillNpcNum() {
    if (m_pSave) {
        m_pSave->m_AllKillNpcNum = 0;
    }
}

u16 cCoreSave::getAllKillNpcNum() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_AllKillNpcNum;
}

void cCoreSave::clearAllContinueNum() {
    if (m_pSave) {
        m_pSave->m_AllContinueNum = 0;
    }
}

u16 cCoreSave::getAllContinueNum() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_AllContinueNum;
}

void cCoreSave::clearAllStageTime() {
    if (m_pSave) {
        m_pSave->m_AllStageTime = 0;
    }
}

void cCoreSave::addAllStageTime(u32 time) {
    if (m_pSave) {
        m_pSave->m_AllStageTime += time;
    }
}

void cCoreSave::getAllStageTime(u32 *hour, u32 *min, u32 *sec) {
    if (m_pSave) {
        u32 time = m_pSave->m_AllStageTime;
        u32 h = time / (30 * 60 * 60);
        time -= h * (30 * 60 * 60);
        u32 m = time / (30 * 60);
        time -= m * (30 * 60);
        u32 s = time / 30;
        if (hour) {
            *hour = h;
        }
        if (min) {
            *min = m;
        }
        if (sec) {
            *sec = s;
        }
    }
}

void cCoreSave::offBossBar() {
    if (m_pSave) {
        m_pSave->m_Option &= ~CORE_SAVE::OPTION_BOSS_BAR;
    }
}

void cCoreSave::onBossBar() {
    if (m_pSave) {
        m_pSave->m_Option |= CORE_SAVE::OPTION_BOSS_BAR;
    }
}

int cCoreSave::isBossBar() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_Option & CORE_SAVE::OPTION_BOSS_BAR;
}

void cCoreSave::SetOliviaCostumeNo(u32 no) {
    if (m_pSave) {
        m_pSave->m_OliviaCostumeNo = no;
    }
}

int cCoreSave::GetOliviaCostumeNo() {
    if (!m_pSave) {
        return 0;
    }
    return m_pSave->m_OliviaCostumeNo;
}
