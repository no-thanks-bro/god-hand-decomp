#ifndef CCORESAVE_H
#define CCORESAVE_H

#include "types.h"

class cMatrix;

/* GUESS: the names of the values; a skill and a command can be negative, a difficulty can not */
enum PL_SKILL {
    PL_SKILL_NONE = -1,
    PL_SKILL_NUM = 0x80
};

enum eCommandNo {
    COMMAND_NO_NONE = -1,
    COMMAND_NO_NUM = 0x1F
};

enum eDifficulty {
    DIFFICULTY_EASY,
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD
};

/* an item that lies in a room that is remembered
   GUESS: the names of the three types of this file without functions, and of their members */
struct ITEM_SAVE {
    u16 m_RoomNo;   /* 0x0 0xFFFF: free */
    u16 m_ObjId;    /* 0x2 eObjId */
    u8 field_0x04;  /* 0x4 */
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

struct CORE_SAVE {
    enum eFlag {
        FLAG_R806_OPENING = 0x10000, /* the first scene of r806 was shown */
        FLAG_COLISEUM = 0x4000000    /* GUESS: a battle of the arena is on */
    };

    u32 m_GlobalTime;           /* 0x0000 */
    u32 m_StageTime;            /* 0x0004 */
    u32 m_SaveCount;            /* 0x0008 999 at most */
    u16 m_RoomNo;               /* 0x000C */
    u16 field_0x0e;             /* 0x000E */
    u16 m_ClearNum;             /* 0x0010 99 at most */
    u16 m_ContinueNum;          /* 0x0012 */
    u32 m_Flag;                 /* 0x0014 eFlag */
    int field_0x18;             /* 0x0018 */
    s16 m_GameLevelPoint;       /* 0x001C */
    u8 field_0x1e;              /* 0x001E */
    s8 m_Difficulty;            /* 0x001F eDifficulty */
    int m_Gold;                 /* 0x0020 999999 at most */
    int m_AddGold;              /* 0x0024 */
    int field_0x28[16];         /* 0x0028 */
    int m_KeyCardNum;           /* 0x0068 0 to 9 */
    int m_KeyNum;               /* 0x006C 0 to 9 */
    int field_0x70[4];          /* 0x0070 each 0 to 9 */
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
    u8 field_0x134[32];         /* 0x0134 */
    u8 m_VitalItem;             /* 0x0154 0 to 13 */
    u8 m_TensionItem;           /* 0x0155 0 to 5 */
    u8 m_ReelItem;              /* 0x0156 so many of m_GodItem can be used */
    u8 m_Paper;                 /* 0x0157 */
    u8 field_0x158;             /* 0x0158 this and the next six: from Door */
    u8 field_0x159;             /* 0x0159 */
    u16 field_0x15a;            /* 0x015A */
    f32 field_0x15c;            /* 0x015C */
    f32 field_0x160[3];         /* 0x0160 */
    int field_0x16c;            /* 0x016C */
    int m_SoundOutMode;         /* 0x0170 */
    int field_0x174;            /* 0x0174 */
    int field_0x178;            /* 0x0178 */
    u8 field_0x17c[0x4];        /* 0x017C */
    u8 field_0x180[0x30];       /* 0x0180 */
    COMBO_SAVE m_Combo[6];      /* 0x01B0 */
    u16 m_ItemNo;               /* 0x0288 m_No of the next item */
    ITEM_SAVE m_Item[128];      /* 0x028A */
    u8 field_0xa8a[0x106];      /* 0x0A8A */
    u32 field_0xb90;            /* 0x0B90 one bit for each number */
    int m_CasinoTicketNum;      /* 0x0B94 0 to 9 */
    u32 m_FightingRingClear[4]; /* 0x0B98 one bit for each battle of the arena */
    int m_FightingRingEmListNo; /* 0x0BA8 the battle of the arena that was chosen */
    u16 m_AllKillEmNum[5];      /* 0x0BAC like m_KillEmNum, over all stages */
    u16 m_AllKillNpcNum;        /* 0x0BB6 */
    u16 m_AllContinueNum;       /* 0x0BB8 */
    u16 field_0xbba;            /* 0x0BBA bit 0 is used */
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
    void stageInit();
    int getGameLevel();
    void setGameLevel(int level);
    void addGameLevelPoint(int point);
    void GameLevelUp();
    int getGameLevelPoint();
    void setGameDifficulty(eDifficulty difficulty);
    int getGameDifficulty();
    void setClearNum(u16 num);
    int getClearNum();
    void setGold(int gold);
    int getGold();
    void addGold(int gold, bool a);
    void initAddGold();
    void subGold(int gold);
    void setKeyCardNum(int num);
    int getKeyCardNum();
    void setKeyNum(int num);
    int getKeyNum();
    void clearGodItem();
    int addGodItem(u8 item);
    int getGodItemNum();
    void useGodItem();
    int getGodItem();
    int getVital();
    int getVitalMax();
    void setVital(int vital);
    void addVitalItem(u8 num);
    void addTensionItem(u8 num);
    void addReelItem(u8 num);
    int getReelItem();
    void setSkill(PL_SKILL skill, s8 value);
    int getSkill(PL_SKILL skill);
    void translateSaveItem(u16 roomTo, u16 roomFrom, const cMatrix &mtx);
    int getCombo(u32 combo, u32 no);
    int getComboLv(u32 combo, u32 no);
    void setCombo(u32 combo, u32 no, PL_SKILL skill, s8 lv);
    int getComboMax(u32 combo);
    void setComboMax(u32 combo, int max);
    void setGodReel(eCommandNo no);
    int ckGodReel(eCommandNo no);
    void addComboST(u8 num);
    int getComboST();
    void clearKillEmNum();
    int getKillEmNum(int level);
    void addKillEmNum();
    void clearKillNpcNum();
    int getKillNpcNum();
    void addKillNpcNum();
    int getContinueNum();
    void initContinueNum();
    void setClearStage(u16 stage);
    int ckClearStage(u16 stage);
    int getCostumeNo();
    void setCostumeNo(u8 no);
    int ckPaper();
    void setCasinoTicketNum(int num);
    int getCasinoTicketNum();
    void addCasinoTicket(int num);
    void SetFightingRingClearFlag(u32 no, bool clear);
    int GetFightingRingEmListNo();
    int getAllKillEmNum(int level);
    int getAllKillNpcNum();
    int getAllContinueNum();
    void addAllStageTime(u32 time);
    void getAllStageTime(u32 *hour, u32 *min, u32 *sec);
    void SetOliviaCostumeNo(u32 no);
    int GetOliviaCostumeNo();

    CORE_SAVE *m_pSave; /* 0x0 */
};

extern cCoreSave CoreSave;

#endif
