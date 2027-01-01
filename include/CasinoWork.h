/* The state of the casino and its arena. */
#ifndef CASINOWORK_H
#define CASINOWORK_H

#include "types.h"

/* GUESS: the names; a battle of the arena */
struct COLISEUM_ENTRY {
    s16 m_No;          /* 0x00 from 1 on */
    u16 m_RoomNo;      /* 0x02 where it is fought: 0x40, 0x41, 0x42, 0x4E or 0x4F */
    u16 m_Stage;       /* 0x04 the stage that must be cleared before */
    u8 m_LevelStage;   /* 0x06 cEmManage::m_LevelStage */
    s16 m_Type;        /* 0x08 2, 3 or 5: its picture in the list */
    s16 m_EmNum;       /* 0x0A the number of enemies */
    int m_Time;        /* 0x0C seconds, 0: as long as it takes */
    int m_Prize;       /* 0x10 only for the first time */
    s16 m_VitalItem;   /* 0x14 how many the player has, -1: his own ones */
    s16 m_Vital;       /* 0x16 per cent when m_VitalItem is -1 */
    s16 m_TensionItem; /* 0x18 the same for the gauge */
    f32 m_HeatGage;    /* 0x1C per cent when m_TensionItem is -1 */
    s16 m_ReelItem;    /* 0x20 -1: his own ones */
    u8 m_ReelNum;      /* 0x22 so many of them are filled */
    int m_BgmNo;       /* 0x24 eBgmReqNo */
};

class CasinoWork {
public:
    /* the numbers of the bits of m_Flag. GUESS: the names */
    enum {
        BIT_WARM_UP = 0,      /* SetWarmUpRoom was called */
        BIT_LEVEL = 1,        /* the level of the game goes up and down in a battle of the arena, too */
        BIT_LAST_BATTLE = 2,  /* set together with it, in the battle 40 */
        BIT_KUROHUKU = 3,     /* cScenario::beginKurohukuBattle */
        BIT_KUROHUKU_WIN = 4
    };

    CasinoWork();
    COLISEUM_ENTRY getEntry() { return m_Entry; } /* GUESS: the names of these six */
    void setEntry(const COLISEUM_ENTRY &entry) { m_Entry = entry; }
    int getEntryNo() { return m_EntryNo; }
    int getEntryTop() { return m_EntryTop; }
    void setEntryNo(int no) { m_EntryNo = no; }
    void setEntryTop(int top) { m_EntryTop = top; }
    void init();
    void SetWarmUpRoom(int vital, f32 heatGage, s16 levelPoint, u16 godItem); /* what ResetWarmUpRoom gives back */
    void ResetWarmUpRoom();

    u32 m_Flag;             /* 0x00 BIT_... */
    int m_Vital;            /* 0x04 */
    f32 m_HeatGage;         /* 0x08 */
    s16 m_LevelPoint;       /* 0x0C */
    u16 m_GodItem;          /* 0x0E */
    s16 m_EntryNo;          /* 0x10 the battle that was chosen last */
    s16 m_EntryTop;         /* 0x12 the first line of the list then */
    u32 field_0x14;         /* 0x14 */
    COLISEUM_ENTRY m_Entry; /* 0x18 */
};

extern CasinoWork g_CasinoWork;

#endif
