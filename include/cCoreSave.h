#ifndef CCORESAVE_H
#define CCORESAVE_H

#include "fpu.h"
#include "types.h"
#include "cEvent.h"
#include "objId.h"
#include "vec.h"

/* GUESS: the names of the values; a skill and a command can be negative, a difficulty can not */
enum PL_SKILL {
    PL_SKILL_NONE = -1,
    PL_SKILL_NUM = 0x72
};

enum eCommandNo {
    COMMAND_NO_NONE = -1,
    COMMAND_NO_NUM = 0x1F /* in m_ReelCommand: none */
};

enum eDifficulty {
    DIFFICULTY_EASY,
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD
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

    u16 m_RoomNo;   /* 0x0 0xFFFF: free */
    u16 m_ObjId;    /* 0x2 eObjId */
    ITEM_FLAG m_Flag; /* 0x4 of the cOmItem */
    s8 m_AngY;      /* 0x5 in steps of two degrees */
    u16 m_No;       /* 0x6 counted up with each item */
    s16 m_Pos[3];   /* 0x8 in 1/10 */
    u16 m_DropItem; /* 0xE eObjId, 0xFFFF = none */
};

/* one of the series of blows that the player puts together */
struct COMBO_SAVE {
    int m_Skill[6]; /* 0x00 PL_SKILL */
    s8 m_Lv[6];     /* 0x18 */
    int m_Max;      /* 0x20 how many blows it can have */
};

/* GUESS: the names of the type and of the member */
struct CORE_SAVE_FLAG {
    CORE_SAVE_FLAG() { m_Flag = 0; }

    u32 m_Flag; /* 0x0 */
};

struct CORE_SAVE {
    enum eFlag {
        FLAG_R806_OPENING = 0x10000, /* the first scene of r806 was shown */
        FLAG_COLISEUM_LAST = 0x800000, /* GUESS: the last battle of the arena is in its list */
        FLAG_WARM_UP_MESS = 0x1000000,  /* GUESS: the names; r000 has shown its text for the room to try blows */
        FLAG_COLISEUM_MESS = 0x2000000, /* and the one for the battles of the arena */
        FLAG_COLISEUM = 0x4000000,    /* GUESS: a battle of the arena is on */
        FLAG_CASINO_TICKET = 0x8000000 /* the first ticket was won, its text was shown */
    };

    enum eOption {
        OPTION_BOSS_BAR = 1 /* GUESS: the bars of the bosses are drawn */
    };

    u32 m_GlobalTime;           /* 0x0000 */
    u32 m_StageTime;            /* 0x0004 */
    u32 m_SaveCount;            /* 0x0008 999 at most */
    u16 m_RoomNo;               /* 0x000C */
    u16 field_0x0e;             /* 0x000E Sys + 0x5b6 */
    u16 m_ClearNum;             /* 0x0010 99 at most */
    u16 m_ContinueNum;          /* 0x0012 */
    u32 m_Flag;                 /* 0x0014 eFlag */
    int field_0x18;             /* 0x0018 */
    s16 m_GameLevelPoint;       /* 0x001C */
    s8 m_LevelKeep;             /* 0x001E so often the level stays when there are not enough points for it */
    s8 m_Difficulty;            /* 0x001F eDifficulty */
    int m_Gold;                 /* 0x0020 999999 at most */
    int m_AddGoldNum;           /* 0x0024 */
    int m_AddGold[16];          /* 0x0028 the last amounts that addGold got */
    int m_KeyCardNum;           /* 0x0068 0 to 9 */
    int m_KeyNum;               /* 0x006C 0 to 9 */
    int m_KeyItemNum[4];        /* 0x0070 each 0 to 9 */
    int m_VitalMax;             /* 0x0080 */
    int m_Vital;                /* 0x0084 */
    s16 field_0x88;             /* 0x0088 */
    u8 m_ComboST;               /* 0x008A 1 to 6 */
    s16 m_KillEmNum[5];         /* 0x008C for each level of the game */
    s16 m_KillNpcNum;           /* 0x0096 */
    u8 m_ReelCommand[10];       /* 0x0098 eCommandNo, 0x1F = none */
    u32 m_ClearStage;           /* 0x00A4 one bit for each stage */
    u8 m_GodItem[6];            /* 0x00A8 */
    u8 m_CostumeNo;             /* 0x00AE */
    u8 m_CostumeNoOld;          /* 0x00AF */
    s8 m_Skill[128];            /* 0x00B0 for each PL_SKILL */
    u32 m_GodReel;              /* 0x0130 one bit for each eCommandNo */
    u8 m_ShopItem[32];          /* 0x0134 */
    u8 m_VitalItem;             /* 0x0154 0 to 13 */
    u8 m_TensionItem;           /* 0x0155 0 to 5 */
    u8 m_ReelItem;              /* 0x0156 so many of m_GodItem can be used */
    u8 m_Paper;                 /* 0x0157 */
    u8 field_0x158;             /* 0x0158 this and the next six: cDoor::m_CasinoJump */
    u8 field_0x159;             /* 0x0159 */
    u16 m_CasinoRoomNo;         /* 0x015A */
    f32 m_CasinoPosX;           /* 0x015C */
    f32 m_CasinoPosY;           /* 0x0160 */
    f32 m_CasinoPosZ;           /* 0x0164 */
    f32 m_CasinoAngY;           /* 0x0168 */
    u32 m_CasinoFlag;           /* 0x016C: DOOR_JUMP::m_Flag */
    int m_SoundOutMode;         /* 0x0170 */
    int m_Vibration;            /* 0x0174 */
    int m_Language;             /* 0x0178 cSys::m_Language */
    u8 field_0x17c[0x4];        /* 0x017C */
    EVENT_RESERVE m_EventReserve; /* 0x0180 */
    COMBO_SAVE m_Combo[6];      /* 0x01B0 */
    u16 m_ItemNo;               /* 0x0288 m_No of the next item */
    ITEM_SAVE m_Item[128];      /* 0x028A */
    u8 field_0xa8a[0x102];      /* 0x0A8A */
    CORE_SAVE_FLAG field_0xb8c; /* 0x0B8C */
    u32 m_MenuFlag;             /* 0x0B90 one bit for each number */
    int m_CasinoTicketNum;      /* 0x0B94 0 to 9 */
    u32 m_FightingRingClear[4]; /* 0x0B98 one bit for each battle of the arena */
    int m_FightingRingEmListNo; /* 0x0BA8 the battle of the arena that was chosen */
    u16 m_AllKillEmNum[5];      /* 0x0BAC like m_KillEmNum, over all stages */
    u16 m_AllKillNpcNum;        /* 0x0BB6 */
    u16 m_AllContinueNum;       /* 0x0BB8 */
    u16 m_Option;               /* 0x0BBA eOption */
    u32 m_AllStageTime;         /* 0x0BBC */
    u32 m_OliviaCostumeNo;      /* 0x0BC0 */
    u8 field_0xbc4[0x8DC];      /* 0x0BC4 */
    /* size 0x14A0 */
};

/* what the game remembers of the player: written to the memory card */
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
    void addGold(int gold, bool a);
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

    CORE_SAVE *m_pSave; /* 0x0 */
};

extern cCoreSave CoreSave;

extern "C" void func_001FBDA0(cCoreSave *pCoreSave, s16 value); /* into field_0x88, when it is below 1000 */

#endif
