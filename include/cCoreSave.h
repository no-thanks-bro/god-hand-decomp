#ifndef CCORESAVE_H
#define CCORESAVE_H

#include "fpu.h"
#include "types.h"
#include "cEvent.h"
#include "objId.h"
#include "vec.h"

/* GUESS: the names of the values; a skill and a command can be negative, a difficulty can not */
/* the blows of the player, with the names that the game shows for them */
enum PL_SKILL {
    PL_SKILL_NONE = -1,
    PL_SKILL_LEFT_JAB_1 = 0x0,
    PL_SKILL_LEFT_JAB_2 = 0x1,
    PL_SKILL_LEFT_JAB_3 = 0x2,
    PL_SKILL_MACH_SPEED_JAB_1 = 0x3,
    PL_SKILL_STRAIGHT_1 = 0x4,
    PL_SKILL_STRAIGHT_2 = 0x5,
    PL_SKILL_STRAIGHT_3 = 0x6,
    PL_SKILL_LONG_STRAIGHT_1 = 0x7,
    PL_SKILL_LONG_STRAIGHT_2 = 0x8,
    PL_SKILL_LONG_STRAIGHT_3 = 0x9,
    PL_SKILL_LEFT_HOOK_1 = 0xA,
    PL_SKILL_LEFT_HOOK_2 = 0xB,
    PL_SKILL_LEFT_HOOK_3 = 0xC,
    PL_SKILL_UPPERCUT_1 = 0xD,
    PL_SKILL_UPPERCUT_2 = 0xE,
    PL_SKILL_UPPERCUT_3 = 0xF,
    PL_SKILL_CHOP = 0x10,
    PL_SKILL_ELBOW_SPIN_1 = 0x11,
    PL_SKILL_ELBOW_SPIN_2 = 0x12,
    PL_SKILL_ELBOW_SPIN_3 = 0x13,
    PL_SKILL_PAY_UP = 0x14,
    PL_SKILL_REALLY_PAY_UP = 0x15,
    PL_SKILL_PAY_UP_NOW = 0x16,
    PL_SKILL_PIMP_HAND = 0x17,
    PL_SKILL_PIMP_SMACK = 0x18,
    PL_SKILL_GODLY_SMACK = 0x19,
    PL_SKILL_LOW_KICK_1 = 0x1A,
    PL_SKILL_LOW_KICK_2 = 0x1B,
    PL_SKILL_GODLY_LOW_KICK = 0x1C,
    PL_SKILL_RIGHT_ROUNDHOUSE_1 = 0x1D,
    PL_SKILL_RIGHT_ROUNDHOUSE_2 = 0x1E,
    PL_SKILL_RIGHT_ROUNDHOUSE_3 = 0x1F,
    PL_SKILL_LEFT_ROUNDHOUSE = 0x20,
    PL_SKILL_SPINNING_BACKFIST = 0x21,
    PL_SKILL_BACKFIST_STRIKE_1 = 0x22,
    PL_SKILL_DOUBLE_SPIN_KICK = 0x23,
    PL_SKILL_MULE_KICK = 0x24,
    PL_SKILL_HIGH_SIDE_KICK_1 = 0x25,
    PL_SKILL_ROLLING_SOBAT = 0x26,
    PL_SKILL_HAYMAKER_1 = 0x27,
    PL_SKILL_HIGH_KICK = 0x28,
    PL_SKILL_KNEE_STRIKE = 0x29,
    PL_SKILL_HIGH_SNAP_KICK = 0x2A,
    PL_SKILL_TRIPLE_SIDE_KICK = 0x2B,
    PL_SKILL_FLYING_TRIPLE = 0x2C,
    PL_SKILL_STEP_BACK_KICK = 0x2D,
    PL_SKILL_FIST_OF_JUSTICE = 0x2E,
    PL_SKILL_REVERSE_SWEEP = 0x2F,
    PL_SKILL_BACK_ROUNDHOUSE = 0x30,
    PL_SKILL_SPINNING_SOBAT = 0x31,
    PL_SKILL_SOMERSAULT = 0x32,
    PL_SKILL_ONE_TWO_PUNCH = 0x33,
    PL_SKILL_BARREL_ROLL_KICK = 0x34,
    PL_SKILL_EXPERT_SOBAT = 0x35,
    PL_SKILL_DASHING_SOBAT = 0x36,
    PL_SKILL_HAND_PLANT_KICK = 0x37,
    PL_SKILL_HIGH_CROSS_KICK = 0x38,
    PL_SKILL_FLYING_KNEE = 0x39,
    PL_SKILL_ELBOW_VORTEX = 0x3A,
    PL_SKILL_FOREARM_SMASH_1 = 0x3B,
    PL_SKILL_PALM_SMASH = 0x3C,
    PL_SKILL_REVERSE_HELL_KICK = 0x3D,
    PL_SKILL_DOUBLE_SNAP_KICK = 0x3E,
    PL_SKILL_SUGAR_GENE_COMBO = 0x3F,
    PL_SKILL_FLOATING_BUTTERFLY = 0x40,
    PL_SKILL_STINGING_BEE = 0x41,
    PL_SKILL_PUNCH_RUSH = 0x42,
    PL_SKILL_CHIN_MUSIC = 0x43,
    PL_SKILL_INVINCIBLE_FIST = 0x44,
    PL_SKILL_RIGHT_HIGH_KNEE = 0x45,
    PL_SKILL_DRUNKEN_TWIST = 0x46,
    PL_SKILL_DRUNKEN_FIST_1 = 0x47,
    PL_SKILL_DRUNKEN_SWEEP = 0x48,
    PL_SKILL_TOE_TOUCH_KICK = 0x49,
    PL_SKILL_DRUNKEN_FALL = 0x4A,
    PL_SKILL_HEEL_DROP = 0x4B,
    PL_SKILL_SIDE_SWIPE = 0x4C,
    PL_SKILL_CHIN_ROCKER = 0x4D,
    PL_SKILL_ROCKET_UPPERCUT = 0x4E,
    PL_SKILL_OVERHEAD_BLOW = 0x4F,
    PL_SKILL_STOMPING_FIST = 0x50,
    PL_SKILL_RIGHT_TWISTER = 0x51,
    PL_SKILL_LEFT_TWISTER = 0x52,
    PL_SKILL_HALF_MOON_KICK = 0x53,
    PL_SKILL_GUARD_BREAKER_1 = 0x54,
    PL_SKILL_CHARGED_PUNCH_1 = 0x55,
    PL_SKILL_SHORT_UPPERCUT_1 = 0x56,
    PL_SKILL_SHORT_UPPERCUT_2 = 0x57,
    PL_SKILL_SHORT_UPPERCUT_3 = 0x58,
    PL_SKILL_RIGHT_HOOK_1 = 0x59,
    PL_SKILL_RIGHT_HOOK_2 = 0x5A,
    PL_SKILL_RIGHT_HOOK_3 = 0x5B,
    PL_SKILL_GRANNY_SMACKER = 0x5C,
    PL_SKILL_YES_MAN_KABLAAM = 0x5D,
    PL_SKILL_JAB_OF_GOD = 0x5E,
    PL_SKILL_GODLY_STRAIGHT = 0x5F,
    PL_SKILL_GOD_HOOK = 0x60,
    PL_SKILL_GOD_UPPERCUT = 0x61,
    PL_SKILL_GODLY_CHOP = 0x62,
    PL_SKILL_FIST_OF_GOD = 0x63,
    PL_SKILL_HIGH_SIDE_KICK_2 = 0x64,
    PL_SKILL_HIGH_SIDE_KICK_3 = 0x65,
    PL_SKILL_MACH_SPEED_JAB_2 = 0x66,
    PL_SKILL_FOREARM_SMASH_2 = 0x67,
    PL_SKILL_HAYMAKER_2 = 0x68,
    PL_SKILL_HAYMAKER_OF_GOD = 0x69,
    PL_SKILL_GUARD_BREAKER_2 = 0x6A,
    PL_SKILL_GOD_BREAKER = 0x6B,
    PL_SKILL_BACKFIST_STRIKE_2 = 0x6C,
    PL_SKILL_DRUNKEN_FIST_2 = 0x6D,
    PL_SKILL_CHARGED_PUNCH_2 = 0x6E,
    PL_SKILL_CHARGED_PUNCH_3 = 0x6F,
    PL_SKILL_CHARGED_PUNCH_4 = 0x70,
    PL_SKILL_GOD_CHARGED_PUNCH = 0x71,
    PL_SKILL_NUM = 0x72
};

/* the blows of the god reel, in the same way */
enum eCommandNo {
    COMMAND_NO_NONE = -1,
    COMMAND_GOD_CHARGE = 0,
    COMMAND_DIVINE_SMASH = 1,
    COMMAND_GOD_STOMP = 2,
    COMMAND_LA_BOMBA = 3,
    COMMAND_DAISY_CUTTER = 4,
    COMMAND_DRAGON_KICK = 5,
    COMMAND_SHAOLIN_BLAST = 6,
    COMMAND_BALL_BUSTER = 7,
    COMMAND_ZEN_REVIVAL = 8,
    COMMAND_ENLIGHTENMENT = 9,
    COMMAND_100_FISTS = 10,
    COMMAND_DEAD_PAN = 11,
    COMMAND_CRESCENT_KICK = 12,
    COMMAND_HEAD_SLICER = 13,
    COMMAND_SHOCKWAVE = 14,
    COMMAND_GROVEL = 15,
    COMMAND_ONE_INCH_PUNCH = 16,
    COMMAND_HOME_RUN_GOD = 17,
    COMMAND_KUNG_FU_SAMBA = 18,
    COMMAND_KUNG_FU_TANGO = 19,
    COMMAND_DISCOMBOBULATOR = 20,
    COMMAND_FACE_RUNNER = 21,
    COMMAND_TYPHOON_KICK = 22,
    COMMAND_WILD_PITCH = 23,
    COMMAND_DOUBLE_SHAOLIN = 24,
    COMMAND_CHAIN_YANKER = 25,
    COMMAND_DIVINE_SMASH_2 = 26,
    COMMAND_GOD_STOMP_2 = 27,
    COMMAND_LA_BOMBA_2 = 28,
    COMMAND_SHOCKWAVE_2 = 29,
    COMMAND_SPIRIT_OF_GOD = 30,
    COMMAND_NO_NUM = 0x1F /* in m_ReelCommand: none */
};

enum eDifficulty {
    DIFFICULTY_EASY,
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD
};

/* cCoreSave::getGameLevel. GUESS: the names; the screen shows 4 as 3, and 5 with a picture of its own. 4 never comes out of the points */
enum eGameLevel {
    GAME_LEVEL_1 = 1,
    GAME_LEVEL_2 = 2,
    GAME_LEVEL_3 = 3,
    GAME_LEVEL_4 = 4,
    GAME_LEVEL_MAX = 5
};

/* they count from 1 */
enum {
    GAME_STAGE_NUM = 8
};

/* the series of blows by their button; with the stick away from the enemy: BACK. GUESS: the names */
enum eComboNo {
    COMBO_SQUARE = 0,
    COMBO_TRIANGLE = 1,
    COMBO_CROSS = 2,
    COMBO_BACK_SQUARE = 3,
    COMBO_BACK_TRIANGLE = 4,
    COMBO_BACK_CROSS = 5,
    COMBO_NUM = 6
};

/* GUESS: the names of the type and of the member; cOmItem has two of them */
struct ITEM_FLAG {
    ITEM_FLAG() { m_Flag = 0; }
    ~ITEM_FLAG() {}

    u8 m_Flag; /* 0x0 */
};

#define ITEM_POS_SCALE 10.0f /* in ITEM_SAVE */
#define ITEM_POS_UNIT 0.1f    /* and back */

/* an item that lies in a room that is remembered
   GUESS: the names of the three types of this file without functions, and of their members */
struct ITEM_SAVE {
    u16 getNo() { return m_No; }
    u16 getRoomNo() { return m_RoomNo; }
    u16 getObjId() { return m_ObjId; }
    u16 getDropItem() { return m_DropItem; }
    f32 getPosX() { return itof(m_Pos[0]) * ITEM_POS_UNIT; }
    f32 getPosY() { return itof(m_Pos[1]) * ITEM_POS_UNIT; }
    f32 getPosZ() { return itof(m_Pos[2]) * ITEM_POS_UNIT; }
    f32 getAngY() { return itof(m_AngY) * 2.0f * (PI / 180.0f); }
    void setNo(u16 no) { m_No = no; }
    void setRoomNo(u16 no) { m_RoomNo = no; }
    void setObjId(u16 id) { m_ObjId = id; }
    void setPosX(f32 x) { m_Pos[0] = ftoi(x * ITEM_POS_SCALE); }
    void setPosY(f32 y) { m_Pos[1] = ftoi(y * ITEM_POS_SCALE); }
    void setPosZ(f32 z) { m_Pos[2] = ftoi(z * ITEM_POS_SCALE); }
    void setAngY(f32 ang) { m_AngY = ftoi(ang * (180.0f / PI) * 0.5f); }
    void setDropItem(int id) { m_DropItem = id; }
    void setFlag(const ITEM_FLAG &flag) { m_Flag = flag; }

    u16 m_RoomNo;     /* 0x0 0xFFFF: free */
    u16 m_ObjId;      /* 0x2 eObjId */
    ITEM_FLAG m_Flag; /* 0x4 of the cOmItem */
    s8 m_AngY;        /* 0x5 in steps of two degrees */
    u16 m_No;         /* 0x6 counted up with each item */
    s16 m_Pos[3];     /* 0x8 in 1/10 */
    u16 m_DropItem;   /* 0xE eObjId, 0xFFFF = none */
};

/* one of the series of blows that the player puts together */
struct COMBO_SAVE {
    int m_Skill[6]; /* 0x00 PL_SKILL */
    s8 m_Lv[6];     /* 0x18 */
    int m_Max;      /* 0x20 how many blows it can have */
};

/* GUESS: the names of the type and of the member */
struct CORE_SAVE_FLAG {
    /* the numbers of the bits */
    enum {
        START_STAGE_INIT = 0 /* the next room begins with cGame::STEP_STAGE_INIT, once */
    };

    CORE_SAVE_FLAG() { m_Flag = 0; }

    u32 m_Flag; /* 0x0 */
};

struct CORE_SAVE {
    /* the sizes of the arrays */
    enum {
        ADD_GOLD_MAX = 16,
        KEY_ITEM_NUM = 4,
        REEL_COMMAND_NUM = 10,
        SKILL_MAX = 128,
        FIGHTING_RING_WORD_NUM = 4
    };
    /* the numbers of some bits of m_Flag */
    enum {
        /* cEmad is gone from this room for good */
        BIT_EMAD_R802 = 6,
        BIT_EMAD_R701 = 7,
        BIT_EMAD_R607 = 8,
        BIT_EMAD_R503 = 9,
        BIT_EMAD_R404 = 10,
        BIT_EMAD_R300 = 11,
        BIT_EMAD_R204 = 12,
        BIT_EMAD_R102 = 13,
        BIT_EMAD_R105 = 14,
        BIT_COLISEUM = 26,
        BIT_UFO_END = 28,
        BIT_DARK_OFF = 30
    };
    enum eFlag {
        FLAG_R806_OPENING = 0x10000, /* the first scene of r806 was shown */
        FLAG_COLISEUM_LAST = 0x800000, /* GUESS: the last battle of the arena is in its list */
        FLAG_WARM_UP_MESS = 0x1000000,  /* GUESS: the names; r000 has shown its text for the room to try blows */
        FLAG_COLISEUM_MESS = 0x2000000, /* and the one for the battles of the arena */
        FLAG_COLISEUM = 0x4000000,    /* GUESS: a battle of the arena is on */
        FLAG_COLISEUM_BONUS = 0x20000, /* the gold for the first forty battles was given */
        FLAG_COLISEUM_ALL = 0x400000, /* all battles of the arena were won */
        FLAG_UFO_END = 0x10000000,    /* the UFO of r501 was shot down */
        FLAG_R501_NO_NPC = 0x20000000, /* nobody was left at the end of r501: r503 has no one to help */
        FLAG_DARK_OFF = 0x40000000,   /* cEmManage ends the dark world; GUESS: this name and the next */
        FLAG_DARK_ON = 0x80000000,    /* and begins it; a scene asks for it */
        FLAG_CASINO_TICKET = 0x8000000 /* the first ticket was won, its text was shown */
    };

    enum eOption {
        OPTION_BOSS_BAR = 1 /* GUESS: the bars of the bosses are drawn */
    };

    u32 m_GlobalTime;                                /* 0x0000 */
    u32 m_StageTime;                                 /* 0x0004 */
    u32 m_SaveCount;                                 /* 0x0008 999 at most */
    u16 m_RoomNo;                                    /* 0x000C */
    u16 m_LastRoomNo;                                /* 0x000E the room before m_RoomNo */
    u16 m_ClearNum;                                  /* 0x0010 99 at most */
    u16 m_ContinueNum;                               /* 0x0012 */
    u32 m_Flag;                                      /* 0x0014 eFlag */
    int field_0x18;                                  /* 0x0018 */
    s16 m_GameLevelPoint;                            /* 0x001C */
    s8 m_LevelKeep;                                  /* 0x001E so often the level stays when there are not enough points for it */
    s8 m_Difficulty;                                 /* 0x001F eDifficulty */
    int m_Gold;                                      /* 0x0020 999999 at most */
    int m_AddGoldNum;                                /* 0x0024 */
    int m_AddGold[ADD_GOLD_MAX];                     /* 0x0028 the last amounts that addGold got */
    int m_KeyCardNum;                                /* 0x0068 0 to 9 */
    int m_KeyNum;                                    /* 0x006C 0 to 9 */
    int m_KeyItemNum[KEY_ITEM_NUM];                  /* 0x0070 each 0 to 9 */
    int m_VitalMax;                                  /* 0x0080 */
    int m_Vital;                                     /* 0x0084 */
    s16 field_0x88;                                  /* 0x0088 */
    u8 m_ComboST;                                    /* 0x008A 1 to 6 */
    s16 m_KillEmNum[5];                              /* 0x008C for each level of the game */
    s16 m_KillNpcNum;                                /* 0x0096 */
    u8 m_ReelCommand[REEL_COMMAND_NUM];              /* 0x0098 eCommandNo, 0x1F = none */
    u32 m_ClearStage;                                /* 0x00A4 one bit for each stage */
    u8 m_GodItem[6];                                 /* 0x00A8 */
    u8 m_CostumeNo;                                  /* 0x00AE */
    u8 m_CostumeNoOld;                               /* 0x00AF */
    s8 m_Skill[SKILL_MAX];                           /* 0x00B0 for each PL_SKILL */
    u32 m_GodReel;                                   /* 0x0130 one bit for each eCommandNo */
    u8 m_ShopItem[32];                               /* 0x0134 */
    u8 m_VitalItem;                                  /* 0x0154 0 to 13 */
    u8 m_TensionItem;                                /* 0x0155 0 to 5 */
    u8 m_ReelItem;                                   /* 0x0156 so many of m_GodItem can be used */
    u8 m_Paper;                                      /* 0x0157 */
    u8 m_CasinoDoorNo;                               /* 0x0158 this and the next six: cDoor::m_CasinoJump */
    u8 m_CasinoKind;                                 /* 0x0159 DOOR_JUMP::m_Kind */
    u16 m_CasinoRoomNo;                              /* 0x015A */
    f32 m_CasinoPosX;                                /* 0x015C */
    f32 m_CasinoPosY;                                /* 0x0160 */
    f32 m_CasinoPosZ;                                /* 0x0164 */
    f32 m_CasinoAngY;                                /* 0x0168 */
    u32 m_CasinoFlag;                                /* 0x016C DOOR_JUMP::m_Flag */
    int m_SoundOutMode;                              /* 0x0170 */
    int m_Vibration;                                 /* 0x0174 */
    int m_Language;                                  /* 0x0178 cSys::m_Language */
    u8 field_0x17c[0x4];                             /* 0x017C */
    EVENT_RESERVE m_EventReserve;                    /* 0x0180 */
    COMBO_SAVE m_Combo[COMBO_NUM];                   /* 0x01B0 eComboNo */
    u16 m_ItemNo;                                    /* 0x0288 m_No of the next item */
    ITEM_SAVE m_Item[128];                           /* 0x028A */
    u8 field_0xa8a[0x102];                           /* 0x0A8A */
    CORE_SAVE_FLAG m_StartFlag;                      /* 0x0B8C GUESS: START_... */
    u32 m_MenuFlag;                                  /* 0x0B90 one bit for each number */
    int m_CasinoTicketNum;                           /* 0x0B94 0 to 9 */
    u32 m_FightingRingClear[FIGHTING_RING_WORD_NUM]; /* 0x0B98 one bit for each battle of the arena */
    int m_FightingRingEmListNo;                      /* 0x0BA8 the battle of the arena that was chosen */
    u16 m_AllKillEmNum[5];                           /* 0x0BAC like m_KillEmNum, over all stages */
    u16 m_AllKillNpcNum;                             /* 0x0BB6 */
    u16 m_AllContinueNum;                            /* 0x0BB8 */
    u16 m_Option;                                    /* 0x0BBA eOption */
    u32 m_AllStageTime;                              /* 0x0BBC */
    u32 m_OliviaCostumeNo;                           /* 0x0BC0 */
    u8 field_0xbc4[0x8DC];                           /* 0x0BC4 */
    /* size 0x14A0 */
};

/* what the game remembers of the player: written to the memory card */
/* the clothes of the player, CORE_SAVE::m_CostumeNo; ..._END: without the Godhand, after the last battle */
enum eCostume {
    COSTUME_ORIGINAL,
    COSTUME_ORIGINAL_END,
    COSTUME_DEVIL_HAND,
    COSTUME_DEVIL_HAND_END,
    COSTUME_KARATE,
    COSTUME_KARATE_END,
    COSTUME_CARNIVAL,
    COSTUME_CARNIVAL_END
};

/* those of the woman, m_OliviaCostumeNo */
enum eOliviaCostume {
    OLIVIA_COSTUME_ORIGINAL,
    OLIVIA_COSTUME_BUNNY
};

class cCoreSave {
public:
    void systemInit();
    void gameInit();
    void gameInitEasy();
    void gameInitNormal();
    void gameInitHard();
    void stageInit();
    void saveState(bool all); /* from the objects of the game into m_pSave; all false: only the place and the vital */
    void saveWorldTime();
    void countSave();
    void saveRoomNo();
    void loadState(bool all); /* and back; all false: nothing happens */
    void saveVibration();
    void loadVibration();
    void saveSoundOutMode();
    void loadSoundOutMode();
    void saveLanguage();
    void loadLanguage();
    void saveCasinoJump();
    void loadCasinoJump();
    void clearEventReserve();
    EVENT_RESERVE *getEventReserve();
    int getGameLevel();
    f32 getGameLevelRate(); /* how far the points are on the way to the next level, 0 to 1 */
    void setGameLevel(int level);
    void lowerGameLevel();
    void addGameLevelPoint(int point);
    void GameLevelUp();
    s16 getGameLevelPoint();
    void setGameLevelPoint(s16 point);
    void setGameDifficulty(eDifficulty difficulty);
    int getGameDifficulty();
    bool isHard() { return getGameDifficulty() == DIFFICULTY_HARD; } /* GUESS: the name */
    void setClearNum(u16 num);
    u16 getClearNum();
    bool isGameClear() { return getClearNum() != 0; } /* GUESS: the name. The game was finished at least once */
    void setGold(int gold);
    int getGold();
    void addGold(int gold, bool clear);
    void initAddGold();
    int getAddGold(int no);
    int getAddGoldNum();
    void subGold(int gold);
    int isGoldMax();
    void setKeyCardNum(int num);
    int getKeyCardNum();
    void addKeyCard(int num);
    void setKeyNum(int num);
    int getKeyNum();
    void addKey(int num);
    void setKeyItemNum(int no, int num); /* GUESS: the names of these two */
    void addKeyItem(int no, int num);
    void clearGodItem();
    int addGodItem(u8 item);
    int getGodItemNum();
    void useGodItem();
    int getGodItem();
    /* GUESS: the names of the three */
    int getSoundOutMode() { return m_pSave->m_SoundOutMode; }
    int getVibration() { return m_pSave->m_Vibration; }
    u16 getOption() { return m_pSave->m_Option; }
    int getVital();
    int getVitalMax();
    void setVital(int vital);
    void calcVitalMax();
    int addShopItem(int no, int num); /* GUESS: the names of these two; 0: there are 255, more is not possible */
    int getShopItem(int no);
    void setVitalItem(u8 num);
    void addVitalItem(u8 num);
    void setTensionItem(u8 num);
    void addTensionItem(u8 num);
    void setReelItem(u8 num);
    void addReelItem(u8 num);
    int getVitalItem();
    int getTensionItem();
    s16 getReelItem();
    void setSkill(PL_SKILL skill, s8 value);
    int getSkill(PL_SKILL skill);
    void initSaveItem();
    int addSaveItem(eObjId id, const cVec *pos, const cVec *ang, int dropItem, const ITEM_FLAG &flag); /* the number of the item, 0: not remembered */
    void updateSaveItem(u16 no, const cVec *pos, const cVec *ang, int dropItem, const ITEM_FLAG &flag);
    void deleteSaveItem(u16 no);
    void createSaveItem(); /* the items of this room */
    void translateSaveItem(u16 roomTo, u16 roomFrom, const cMatrix &mtx);
    int getCombo(u32 combo, u32 no);
    int getComboLv(u32 combo, u32 no);
    void setCombo(u32 combo, u32 no, PL_SKILL skill, s8 lv);
    int getComboMax(u32 combo);
    void setComboMax(u32 combo, int max);
    void setGodReel(eCommandNo no);
    int ckGodReel(eCommandNo no);
    void initCombo();
    void setComboST(u8 num);
    void addComboST(u8 num);
    int getComboST();
    void clearKillEmNum();
    s16 getKillEmNum(int level);
    void addKillEmNum();
    void clearKillNpcNum();
    s16 getKillNpcNum();
    void addKillNpcNum();
    void addContinueNum();
    u16 getContinueNum();
    void initContinueNum();
    void setContinueNum(u16 num);
    void setClearStage(u16 stage);
    int ckClearStage(u16 stage);
    s8 getNextStage(); /* the first one that is not cleared, 1 to 8 */
    void clearClearStage();
    u8 getCostumeNo();
    u8 getCostumeNoOld();
    void setCostumeNo(u8 no);
    void initCostumeNo(u8 no);
    void setPaper();
    void clearPaper();
    int ckPaper();
    void setReelCommand(u8 no, eCommandNo command);
    int getReelCommand(u8 no);
    int isReelCommand(eCommandNo command);
    int getReelCommandFree(); /* -1: all have a command */
    void initReelCommand();
    void clearMenuFlag(); /* GUESS: the names of these three */
    void setMenuFlag(int no);
    int ckMenuFlag(int no);
    void setCasinoTicketNum(int num);
    int getCasinoTicketNum();
    void addCasinoTicket(int num);
    void clearFightingRingClearFlag();
    void SetFightingRingClearFlag(u32 no, bool clear);
    int CkFightingRingClearFlag(u32 no);
    void SetFightingRingEmListNo(int no);
    int GetFightingRingEmListNo();
    void clearAllKillEmNum();
    u16 getAllKillEmNum(int level);
    void clearAllKillNpcNum();
    u16 getAllKillNpcNum();
    void clearAllContinueNum();
    u16 getAllContinueNum();
    void clearAllStageTime();
    void addAllStageTime(u32 time);
    void getAllStageTime(u32 *hour, u32 *min, u32 *sec);
    void offBossBar();
    void onBossBar();
    int isBossBar();
    void SetOliviaCostumeNo(u32 no);
    int GetOliviaCostumeNo();
    void setField0x88(s16 value); /* only 0 to 999 */

    CORE_SAVE *m_pSave; /* 0x0 */
};

extern cCoreSave CoreSave;

#endif
