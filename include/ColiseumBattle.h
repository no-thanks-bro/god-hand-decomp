/* The battles of the arena. */
#ifndef COLISEUMBATTLE_H
#define COLISEUMBATTLE_H

#include "types.h"
#include "CasinoWork.h"
#include "cIDBase.h"
#include "ColiseumEmSelect.h"
#include "CustomIDWork.h"
#include "objId.h"
#include "vec.h"

class cDamageGive;
class cGameObj;
class cObj;

/* GUESS: the names of the class and of its functions; the parts of the picture */
class ColiseumBattleId {
public:
    enum {
        ID_READY = 0,
        ID_READY_LIGHT = 1,
        ID_CLEAR = 2,
        ID_TIME_OVER = 4,
        ID_EM_NUM_BACK = 5,
        ID_EM_NUM = 6,
        ID_TIME_MIN = 7,
        ID_TIME_SEC = 8,
        ID_TIME_DEC = 9,
        ID_TIME_BACK = 10,
        ID_BONUS = 13, /* five of them */
        ID_BONUS_GOLD = 14,
        ID_NUM = 18 /* SetDisp: all */
    };
    enum { /* m_Mess */
        ID_MESS_WINDOW = 0, /* the other two hang on it */
        ID_MESS_TEXT = 2,
        ID_MESS_NUM = 3
    };
    enum { /* eIdNo in the file */
        ID_BATTLE = 1,
        ID_MESS = 2
    };
    enum { /* the sound, of SE_BLK_ROOM */
        SE_NO_READY = 0x105
    };
    enum { /* the text after the last battle: "Check the shop" */
        MESS_CHECK_SHOP = 0x300F
    };
    enum { /* SetMess */
        MESS_OFF = 0,
        MESS_ON = 1,
        MESS_IN = 2,
        MESS_OUT = 3
    };
    enum { /* m_Flag; the same as numbers of the bits */
        FLAG_READY = 1,
        FLAG_CLEAR = 2,
        FLAG_TIME_OVER = 4,
        NO_READY = 0,
        NO_CLEAR = 1,
        NO_TIME_OVER = 2
    };

    ColiseumBattleId();
    void Initialize();
    void Release();
    void Move();
    void Trans();
    void SetDisp(int no, int isDisp);
    void InitDisp(int isTime);
    void SetEmNum(int num, int isDisp);
    void SetTime(int isDisp, int min, int sec, int dec, int isWarn);
    void StartReady();
    void MoveReady();
    void SetClear(int isDisp);
    void MoveClear();
    void StartTimeOver();
    void MoveTimeOver();
    void SetBonus(int isDisp, int gold);
    void SetMess(u16 type);

    u32 m_Flag;                       /* 0x000 */
    cIDBase m_ID;                     /* 0x010 */
    CustomIDWork m_Parts[ID_NUM];     /* 0x060 */
    int m_ReadyStep;                  /* 0x918 */
    int m_ReadyTimer;                 /* 0x91C */
    int m_ClearStep;                  /* 0x920 */
    int m_ClearTimer;                 /* 0x924 */
    int m_TimeOverStep;               /* 0x928 */
    int m_TimeOverTimer;              /* 0x92C */
    cIDBase m_MessID;                 /* 0x930 */
    CustomIDWork m_Mess[ID_MESS_NUM]; /* 0x980 */
};

/* GUESS: the names of the members, and of the functions but the first four */
class ColiseumBattle : public ColiseumWork {
public:
    enum { /* things in the ring that only some battles have: the layer of the scenery, then those that one runs into */
        LAYER_STAND = 4,
        COLL_LAYER_STAND = 4,
        COLL_LAYER_BOX = 5,
        COLL_LAYER_DRUM = 6
    };
    enum { /* m_State */
        STATE_BATTLE = 0,
        STATE_CLEAR = 1,
        STATE_TIME_OVER = 3,
        STATE_END = 4
    };
    enum { /* m_Step of STATE_BATTLE */
        BATTLE_INIT,
        BATTLE_FADE,
        BATTLE_READY,
        BATTLE_READY_WAIT,
        BATTLE_FIGHT,
        BATTLE_WIN,
        BATTLE_LOSE
    };
    enum { /* m_Step of STATE_CLEAR */
        CLEAR_INIT,
        CLEAR_PRIZE,
        CLEAR_BONUS_CHECK,
        CLEAR_BONUS,
        CLEAR_BONUS_WAIT,
        CLEAR_BONUS_COUNT,
        CLEAR_MESS_CHECK,
        CLEAR_MESS,
        CLEAR_MESS_WAIT,
        CLEAR_FADE,
        CLEAR_ROOM_JUMP
    };
    enum { /* m_Step of STATE_TIME_OVER */
        TIME_OVER_INIT,
        TIME_OVER_GAME_OVER,
        TIME_OVER_WAIT
    };
    enum { /* m_Step of STATE_END */
        END_INIT,
        END_FADE,
        END_WAIT
    };
    enum { /* m_Flag; the same as numbers of the bits */
        FLAG_END = 0x01,
        FLAG_FADE = 0x02,
        FLAG_CTRL_OFF = 0x04,
        FLAG_FENCE = 0x08,
        FLAG_ALL_CLEAR = 0x10, /* the last battle was won for the first time */
        NO_FADE = 1,
        NO_CTRL_OFF = 2,
        NO_FENCE = 3,
        NO_ALL_CLEAR = 4
    };
    enum {
        FADE_IN = 0,
        FADE_OUT = 1
    };
    enum { /* the sounds of a wall that hurts, of SE_BLK_ROOM */
        SE_NO_FENCE_1 = 0xD2,
        SE_NO_FENCE_2 = 0xD3
    };
    enum {
        OBJ_NUM = 30,
        FENCE_NUM = 6,
        BONUS_GOLD = 50000,
        BONUS_STEP = 1000 /* what the count adds in a frame */
    };

    ColiseumBattle();
    void Initialize();
    void Main();
    void PlCtrlOff(bool off);

    void Release();
    void MoveBattle();
    void MoveClear();
    void MoveState2(); /* nothing */
    void MoveTimeOver();
    void MoveEnd();
    int GetEmNum();   /* the enemies that are alive */
    void StartEm();   /* all of them begin */
    void InitPlayer(); /* energy, gauge and reel as the entry wants them */
    void StartFade(u8 type);
    void EndFade();
    void InitTime();
    void MoveTime(int isDisp);
    /* the walls of the arena hurt who comes near them */
    void SetFenceHit(const cVec &pos, const cVec &dir);
    void InitFence();
    void CheckFence(cGameObj *pObj, f32 range);
    void CheckFence(cGameObj *pObj);
    void MoveFence();
    void MoveCommon(); /* nothing; in each frame of every state */
    cObj *SetObj(int id, const cVec &pos, f32 angY); /* 0: it could not be made */
    /* one battle each: its number in the list. GUESS: 00 is what the plain ones share */
    void InitBattle00();
    void MoveBattle00();
    void InitBattle03();
    void MoveBattle03();
    void InitBattle04();
    void MoveBattle04();
    void InitBattle05();
    void MoveBattle05();
    void InitBattle07();
    void MoveBattle07();
    void InitBattle08();
    void MoveBattle08();
    void InitBattle09();
    void MoveBattle09();
    void InitBattle10();
    void MoveBattle10();
    void InitBattle12();
    void MoveBattle12();
    void InitBattle14();
    void MoveBattle14();
    void InitBattle15();
    void MoveBattle15();
    void InitBattle16();
    void MoveBattle16();
    void InitBattle17();
    void MoveBattle17();
    void InitBattle20();
    void MoveBattle20();
    void InitBattle21();
    void MoveBattle21();
    void InitBattle27();
    void MoveBattle27();
    void InitBattle28();
    void MoveBattle28();
    void InitBattle30();
    void MoveBattle30();
    void InitBattle35();
    void MoveBattle35();
    void InitBattle36();
    void MoveBattle36();
    void InitBattle40();
    void MoveBattle40();
    void InitBattle42();
    void MoveBattle42();
    void InitBattle49();
    void MoveBattle49();
    void InitBattle51();
    void MoveBattle51();
    void AppearEm(u8 no); /* an enemy of the room comes into the battle */

    u32 m_Flag;                          /* 0x054 */
    ColiseumBattleId m_Id;               /* 0x060 */
    COLISEUM_ENTRY m_Entry;              /* 0xB60 */
    int m_DeadNum;                       /* 0xB88 */
    int m_EmTotal;                       /* 0xB8C the enemies that have come until now */
    int m_EmNo;                          /* 0xB90 the one that came last, for battles where they come again */
    int m_BattleStep;                    /* 0xB94 of MoveBattle01 and so on */
    f32 m_Time;                          /* 0xB98 what is left of the time, 30 for a second */
    u8 field_0xb9c[0x4];                 /* 0xB9C */
    int m_BattleTimer;                   /* 0xBA0 */
    int m_Bonus;                         /* 0xBA4 */
    int m_BonusCount;                    /* 0xBA8 */
    u32 m_DeadFlag;                      /* 0xBAC battle 16: which of the enemies are dead */
    cDamageGive *m_pFenceDmg[FENCE_NUM]; /* 0xBB0 */
    u32 m_FenceDmgNum;                   /* 0xBC8 those that were used in this frame */
    cVec field_0xbd0[9];                 /* 0xBD0 */
    int field_0xc60;                     /* 0xC60 */
    cObj *m_pObj[OBJ_NUM];               /* 0xC64 */
    /* size 0xCE0 */
};

#endif
