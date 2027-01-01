/* The list of the battles of the arena, where the player chooses one. */
#ifndef COLISEUMEMSELECT_H
#define COLISEUMEMSELECT_H

#include "types.h"
#include "string.h"
#include "cIDBase.h"
#include "CasinoWork.h"
#include "CustomIDWork.h"

/* GUESS: the names of the class and of its functions; the parts of the picture */
class ColiseumEmSelectId {
public:
    enum {
        LINE_NUM = 7
    };
    /* the parts; those of a line stand LINE_NUM times behind each other */
    enum {
        ID_GOLD = 0x02,
        ID_CURSOR = 0x08,
        ID_CURSOR_BAR = 0x09,
        ID_NOT_CLEAR = 0x0A,
        ID_CLEAR = 0x11,
        ID_NO = 0x18,
        ID_TYPE = 0x1F,
        ID_EM_NUM = 0x26,
        ID_TIME = 0x2D, /* three for each line: minutes, seconds, the sign between them */
        ID_PRIZE = 0x42,
        ID_LOCKED = 0x49,
        ID_REEL_ITEM = 0x50, /* up to 6 */
        ID_STATUS = 0x56,
        ID_VITAL_MAX = 0x57,
        ID_VITAL = 0x58,
        ID_HEAT_MAX = 0x5B,
        ID_HEAT = 0x5C,
        ID_STATUS_BACK = 0x60,
        ID_SCROLL_UP = 0x61,
        ID_SCROLL_DOWN = 0x62,
        ID_SCROLL_BACK = 0x64,
        ID_SCROLL_BAR = 0x66,
        ID_NO_TIME = 0x68,
        ID_NUM = 0x6F /* SetDisp: all */
    };
    enum eStatus {
        STATUS_LOCKED = 1,
        STATUS_OPEN = 2
    };
    enum {
        MESS_NO_TIME = 0x102B
    };

    ColiseumEmSelectId();
    void Initialize();
    void Release();
    void Move();
    void Trans();
    void SetDisp(int no, int isDisp);
    void InitDisp();
    void SetDispStatus(int isDisp);
    void SetGold(int gold);
    void SetClear(u16 line, int isClear, int isDisp);
    void SetNo(u16 line, int no, int isDisp);
    void SetType(u16 line, int type, int isDisp);
    void SetEmNum(u16 line, int num, int isDisp);
    void SetDummy(u16 line, int unused, int isDisp); /* nothing */
    void SetTime(u16 line, int time, int isDisp);
    void SetPrize(u16 line, int prize, int isDisp);
    void SetLocked(u16 line, int isDisp);
    void SetCursor(u16 line, int isDisp);
    void SetCursorAnim(int isAnim);
    void SetDispScroll(int isDisp);
    void InitScroll(int num, int lineNum);
    void SetScroll(int num, int lineNum, int top);
    void SetStatus(u8 status, s16 vitalMax, s16 vital, s16 heatMax, s16 heat, s16 reelItem, s16 reelNum);

    int field_0x00;               /* 0x0000 */
    cIDBase m_ID;                 /* 0x0010 */
    CustomIDWork m_Parts[ID_NUM]; /* 0x0060 */
};

/* GUESS: the names; ColiseumBattle begins with the same */
class ColiseumWork {
public:
    ColiseumWork() { memset(this, 0, sizeof(*this)); }
    bool isWaitEnd() {
        if (m_Wait) {
            m_Wait--;
            return false;
        }
        return true;
    }

    int field_0x00;      /* 0x00 */
    int m_State;         /* 0x04 the function that Main calls */
    int m_Step;          /* 0x08 */
    int m_SubStep;       /* 0x0C GUESS: only set to 0 */
    int m_Wait;          /* 0x10 frames */
    u8 field_0x14[0x40]; /* 0x14 */
};

class ColiseumEmSelect : public ColiseumWork {
public:
    enum {
        LINE_NUM = ColiseumEmSelectId::LINE_NUM,
        ENTRY_NUM = 51 /* the last one only with CORE_SAVE::FLAG_COLISEUM_LAST */
    };
    /* m_State */
    enum {
        STATE_SELECT = 0,
        STATE_CANCEL = 1,
        STATE_START = 2
    };
    /* m_Flag */
    enum {
        FLAG_CANCEL = 1, /* the player goes without a battle */
        FLAG_FADE = 2
    };
    enum {
        FADE_IN = 0,
        FADE_OUT = 1
    };

    ColiseumEmSelect();
    void Initialize();
    void Release(); /* GUESS: the names from here on */
    void Main();
    void MoveSelect();
    void MoveCancel();
    void MoveStart();
    void SetLine(u16 line, const COLISEUM_ENTRY *pEntry, int isDisp);
    void SetStatus(int isDisp);
    void StartFade(u8 type);
    void EndFade();
    int IsOpen(int no, int stage);

    u32 m_Flag;               /* 0x0054 */
    ColiseumEmSelectId m_Id;  /* 0x0060 */
    u8 field_0x3690[0x118];   /* 0x3690 */
    COLISEUM_ENTRY m_Entry;   /* 0x37A8 the one below the cursor */
    s16 m_No;                 /* 0x37D0 its place in the table */
    s16 m_Line;               /* 0x37D2 */
    s16 m_Top;                /* 0x37D4 the one in the first line */
    s16 m_Num;                /* 0x37D6 */
    void *m_pFile;            /* 0x37D8 */
};

extern COLISEUM_ENTRY g_ColiseumEntry[ColiseumEmSelect::ENTRY_NUM]; /* GUESS: the name */

#endif
